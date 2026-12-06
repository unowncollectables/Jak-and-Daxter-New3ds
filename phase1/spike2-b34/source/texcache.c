//-----------------------------------------------------------------------------
// texcache.c -- see texcache.h and streaming-design.md.
//
// Structure:
//   bundles[slot]  : open FILE*, parsed records, remap table
//                    (local tex_id -> pool index, -1 = not resident)
//   pool[entry]    : one texture slot shared by all bundles; an entry
//                    knows its (bundle slot, local id), its stored byte
//                    count, whether it is mip-0-only (partial), and its
//                    last-used tick for LRU.
//
// Purge order (streaming-design.md SS4.3): LRU among entries whose
// bundle is not pinned and not the active bundle; if still over budget,
// LRU among active-bundle entries; pinned entries are never purged by
// the budget path.
//-----------------------------------------------------------------------------
#include "texcache.h"

#include <string.h>
#include <stdlib.h>

typedef struct {
	bool     open;
	FILE*    f;
	uint32_t count;
	uint32_t index_tex_count;
	TexCacheRecord* records; // count entries
	int32_t* remap;          // count entries: local id -> pool index or -1
	bool     pinned;
	char     name[64];       // Build 25: basename of the bundle path,
	                         // for the TEXUP census lines
} Bundle;

typedef struct {
	bool     used;
	int      bundle;     // slot
	int32_t  local_id;
	bool     partial;    // mip-0 only (neighbour stage 1)
	uint32_t bytes;      // stored payload bytes (accounting unit)
	uint64_t last_used;
	TexCacheTex tex;
} Entry;

static Bundle g_bundles[TEXCACHE_MAX_BUNDLES];
static Entry  g_pool[TEXCACHE_MAX_ENTRIES];
static int    g_active = -1;
static uint32_t g_budget = TEXCACHE_DEFAULT_BUDGET;
static uint64_t g_tick = 0;
static TexCacheStats g_stats;

// Build 22 (F-3): remap sentinel for the negative cache. A texture
// whose install failed is marked failed for the bundle's lifetime
// (a fresh texcache_open_bundle re-initialises the remap, so retry
// happens only on a fresh level load). Before F-3, remap stayed -1
// and every bind of a failed id re-ran malloc + SD fread +
// C3D_TexInit, every frame (build22-citadel-audit.md SS3/F-3).
#define TC_REMAP_FAILED (-2)

// Build 22 (F-1): preload reserve hook -- see texcache.h.
static uint32_t g_reserve_bytes = 0;
static uint32_t (*g_reserve_fn)(void) = NULL;
static TexCacheProgressCb g_progress_cb = NULL; // default: no callback
static void*  g_progress_ctx = NULL;
static TexCacheCensusCb g_census_cb = NULL; // Build 25: default none
static void*  g_census_ctx = NULL;

// Build 31 (lane 1): the texmip= level-0 clamp arm. Applies to
// resident full-chain entries immediately and to every future
// install; see texcache.h.
static bool g_mip_clamp = false;

void texcache_set_mip_clamp(bool clamp)
{
	g_mip_clamp = clamp;
#ifndef TEXCACHE_HOST
	for (int i = 0; i < TEXCACHE_MAX_ENTRIES; i++)
	{
		Entry* e = &g_pool[i];
		if (!e->used || !e->tex.initialised || !e->tex.has_mips)
			continue;
		e->tex.c3d.maxLevel = clamp ? 0 : e->tex.max_level_orig;
	}
#endif
}

void texcache_set_census_cb(TexCacheCensusCb cb, void* ctx)
{
	g_census_cb = cb;
	g_census_ctx = ctx;
}

static uint32_t rd32(const uint8_t* p) { uint32_t v; memcpy(&v, p, 4); return v; }

// ---- size math (TEXTURE-SPEC.md) -------------------------------------------

uint32_t texcache_level_size(uint32_t fmt, uint32_t sw, uint32_t sh)
{
	switch (fmt) {
		case 0: return (sw / 4) * (sh / 4) * 8;   // ETC1
		case 1: return (sw / 4) * (sh / 4) * 16;  // ETC1A4
		case 2: case 3: return sw * sh * 2;       // RGB565 / RGBA5551
		case 4: return sw * sh * 4;               // RGBA8
	}
	return 0;
}

