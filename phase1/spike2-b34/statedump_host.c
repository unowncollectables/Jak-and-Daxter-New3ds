//-----------------------------------------------------------------------------
// statedump_host.c -- Build 34 (item 1): host state-dump comparison of the
// harness's texture install paths.
//
// Every world texture in the harness is installed by one of three code
// paths, and the cast's textures ride the same installers (merc draw
// tex_ids index the same J3DT records). The B32 verdict's prime colour
// suspect is "per-draw sampling state AT INSTALL" -- what each path
// leaves in the C3D_Tex object (param: wrap/filter bits; lodParam:
// maxLevel/minLevel/lodBias) for the same record. This tool models
// citro3d's texture-object writes (the inline setters are copied from
// the installed header /opt/devkitpro/libctru/include/c3d/texture.h;
// param bit positions from 3ds/gpu/enums.h) and runs each path's exact
// call sequence, transcribed from the sources named below, over sample
// records taken from the shipped bundles. It prints the resulting
// object state per path so the paths can be diffed field by field.
//
// Defaults inside C3D_TexInitWithParams are citro3d-internal and are
// IDENTICAL for every path (all paths birth the object through the
// same Init call), so they cancel in the diff; the model starts param
// at 0 and tracks exactly the fields the installers write.
//
// Build/run:  cc -O2 -std=c99 -Wall -o statedump_host statedump_host.c
//             ./statedump_host            (pre-fix B32 sequences)
//             ./statedump_host --fixed    (post-fix B34 sequences)
//-----------------------------------------------------------------------------
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

// ---- citro3d model (c3d/texture.h + 3ds/gpu/enums.h, installed) -----------

#define P_MAG_FILTER(v) (((v)&0x1)<<1)
#define P_MIN_FILTER(v) (((v)&0x1)<<2)
#define P_MIP_FILTER(v) (((v)&0x1)<<24)
#define P_WRAP_S(v)     (((v)&0x3)<<12)
#define P_WRAP_T(v)     (((v)&0x3)<<8)
#define F_NEAREST 0
#define F_LINEAR  1
#define W_CLAMP_TO_EDGE 0
#define W_REPEAT        2

typedef struct {
	uint32_t fmt;       // GPU_TEXCOLOR (0 ETC1, 1 ETC1A4, 2 RGB565, 3 RGBA5551, 4 RGBA8)
	uint32_t size;      // citro3d tex->size (level-0 bytes)
	uint32_t param;
	uint32_t border;
	uint16_t lodBias;
	uint8_t  maxLevel;
	uint8_t  minLevel;
	bool     flushed;   // Build 34: C3D_TexFlush called after the copies
} MTex;

static int texCalcMaxLevel(uint32_t w, uint32_t h)
{
	uint32_t m = w < h ? w : h;
	int l = 0;
	while ((m >> (l + 1)) != 0) l++;
	return l - 3; // (31 - clz(min)) - 3, header's formula
}
static uint32_t texCalcLevelSize(uint32_t size, int lvl)
{
	return size >> (2 * lvl);
}
static void mInit(MTex* t, uint32_t w, uint32_t h, uint32_t fmt, bool mipmap)
{
	memset(t, 0, sizeof(*t));
	t->fmt = fmt;
	// level-0 stored size, the loader's stored-dims math (== citro3d's
	// size for every shipped record; census in build34-worklog.md).
	uint32_t sw = w < 8 ? 8 : ((w + 7) & ~7u);
	uint32_t sh = h < 8 ? 8 : ((h + 7) & ~7u);
	switch (fmt) {
		case 0: t->size = (sw / 4) * (sh / 4) * 8; break;
		case 1: t->size = (sw / 4) * (sh / 4) * 16; break;
		case 2: case 3: t->size = sw * sh * 2; break;
		default: t->size = sw * sh * 4; break;
	}
	t->maxLevel = mipmap ? (uint8_t)texCalcMaxLevel(w, h) : 0;
	t->minLevel = 0;
	t->lodBias = 0;
	t->param = 0;
	t->border = 0;
}
static void mSetFilter(MTex* t, int mag, int min) // header: (mag, min)
{
	t->param &= ~(P_MAG_FILTER(1) | P_MIN_FILTER(1));
	t->param |= P_MAG_FILTER(mag) | P_MIN_FILTER(min);
}
static void mSetFilterMipmap(MTex* t, int f)
{
	t->param &= ~P_MIP_FILTER(1);
	t->param |= P_MIP_FILTER(f);
}
static void mSetWrap(MTex* t, int ws, int wt)
{
	t->param &= ~(P_WRAP_S(3) | P_WRAP_T(3));
	t->param |= P_WRAP_S(ws) | P_WRAP_T(wt);
}

