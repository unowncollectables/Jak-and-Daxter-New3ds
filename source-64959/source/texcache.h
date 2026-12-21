//-----------------------------------------------------------------------------
// texcache.h -- per-level J3DT v1 texture cache with tex_id remapping.
//
// Implements the core of phase1/streaming/streaming-design.md:
//   * per-level bundles opened independently (up to TEXCACHE_MAX_BUNDLES),
//     each keeping its own FR3-local tex_id space -- geometry is never
//     rewritten and bundles are never merged;
//   * a shared pool of texture entries; each bundle has a remap table
//     (local tex_id -> pool index) so purge/reload is invisible to
//     geometry;
//   * payloads read from the bundle file ON DEMAND (header + records are
//     parsed at open; the file is never loaded whole, unlike the Build
//     5-14 harness loader);
//   * residency policy: pinned bundles (GAME), one active (current)
//     bundle protected from purge, LRU purge of everything else under a
//     configurable byte budget;
//   * neighbour pre-load: mip-0-only partial entries, upgraded to the
//     full mip chain on first bind;
//   * counters: hits / misses / loads / partial loads / upgrades /
//     purges / bytes resident / peak bytes.
//
// Targets: define __3DS__ (devkitARM does) for the citro3d path, or
// TEXCACHE_HOST for the host build used by test_texcache.c (payloads are
// malloc'd and checksummed instead of uploaded to a C3D_Tex).
//
// Threading: single-threaded, like the harness. Loads are synchronous.
//-----------------------------------------------------------------------------
#ifndef TEXCACHE_H
#define TEXCACHE_H

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

#ifdef __3DS__
#include <3ds.h>
#include <citro3d.h>
#endif

#define TEXCACHE_MAX_BUNDLES 4
#define TEXCACHE_MAX_ENTRIES 3072
#define TEXCACHE_DEFAULT_BUDGET (16u * 1024u * 1024u)

// J3DT v1 record, mirrored from phase1/textures/TEXTURE-SPEC.md (76 B).
typedef struct {
	uint32_t src_w, src_h;
	uint32_t pad_w, pad_h;
	uint32_t format;      // 0 ETC1, 1 ETC1A4, 2 RGB565, 3 RGBA5551, 4 RGBA8
	uint32_t flags;       // bit0 load_to_pool, bit1 has_alpha, bit2 fallback
	uint32_t mip_levels;
	uint32_t data_offset; // from file start
	uint32_t data_bytes;  // all mip levels concatenated
	float    rmse;
	uint32_t combo_id;
	char     name[32];
} TexCacheRecord;

// Platform texture object.
#ifdef TEXCACHE_HOST
typedef struct {
	uint32_t w, h, format;
	uint8_t* data;        // stored payload bytes (full chain or mip 0)
	uint32_t stored_bytes;
	uint32_t checksum;    // FNV-1a over stored bytes (host validation)
} TexCacheTex;
#else
typedef struct {
	C3D_Tex  c3d;
	bool     initialised;
	uint32_t w, h, format;
	uint32_t stored_bytes;
	uint8_t  max_level_orig; // Build 31: citro3d's maxLevel at install
	bool     has_mips;       // Build 31: full chain with >1 level
} TexCacheTex;
#endif

typedef struct {
	uint64_t hits;          // binds/gets served from a resident full entry
	uint64_t misses;        // gets that had to load (or upgrade) from SD
	uint64_t loads;         // full-chain loads performed
	uint64_t partial_loads; // mip-0-only loads performed (neighbour stage 1)
	uint64_t upgrades;      // partial entries upgraded to full on bind
	uint64_t purges;        // entries evicted (LRU or explicit)
	uint64_t bytes_resident;
	uint64_t peak_bytes_resident;
	uint64_t fail_binds;    // Build 22 (F-3): binds short-circuited by
	                        // the negative cache (no retry attempted)
	uint64_t miss_retries;  // Build 22 (F-3): install attempts against an
	                        // already-failed entry -- structurally 0 once
	                        // the negative cache is in; I-5 watches it
} TexCacheStats;

// Initialise (or fully reset) the cache with a payload byte budget.
// All bundles are closed and all entries freed.
void texcache_init(uint32_t budget_bytes);

// Open a per-level J3DT v1 bundle into a slot (0..TEXCACHE_MAX_BUNDLES-1).
// Parses header + records only; no payload is read. Returns the texture
// count, or -1 on error (bad magic/version, truncated records, slot busy).
int texcache_open_bundle(int slot, const char* path);
void texcache_close_bundle(int slot);
int texcache_bundle_count(int slot); // -1 if slot empty

// Residency policy.
void texcache_set_pinned(int slot, bool pinned); // pinned: never purged

// Optional progress reporting for the synchronous full pre-load done by
// texcache_preload(). Set a callback before texcache_activate() and it
// fires during the pre-load that activate performs (activate itself is
// unchanged). `done` counts entries processed so far -- including
// entries skipped because they were already resident -- out of `total`
// bundle entries, so the final invocation is always exactly
// (total, total). Invocations are throttled to at most one per 8
// entries, plus the final one. Passing a NULL callback (the default)
// disables reporting; stats, residency and return values are identical
// either way. The callback is a registration, not cache state:
// texcache_init() does not clear it.
typedef void (*TexCacheProgressCb)(void* ctx, uint32_t done, uint32_t total);
void texcache_set_progress_cb(TexCacheProgressCb cb, void* ctx);