// Stored dims for mip level `lvl` of a record (spec: dims halve, stored
// dims padded to a multiple of 8, minimum 8).
static void level_dims(const TexCacheRecord* rec, uint32_t lvl,
	uint32_t* sw, uint32_t* sh)
{
	uint32_t w = rec->pad_w >> lvl; if (w == 0) w = 1;
	uint32_t h = rec->pad_h >> lvl; if (h == 0) h = 1;
	*sw = w < 8 ? 8 : ((w + 7) & ~7u);
	*sh = h < 8 ? 8 : ((h + 7) & ~7u);
}

uint32_t texcache_level0_bytes(const TexCacheRecord* rec)
{
	uint32_t sw, sh;
	level_dims(rec, 0, &sw, &sh);
	return texcache_level_size(rec->format, sw, sh);
}

// ---- platform texture load/free ---------------------------------------------

#ifdef TEXCACHE_HOST
static uint32_t fnv1a(const uint8_t* p, uint32_t n)
{
	uint32_t h = 2166136261u;
	for (uint32_t i = 0; i < n; i++) { h ^= p[i]; h *= 16777619u; }
	return h;
}
#endif

// Read and install one texture's payload. mip0_only stores only level 0.
// Returns stored bytes, or 0 on failure.
static uint32_t entry_load(Entry* e, Bundle* b, const TexCacheRecord* rec,
	bool mip0_only)
{
	uint32_t want = mip0_only ? texcache_level0_bytes(rec) : rec->data_bytes;
	if (want == 0 || want > rec->data_bytes)
		return 0;
	if (fseek(b->f, (long)rec->data_offset, SEEK_SET) != 0)
		return 0;
#ifdef TEXCACHE_HOST
	uint8_t* buf = (uint8_t*)malloc(want);
	if (!buf)
		return 0;
	if (fread(buf, 1, want, b->f) != want) { free(buf); return 0; }
	e->tex.w = rec->pad_w; e->tex.h = rec->pad_h; e->tex.format = rec->format;
	e->tex.data = buf;
	e->tex.stored_bytes = want;
	e->tex.checksum = fnv1a(buf, want);
	(void)e;
	return want;
#else
	// 3DS path: the level-copy logic of the Build 14 harness loader
	// (loadTextureBundle), verbatim in spirit -- copy each mip level
	// while the bundle's stored-dims size math and citro3d's own agree.
	static const GPU_TEXCOLOR gpu_fmt[5] = {
		GPU_ETC1, GPU_ETC1A4, GPU_RGB565, GPU_RGBA5551, GPU_RGBA8
	};
	if (rec->format > 4)
		return 0;
	uint8_t* staging = (uint8_t*)malloc(want);
	if (!staging)
		return 0;
	if (fread(staging, 1, want, b->f) != want) { free(staging); return 0; }
	C3D_Tex* tex = &e->tex.c3d;
	bool ok;
	if (!mip0_only && rec->mip_levels > 1)
		ok = C3D_TexInitMipmap(tex, (u16)rec->pad_w, (u16)rec->pad_h,
			gpu_fmt[rec->format]);
	else
		ok = C3D_TexInit(tex, (u16)rec->pad_w, (u16)rec->pad_h,
			gpu_fmt[rec->format]);
	if (!ok) { free(staging); return 0; }
	e->tex.initialised = true;
	const uint8_t* src = staging;
	uint32_t off = 0;
	uint32_t levels = mip0_only ? 1 : rec->mip_levels;
	// Build 34 (item 1): track what the copy loop ACTUALLY landed,
	// exactly like the main.c installers -- the sampler state below
	// keys on the copied chain, never on the record's claim.
	bool any_mip = false;
	int highest = 0;
	for (uint32_t lvl = 0; lvl < levels; lvl++) {
		uint32_t sw, sh;
		level_dims(rec, lvl, &sw, &sh);
		uint32_t bsz = texcache_level_size(rec->format, sw, sh);
		if (off + bsz > want)
			break;
		if (lvl == 0) {
			memcpy(tex->data, src, bsz);
		} else {
			if ((int)lvl > tex->maxLevel)
				break;
			if (C3D_TexCalcLevelSize(tex->size, lvl) != bsz)
				break;
			memcpy(C3D_TexGetImagePtr(tex, tex->data, lvl, NULL),
				src + off, bsz);
			any_mip = true;
			highest = (int)lvl;
		}
		off += bsz;
	}
	free(staging);
	// Build 34 (item 1): the invariant every install path now
	// keeps -- maxLevel never advertises a level the copies did
	// not land. On shipped data this never fires (the census over
	// all 3,180 records: data_bytes always covers citro3d's full
	// chain); it closes the latent hole the statedump's synthetic
	// short chain exposed.
	if (!mip0_only && rec->mip_levels > 1 && highest < (int)tex->maxLevel)
		tex->maxLevel = (uint8_t)highest;
	C3D_TexSetWrap(tex, GPU_REPEAT, GPU_REPEAT);
	C3D_TexSetFilter(tex, GPU_LINEAR, GPU_LINEAR);
	if (any_mip)
		C3D_TexSetFilterMipmap(tex, GPU_LINEAR);
	// Build 34 (item 1): the upload completion step no path ever
	// took -- flush the texture's data-cache range so the GPU
	// sampler reads the bytes the CPU just wrote. The geometry
	// paths in main.c flush every CPU-written buffer
	// (GSPGPU_FlushDataCache); textures never got the same
	// discipline, and citro3d provides C3D_TexFlush for exactly
	// this. SELF's readback is CPU-side and cannot see the gap.
	C3D_TexFlush(tex);
	// Build 31 (lane 1): record the clamp bookkeeping, then let
	// the live arm govern this install like every resident one.
	// Build 34: has_mips keys on the copied chain (any_mip), like
	// the main.c paths -- pre-B34 it keyed on the record, so a
	// short-copying chain claimed a mipmap filter (and clamp
	// bookkeeping) for levels that were never uploaded.
	e->tex.has_mips = any_mip;
	e->tex.max_level_orig = (uint8_t)tex->maxLevel;
	if (g_mip_clamp && e->tex.has_mips)
		tex->maxLevel = 0;
	e->tex.w = rec->pad_w; e->tex.h = rec->pad_h; e->tex.format = rec->format;
	e->tex.stored_bytes = want;
	// Build 25: upload census -- declared (rec->format) vs the
	// GPU_TEXCOLOR actually passed to C3D_TexInit above.
	// Build 34: the census also carries the installed sampler
	// state (param + maxLevel, post-clamp bookkeeping) so the
	// TEXUP line is an on-device witness of the statedump table.
	if (g_census_cb)
		g_census_cb(g_census_ctx, e->bundle, e->local_id, b->name,
			rec, (uint32_t)gpu_fmt[rec->format],
			(uint32_t)tex->param, (uint32_t)tex->maxLevel);
	return want;
#endif
}