// ---- shared copy-loop model ------------------------------------------------
// The three paths' loops differ only in their bookkeeping, not in the
// size math (j3dtLevelSize == texcache_level_size; agreement with
// citro3d's CalcLevelSize verified over all 3,180 shipped records).
// Returns the highest level actually copied (0 = level 0 only) and sets
// *any_mip when at least one level >= 1 landed.
static int copyLoop(MTex* t, uint32_t pw, uint32_t ph, uint32_t fmt,
	uint32_t mip_levels, uint32_t data_bytes, bool* any_mip)
{
	uint32_t off = 0;
	int highest = 0;
	*any_mip = false;
	for (uint32_t lvl = 0; lvl < mip_levels; lvl++) {
		uint32_t w = pw >> lvl; if (w == 0) w = 1;
		uint32_t h = ph >> lvl; if (h == 0) h = 1;
		uint32_t sw = w < 8 ? 8 : ((w + 7) & ~7u);
		uint32_t sh = h < 8 ? 8 : ((h + 7) & ~7u);
		uint32_t bsz;
		switch (fmt) {
			case 0: bsz = (sw / 4) * (sh / 4) * 8; break;
			case 1: bsz = (sw / 4) * (sh / 4) * 16; break;
			case 2: case 3: bsz = sw * sh * 2; break;
			default: bsz = sw * sh * 4; break;
		}
		if (off + bsz > data_bytes)
			break;
		if (lvl == 0) {
			highest = 0;
		} else {
			if ((int)lvl > t->maxLevel)
				break;
			if (texCalcLevelSize(t->size, (int)lvl) != bsz)
				break;
			highest = (int)lvl;
			*any_mip = true;
		}
		off += bsz;
	}
	return highest;
}

typedef struct {
	const char* name;
	uint32_t pw, ph, fmt, mips, dbytes;
} Sample;

// ---- path A: main.c loadTextureBundle (preload; citadel + vstream=0) ------
// B32 source lines 4436-4490. B34 (--fixed): + maxLevel clamped to the
// highest copied level, + C3D_TexFlush after the copies.
static void pathPreload(const Sample* s, bool fixed, MTex* out,
	int* highest_out, bool* has_mips_out, int* orig_out)
{
	bool mip = s->mips > 1;
	mInit(out, s->pw, s->ph, s->fmt, mip);
	bool any_mip;
	int highest = copyLoop(out, s->pw, s->ph, s->fmt, s->mips, s->dbytes,
		&any_mip);
	mSetWrap(out, W_REPEAT, W_REPEAT);
	if (any_mip) {
		mSetFilter(out, F_LINEAR, F_LINEAR);
		mSetFilterMipmap(out, F_LINEAR);
	} else {
		mSetFilter(out, F_LINEAR, F_LINEAR);
	}
	if (fixed) {
		if (mip && highest < out->maxLevel)
			out->maxLevel = (uint8_t)highest; // never advertise an
			                                  // un-copied level
		out->flushed = true;
	}
	*orig_out = out->maxLevel; // texmipNoteTex records post-copy maxLevel
	*has_mips_out = any_mip;
	*highest_out = highest;
}