// Build 25 (TEXUP census): invoked on the 3DS path after a texture
// is successfully installed by entry_load -- rec is the record as
// the converter declared it; gpu_format is the GPU_TEXCOLOR value
// (as uint32_t) actually passed to C3D_TexInit for it. Lets the
// harness log declared-vs-passed per texture without texcache.c
// knowing the log sink (same pattern as the progress callback).
typedef void (*TexCacheCensusCb)(void* ctx, int slot, int32_t local_id,
	const char* bundle, const TexCacheRecord* rec, uint32_t gpu_format,
	uint32_t tex_param, uint32_t tex_max_level); /* Build 43: installed state */
void texcache_set_census_cb(TexCacheCensusCb cb, void* ctx);

int  texcache_activate(int slot);   // make slot the current level:
                                    // demotes the previous current;
                                    // full pre-load of the new current

// Build 30 (streaming proof 1, phase1/streaming-scope.md SS3.5):
// the non-stalling surface. texcache_activate() above stays the
// preload path, bit-for-bit; the functions below let a caller run
// the demand-driven policy instead: mark the bundle current
// WITHOUT preloading, query residency without side effects,
// install on a service thread's schedule (never inside a bind),
// and bind only what is already resident.
void texcache_set_active(int slot); // mark slot current; no preload
// Residency query, no side effects: -2 invalid slot/id, -1 the
// negative cache holds this id (install already failed), 0 not
// resident, 1 resident mip-0 partial, 2 resident full chain.
int  texcache_resident_state(int slot, int local_id);
// Record sizes for service accounting: full-chain data_bytes and
// the mip-0-only byte count; 0 for an invalid slot/id.
uint32_t texcache_record_bytes(int slot, int local_id);
uint32_t texcache_record_level0_bytes(int slot, int local_id);
// Install (slot, local_id) now: full chain, or mip-0 partial when
// mip0_only. A resident partial is upgraded when mip0_only is
// false. Returns the residency state after the attempt (0 = still
// absent / failed, 1 = partial, 2 = full). Installs count in the
// stats exactly as the preload path's do (same entry_install).
int  texcache_install(int slot, int local_id, bool mip0_only);
#ifdef __3DS__
// Bind only if resident (partial or full): touches the LRU stamp,
// never loads, never upgrades. Returns false when not resident.
bool texcache_bind_resident(int slot, int local_id);
#endif
int  texcache_preload(int slot, bool mip0_only); // load every texture of
                                    // the bundle (returns # loaded)
void texcache_purge_bundle(int slot); // evict every entry of a bundle
                                      // (pinned entries are kept)

// Resolve (slot, local tex_id) -> texture, loading on miss. This is the
// remap: the same local id in two bundles is two different textures.
// Returns NULL for an invalid slot/id. A partial (mip-0-only) entry is
// upgraded to the full chain before being returned.
const TexCacheTex* texcache_get(int slot, int local_id);

#ifdef __3DS__
// Renderer convenience: bind (slot, local tex_id) to texture unit 0,
// loading on miss. Returns false (bind nothing) on an invalid id -- the
// caller falls back to its stand-in texture, as the harness does today.
bool texcache_bind(int slot, int local_id);
#endif

void texcache_get_stats(TexCacheStats* out);
uint32_t texcache_budget(void);

// Build 31 (lane 1, the texmip= A/B): the level-0 clamp. When
// on, every full-chain entry samples its base level only
// (C3D_Tex.maxLevel = 0, the lodParam field citro3d re-writes
// at bind, so the change is live on resident textures); future
// installs inherit the arm. Off restores each entry's recorded
// original maxLevel. Mip-0 partials are already level-0 and are
// untouched either way.
void texcache_set_mip_clamp(bool clamp);

// Build 22 additions.
// Change the byte budget after init (e.g. per-level: bundle total
// minus a trim). Calls enforce_budget() so an over-budget resident
// set is purged immediately.
void texcache_set_budget(uint32_t budget_bytes);
// Sum of data_bytes over an open bundle's records (its full
// residency if everything installs), or 0 for an invalid slot.
uint32_t texcache_bundle_total_bytes(int slot);
// Entries of the bundle currently resident with a full mip chain.
int texcache_resident_count(int slot);
// F-1 preload reserve: while a preload is running, installs stop
// once free_fn() reports less than reserve_bytes free (the caller
// prices the reserve; main.c passes linearSpaceFree). Remaining
// entries stay non-resident and load on demand via texcache_get.
// Registration, like the progress callback: texcache_init() does
// not clear it. Pass free_fn == NULL to disable.
void texcache_set_preload_reserve(uint32_t reserve_bytes,
	uint32_t (*free_fn)(void));
// F-3 counters for the harness's first-frame markers (I-5).
uint64_t texcache_miss_retries(void);
uint64_t texcache_fail_binds(void);

// Shared J3DT size math (identical formulas to TEXTURE-SPEC.md and to
// the Build 14 harness loader's j3dtLevelSize).
uint32_t texcache_level_size(uint32_t fmt, uint32_t sw, uint32_t sh);
uint32_t texcache_level0_bytes(const TexCacheRecord* rec);

#endif // TEXCACHE_H