static void entry_free_tex(Entry* e)
{
#ifdef TEXCACHE_HOST
	free(e->tex.data);
	e->tex.data = NULL;
#else
	if (e->tex.initialised) {
		C3D_TexDelete(&e->tex.c3d);
		e->tex.initialised = false;
	}
#endif
	e->tex.stored_bytes = 0;
}

// ---- pool management ----------------------------------------------------------

static void entry_evict(int idx)
{
	Entry* e = &g_pool[idx];
	if (!e->used)
		return;
	Bundle* b = &g_bundles[e->bundle];
	if (b->open && e->local_id >= 0 && (uint32_t)e->local_id < b->count &&
	    b->remap[e->local_id] == idx)
		b->remap[e->local_id] = -1;
	entry_free_tex(e);
	g_stats.bytes_resident -= e->bytes;
	g_stats.purges++;
	e->used = false;
	e->bytes = 0;
	e->partial = false;
}

static int pool_alloc(void)
{
	for (int i = 0; i < TEXCACHE_MAX_ENTRIES; i++)
		if (!g_pool[i].used)
			return i;
	// Pool full: evict the globally-oldest unpinned, non-active entry.
	int best = -1;
	for (int i = 0; i < TEXCACHE_MAX_ENTRIES; i++) {
		Entry* e = &g_pool[i];
		if (!e->used || g_bundles[e->bundle].pinned || e->bundle == g_active)
			continue;
		if (best < 0 || e->last_used < g_pool[best].last_used)
			best = i;
	}
	if (best >= 0)
		entry_evict(best);
	return best;
}