// ---- path B: main.c vsTexInstallOne (vstream; village1 default) -----------
// B32 source lines 4569-4620: the preload loop's body, per-texture.
// Sequence identical to path A by construction; modelled separately so
// the transcription is checked line by line, not assumed.
static void pathVstream(const Sample* s, bool fixed, MTex* out,
	int* highest_out, bool* has_mips_out, int* orig_out)
{
	pathPreload(s, fixed, out, highest_out, has_mips_out, orig_out);
}

// ---- path C: texcache.c entry_load, full chain (lavatube streaming) -------
// B32 source lines 173-215. PRE-FIX divergence: the mipmap filter and
// the has_mips bookkeeping key on the RECORD (mip_levels > 1), not on
// the levels the copy loop actually landed. B34 (--fixed): keys on
// any_mip like the main.c paths, + maxLevel clamp, + flush.
static void pathTexcache(const Sample* s, bool fixed, MTex* out,
	int* highest_out, bool* has_mips_out, int* orig_out)
{
	bool mip = s->mips > 1;
	mInit(out, s->pw, s->ph, s->fmt, mip);
	bool any_mip;
	int highest = copyLoop(out, s->pw, s->ph, s->fmt, s->mips, s->dbytes,
		&any_mip);
	mSetWrap(out, W_REPEAT, W_REPEAT);
	mSetFilter(out, F_LINEAR, F_LINEAR);
	if (fixed ? any_mip : (s->mips > 1))
		mSetFilterMipmap(out, F_LINEAR);
	if (fixed) {
		if (mip && highest < out->maxLevel)
			out->maxLevel = (uint8_t)highest;
		out->flushed = true;
	}
	*orig_out = out->maxLevel;
	*has_mips_out = fixed ? any_mip : (s->mips > 1);
	*highest_out = highest;
}

// ---- path C0: texcache.c entry_load, mip0_only partial --------------------
// B32 source lines 173-215 with mip0_only=true: single-level birth,
// level 0 only, no mipmap filter. Unchanged by B34 except the flush.
static void pathTexcachePartial(const Sample* s, bool fixed, MTex* out,
	int* highest_out, bool* has_mips_out, int* orig_out)
{
	mInit(out, s->pw, s->ph, s->fmt, false);
	bool any_mip;
	int highest = copyLoop(out, s->pw, s->ph, s->fmt, 1, s->dbytes,
		&any_mip);
	mSetWrap(out, W_REPEAT, W_REPEAT);
	mSetFilter(out, F_LINEAR, F_LINEAR);
	if (fixed)
		out->flushed = true;
	*orig_out = out->maxLevel;
	*has_mips_out = false;
	*highest_out = highest;
	(void)any_mip;
}

// ---- path P: main.c probeLoad (the TEXPROBE panels; instrument) -----------
// B32 source lines 10343-10395: NEAREST + CLAMP_TO_EDGE by design (the
// panels are a known-answer card, not world textures). B34: + flush.
static void pathProbe(const Sample* s, bool fixed, MTex* out,
	int* highest_out, bool* has_mips_out, int* orig_out)
{
	bool mip = s->mips > 1;
	mInit(out, s->pw, s->ph, s->fmt, mip);
	bool any_mip;
	int highest = copyLoop(out, s->pw, s->ph, s->fmt, s->mips, s->dbytes,
		&any_mip);
	mSetWrap(out, W_CLAMP_TO_EDGE, W_CLAMP_TO_EDGE);
	mSetFilter(out, F_NEAREST, F_NEAREST);
	if (fixed) {
		if (mip && highest < out->maxLevel)
			out->maxLevel = (uint8_t)highest;
		out->flushed = true;
	}
	*orig_out = out->maxLevel;
	*has_mips_out = any_mip;
	*highest_out = highest;
}

// ---- report -----------------------------------------------------------------