// Evict until bytes_resident fits the budget. Pass 1: non-active,
// non-pinned, LRU first. Pass 2 (should not happen per design SS3):
// active bundle too. Pinned is never touched.
static void enforce_budget(void)
{
	for (int pass = 0; pass < 2 && g_stats.bytes_resident > g_budget; pass++) {
		for (;;) {
			if (g_stats.bytes_resident <= g_budget)
				return;
			int best = -1;
			for (int i = 0; i < TEXCACHE_MAX_ENTRIES; i++) {
				Entry* e = &g_pool[i];
				if (!e->used || g_bundles[e->bundle].pinned)
					continue;
				if (pass == 0 && e->bundle == g_active)
					continue;
				if (best < 0 || e->last_used < g_pool[best].last_used)
					best = i;
			}
			if (best < 0)
				return;
			entry_evict(best);
		}
	}
}

// Load (slot, local_id) into the pool. Caller guarantees validity and
// that it is not already resident-full.
static const TexCacheTex* entry_install(int slot, int32_t local_id,
	bool mip0_only)
{
	Bundle* b = &g_bundles[slot];
	const TexCacheRecord* rec = &b->records[local_id];
	// Build 22 (F-3): never re-attempt an install for an entry the
	// negative cache already holds. texcache_get() checks first, so
	// reaching this means a caller bypassed it -- count the retry
	// (I-5's marker; expected to stay 0) and refuse.
	if (b->remap[local_id] == TC_REMAP_FAILED) {
		g_stats.miss_retries++;
		return NULL;
	}
	int idx = pool_alloc();
	if (idx < 0) {
		b->remap[local_id] = TC_REMAP_FAILED; // F-3: fail once, remember
		return NULL;
	}
	Entry* e = &g_pool[idx];
	memset(e, 0, sizeof(*e));
	e->used = true;
	e->bundle = slot;
	e->local_id = local_id;
	e->partial = mip0_only;
	e->last_used = ++g_tick;
	uint32_t stored = entry_load(e, b, rec, mip0_only);
	if (stored == 0) {
		e->used = false;
		b->remap[local_id] = TC_REMAP_FAILED; // F-3: fail once, remember
		return NULL;
	}
	e->bytes = stored;
	b->remap[local_id] = idx;
	g_stats.bytes_resident += stored;
	if (g_stats.bytes_resident > g_stats.peak_bytes_resident)
		g_stats.peak_bytes_resident = g_stats.bytes_resident;
	if (mip0_only)
		g_stats.partial_loads++;
	else
		g_stats.loads++;
	enforce_budget();
	// enforce_budget may have evicted this very entry if it alone
	// exceeds the budget and nothing else was evictable; report honestly.
	if (!e->used || b->remap[local_id] != idx)
		return NULL;
	return &e->tex;
}

// ---- public API -----------------------------------------------------------------

void texcache_init(uint32_t budget_bytes)
{
	for (int s = 0; s < TEXCACHE_MAX_BUNDLES; s++)
		texcache_close_bundle(s);
	for (int i = 0; i < TEXCACHE_MAX_ENTRIES; i++) {
		if (g_pool[i].used)
			entry_free_tex(&g_pool[i]);
		g_pool[i].used = false;
		g_pool[i].bytes = 0;
	}
	memset(&g_stats, 0, sizeof(g_stats));
	g_active = -1;
	g_tick = 0;
	g_budget = budget_bytes ? budget_bytes : TEXCACHE_DEFAULT_BUDGET;
}

int texcache_open_bundle(int slot, const char* path)
{
	if (slot < 0 || slot >= TEXCACHE_MAX_BUNDLES || !path)
		return -1;
	Bundle* b = &g_bundles[slot];
	if (b->open)
		return -1;
	memset(b, 0, sizeof(*b));
	{
		const char* base = strrchr(path, '/');
		strncpy(b->name, base ? base + 1 : path, sizeof(b->name) - 1);
		b->name[sizeof(b->name) - 1] = 0;
	}
	b->f = fopen(path, "rb");
	if (!b->f)
		return -1;
	uint8_t hdr[24];
	if (fread(hdr, 1, 24, b->f) != 24 ||
	    memcmp(hdr, "J3DT", 4) != 0 || rd32(hdr + 4) != 1)
		goto fail;
	b->count = rd32(hdr + 8);
	b->index_tex_count = rd32(hdr + 12);
	if (b->count == 0)
		goto fail;
	b->records = (TexCacheRecord*)malloc(sizeof(TexCacheRecord) * b->count);
	b->remap = (int32_t*)malloc(sizeof(int32_t) * b->count);
	if (!b->records || !b->remap)
		goto fail;
	// Records are 76 B packed in the file; the in-memory struct has the
	// same layout for the fields we read, but read field-wise through a
	// raw buffer to stay alignment-safe on ARM11 (Build 13's lesson).
	{
		uint8_t* raw = (uint8_t*)malloc((size_t)b->count * 76);
		if (!raw)
			goto fail;
		if (fread(raw, 76, b->count, b->f) != b->count) {
			free(raw);
			goto fail;
		}
		for (uint32_t i = 0; i < b->count; i++) {
			const uint8_t* r = raw + (size_t)i * 76;
			TexCacheRecord* d = &b->records[i];
			d->src_w = rd32(r + 0);  d->src_h = rd32(r + 4);
			d->pad_w = rd32(r + 8);  d->pad_h = rd32(r + 12);
			d->format = rd32(r + 16); d->flags = rd32(r + 20);
			d->mip_levels = rd32(r + 24);
			d->data_offset = rd32(r + 28); d->data_bytes = rd32(r + 32);
			memcpy(&d->rmse, r + 36, 4);
			d->combo_id = rd32(r + 40);
			memcpy(d->name, r + 44, 32);
			d->name[31] = 0;
			if (d->format > 4 || d->pad_w == 0 || d->pad_h == 0)
				{ free(raw); goto fail; }
		}
		free(raw);
	}
	for (uint32_t i = 0; i < b->count; i++)
		b->remap[i] = -1;
	b->open = true;
	return (int)b->count;
fail:
	if (b->f) fclose(b->f);
	free(b->records);
	free(b->remap);
	memset(b, 0, sizeof(*b));
	return -1;
}

void texcache_close_bundle(int slot)
{
	if (slot < 0 || slot >= TEXCACHE_MAX_BUNDLES)
		return;
	Bundle* b = &g_bundles[slot];
	if (!b->open)
		return;
	for (int i = 0; i < TEXCACHE_MAX_ENTRIES; i++)
		if (g_pool[i].used && g_pool[i].bundle == slot) {
			Entry* e = &g_pool[i];
			entry_free_tex(e);
			g_stats.bytes_resident -= e->bytes;
			e->used = false;
			e->bytes = 0;
		}
	fclose(b->f);
	free(b->records);
	free(b->remap);
	if (g_active == slot)
		g_active = -1;
	memset(b, 0, sizeof(*b));
}

int texcache_bundle_count(int slot)
{
	if (slot < 0 || slot >= TEXCACHE_MAX_BUNDLES || !g_bundles[slot].open)
		return -1;
	return (int)g_bundles[slot].count;
}

void texcache_set_pinned(int slot, bool pinned)
{
	if (slot >= 0 && slot < TEXCACHE_MAX_BUNDLES)
		g_bundles[slot].pinned = pinned;
}