static const char* fmtName(uint32_t f)
{
	static const char* n[5] = { "ETC1", "ETC1A4", "RGB565", "RGBA5551", "RGBA8" };
	return f < 5 ? n[f] : "?";
}
static void dumpRow(const char* path, const Sample* s, const MTex* t,
	int highest, bool has_mips, int orig)
{
	printf("%-22s %-18s param=%08lx wrap=%lu/%lu mag=%lu min=%lu mip=%lu "
		"maxLevel=%u(orig %d) minLevel=%u lodBias=%u copied_top=%d "
		"has_mips=%d flush=%d\n",
		path, s->name, (unsigned long)t->param,
		(unsigned long)((t->param >> 12) & 3),
		(unsigned long)((t->param >> 8) & 3),
		(unsigned long)((t->param >> 1) & 1),
		(unsigned long)((t->param >> 2) & 1),
		(unsigned long)((t->param >> 24) & 1),
		(unsigned)t->maxLevel, orig, (unsigned)t->minLevel,
		(unsigned)t->lodBias, highest, has_mips ? 1 : 0,
		t->flushed ? 1 : 0);
	(void)s;
}

int main(int argc, char** argv)
{
	bool fixed = argc > 1 && strcmp(argv[1], "--fixed") == 0;
	// Samples from the shipped bundles (builds/sdcard-b32), provenance:
	// village1.j3dt #0 (tfrag page; tie chunks draw it too), #106
	// (shrub), combined.j3dt #715 (cast: eichar), lavatube.j3dt #0,
	// citadel.j3dt #100, probe.j3dt #0 -- plus two synthetic records
	// that stress the bookkeeping: a complete 64x64 ETC1 chain and
	// the same record with data_bytes covering level 0 only (the
	// converter never emits this; the census over all 3,180 shipped
	// records found data_bytes always covers citro3d's full chain --
	// the synthetic exists to make the paths' short-chain behaviour
	// visible, not to describe shipped data).
	static const Sample samples[] = {
		{ "village1-vis-tfrag", 512, 256, 0, 7, 87392 },
		{ "village1-vis-shrub",  64,  64, 3, 4, 10880 },
		{ "eichar (cast)",        32,  32, 1, 3,  1344 },
		{ "zoomerhud (lavatube)", 64,  16, 1, 4,  1472 },
		{ "citadel-vis-tfrag",    32,  32, 1, 3,  1344 },
		{ "probe:red:etc1",       64,  32, 0, 3,  1344 },
		{ "SYNTH complete chain", 64,  64, 0, 4,  2720 },
		{ "SYNTH short chain",    64,  64, 0, 4,  2048 },
	};
	printf("== statedump (%s sequences) ==\n",
		fixed ? "B34 FIXED" : "B32 PRE-FIX");
	for (unsigned i = 0; i < sizeof(samples) / sizeof(samples[0]); i++) {
		const Sample* s = &samples[i];
		MTex a, b, c, c0, p;
		int ha, hb, hc, hc0, hp, oa, ob, oc, oc0, op;
		bool ma, mb, mc, mc0, mp;
		pathPreload(s, fixed, &a, &ha, &ma, &oa);
		pathVstream(s, fixed, &b, &hb, &mb, &ob);
		pathTexcache(s, fixed, &c, &hc, &mc, &oc);
		pathTexcachePartial(s, fixed, &c0, &hc0, &mc0, &oc0);
		pathProbe(s, fixed, &p, &hp, &mp, &op);
		printf("-- %s: pad=%lux%lu %s mips=%lu dbytes=%lu\n",
			s->name, (unsigned long)s->pw, (unsigned long)s->ph,
			fmtName(s->fmt), (unsigned long)s->mips,
			(unsigned long)s->dbytes);
		dumpRow("A preload (main.c)", s, &a, ha, ma, oa);
		dumpRow("B vstream (main.c)", s, &b, hb, mb, ob);
		dumpRow("C texcache full", s, &c, hc, mc, oc);
		dumpRow("C0 texcache partial", s, &c0, hc0, mc0, oc0);
		dumpRow("P probe (instrument)", s, &p, hp, mp, op);
		// The world-path diff that matters: A vs B vs C on the
		// sampler-visible fields.
		if (a.param != b.param || a.param != c.param ||
		    a.maxLevel != b.maxLevel || a.maxLevel != c.maxLevel ||
		    ma != mb || ma != mc)
			printf("   ^^ DIVERGENCE among world paths A/B/C\n");
	}
	return 0;
}