const TexCacheTex* texcache_get(int slot, int local_id)
{
	if (slot < 0 || slot >= TEXCACHE_MAX_BUNDLES)
		return NULL;
	Bundle* b = &g_bundles[slot];
	if (!b->open || local_id < 0 || (uint32_t)local_id >= b->count)
		return NULL;
	int idx = b->remap[local_id];
	if (idx == TC_REMAP_FAILED) {
		// Build 22 (F-3): negative cache -- this id's install already
		// failed this level. Serve the miss from the marker: no
		// malloc, no SD fread, no C3D_TexInit retry.
		g_stats.fail_binds++;
		return NULL;
	}
	if (idx >= 0) {
		Entry* e = &g_pool[idx];
		e->last_used = ++g_tick;
		if (!e->partial) {
			g_stats.hits++;
			return &e->tex;
		}
		// Partial (mip-0) entry: upgrade to the full chain in place.
		g_stats.misses++;
		g_stats.upgrades++;
		entry_free_tex(e);
		g_stats.bytes_resident -= e->bytes;
		e->bytes = 0;
		e->partial = false;
		uint32_t stored = entry_load(e, b, &b->records[local_id], false);
		if (stored == 0) {
			b->remap[local_id] = TC_REMAP_FAILED; // F-3 (was -1: retried per bind)
			e->used = false;
			return NULL;
		}
		e->bytes = stored;
		g_stats.loads++;
		g_stats.bytes_resident += stored;
		if (g_stats.bytes_resident > g_stats.peak_bytes_resident)
			g_stats.peak_bytes_resident = g_stats.bytes_resident;
		enforce_budget();
		if (!e->used || b->remap[local_id] != idx)
			return NULL;
		return &e->tex;
	}
	g_stats.misses++;
	return entry_install(slot, local_id, false);
}

void texcache_set_progress_cb(TexCacheProgressCb cb, void* ctx)
{
	g_progress_cb = cb;
	g_progress_ctx = ctx;
}

// ---- Build 30: streaming surface (see texcache.h) ---------------------------

void texcache_set_active(int slot)
{
	if (slot < 0 || slot >= TEXCACHE_MAX_BUNDLES || !g_bundles[slot].open)
		return;
	g_active = slot;
}

int texcache_resident_state(int slot, int local_id)
{
	if (slot < 0 || slot >= TEXCACHE_MAX_BUNDLES)
		return -2;
	Bundle* b = &g_bundles[slot];
	if (!b->open || local_id < 0 || (uint32_t)local_id >= b->count)
		return -2;
	int idx = b->remap[local_id];
	if (idx == TC_REMAP_FAILED)
		return -1;
	if (idx < 0)
		return 0;
	return g_pool[idx].partial ? 1 : 2;
}

uint32_t texcache_record_bytes(int slot, int local_id)
{
	if (slot < 0 || slot >= TEXCACHE_MAX_BUNDLES)
		return 0;
	Bundle* b = &g_bundles[slot];
	if (!b->open || local_id < 0 || (uint32_t)local_id >= b->count)
		return 0;
	return b->records[local_id].data_bytes;
}

uint32_t texcache_record_level0_bytes(int slot, int local_id)
{
	if (slot < 0 || slot >= TEXCACHE_MAX_BUNDLES)
		return 0;
	Bundle* b = &g_bundles[slot];
	if (!b->open || local_id < 0 || (uint32_t)local_id >= b->count)
		return 0;
	return texcache_level0_bytes(&b->records[local_id]);
}

int texcache_install(int slot, int local_id, bool mip0_only)
{
	int st = texcache_resident_state(slot, local_id);
	if (st < 0 || st == 2)
		return st < 0 ? 0 : 2;
	if (st == 1 && mip0_only)
		return 1;
	if (st == 1) {
		// Upgrade in place via the get path (its upgrade branch).
		texcache_get(slot, local_id);
		return texcache_resident_state(slot, local_id);
	}
	const TexCacheTex* t = entry_install(slot, (int32_t)local_id, mip0_only);
	if (!t)
		return 0;
	return texcache_resident_state(slot, local_id);
}

#ifdef __3DS__
bool texcache_bind_resident(int slot, int local_id)
{
	if (slot < 0 || slot >= TEXCACHE_MAX_BUNDLES)
		return false;
	Bundle* b = &g_bundles[slot];
	if (!b->open || local_id < 0 || (uint32_t)local_id >= b->count)
		return false;
	int idx = b->remap[local_id];
	if (idx < 0)
		return false;
	Entry* e = &g_pool[idx];
	e->last_used = ++g_tick;
	C3D_TexBind(0, (C3D_Tex*)&e->tex.c3d);
	return true;
}
#endif

int texcache_preload(int slot, bool mip0_only)
{
	if (slot < 0 || slot >= TEXCACHE_MAX_BUNDLES || !g_bundles[slot].open)
		return -1;
	Bundle* b = &g_bundles[slot];
	int loaded = 0;
	uint32_t last_reported = 0;
	// Build 22 (F-1): once the reserve hook reports the pool below
	// the cast reserve, no further installs this preload -- the
	// remaining textures load on demand via texcache_get's miss
	// path. Entries are still walked so progress reporting keeps
	// its (processed, total) contract.
	bool reserve_stop = false;
	for (uint32_t i = 0; i < b->count; i++) {
		int idx = b->remap[i];
		if (idx == TC_REMAP_FAILED) {
			// F-3: failed earlier this level; processed, not retried.
		} else if (idx >= 0 && !g_pool[idx].partial) {
			// already fully resident: counts as processed below
		} else if (idx >= 0 && mip0_only) {
			// partial already satisfies a mip0 preload: also processed
		} else if (reserve_stop) {
			// F-1: left non-resident for on-demand load.
		} else if (g_reserve_fn && g_reserve_fn() < g_reserve_bytes) {
			reserve_stop = true; // F-1: this and all later installs stop
		} else if (idx >= 0) {
			if (texcache_get(slot, (int)i))
				loaded++;
		} else if (entry_install(slot, (int32_t)i, mip0_only)) {
			loaded++;
		}
		// Progress: `done` is entries processed so far (resident skips
		// included). Throttled to one call per 8 entries; the final
		// (count, count) call after the loop tops it up.
		if (g_progress_cb) {
			uint32_t done = i + 1;
			if ((done % 8u) == 0) {
				g_progress_cb(g_progress_ctx, done, b->count);
				last_reported = done;
			}
		}
	}
	if (g_progress_cb && last_reported != b->count)
		g_progress_cb(g_progress_ctx, b->count, b->count);
	return loaded;
}

int texcache_activate(int slot)
{
	if (slot < 0 || slot >= TEXCACHE_MAX_BUNDLES || !g_bundles[slot].open)
		return -1;
	g_active = slot;
	return texcache_preload(slot, false);
}

void texcache_purge_bundle(int slot)
{
	if (slot < 0 || slot >= TEXCACHE_MAX_BUNDLES)
		return;
	for (int i = 0; i < TEXCACHE_MAX_ENTRIES; i++)
		if (g_pool[i].used && g_pool[i].bundle == slot &&
		    !g_bundles[slot].pinned)
			entry_evict(i);
}

#ifdef __3DS__
bool texcache_bind(int slot, int local_id)
{
	const TexCacheTex* t = texcache_get(slot, local_id);
	if (!t)
		return false;
	C3D_TexBind(0, (C3D_Tex*)&t->c3d);
	return true;
}
#endif

void texcache_get_stats(TexCacheStats* out)
{
	if (out)
		*out = g_stats;
}

uint32_t texcache_budget(void)
{
	return g_budget;
}

void texcache_set_budget(uint32_t budget_bytes)
{
	g_budget = budget_bytes ? budget_bytes : TEXCACHE_DEFAULT_BUDGET;
	enforce_budget();
}

uint32_t texcache_bundle_total_bytes(int slot)
{
	if (slot < 0 || slot >= TEXCACHE_MAX_BUNDLES || !g_bundles[slot].open)
		return 0;
	Bundle* b = &g_bundles[slot];
	uint32_t total = 0;
	for (uint32_t i = 0; i < b->count; i++)
		total += b->records[i].data_bytes;
	return total;
}

int texcache_resident_count(int slot)
{
	if (slot < 0 || slot >= TEXCACHE_MAX_BUNDLES || !g_bundles[slot].open)
		return 0;
	Bundle* b = &g_bundles[slot];
	int n = 0;
	for (uint32_t i = 0; i < b->count; i++) {
		int idx = b->remap[i];
		if (idx >= 0 && !g_pool[idx].partial)
			n++;
	}
	return n;
}

void texcache_set_preload_reserve(uint32_t reserve_bytes,
	uint32_t (*free_fn)(void))
{
	g_reserve_bytes = reserve_bytes;
	g_reserve_fn = free_fn;
}

uint64_t texcache_miss_retries(void)
{
	return g_stats.miss_retries;
}

uint64_t texcache_fail_binds(void)
{
	return g_stats.fail_binds;
}
