/* gs_ps2.c -- the game's own draw commands, interpreted (Build 79).
 * See gs_ps2.h. Written from the PS2 hardware documentation (DMAC
 * chain tags, VIF1 command set, GIF tag/packing formats, GS register
 * map); no disc data and no upstream renderer code. */
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "gs_ps2.h"
#if (defined(JAK_SKY) && JAK_SKY) || (defined(JAK_OCEAN) && JAK_OCEAN)
#define GS_RASTER 1 /* draws into the VRAM model (sky blends, ocean texture) */
#include <math.h>
#else
#define GS_RASTER 0
#endif
/* JAK_FAST_CHAIN: the same chain walk with its unpacks, skips and the
 * ocean programs' GIF packets taken a run at a time instead of a word at a
 * time, and without Build 84's payload hash (BATCHSTAT, a measurement
 * nothing uses). What it draws and keeps is the same, byte for byte
 * (tools/speed/check.sh). */
#if defined(JAK_FAST_CHAIN) && JAK_FAST_CHAIN
#define GS_FAST_CHAIN 1
#else
#define GS_FAST_CHAIN 0
#endif
/* JAK_LAZY_UPLOAD: the frame's texture page uploads are put in place page by
 * page when something reads or draws into that part of the GS memory,
 * instead of all being copied every frame (the pages share memory, so they
 * overwrite each other from bucket to bucket). What is read is the same. */
#if defined(JAK_LAZY_UPLOAD) && JAK_LAZY_UPLOAD
#if !(defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD)
#error "JAK_LAZY_UPLOAD needs JAK_TEX_UPLOAD (the draw hook's texture uploads)"
#endif
#define GS_LAZY_UPLOAD 1
#else
#define GS_LAZY_UPLOAD 0
#endif
#if (defined(JAK_SHADOW) && JAK_SHADOW) || (defined(JAK_OCEAN) && JAK_OCEAN)
#define GS_VU1_V48 1 /* UNPACK V4_8 into the VU1 model */
#else
#define GS_VU1_V48 0
#endif
#include "texview_gs.h"
#if GS_FAST_CHAIN && defined(__arm__) && defined(__ARM_FEATURE_SIMD32)
#include <arm_acle.h>
#endif
#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD && !defined(GS_NO_GKLITE)
#define GS_EYE_OPS 1 /* eye sprites run between the chain's texture uploads */
#else
#define GS_EYE_OPS 0
#endif
#if defined(JAK_GENERIC) && JAK_GENERIC
#define GS_GENERIC 1 /* generic buckets kept fragment by fragment */
#else
#define GS_GENERIC 0
#endif
/* JAK_VRAM_KEEP: what the chain draws into the GS memory on the CPU (the
 * sky's textures, the eyes, the sea's own source texture) is kept while what
 * it is made from stays the same: the same draws, from pages holding the
 * same (vram_page_stamp), over the same. */
#if defined(JAK_VRAM_KEEP) && JAK_VRAM_KEEP
#if !(defined(JAK_LAZY_UPLOAD) && JAK_LAZY_UPLOAD)
#error "JAK_VRAM_KEEP needs JAK_LAZY_UPLOAD (page stamps that tell contents apart)"
#endif
#define GS_VRAM_KEEP 1
uint32_t gs_tex0_stamp(uint64_t tex0);
uint32_t gs_kept_sky, gs_kept_eyes, gs_kept_sea, gs_made_sky, gs_made_eyes, gs_made_sea;
#else
#define GS_VRAM_KEEP 0
#endif
#if GS_EYE_OPS
/* The eye sprites (gs-hero-eyes.inc) run between the chain's texture uploads (see
 * tex_uploads_apply), in chain order with the other draws into VRAM. */
static uint32_t gs_tex_up_n; /* (defined with the texture uploads below) */
static uint32_t eye_op_n, eye_op_done;
static int eye_op_ready(uint32_t upto, uint32_t* seq);
static void eye_op_run_next(void);
static void eye_op_run_upto(uint32_t upto);
#endif

#ifndef GS_NO_GKLITE
#include <stdio.h>
#include "gklite.h"
#endif

static uint8_t* vram;
static uint8_t vram_page_written[GS_VRAM_BYTES / 8192u];
uint32_t gs_vram_gen;
#if GS_PAGE_STAMPS
/* The upload (gs_vram_gen) that last wrote each 8 KiB page, so a decoded
 * texture can tell whether its pages changed since it was decoded. */
static uint32_t vram_page_stamp[GS_VRAM_BYTES / 8192u];
uint32_t gs_vram_range_stamp(uint32_t byte_addr, uint32_t bytes)
{
#if GS_LAZY_UPLOAD
	/* a page takes back its old stamp when its old contents come back, so
	 * the highest stamp does not tell the range's contents apart: a hash
	 * of them all does */
	uint32_t h = 0x811C9DC5u;
	for (uint32_t p = byte_addr / 8192u; p < GS_VRAM_BYTES / 8192u && p * 8192u < byte_addr + bytes; p++)
	{
		h = (h ^ vram_page_stamp[p]) * 0x9E3779B1u;
		h ^= h >> 15;
	}
	return h;
#endif
	uint32_t s = 0;
	for (uint32_t p = byte_addr / 8192u; p < GS_VRAM_BYTES / 8192u && p * 8192u < byte_addr + bytes; p++)
		if (vram_page_stamp[p] > s) s = vram_page_stamp[p];
	return s;
}
#endif
static inline void vram_mark(uint32_t byte_addr)
{
#if GS_PAGE_STAMPS
	if (byte_addr < GS_VRAM_BYTES) vram_page_stamp[byte_addr / 8192u] = gs_vram_gen;
#endif
	if (byte_addr < GS_VRAM_BYTES && !vram_page_written[byte_addr / 8192u])
		vram_page_written[byte_addr / 8192u] = 1;
}
int gs_vram_page_written(uint32_t byte_addr)
{
	return byte_addr < GS_VRAM_BYTES && vram_page_written[byte_addr / 8192u];
}
uint8_t* gs_vram(void)
{
	if (!vram)
		vram = (uint8_t*)calloc(1, GS_VRAM_BYTES);
	return vram;
}
/* The texels of 32-bit rows of 8 (EE order) into one 8x8 block. */
static inline void vram_put_block32(uint8_t* d0, const uint8_t* s0, uint32_t stride)
{
	for (uint32_t y = 0; y < 8u; y++)
	{
		const uint8_t* sr = s0 + y * stride;
		uint8_t* d = d0 + ((y & 1u) << 3) + ((y & 6u) << 5);
		memcpy(d, sr, 8);
		memcpy(d + 16, sr + 8, 8);
		memcpy(d + 32, sr + 16, 8);
		memcpy(d + 48, sr + 24, 8);
	}
}
#if GS_LAZY_UPLOAD
/* 8 KiB pages whose last upload has not been copied yet: where in the EE
 * memory the page's 64x32 texels stand (rows of 128), and the texture page
 * they belong to. */
typedef struct { uint32_t src, page, id, data, seen; } vram_pend;
static vram_pend vram_pending[GS_VRAM_BYTES / 8192u];
static uint32_t vram_pending_n, vram_submit;
static const uint8_t* vram_ee;
static uint32_t vram_ee_size;
uint32_t gs_tex_pages_filled, gs_tex_pages_lost;
static void vram_page_fill(uint32_t p)
{
	vram_pend* q = &vram_pending[p];
	uint32_t id = 0;
	/* the texture page still stands where its upload found it */
	if (q->page + 12u <= vram_ee_size) memcpy(&id, vram_ee + q->page + 8u, 4);
	if (id == q->id && gs_vram())
	{
		for (uint32_t by = 0; by < 32u; by += 8u)
			for (uint32_t bx = 0; bx < 64u; bx += 8u)
				vram_put_block32(vram + p * 8192u + gs_blk32[by / 8u][bx / 8u] * 256u,
				                 vram_ee + q->src + (by * 128u + bx) * 4u, 512u);
		gs_tex_pages_filled++;
	}
	else gs_tex_pages_lost++;
	q->src = 0;
	vram_pending_n--;
}
/* The VRAM bytes [lo, lo + bytes) are about to be read or drawn into. */
static void vram_need(uint32_t lo, uint32_t bytes)
{
	if (!vram_pending_n) return;
	for (uint32_t p = lo / 8192u; p < GS_VRAM_BYTES / 8192u && p * 8192u < lo + bytes; p++)
		if (vram_pending[p].src) vram_page_fill(p);
}
#else
static inline void vram_need(uint32_t lo, uint32_t bytes) { (void)lo; (void)bytes; }
#endif
/* The bytes w x h texels of a buffer `width` wide reach from its start (a
 * whole page over, for a start inside a page). */
static inline uint32_t vram_span(uint32_t psm, uint32_t width, uint32_t h)
{
	const uint32_t pw = psm == 0x13 || psm == 0x14 ? 128u : 64u;
	const uint32_t ph = psm == 0x14 ? 128u : psm == 0x13 || psm == 0x02 || psm == 0x0A ? 64u : 32u;
	const uint32_t cols = width < pw ? 1u : width / pw;
	return ((h + ph - 1u) / ph) * cols * 8192u;
}

/* ------------------------------------------------------------------ */
/* GS register model                                                   */

enum {
	GS_PRIM = 0x00, GS_RGBAQ = 0x01, GS_ST = 0x02, GS_UV = 0x03,
	GS_XYZF2 = 0x04, GS_XYZ2 = 0x05, GS_TEX0_1 = 0x06, GS_TEX0_2 = 0x07,
	GS_CLAMP_1 = 0x08, GS_FOG = 0x0A, GS_XYZF3 = 0x0C, GS_XYZ3 = 0x0D,
	GS_XYOFFSET_1 = 0x18, GS_PRMODECONT = 0x1A, GS_PRMODE = 0x1B,
	GS_SCISSOR_1 = 0x40, GS_ALPHA_1 = 0x42, GS_TEST_1 = 0x47,
	GS_FRAME_1 = 0x4C, GS_BITBLTBUF = 0x50, GS_TRXPOS = 0x51,
	GS_TRXREG = 0x52, GS_TRXDIR = 0x53,
};

typedef struct {
	uint32_t x, y, z;   /* raw GS units (x,y 12.4 fixed) */
	uint8_t r, g, b, a;
	float s, t, q;
	uint32_t u, v;      /* 10.4 fixed */
#if defined(JAK_OCEAN) && JAK_OCEAN
	uint8_t f;          /* XYZF's fog */
#endif
} gs_rawv;

typedef struct {
	uint64_t prim, prmode, tex0, clamp, alpha, test, xyoffset, scissor, frame;
	int prmodecont;
	uint8_t r, g, b, a;
	float s, t, q;
	uint32_t u, v;
	gs_rawv q3[3];
	int nq;      /* vertices queued for the current primitive */
	int strip_n; /* vertices seen since PRIM (strip/fan parity) */
	/* IMAGE transfer */
	uint64_t bitbltbuf, trxpos, trxreg;
	int xfer_on;
	uint32_t xfer_x, xfer_y;
	gs_frame* out;
#if GS_RASTER || (defined(JAK_DIRECT) && JAK_DIRECT)
	uint64_t tex1;
#endif
#if (defined(JAK_OCEAN) && JAK_OCEAN) || (defined(JAK_GENERIC) && JAK_GENERIC)
	uint64_t zbuf;
#endif
#if defined(JAK_OCEAN) && JAK_OCEAN
	uint8_t f;
#endif
} gs_state;

static gs_state gs;

static uint64_t prim_bits(void)
{
	/* PRMODECONT=1: PRIM's attribute bits apply; else PRMODE's */
	return gs.prmodecont ? gs.prim : ((gs.prim & 7u) | (gs.prmode & ~7ull));
}

#if defined(JAK_DIRECT) && JAK_DIRECT
static int gs_bucket; /* defined with the bucket tags below */
#endif
static void draw_key_check(void)
{
	gs_frame* f = gs.out;
	uint64_t p = prim_bits();
	uint8_t tme = (uint8_t)((p >> 4) & 1u), abe = (uint8_t)((p >> 6) & 1u), fst = (uint8_t)((p >> 8) & 1u);
	uint64_t tex0 = tme ? (gs.tex0 & ~(7ull << 61)) : 0;
	uint64_t alpha = abe ? gs.alpha : 0;
	uint8_t zte = (uint8_t)((gs.test >> 16) & 1u);
	uint16_t clamp = (uint16_t)(gs.clamp & 0xF);
#if defined(JAK_DIRECT) && JAK_DIRECT
	const uint8_t bucket = (uint8_t)(gs_bucket < 0 ? 255 : gs_bucket);
	const uint8_t linear = (uint8_t)((gs.tex1 >> 5) & 1u);
#endif
	if (f->draws)
	{
		gs_draw* d = &f->draws_buf[f->draws - 1];
		if (d->tex0 == tex0 && d->alpha == alpha && d->abe == abe && d->tme == tme &&
		    d->zte == zte && d->fst == fst && d->clamp == clamp
#if defined(JAK_DIRECT) && JAK_DIRECT
		    && d->bucket == bucket && d->linear == linear
#endif
		    )
			return;
		if (d->count == 0)
		{
			f->draws--; /* reuse an empty draw */
		}
	}
	if (f->draws >= GS_MAX_DRAWS)
	{
		f->dropped++;
		return;
	}
	gs_draw* d = &f->draws_buf[f->draws++];
	d->first = f->verts;
	d->count = 0;
	d->tex0 = tex0;
	d->alpha = alpha;
	d->abe = abe;
	d->tme = tme;
	d->zte = zte;
	d->fst = fst;
	d->clamp = clamp;
#if defined(JAK_DIRECT) && JAK_DIRECT
	d->bucket = bucket;
	d->linear = linear;
#endif
}

static void emit_vert(const gs_rawv* v, const gs_rawv* colsrc)
{
	gs_frame* f = gs.out;
	if (f->verts >= GS_MAX_VERTS || !f->draws)
	{
		f->dropped++;
		return;
	}
	gs_vert* o = &f->verts_buf[f->verts++];
	float ofx = (float)(gs.xyoffset & 0xFFFF) / 16.0f;
	float ofy = (float)((gs.xyoffset >> 32) & 0xFFFF) / 16.0f;
	o->x = (float)(v->x) / 16.0f - ofx;
	o->y = (float)(v->y) / 16.0f - ofy;
	o->z = (float)v->z / 16777216.0f;
	uint64_t p = prim_bits();
	if ((p >> 8) & 1u) /* FST: UV in texels */
	{
		uint32_t tw = 1u << ((gs.tex0 >> 26) & 0xF), th = 1u << ((gs.tex0 >> 30) & 0xF);
		o->s = ((float)v->u / 16.0f) / (float)tw;
		o->t = ((float)v->v / 16.0f) / (float)th;
	}
	else
	{
		float q = v->q != 0.0f ? v->q : 1.0f;
		o->s = v->s / q;
		o->t = v->t / q;
	}
	o->r = colsrc->r; o->g = colsrc->g; o->b = colsrc->b; o->a = colsrc->a;
	f->draws_buf[f->draws - 1].count++;
}

#if defined(JAK_TIME_OF_DAY) && JAK_TIME_OF_DAY
/* Draws whose FRAME_1 is not the display framebuffer render into a
 * texture (the sky textures update-time-of-day makes, the eye textures):
 * they are not part of the picture on screen. */
static uint32_t gs_display_fbp = 0xFFFFFFFFu;
uint32_t gs_offscreen_prims;
void gs_set_display_fbp(uint32_t fbp) { gs_display_fbp = fbp & 0x1FFu; }
static int gs_offscreen(void)
{
	if (gs_display_fbp == 0xFFFFFFFFu || (uint32_t)(gs.frame & 0x1FFu) == gs_display_fbp) return 0;
	gs_offscreen_prims++;
	return 1;
}
#endif
#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE && !defined(GS_NO_GKLITE)
#define GS_BUCKET_TIMES GS_BUCKET_TAGS
/* the 3DS system tick */
static inline uint64_t gs_perf_now(void)
{
	register uint32_t lo __asm__("r0");
	register uint32_t hi __asm__("r1");
	__asm__ volatile("svc 0x28" : "=r"(lo), "=r"(hi) : : "memory");
	return ((uint64_t)hi << 32) | lo;
}
#if !GS_BUCKET_TIMES
uint64_t gs_bucket_times(char* line, size_t size, uint32_t frames) { (void)size; (void)frames; line[0] = 0; return 0; }
#endif
#else
#define GS_BUCKET_TIMES 0
#endif
#if GS_BUCKET_TAGS
/* Which bucket of the frame's bucket tags the chain walk is in (-1: none
 * yet, or a chain whose bucket tags were not given). */
#define GS_BUCKETS 70u
static uint32_t gs_bucket_group;
static int gs_bucket = -1;
void gs_set_bucket_group(uint32_t addr) { gs_bucket_group = addr & 0x7FFFFFF0u; }
#if GS_BUCKET_TIMES
/* The walk's time by the bucket it is in, for the WORLDPERF line; the last
 * is before the first bucket. */
static uint64_t gs_bucket_ticks[GS_BUCKETS + 1u], gs_bucket_from;
static void gs_bucket_lap(void)
{
	const uint64_t now = gs_perf_now();
	gs_bucket_ticks[gs_bucket < 0 ? GS_BUCKETS : (uint32_t)gs_bucket] += now - gs_bucket_from;
	gs_bucket_from = now;
}
/* The walk's whole time in ticks since the last call, and in line the
 * buckets that took most of it, in us a frame. */
uint64_t gs_bucket_times(char* line, size_t size, uint32_t frames)
{
	uint64_t all = 0;
	size_t k = 0;
	for (uint32_t i = 0; i <= GS_BUCKETS; i++) all += gs_bucket_ticks[i];
	line[0] = 0;
	for (int n = 0; n < 14; n++)
	{
		uint32_t best = 0;
		for (uint32_t i = 1; i <= GS_BUCKETS; i++) if (gs_bucket_ticks[i] > gs_bucket_ticks[best]) best = i;
		const uint64_t us = gs_bucket_ticks[best] * 1000000ull / 268123480ull / (frames ? frames : 1u);
		if (!us || k + 24u > size) break;
		k += (size_t)snprintf(line + k, size - k, " %ld=%llu", best == GS_BUCKETS ? -1L : (long)best, (unsigned long long)us);
		gs_bucket_ticks[best] = 0;
	}
	memset(gs_bucket_ticks, 0, sizeof gs_bucket_ticks);
	return all;
}
#endif
#endif
#if defined(JAK_SHADOW) && JAK_SHADOW
#if !(defined(JAK_SPRITE) && JAK_SPRITE)
#error "JAK_SHADOW needs JAK_SPRITE (its VU1 data memory model)"
#endif
static void (*gs_shadow_hook)(void* vu_mem, uint32_t prog);
uint32_t gs_shadow_mscals, gs_shadow_rgba;
void gs_set_shadow_hook(void (*hook)(void* vu_mem, uint32_t prog)) { gs_shadow_hook = hook; }
#endif
#if GS_RASTER
/* ---- Drawing into the VRAM model, as the GS would ------------------- */
static int eye_decode(uint64_t,uint32_t*,uint32_t*,uint32_t*,int);
static uint32_t* rs_src;
static uint32_t rs_src_px;

static inline int rs_clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
static uint32_t rs_texel(const uint32_t* src, int tw, int th, int x, int y, unsigned wms, unsigned wmt)
{
	x = wms == 0u ? (x & (tw - 1)) : rs_clampi(x, 0, tw - 1);
	y = wmt == 0u ? (y & (th - 1)) : rs_clampi(y, 0, th - 1);
	return src[y * tw + x];
}
/* Texel at (u, v) in texels: nearest takes the texel the point falls in,
 * linear blends the four around (u - 0.5, v - 0.5), as the GS does. */
static uint32_t rs_sample(const uint32_t* src, int tw, int th, float u, float v, int linear, unsigned wms, unsigned wmt)
{
	if (!linear) return rs_texel(src, tw, th, (int)floorf(u), (int)floorf(v), wms, wmt);
	const float fu = u - 0.5f, fv = v - 0.5f;
	const int x = (int)floorf(fu), y = (int)floorf(fv);
	const int ax = (int)((fu - (float)x) * 256.0f), ay = (int)((fv - (float)y) * 256.0f);
	const uint32_t c00 = rs_texel(src, tw, th, x, y, wms, wmt), c10 = rs_texel(src, tw, th, x + 1, y, wms, wmt);
	const uint32_t c01 = rs_texel(src, tw, th, x, y + 1, wms, wmt), c11 = rs_texel(src, tw, th, x + 1, y + 1, wms, wmt);
	uint32_t out = 0;
	for (unsigned k = 0; k < 32u; k += 8u)
	{
		const int a = (int)((c00 >> k) & 0xFF), b = (int)((c10 >> k) & 0xFF);
		const int c = (int)((c01 >> k) & 0xFF), d = (int)((c11 >> k) & 0xFF);
		const int top = a * (256 - ax) + b * ax, bot = c * (256 - ax) + d * ax;
		const int v8 = (top * (256 - ay) + bot * ay) >> 16;
		out |= (uint32_t)rs_clampi(v8, 0, 255) << k;
	}
	return out;
}
static int rs_atest(unsigned atst, unsigned a, unsigned ref)
{
	switch (atst)
	{
	case 0: return 0;
	case 1: return 1;
	case 2: return a < ref;
	case 3: return a <= ref;
	case 4: return a == ref;
	case 5: return a >= ref;
	case 6: return a > ref;
	default: return a != ref;
	}
}
/* What a draw into the VRAM model needs from the GS registers. */
typedef struct {
	uint8_t* m;
	uint32_t base, width, fpsm, fbmsk;
	unsigned tme, tcc, tfx, wms, wmt, abe, sa, sb, sc, sd, ate, atst, aref, afail;
	int linear, fix, tw, th;
	int sx0, sx1, sy0, sy1;
} gs_rs;
/* The decoded texture in rs_src: kept between draws only when the caller
 * says its pages cannot have changed (rs_cache_epoch, bumped by
 * gs_raster_new_epoch). */
static uint64_t rs_src_tex0;
static uint32_t rs_src_epoch, rs_cache_epoch = 1;
static int rs_src_valid;
/* The draws into VRAM that wait for the chain's texture uploads (sky
 * blends, ocean texture) run in the order the chain had them. */
static uint32_t gs_vop_seq;

/* FRAME_1, PRIM (attribute bits), TEX0_1, TEX1_1, CLAMP_1, ALPHA_1,
 * TEST_1 and SCISSOR_1 into r; 0 when the draw is one the model does not
 * do (a frame format other than CT32/CT24, a texture over 1024 texels or
 * one that does not decode). */
static int rs_setup(gs_rs* r, uint64_t frame, uint64_t prim, uint64_t tex0, uint64_t tex1, uint64_t clamp,
                    uint64_t alpha, uint64_t test, uint64_t scissor, int cache)
{
	memset(r, 0, sizeof *r);
	r->m = gs_vram();
	if (!r->m) return 0;
	const uint32_t fbp = (uint32_t)(frame & 0x1FFu), fbw = (uint32_t)((frame >> 16) & 0x3Fu);
	r->fpsm = (uint32_t)((frame >> 24) & 0x3Fu);
	r->fbmsk = (uint32_t)(frame >> 32);
	if (!fbw || (r->fpsm != 0u && r->fpsm != 1u)) return 0;
	r->width = fbw * 64u;
	r->base = fbp * 8192u;
	vram_need(r->base, vram_span(0, r->width, (uint32_t)((scissor >> 48) & 0x7FF) + 1u));
	r->tme = (unsigned)((prim >> 4) & 1u);
	r->abe = (unsigned)((prim >> 6) & 1u);
	r->tw = r->th = 0;
	if (r->tme)
	{
		const uint32_t w = 1u << ((tex0 >> 26) & 0xF), h = 1u << ((tex0 >> 30) & 0xF);
		if (w > 1024u || h > 1024u) return 0;
		if (!(cache && rs_src_valid && rs_src_tex0 == tex0 && rs_src_epoch == rs_cache_epoch))
		{
			rs_src_valid = 0;
			if (rs_src_px < w * h)
			{
				free(rs_src);
				rs_src = (uint32_t*)malloc(4u * w * h);
				rs_src_px = rs_src ? w * h : 0u;
				if (!rs_src) return 0;
			}
			uint32_t dw = 0, dh = 0;
			if (!eye_decode(tex0, rs_src, &dw, &dh, 1) || dw != w || dh != h) return 0;
			rs_src_tex0 = tex0;
			rs_src_epoch = rs_cache_epoch;
			rs_src_valid = cache;
		}
		r->tw = (int)w; r->th = (int)h;
	}
	r->tcc = (unsigned)((tex0 >> 34) & 1u);
	r->tfx = (unsigned)((tex0 >> 35) & 3u);
	r->linear = (int)((tex1 >> 5) & 1u);
	r->wms = (unsigned)(clamp & 3u);
	r->wmt = (unsigned)((clamp >> 2) & 3u);
	r->sa = (unsigned)(alpha & 3u); r->sb = (unsigned)((alpha >> 2) & 3u);
	r->sc = (unsigned)((alpha >> 4) & 3u); r->sd = (unsigned)((alpha >> 6) & 3u);
	r->fix = (int)((alpha >> 32) & 0xFFu);
	r->ate = (unsigned)(test & 1u); r->atst = (unsigned)((test >> 1) & 7u);
	r->aref = (unsigned)((test >> 4) & 0xFFu); r->afail = (unsigned)((test >> 12) & 3u);
	r->sx0 = (int)(scissor & 0x7FF); r->sx1 = (int)((scissor >> 16) & 0x7FF);
	r->sy0 = (int)((scissor >> 32) & 0x7FF); r->sy1 = (int)((scissor >> 48) & 0x7FF);
	return 1;
}

/* One pixel at (px, py) of the frame: colour (fr, fg, fb, fa) from the
 * vertices, texel at (u, v) in texels when textured, then the texture
 * function TEX0 TFX/TCC, the alpha test TEST_1, blending ALPHA_1
 * ((A - B) * C >> 7) + D with colour clamping, and FRAME_1 FBMSK.
 * Returns 1 when a pixel was written. */
static int rs_pixel(const gs_rs* r, int px, int py, int fr, int fg, int fb, int fa, float u, float v)
{
	int cr = fr, cg = fg, cb = fb, ca = fa;
	if (r->tme)
	{
		const uint32_t tc = rs_sample(rs_src, r->tw, r->th, u, v, r->linear, r->wms, r->wmt);
		const int tr = (int)(tc & 0xFF), tg = (int)((tc >> 8) & 0xFF), tb = (int)((tc >> 16) & 0xFF);
		const int ta = (int)(tc >> 24);
		if (r->tfx == 1u) { cr = tr; cg = tg; cb = tb; ca = r->tcc ? ta : fa; }
		else
		{
			cr = (tr * fr) >> 7; cg = (tg * fg) >> 7; cb = (tb * fb) >> 7;
			if (r->tfx >= 2u) { cr += fa; cg += fa; cb += fa; }
			ca = r->tcc ? (r->tfx == 2u ? ta + fa : r->tfx == 3u ? ta : (ta * fa) >> 7) : fa;
		}
		cr = rs_clampi(cr, 0, 255); cg = rs_clampi(cg, 0, 255); cb = rs_clampi(cb, 0, 255);
		ca = rs_clampi(ca, 0, 255);
	}
	int write_rgb = 1, write_a = 1;
	if (r->ate && !rs_atest(r->atst, (unsigned)ca, r->aref))
	{
		if (r->afail == 0u || r->afail == 2u) return 0;
		if (r->afail == 3u) write_a = 0;
	}
	const uint32_t at = r->base + gs_addr32((uint32_t)px, (uint32_t)py, r->width);
	if (at + 4u > GS_VRAM_BYTES) return 0;
	uint32_t old;
	memcpy(&old, r->m + at, 4);
	if (r->abe)
	{
		const int dr = (int)(old & 0xFF), dg = (int)((old >> 8) & 0xFF), db = (int)((old >> 16) & 0xFF);
		const int da = r->fpsm == 1u ? 0x80 : (int)(old >> 24);
		const int cf = r->sc == 0u ? ca : r->sc == 1u ? da : r->fix;
		const int s3[3] = {cr, cg, cb}, d3[3] = {dr, dg, db};
		int o3[3];
		for (int k = 0; k < 3; k++)
		{
			const int A = r->sa == 0u ? s3[k] : r->sa == 1u ? d3[k] : 0;
			const int B = r->sb == 0u ? s3[k] : r->sb == 1u ? d3[k] : 0;
			const int D = r->sd == 0u ? s3[k] : r->sd == 1u ? d3[k] : 0;
			o3[k] = rs_clampi((((A - B) * cf) >> 7) + D, 0, 255);
		}
		cr = o3[0]; cg = o3[1]; cb = o3[2];
	}
	uint32_t nw = (uint32_t)cr | ((uint32_t)cg << 8) | ((uint32_t)cb << 16) | ((uint32_t)ca << 24);
	uint32_t keep = r->fbmsk;
	if (!write_rgb) keep |= 0x00FFFFFFu;
	if (!write_a || r->fpsm == 1u) keep |= 0xFF000000u;
	nw = (nw & ~keep) | (old & keep);
	memcpy(r->m + at, &nw, 4);
	vram_mark(at);
	return 1;
}
#endif
#if defined(JAK_SKY) && JAK_SKY
#if !(defined(JAK_TIME_OF_DAY) && JAK_TIME_OF_DAY)
#error "JAK_SKY needs JAK_TIME_OF_DAY (the sky textures are made by update-time-of-day)"
#endif
gs_sky_tri gs_sky_tris[GS_MAX_SKY_TRIS];
uint32_t gs_sky_tri_count, gs_sky_tri_dropped;
uint32_t gs_sky_ops_seen, gs_sky_ops_run, gs_sky_ops_dropped, gs_sky_ops_unsupported, gs_sky_pixels;

static uint32_t gs_submits, gs_sky_choice_mode, gs_sky_choice_rgba, gs_sky_choice_at;
void gs_set_sky_choice(uint32_t mode, uint32_t rgba)
{
	gs_sky_choice_mode = mode; gs_sky_choice_rgba = rgba; gs_sky_choice_at = gs_submits;
}
uint32_t gs_sky_choice(uint32_t* rgba)
{
	if (!gs_sky_choice_mode || gs_submits - gs_sky_choice_at > 1u) return 0;
	if (rgba) *rgba = gs_sky_choice_rgba;
	return gs_sky_choice_mode;
}

static void sky_vert(gs_sky_vert* o, const gs_rawv* v, const gs_rawv* col)
{
	o->x = (float)v->x / 16.0f; o->y = (float)v->y / 16.0f;
	o->s = v->s; o->t = v->t; o->q = v->q; o->u = v->u; o->v = v->v;
	o->r = col->r; o->g = col->g; o->b = col->b; o->a = col->a;
}
/* A triangle the sky-draw bucket puts on screen, kept raw. */
static void sky_capture(const gs_rawv* a, const gs_rawv* b, const gs_rawv* c, int gouraud)
{
	if (gs_sky_tri_count >= GS_MAX_SKY_TRIS) { gs_sky_tri_dropped++; return; }
	gs_sky_tri* t = &gs_sky_tris[gs_sky_tri_count++];
	const uint64_t p = prim_bits();
	sky_vert(&t->v[0], a, gouraud ? a : c);
	sky_vert(&t->v[1], b, gouraud ? b : c);
	sky_vert(&t->v[2], c, c);
	t->tme = (uint8_t)((p >> 4) & 1u); t->abe = (uint8_t)((p >> 6) & 1u); t->fst = (uint8_t)((p >> 8) & 1u);
	t->pad = 0;
	t->tex0 = gs.tex0; t->tex1 = gs.tex1; t->alpha = gs.alpha; t->clamp = gs.clamp;
}

/* make-sky-textures' sprites into the sky's framebuffer: recorded with the
 * GS state they draw with, and how many texture uploads came before them
 * in the chain, then drawn into the VRAM model in that order. */
#define GS_MAX_SKY_OPS 48
typedef struct {
	gs_rawv a, b;
	uint64_t prim, frame, scissor, xyoffset, tex0, tex1, clamp, alpha, test;
	uint32_t after, seq;
} gs_sky_op;
static gs_sky_op gs_sky_ops[GS_MAX_SKY_OPS];
static uint32_t gs_sky_op_n, gs_sky_op_done;
#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
static uint32_t gs_tex_up_n; /* (defined with the texture uploads below) */
#endif
static void sky_op_record(const gs_rawv* a, const gs_rawv* b)
{
	gs_sky_ops_seen++;
	if (gs_sky_op_n >= GS_MAX_SKY_OPS) { gs_sky_ops_dropped++; return; }
	gs_sky_op* o = &gs_sky_ops[gs_sky_op_n++];
	o->a = *a; o->b = *b;
	o->prim = prim_bits(); o->frame = gs.frame; o->scissor = gs.scissor; o->xyoffset = gs.xyoffset;
	o->tex0 = gs.tex0; o->tex1 = gs.tex1; o->clamp = gs.clamp; o->alpha = gs.alpha; o->test = gs.test;
	o->seq = gs_vop_seq++;
#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
	o->after = gs_tex_up_n;
#else
	o->after = 0;
#endif
}

#if GS_FAST_CHAIN
/* sky_op_run's pixels for the sprites make-sky-textures sends (one texel
 * step a pixel, the sprite colour at most 1.0, and either no blending or
 * Cs * 1.0 + Cd): the same integers as rs_sample and rs_pixel, whole rows
 * at a time with two channels in a word. 0 when the sprite is another
 * kind. */
#define SKY_RUN_W 128
/* Per byte a + b, held at 255. */
static inline uint32_t px_addsat(uint32_t a, uint32_t b)
{
#if defined(__arm__) && defined(__ARM_FEATURE_SIMD32)
	return __uqadd8(a, b);
#else
	uint32_t o = 0;
	for (unsigned k = 0; k < 32u; k += 8u)
	{
		const uint32_t c = ((a >> k) & 0xFFu) + ((b >> k) & 0xFFu);
		o |= (c > 255u ? 255u : c) << k;
	}
	return o;
#endif
}
/* One row: d holds the 8-pixel pieces of VRAM it lies in, c the first
 * pixel's place in the first. */
static inline __attribute__((always_inline)) void sky_row(uint8_t* const* d, int c, int w, const uint32_t* r0,
                                                         const uint32_t* r1, int half, int abe, uint32_t rgb,
                                                         uint32_t fa, uint32_t tcc, uint32_t keep)
{
	const uint32_t M = 0x00FF00FFu;
	uint32_t* p = (uint32_t*)(void*)*d++;
	for (; w--; r0 += 2, r1 += 2)
	{
		uint32_t rb = r0[0], ga = r0[1];
		if (half)
		{
			rb = ((rb + r1[0]) >> 2) & M;
			ga = ((ga + r1[1]) >> 2) & M;
		}
		rb = ((rb * rgb) >> 7) & M;
		const uint32_t al = tcc ? ((ga >> 16) * fa) >> 7 : fa;
		uint32_t nw = rb | ((((ga & 0xFFu) * rgb) >> 7) << 8);
		uint32_t* q = p + ((c & 1) | ((c & 6) << 1)); /* gs_col32, row 0 */
		const uint32_t old = *q;
		if (abe) nw = px_addsat(nw, old & 0x00FFFFFFu);
		nw |= al << 24;
		*q = (nw & ~keep) | (old & keep);
		if (++c == 8 && w) { c = 0; p = (uint32_t*)(void*)*d++; }
	}
}
static int sky_op_rows(const gs_rs* r, const gs_sky_op* o, int px0, int px1, int py0, int py1, float x0, float y0,
                       float x1, float y1)
{
	const gs_rawv *a = &o->a, *b = &o->b;
	const int w = px1 - px0;
	if (!r->tme || r->tfx != 0u || w > SKY_RUN_W || b->r != b->g || b->r != b->b || b->r > 128u || b->a > 128u ||
	    (r->ate && r->atst != 1u))
		return 0;
	if (r->abe && (r->sa != 0u || r->sb < 2u || r->sc < 2u || r->fix != 0x80 || r->sd != 1u)) return 0;
	/* the column texels, and whether every column falls on one (step 0) or
	 * halfway between two (step 1) */
	int cx[SKY_RUN_W], half = -1;
	for (int i = 0; i < w; i++)
	{
		const float tx = ((float)(px0 + i) - x0) / (x1 - x0);
		const float u = ((float)a->u + ((float)b->u - (float)a->u) * tx) / 16.0f;
		const float fu = r->linear ? u - 0.5f : u;
		cx[i] = (int)floorf(fu);
		const float f = fu - (float)cx[i];
		const int h = !r->linear || f == 0.0f ? 0 : f == 0.5f ? 1 : 2;
		if (h == 2 || (half >= 0 && h != half)) return 0;
		half = h;
	}
	/* every row the same, looked at before anything is drawn */
	for (int py = py0; py < py1; py++)
	{
		const float ty = ((float)py - y0) / (y1 - y0);
		const float v = ((float)a->v + ((float)b->v - (float)a->v) * ty) / 16.0f, fv = r->linear ? v - 0.5f : v;
		const float f = fv - floorf(fv);
		if (r->linear && f != (half ? 0.5f : 0.0f)) return 0;
		if (r->base + gs_addr32((uint32_t)px1 - 1u, (uint32_t)py, r->width) + 256u > GS_VRAM_BYTES ||
		    r->base + gs_addr32((uint32_t)px0, (uint32_t)py, r->width) + 256u > GS_VRAM_BYTES)
			return 0;
	}
	uint32_t keep = r->fbmsk;
	if (r->fpsm == 1u) keep |= 0xFF000000u;
	/* the columns' texels, wrapped or clamped as rs_texel does */
	int c0[SKY_RUN_W], c1[SKY_RUN_W];
	for (int i = 0; i < w; i++)
	{
		c0[i] = r->wms == 0u ? cx[i] & (r->tw - 1) : rs_clampi(cx[i], 0, r->tw - 1);
		c1[i] = r->wms == 0u ? (cx[i] + 1) & (r->tw - 1) : rs_clampi(cx[i] + 1, 0, r->tw - 1);
	}
	uint32_t row[2][2 * SKY_RUN_W]; /* a texel row's column pairs: red/blue and green/alpha sums in turn */
	int have[2] = {-0x7FFFFFFF, -0x7FFFFFFF};
	for (int py = py0; py < py1; py++)
	{
		const float ty = ((float)py - y0) / (y1 - y0);
		const float v = ((float)a->v + ((float)b->v - (float)a->v) * ty) / 16.0f;
		const int y = (int)floorf(r->linear ? v - 0.5f : v);
		const uint32_t* rs[2] = {row[0], row[0]};
		for (int k = 0; k <= half; k++)
		{
			const int slot = (y + k) & 1;
			rs[k] = row[slot];
			if (have[slot] == y + k) continue;
			have[slot] = y + k;
			const int ry = r->wmt == 0u ? (y + k) & (r->th - 1) : rs_clampi(y + k, 0, r->th - 1);
			const uint32_t* src = rs_src + ry * r->tw;
			uint32_t* o2 = row[slot];
			for (int i = 0; i < w; i++, o2 += 2)
			{
				uint32_t c = src[c0[i]];
				uint32_t rb = c & 0x00FF00FFu, ga = (c >> 8) & 0x00FF00FFu;
				if (half)
				{
					c = src[c1[i]];
					rb += c & 0x00FF00FFu; ga += (c >> 8) & 0x00FF00FFu;
				}
				o2[0] = rb; o2[1] = ga;
			}
		}
		uint8_t* d[SKY_RUN_W / 8 + 1];
		for (int i = px0 & ~7, k = 0; i < px1; i += 8, k++)
		{
			const uint32_t at = r->base + gs_addr32((uint32_t)i, (uint32_t)py, r->width);
			vram_mark(at);
			d[k] = r->m + at;
		}
		if (half && r->abe) sky_row(d, px0 & 7, w, rs[0], rs[1], 1, 1, b->r, b->a, r->tcc, keep);
		else if (half) sky_row(d, px0 & 7, w, rs[0], rs[1], 1, 0, b->r, b->a, r->tcc, keep);
		else sky_row(d, px0 & 7, w, rs[0], rs[1], 0, r->abe, b->r, b->a, r->tcc, keep);
	}
	gs_sky_pixels += (uint32_t)(w * (py1 - py0));
	return 1;
}
#endif

/* One GS sprite drawn into the VRAM model: the pixels whose integer
 * position lies inside it (top-left rule) and inside SCISSOR_1, texture
 * function TEX0 TFX/TCC, alpha test TEST_1, blending ALPHA_1
 * ((A - B) * C >> 7) + D with colour clamping, FRAME_1 FBMSK. */
static void sky_op_run(const gs_sky_op* o)
{
	const uint32_t fbw = (uint32_t)((o->frame >> 16) & 0x3Fu), fpsm = (uint32_t)((o->frame >> 24) & 0x3Fu);
	if (!fbw || (fpsm != 0u && fpsm != 1u) || ((o->prim & 7u) != 6u)) { gs_sky_ops_unsupported++; return; }
	const unsigned fst = (unsigned)((o->prim >> 8) & 1u);
	const float ofx = (float)(o->xyoffset & 0xFFFF) / 16.0f, ofy = (float)((o->xyoffset >> 32) & 0xFFFF) / 16.0f;
	const gs_rawv* a = &o->a;
	const gs_rawv* b = &o->b;
	const float x0 = (float)a->x / 16.0f - ofx, y0 = (float)a->y / 16.0f - ofy;
	const float x1 = (float)b->x / 16.0f - ofx, y1 = (float)b->y / 16.0f - ofy;
	if (!(x1 != x0) || !(y1 != y0)) return;
	const float lx = x0 < x1 ? x0 : x1, hx = x0 < x1 ? x1 : x0, ly = y0 < y1 ? y0 : y1, hy = y0 < y1 ? y1 : y0;
	int px0 = (int)ceilf(lx), px1 = (int)ceilf(hx), py0 = (int)ceilf(ly), py1 = (int)ceilf(hy);
	const int sx0 = (int)(o->scissor & 0x7FF), sx1 = (int)((o->scissor >> 16) & 0x7FF);
	const int sy0 = (int)((o->scissor >> 32) & 0x7FF), sy1 = (int)((o->scissor >> 48) & 0x7FF);
	if (px0 < sx0) px0 = sx0;
	if (py0 < sy0) py0 = sy0;
	if (px1 > sx1 + 1) px1 = sx1 + 1;
	if (py1 > sy1 + 1) py1 = sy1 + 1;
	if (px0 >= px1 || py0 >= py1) return;
	gs_rs r;
	if (!rs_setup(&r, o->frame, o->prim, o->tex0, o->tex1, o->clamp, o->alpha, o->test, o->scissor, 0))
	{
		gs_sky_ops_unsupported++;
		return;
	}
	/* the sprite's colour is its second vertex's (as emit_sprite) */
	const int fr = b->r, fg = b->g, fb = b->b, fa = b->a;
	gs_vram_gen++;
	gs_sky_ops_run++;
#if GS_FAST_CHAIN
	if (fst && sky_op_rows(&r, o, px0, px1, py0, py1, x0, y0, x1, y1)) return;
#endif
	for (int py = py0; py < py1; py++)
	{
		const float ty = ((float)py - y0) / (y1 - y0);
		for (int px = px0; px < px1; px++)
		{
			const float tx = ((float)px - x0) / (x1 - x0);
			float u = 0.f, v = 0.f;
			if (r.tme)
			{
				if (fst)
				{
					u = ((float)a->u + ((float)b->u - (float)a->u) * tx) / 16.0f;
					v = ((float)a->v + ((float)b->v - (float)a->v) * ty) / 16.0f;
				}
				else
				{
					/* a sprite has one Q, its second vertex's */
					const float s = a->s + (b->s - a->s) * tx, t = a->t + (b->t - a->t) * ty;
					u = b->q != 0.0f ? s / b->q * (float)r.tw : 0.0f;
					v = b->q != 0.0f ? t / b->q * (float)r.th : 0.0f;
				}
			}
			gs_sky_pixels += (uint32_t)rs_pixel(&r, px, py, fr, fg, fb, fa, u, v);
		}
	}
}
#if GS_VRAM_KEEP
/* A run of sky blends with nothing between them in the chain, into one
 * page's buffer: what it leaves there follows from the sprites, the texels
 * they read and what the buffer held, so while all of those are the same the
 * result is put back (nothing at all to do when it still stands). */
#define SKY_KEPT 4
#define SKY_KEPT_OPS 20
#define SKY_KEPT_PAGES 4
typedef struct {
	uint32_t ax, ay, au, av, bx, by, bu, bv, rgba;
	float as, at, bs, bt, bq;
	uint64_t prim, frame, scissor, xyoffset, tex0, tex1, clamp, alpha, test;
	uint32_t src, pad;
} sky_key;
static struct {
	uint32_t n, page0, pages, used, ran, pixels, unsupported;
	sky_key key[SKY_KEPT_OPS];
	uint32_t before[SKY_KEPT_PAGES], after[SKY_KEPT_PAGES];
	uint8_t px[SKY_KEPT_PAGES][8192] __attribute__((aligned(4)));
} sky_kept[SKY_KEPT];
static uint8_t sky_was[SKY_KEPT_PAGES][8192] __attribute__((aligned(4)));
static uint32_t sky_kept_clock;
/* Runs the blends that wait (the first may run now); returns how many. */
static uint32_t sky_ops_run_kept(uint32_t first, uint32_t upto)
{
	static sky_key key[SKY_KEPT_OPS];
	const gs_sky_op* o = &gs_sky_ops[first];
	uint8_t* m = gs_vram();
	const uint32_t base = (uint32_t)(o->frame & 0x1FFu) * 8192u, width = (uint32_t)((o->frame >> 16) & 0x3Fu) * 64u;
	const uint32_t bytes = vram_span(0, width, (uint32_t)((o->scissor >> 48) & 0x7FF) + 1u);
	const uint32_t pages = bytes / 8192u, page0 = base / 8192u;
	uint32_t n = 0;
	while (first + n < gs_sky_op_n && o[n].after <= upto && o[n].seq == o->seq + n && o[n].frame == o->frame &&
	       o[n].scissor == o->scissor)
		n++;
	if (!m || !width || !pages || pages > SKY_KEPT_PAGES || n > SKY_KEPT_OPS || base + bytes > GS_VRAM_BYTES)
	{
		sky_op_run(o);
		return 1;
	}
	memset(key, 0, n * sizeof *key);
	for (uint32_t i = 0; i < n; i++)
	{
		const gs_rawv *a = &o[i].a, *b = &o[i].b;
		sky_key* k = &key[i];
		k->ax = a->x; k->ay = a->y; k->au = a->u; k->av = a->v; k->as = a->s; k->at = a->t;
		k->bx = b->x; k->by = b->y; k->bu = b->u; k->bv = b->v; k->bs = b->s; k->bt = b->t; k->bq = b->q;
		k->rgba = b->r | (uint32_t)b->g << 8 | (uint32_t)b->b << 16 | (uint32_t)b->a << 24;
		k->prim = o[i].prim; k->frame = o[i].frame; k->scissor = o[i].scissor; k->xyoffset = o[i].xyoffset;
		k->tex0 = o[i].tex0; k->tex1 = o[i].tex1; k->clamp = o[i].clamp; k->alpha = o[i].alpha; k->test = o[i].test;
		k->src = (o[i].prim >> 4) & 1u ? gs_tex0_stamp(o[i].tex0) : 0u;
	}
	uint32_t slot = 0;
	for (uint32_t i = 0; i < SKY_KEPT; i++)
	{
		if (sky_kept[i].n == n && sky_kept[i].page0 == page0 && sky_kept[i].pages == pages &&
		    !memcmp(sky_kept[i].before, &vram_page_stamp[page0], pages * 4u) &&
		    !memcmp(sky_kept[i].key, key, n * sizeof *key))
		{
			sky_kept[i].used = ++sky_kept_clock;
			if (memcmp(sky_kept[i].before, sky_kept[i].after, pages * 4u))
			{
				vram_need(base, bytes);
				memcpy(m + base, sky_kept[i].px, bytes);
				memcpy(&vram_page_stamp[page0], sky_kept[i].after, pages * 4u);
				for (uint32_t p = 0; p < pages; p++) vram_page_written[page0 + p] = 1;
			}
			gs_sky_ops_run += sky_kept[i].ran;
			gs_sky_pixels += sky_kept[i].pixels;
			gs_sky_ops_unsupported += sky_kept[i].unsupported;
			gs_kept_sky += n;
			return n;
		}
		if (sky_kept[i].used < sky_kept[slot].used) slot = i;
	}
	vram_need(base, bytes);
	memcpy(sky_was, m + base, bytes);
	sky_kept[slot].n = 0;
	memcpy(sky_kept[slot].before, &vram_page_stamp[page0], pages * 4u);
	sky_kept[slot].ran = 0u - gs_sky_ops_run; sky_kept[slot].pixels = 0u - gs_sky_pixels;
	sky_kept[slot].unsupported = 0u - gs_sky_ops_unsupported;
	for (uint32_t i = 0; i < n; i++) sky_op_run(&o[i]);
	sky_kept[slot].ran += gs_sky_ops_run; sky_kept[slot].pixels += gs_sky_pixels;
	sky_kept[slot].unsupported += gs_sky_ops_unsupported;
	gs_vram_gen++; /* the stamps the pages have now are this result's alone */
	for (uint32_t p = 0; p < pages; p++)
		if (!memcmp(sky_was[p], m + base + p * 8192u, 8192u)) vram_page_stamp[page0 + p] = sky_kept[slot].before[p];
	memcpy(sky_kept[slot].after, &vram_page_stamp[page0], pages * 4u);
	memcpy(sky_kept[slot].px, m + base, bytes);
	memcpy(sky_kept[slot].key, key, n * sizeof *key);
	sky_kept[slot].page0 = page0; sky_kept[slot].pages = pages; sky_kept[slot].n = n;
	sky_kept[slot].used = ++sky_kept_clock;
	gs_made_sky += n;
	return n;
}
#endif
#endif

#if defined(JAK_OCEAN) && JAK_OCEAN
#if !(defined(JAK_SPRITE) && JAK_SPRITE)
#error "JAK_OCEAN needs JAK_SPRITE (its VU1 data memory model)"
#endif
#if !(defined(JAK_TIME_OF_DAY) && JAK_TIME_OF_DAY)
#error "JAK_OCEAN needs JAK_TIME_OF_DAY (the display framebuffer)"
#endif
/* The ocean buckets: 4 (ocean-mid-and-far: the ocean texture, the far
 * ocean, the mid ocean) and 63 (ocean-near: the texture again, the near
 * ocean). */
static void gs_write(uint32_t reg, uint64_t d);
static int gs_ocean_bucket(void) { return gs_bucket == 4 || gs_bucket == 63; }
static int (*gs_ocean_hook)(int bucket, uint32_t ofst, void* vu_mem, uint32_t prog, uint32_t top);
void gs_set_ocean_hook(int (*hook)(int bucket, uint32_t ofst, void* vu_mem, uint32_t prog, uint32_t top))
{
	gs_ocean_hook = hook;
}
gs_ocean_tri gs_ocean_tris[GS_MAX_OCEAN_TRIS];
gs_ocean_state gs_ocean_states[GS_MAX_OCEAN_STATES];
uint32_t gs_ocean_tri_count, gs_ocean_state_count, gs_ocean_dropped, gs_ocean_mscals;
uint32_t gs_ocean_tex_batches, gs_ocean_tex_tris, gs_ocean_tex_pixels, gs_ocean_tex_unsupported, gs_ocean_tex_dropped;

/* reset-display-gs-state (display.gc) for this frame, from the draw tail:
 * the GS state the PS2 game sets again after it draws the ocean texture.
 * The PC-port game's draw-ocean-texture leaves that call out (with the
 * mipmap passes OpenGOAL's own renderer replaces), so the port sets it
 * where the game did, or every draw after the ocean texture would go to
 * the ocean's page. */
static uint64_t gs_disp_reset[5];
static int gs_disp_reset_ok;
void gs_set_display_reset(uint64_t scissor, uint64_t xyoffset, uint64_t frame, uint64_t test, uint64_t zbuf)
{
	gs_disp_reset[0] = scissor; gs_disp_reset[1] = xyoffset; gs_disp_reset[2] = frame; gs_disp_reset[3] = test;
	gs_disp_reset[4] = zbuf;
	gs_disp_reset_ok = 1;
}
void gs_display_reset(void)
{
	if (!gs_disp_reset_ok) return;
	gs_write(GS_SCISSOR_1, gs_disp_reset[0]);
	gs_write(GS_XYOFFSET_1, gs_disp_reset[1]);
	gs_write(GS_FRAME_1, gs_disp_reset[2]);
	gs_write(GS_TEST_1, gs_disp_reset[3]);
	gs_write(0x4E, gs_disp_reset[4]); /* ZBUF_1 */
}

/* ---- The ocean texture: triangles into the ocean's page -------------
 * Kept as they come (a batch per run of the ocean texture program) and
 * drawn into the VRAM model in chain order with the texture uploads, as
 * the GS would have drawn them; then the page is decoded into the batch's
 * snapshot, which the ocean draws after it sample (the page is shared
 * with the eyes, which draw into it between the two ocean buckets). */
#if !(defined(JAK_OCEAN_TEX_GPU) && JAK_OCEAN_TEX_GPU)
typedef struct { uint16_t x, y, u, v; float s, t, q; uint8_t r, g, b, a; } gs_otex_vert;
typedef struct { gs_otex_vert v[3]; uint8_t state, gouraud, pad[2]; } gs_otex_tri;
#endif
typedef struct { uint64_t frame, prim, tex0, tex1, clamp, alpha, test, scissor, xyoffset; } gs_otex_state;
typedef struct { uint32_t first, count, after, seq, frame, scissor_w, scissor_h; int bucket; } gs_otex_batch;
#define GS_MAX_OTEX_TRIS 4352
#define GS_MAX_OTEX_STATES 16
#define GS_MAX_OTEX_BATCHES 4
static gs_otex_tri gs_otex_tris[GS_MAX_OTEX_TRIS];
static gs_otex_state gs_otex_states[GS_MAX_OTEX_STATES];
static gs_otex_batch gs_otex_batches[GS_MAX_OTEX_BATCHES];
static uint32_t gs_otex_tri_n, gs_otex_state_n, gs_otex_batch_n, gs_otex_batch_done;
static int gs_otex_open = -1;
static uint32_t gs_ocean_snap_px[GS_MAX_OTEX_BATCHES][128 * 128];
static uint32_t gs_ocean_snap_tbp[GS_MAX_OTEX_BATCHES], gs_ocean_snap_ok[GS_MAX_OTEX_BATCHES];
#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
static uint32_t gs_tex_up_n; /* (defined with the texture uploads below) */
#endif

void gs_ocean_tex_begin(void)
{
	if (gs_otex_batch_n >= GS_MAX_OTEX_BATCHES) { gs_otex_open = -1; gs_ocean_tex_dropped++; return; }
	gs_otex_batch* b = &gs_otex_batches[gs_otex_batch_n];
	b->first = gs_otex_tri_n; b->count = 0;
#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
	b->after = gs_tex_up_n;
#else
	b->after = 0;
#endif
	b->seq = gs_vop_seq++;
	b->frame = (uint32_t)gs.frame & 0x3F01FFu;
	b->scissor_w = (uint32_t)((gs.scissor >> 16) & 0x7FF) + 1u;
	b->scissor_h = (uint32_t)((gs.scissor >> 48) & 0x7FF) + 1u;
	b->bucket = gs_bucket;
	gs_ocean_snap_ok[gs_otex_batch_n] = 0;
	gs_otex_open = (int)gs_otex_batch_n++;
	gs_ocean_tex_batches++;
}
void gs_ocean_tex_end(void)
{
	if (gs_otex_open >= 0) gs_otex_batches[gs_otex_open].count = gs_otex_tri_n - gs_otex_batches[gs_otex_open].first;
	gs_otex_open = -1;
}
static void otex_vert(gs_otex_vert* o, const gs_rawv* v, const gs_rawv* col)
{
	o->x = (uint16_t)v->x; o->y = (uint16_t)v->y; o->u = (uint16_t)v->u; o->v = (uint16_t)v->v;
	o->s = v->s; o->t = v->t; o->q = v->q;
	o->r = col->r; o->g = col->g; o->b = col->b; o->a = col->a;
}
/* The GS state as it stands is the last entry of gs_otex_states; -1 when
 * the table is full. */
static int otex_state_index(void)
{
	const gs_otex_state st = {gs.frame, prim_bits(), gs.tex0, gs.tex1, gs.clamp, gs.alpha, gs.test, gs.scissor,
	                          gs.xyoffset};
	if (!gs_otex_state_n || memcmp(&gs_otex_states[gs_otex_state_n - 1], &st, sizeof st))
	{
		if (gs_otex_state_n >= GS_MAX_OTEX_STATES) return -1;
		gs_otex_states[gs_otex_state_n++] = st;
	}
	return (int)gs_otex_state_n - 1;
}
static void otex_record(const gs_rawv* a, const gs_rawv* b, const gs_rawv* c, int gouraud)
{
	if (gs_otex_open < 0 || gs_otex_tri_n >= GS_MAX_OTEX_TRIS || otex_state_index() < 0)
	{
		gs_ocean_tex_dropped++;
		return;
	}
	gs_otex_tri* t = &gs_otex_tris[gs_otex_tri_n++];
	/* flat shading takes the last vertex's colour, as emit_tri */
	otex_vert(&t->v[0], a, gouraud ? a : c);
	otex_vert(&t->v[1], b, gouraud ? b : c);
	otex_vert(&t->v[2], c, c);
	t->state = (uint8_t)(gs_otex_state_n - 1u);
	t->gouraud = (uint8_t)gouraud;
}

/* One triangle into the VRAM model: the pixels whose integer position is
 * inside it (top-left rule: a pixel on a left edge, or on a top edge, is
 * drawn; on a right or bottom edge it is not) and inside SCISSOR_1, with
 * colour (Gouraud or flat) and S T Q (or UV) interpolated across it, the
 * texture sampled at S/Q, T/Q, and the pixel pipeline of rs_pixel. */
static void otex_raster(const gs_rs* r, const gs_otex_state* st, const gs_otex_tri* t)
{
	const int64_t ox = (int64_t)(st->xyoffset & 0xFFFF), oy = (int64_t)((st->xyoffset >> 32) & 0xFFFF);
	const gs_otex_vert* v[3] = {&t->v[0], &t->v[1], &t->v[2]};
	int64_t x[3], y[3];
	for (int i = 0; i < 3; i++) { x[i] = (int64_t)v[i]->x - ox; y[i] = (int64_t)v[i]->y - oy; }
	int64_t area = (x[1] - x[0]) * (y[2] - y[0]) - (y[1] - y[0]) * (x[2] - x[0]);
	if (!area) return;
	if (area < 0)
	{
		const gs_otex_vert* tv = v[1]; v[1] = v[2]; v[2] = tv;
		int64_t tx = x[1]; x[1] = x[2]; x[2] = tx;
		int64_t ty = y[1]; y[1] = y[2]; y[2] = ty;
		area = -area;
	}
	int64_t lx = x[0], hx = x[0], ly = y[0], hy = y[0];
	for (int i = 1; i < 3; i++)
	{
		if (x[i] < lx) lx = x[i];
		if (x[i] > hx) hx = x[i];
		if (y[i] < ly) ly = y[i];
		if (y[i] > hy) hy = y[i];
	}
	/* integer pixels in [ceil(l/16), floor(h/16)] */
	int px0 = (int)((lx + 15) >> 4), px1 = (int)(hx >> 4), py0 = (int)((ly + 15) >> 4), py1 = (int)(hy >> 4);
	if (px0 < r->sx0) px0 = r->sx0;
	if (py0 < r->sy0) py0 = r->sy0;
	if (px1 > r->sx1) px1 = r->sx1;
	if (py1 > r->sy1) py1 = r->sy1;
	if (px0 > px1 || py0 > py1) return;
	/* edge k is opposite vertex k: from vertex k+1 to vertex k+2 */
	int64_t ex[3], ey[3];
	int tie_in[3];
	for (int k = 0; k < 3; k++)
	{
		const int i = (k + 1) % 3, j = (k + 2) % 3;
		ex[k] = x[j] - x[i];
		ey[k] = y[j] - y[i];
		tie_in[k] = ey[k] < 0 || (ey[k] == 0 && ex[k] > 0); /* left or top edge */
	}
	const unsigned fst = (unsigned)((st->prim >> 8) & 1u);
	const double inv = 1.0 / (double)area;
	for (int py = py0; py <= py1; py++)
	{
		const int64_t qy = (int64_t)py * 16;
		for (int px = px0; px <= px1; px++)
		{
			const int64_t qx = (int64_t)px * 16;
			int64_t w[3];
			int in = 1;
			for (int k = 0; k < 3 && in; k++)
			{
				const int i = (k + 1) % 3;
				w[k] = ex[k] * (qy - y[i]) - ey[k] * (qx - x[i]);
				in = w[k] > 0 || (w[k] == 0 && tie_in[k]);
			}
			if (!in) continue;
			const float l0 = (float)((double)w[0] * inv), l1 = (float)((double)w[1] * inv),
			            l2 = (float)((double)w[2] * inv);
			int cr, cg, cb, ca;
			if (t->gouraud)
			{
				cr = (int)(l0 * v[0]->r + l1 * v[1]->r + l2 * v[2]->r + 0.5f);
				cg = (int)(l0 * v[0]->g + l1 * v[1]->g + l2 * v[2]->g + 0.5f);
				cb = (int)(l0 * v[0]->b + l1 * v[1]->b + l2 * v[2]->b + 0.5f);
				ca = (int)(l0 * v[0]->a + l1 * v[1]->a + l2 * v[2]->a + 0.5f);
			}
			else
			{
				cr = t->v[2].r; cg = t->v[2].g; cb = t->v[2].b; ca = t->v[2].a;
			}
			float u = 0.f, vv = 0.f;
			if (r->tme)
			{
				if (fst)
				{
					u = (l0 * v[0]->u + l1 * v[1]->u + l2 * v[2]->u) / 16.0f;
					vv = (l0 * v[0]->v + l1 * v[1]->v + l2 * v[2]->v) / 16.0f;
				}
				else
				{
					const float s = l0 * v[0]->s + l1 * v[1]->s + l2 * v[2]->s;
					const float tt = l0 * v[0]->t + l1 * v[1]->t + l2 * v[2]->t;
					const float q = l0 * v[0]->q + l1 * v[1]->q + l2 * v[2]->q;
					u = q != 0.0f ? s / q * (float)r->tw : 0.0f;
					vv = q != 0.0f ? tt / q * (float)r->th : 0.0f;
				}
			}
			gs_ocean_tex_pixels += (uint32_t)rs_pixel(r, px, py, cr, cg, cb, ca, u, vv);
		}
	}
}

#if defined(JAK_OCEAN_TEX_GPU) && JAK_OCEAN_TEX_GPU
/* A batch the GPU can draw as the GS would: every triangle in one state,
 * textured (DECAL or MODULATE), no blending, no alpha test, no depth test
 * (ZTST always or off), FRAME_1 CT32 with no FBMSK, REPEAT or CLAMP wrap,
 * a page and source of 8 to 1024 texels a side. Anything else stays with
 * the VRAM model. */
uint32_t gs_ocean_tex_gpu_batches, gs_ocean_tex_cpu_batches;
static uint8_t gs_otex_gpu_ok[GS_MAX_OTEX_BATCHES];
static uint32_t* gs_otex_gpu_src[GS_MAX_OTEX_BATCHES];
static uint32_t gs_otex_gpu_src_px[GS_MAX_OTEX_BATCHES], gs_otex_gpu_tw[GS_MAX_OTEX_BATCHES],
    gs_otex_gpu_th[GS_MAX_OTEX_BATCHES];
/* The number of each batch's source texels, another for every decoding, and
 * what they were decoded from. */
static uint32_t gs_otex_gpu_src_id[GS_MAX_OTEX_BATCHES];
static struct { uint64_t tex0, frame; uint32_t stamp; } gs_otex_src_key[GS_MAX_OTEX_BATCHES];
#if GS_VRAM_KEEP
#define GS_SEA_SRC_STAMP(t) gs_tex0_stamp(t)
#else
#define GS_SEA_SRC_STAMP(t) 0u
#endif
/* The first batches the GPU takes are also drawn by the VRAM model, so the
 * port can compare the two pictures (OCEANGPU check). */
/* Batches still to be drawn both ways: one is counted when the renderer has
 * taken its comparison picture, not when it is made (run 5 made two before
 * the sea first drew and so compared none); the second number bounds the
 * tries. */
static uint32_t gs_otex_check_left = 2, gs_otex_check_tries = 240;
void gs_ocean_tex_checked(void) { if (gs_otex_check_left) gs_otex_check_left--; }
static uint8_t gs_otex_checking[GS_MAX_OTEX_BATCHES];
static int otex_gpu_eligible(const gs_otex_batch* b)
{
	if (!b->count) return 0;
	const uint8_t s0 = gs_otex_tris[b->first].state;
	for (uint32_t i = 1; i < b->count; i++)
		if (gs_otex_tris[b->first + i].state != s0) return 0;
	const gs_otex_state* st = &gs_otex_states[s0];
	const uint64_t p = st->prim;
	if (((p >> 4) & 1u) == 0u || ((p >> 6) & 1u) || (p & 7u) < 3u || (p & 7u) > 5u) return 0;
	if (((st->test >> 16) & 1u) && ((st->test >> 17) & 3u) != 1u) return 0;
	if (st->test & 1u) return 0;
	if (((st->frame >> 24) & 0x3Fu) != 0u || (st->frame >> 32) != 0u) return 0;
	if (((st->tex0 >> 35) & 3u) > 1u) return 0;
	if ((st->clamp & 3u) > 1u || ((st->clamp >> 2) & 3u) > 1u) return 0;
	const uint32_t tw = 1u << ((st->tex0 >> 26) & 0xF), th = 1u << ((st->tex0 >> 30) & 0xF);
	if (tw < 8u || th < 8u || tw > 1024u || th > 1024u) return 0;
	if (b->scissor_w < 8u || b->scissor_h < 8u || b->scissor_w > 128u || b->scissor_h > 128u ||
	    (b->scissor_w & (b->scissor_w - 1u)) || (b->scissor_h & (b->scissor_h - 1u)))
		return 0;
	return 1;
}
#endif

static void otex_batch_run(uint32_t bi)
{
	const gs_otex_batch* b = &gs_otex_batches[bi];
	gs_vram_gen++;
	rs_cache_epoch++; /* the source texture is decoded again for each batch */
	gs_rs r;
	int have = -1, ok = 0;
#if defined(JAK_OCEAN_TEX_GPU) && JAK_OCEAN_TEX_GPU
	gs_otex_gpu_ok[bi] = 0;
	gs_otex_checking[bi] = 0;
	if (otex_gpu_eligible(b))
	{
		const gs_otex_state* st = &gs_otex_states[gs_otex_tris[b->first].state];
		const uint32_t stamp = GS_SEA_SRC_STAMP(st->tex0);
#if GS_VRAM_KEEP
		if (gs_otex_gpu_src_id[bi] && gs_otex_src_key[bi].tex0 == st->tex0 && gs_otex_src_key[bi].frame == st->frame &&
		    gs_otex_src_key[bi].stamp == stamp && !(gs_otex_check_left && gs_otex_check_tries))
		{
			gs_otex_gpu_ok[bi] = 1;
			gs_ocean_tex_gpu_batches++;
			gs_ocean_snap_ok[bi] = 0;
			gs_ocean_snap_tbp[bi] = (b->frame & 0x1FFu) * 32u;
			gs_ocean_tex_tris += b->count;
			gs_kept_sea++;
			return;
		}
#endif
		gs_otex_gpu_src_id[bi] = 0;
		if (rs_setup(&r, st->frame, st->prim, st->tex0, st->tex1, st->clamp, st->alpha, st->test, st->scissor, 1))
		{
			const uint32_t n = (uint32_t)r.tw * (uint32_t)r.th;
			if (gs_otex_gpu_src_px[bi] < n)
			{
				free(gs_otex_gpu_src[bi]);
				gs_otex_gpu_src[bi] = (uint32_t*)malloc(4u * n);
				gs_otex_gpu_src_px[bi] = gs_otex_gpu_src[bi] ? n : 0u;
			}
			if (gs_otex_gpu_src[bi])
			{
				memcpy(gs_otex_gpu_src[bi], rs_src, 4u * n);
				static uint32_t made;
				gs_otex_gpu_src_id[bi] = ++made;
				gs_otex_src_key[bi].tex0 = st->tex0; gs_otex_src_key[bi].frame = st->frame;
				gs_otex_src_key[bi].stamp = stamp;
#if GS_VRAM_KEEP
				gs_made_sea++;
#endif
				gs_otex_gpu_tw[bi] = (uint32_t)r.tw;
				gs_otex_gpu_th[bi] = (uint32_t)r.th;
				gs_otex_gpu_ok[bi] = 1;
				gs_ocean_tex_gpu_batches++;
				gs_ocean_snap_ok[bi] = 0;
				gs_ocean_snap_tbp[bi] = (b->frame & 0x1FFu) * 32u;
				if (!gs_otex_check_left || !gs_otex_check_tries) { gs_ocean_tex_tris += b->count; return; }
				gs_otex_check_tries--;
				gs_otex_checking[bi] = 1; /* and the VRAM model as well, this once */
			}
		}
	}
	if (!gs_otex_gpu_ok[bi]) gs_ocean_tex_cpu_batches++;
#endif
	for (uint32_t i = 0; i < b->count; i++)
	{
		const gs_otex_tri* t = &gs_otex_tris[b->first + i];
		const gs_otex_state* st = &gs_otex_states[t->state];
		if (t->state != have)
		{
			have = t->state;
			/* set-display-gs-state: ZTST always, ZMSK on; any other depth
			   test is not modelled */
			ok = (((st->test >> 16) & 1u) == 0u || ((st->test >> 17) & 3u) == 1u) &&
			     ((st->prim & 7u) >= 3u && (st->prim & 7u) <= 5u) &&
			     rs_setup(&r, st->frame, st->prim, st->tex0, st->tex1, st->clamp, st->alpha, st->test, st->scissor, 1);
		}
		if (!ok) { gs_ocean_tex_unsupported++; continue; }
		otex_raster(&r, st, t);
		gs_ocean_tex_tris++;
	}
	/* the snapshot: the page as a CT32 texture the size of the scissor */
	uint32_t lw = 0, lh = 0;
	while ((1u << lw) < b->scissor_w && lw < 7u) lw++;
	while ((1u << lh) < b->scissor_h && lh < 7u) lh++;
	const uint64_t tex0 = (uint64_t)((b->frame & 0x1FFu) * 32u) | ((uint64_t)((b->frame >> 16) & 0x3Fu) << 14) |
	                      ((uint64_t)lw << 26) | ((uint64_t)lh << 30) | (1ull << 34);
	uint32_t dw = 0, dh = 0;
	gs_ocean_snap_ok[bi] = (b->frame >> 24) == 0u && eye_decode(tex0, gs_ocean_snap_px[bi], &dw, &dh, 0) &&
	                       dw == (1u << lw) && dh == (1u << lh);
	gs_ocean_snap_tbp[bi] = (b->frame & 0x1FFu) * 32u;
}

#if defined(JAK_OCEAN_TEX_GPU) && JAK_OCEAN_TEX_GPU
int gs_ocean_tex_gpu(uint32_t batch, gs_otex_gpu* out)
{
	if (batch >= gs_otex_batch_n || batch >= gs_otex_batch_done || !gs_otex_gpu_ok[batch]) return 0;
	const gs_otex_batch* b = &gs_otex_batches[batch];
	const gs_otex_state* st = &gs_otex_states[gs_otex_tris[b->first].state];
	out->tris = &gs_otex_tris[b->first];
	out->count = b->count;
	out->prim = st->prim; out->tex0 = st->tex0; out->tex1 = st->tex1; out->clamp = st->clamp;
	out->xyoffset = st->xyoffset;
	out->src = gs_otex_gpu_src[batch];
	out->src_id = gs_otex_gpu_src_id[batch];
	out->tw = gs_otex_gpu_tw[batch]; out->th = gs_otex_gpu_th[batch];
	out->w = b->scissor_w; out->h = b->scissor_h;
	out->tbp = (b->frame & 0x1FFu) * 32u;
	out->check = gs_otex_checking[batch] && gs_ocean_snap_ok[batch] ? gs_ocean_snap_px[batch] : NULL;
	return 1;
}
#endif

const uint32_t* gs_ocean_snapshot(uint32_t batch, uint32_t* tbp, uint32_t* w, uint32_t* h)
{
	if (batch >= gs_otex_batch_n || !gs_ocean_snap_ok[batch]) return NULL;
	const gs_otex_batch* b = &gs_otex_batches[batch];
	uint32_t lw = 0, lh = 0;
	while ((1u << lw) < b->scissor_w && lw < 7u) lw++;
	while ((1u << lh) < b->scissor_h && lh < 7u) lh++;
	if (tbp) *tbp = gs_ocean_snap_tbp[batch];
	if (w) *w = 1u << lw;
	if (h) *h = 1u << lh;
	return gs_ocean_snap_px[batch];
}

/* ---- The ocean on screen: triangles kept for the port to draw ------- */
/* The GS state as it stands, as an entry of gs_ocean_states: one entry for
 * each different state of the frame. (The mid and near programs go back and
 * forth between the ocean's texture and the envmap for every strip, so an
 * entry for each change ran out of the 64 within a few tiles, and the
 * triangles after that were dropped.) -1 when the table is full. */
static int ocean_state_index(void)
{
	gs_ocean_state st;
	memset(&st, 0, sizeof st);
	st.tex0 = gs.tex0; st.tex1 = gs.tex1; st.clamp = gs.clamp; st.alpha = gs.alpha; st.test = gs.test;
	st.frame = gs.frame; st.zbuf = gs.zbuf; st.prim = (uint16_t)prim_bits(); st.bucket = (uint8_t)gs_bucket;
	st.snap = (int8_t)((int)gs_otex_batch_n - 1);
	for (uint32_t i = gs_ocean_state_count; i-- > 0;)
	{
		const gs_ocean_state* o = &gs_ocean_states[i];
		if (o->tex0 == st.tex0 && o->frame == st.frame && o->alpha == st.alpha && o->prim == st.prim &&
		    o->test == st.test && o->tex1 == st.tex1 && o->clamp == st.clamp && o->zbuf == st.zbuf &&
		    o->bucket == st.bucket && o->snap == st.snap)
			return (int)i;
	}
	if (gs_ocean_state_count >= GS_MAX_OCEAN_STATES) return -1;
	gs_ocean_states[gs_ocean_state_count] = st;
	return (int)gs_ocean_state_count++;
}
static void ocean_capture(const gs_rawv* a, const gs_rawv* b, const gs_rawv* c, int gouraud)
{
	if (gs_ocean_tri_count >= GS_MAX_OCEAN_TRIS) { gs_ocean_dropped++; return; }
	const int sid = ocean_state_index();
	if (sid < 0) { gs_ocean_dropped++; return; }
	gs_ocean_tri* t = &gs_ocean_tris[gs_ocean_tri_count++];
	const gs_rawv* in[3] = {a, b, c};
	for (int i = 0; i < 3; i++)
	{
		const gs_rawv* col = gouraud ? in[i] : c;
		gs_ocean_vert* o = &t->v[i];
		o->x = (uint16_t)in[i]->x; o->y = (uint16_t)in[i]->y; o->z = in[i]->z;
		o->s = in[i]->s; o->t = in[i]->t; o->q = in[i]->q;
		o->r = col->r; o->g = col->g; o->b = col->b; o->a = col->a; o->f = in[i]->f;
	}
	t->state = (uint16_t)sid;
}

/* A triangle in an ocean bucket: to the ocean's page (offscreen) or on
 * screen. Neither goes into the frame's draw list. */
static void ocean_tri(const gs_rawv* a, const gs_rawv* b, const gs_rawv* c)
{
	const int gouraud = (int)((prim_bits() >> 3) & 1u);
	if (gs_display_fbp != 0xFFFFFFFFu && (uint32_t)(gs.frame & 0x1FFu) != gs_display_fbp)
		otex_record(a, b, c, gouraud);
	else
		ocean_capture(a, b, c, gouraud);
}
#endif

#if GS_RASTER
/* Draw the recorded draws into VRAM that came before upload number
 * `upto`, in chain order. */
static void vram_ops_run_upto(uint32_t upto)
{
	for (;;)
	{
		uint32_t best = 0xFFFFFFFFu;
		int kind = -1;
#if defined(JAK_SKY) && JAK_SKY
		if (gs_sky_op_done < gs_sky_op_n && gs_sky_ops[gs_sky_op_done].after <= upto)
		{
			best = gs_sky_ops[gs_sky_op_done].seq;
			kind = 0;
		}
#endif
#if defined(JAK_OCEAN) && JAK_OCEAN
		if (gs_otex_batch_done < gs_otex_batch_n && gs_otex_batches[gs_otex_batch_done].after <= upto &&
		    gs_otex_batches[gs_otex_batch_done].seq < best)
		{
			best = gs_otex_batches[gs_otex_batch_done].seq;
			kind = 1;
		}
#endif
#if GS_EYE_OPS
		{
			uint32_t es;
			if (eye_op_ready(upto, &es) && es < best)
			{
				best = es;
				kind = 2;
			}
		}
#endif
		if (kind < 0) return;
#if defined(JAK_SKY) && JAK_SKY
#if GS_VRAM_KEEP
		if (kind == 0) gs_sky_op_done += sky_ops_run_kept(gs_sky_op_done, upto);
#else
		if (kind == 0) sky_op_run(&gs_sky_ops[gs_sky_op_done++]);
#endif
#endif
#if defined(JAK_OCEAN) && JAK_OCEAN
		if (kind == 1) otex_batch_run(gs_otex_batch_done++);
#endif
#if GS_EYE_OPS
		if (kind == 2) eye_op_run_next();
#endif
		(void)best;
	}
}
#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
/* Does any recorded draw into VRAM sit between upload i and upload j
 * (i < j)? */
static int vram_ops_between(uint32_t i, uint32_t j)
{
#if defined(JAK_SKY) && JAK_SKY
	for (uint32_t k = 0; k < gs_sky_op_n; k++)
		if (gs_sky_ops[k].after > i && gs_sky_ops[k].after <= j) return 1;
#endif
#if defined(JAK_OCEAN) && JAK_OCEAN
	for (uint32_t k = 0; k < gs_otex_batch_n; k++)
		if (gs_otex_batches[k].after > i && gs_otex_batches[k].after <= j) return 1;
#endif
	return 0;
}
#endif
#endif

static void emit_tri(const gs_rawv* a, const gs_rawv* b, const gs_rawv* c)
{
#if defined(JAK_OCEAN) && JAK_OCEAN
	if (gs_ocean_bucket()) { ocean_tri(a, b, c); return; }
#endif
#if defined(JAK_TIME_OF_DAY) && JAK_TIME_OF_DAY
	if (gs_offscreen()) return;
#endif
	int gouraud = (int)((prim_bits() >> 3) & 1u);
#if defined(JAK_SKY) && JAK_SKY
	if (gs_bucket == 3) sky_capture(a, b, c, gouraud);
#endif
	draw_key_check();
	if (gs.out->verts + 3 > GS_MAX_VERTS)
	{
		gs.out->dropped++;
		return;
	}
	emit_vert(a, gouraud ? a : c);
	emit_vert(b, gouraud ? b : c);
	emit_vert(c, c);
}

#ifndef GS_NO_GKLITE
static int eye_decode(uint64_t,uint32_t*,uint32_t*,uint32_t*,int);
#include "gs-hero-eyes.inc"
#endif
static void emit_sprite(const gs_rawv* a, const gs_rawv* b)
{
#ifndef GS_NO_GKLITE
    eye_sprite(a,b);
#endif
#if defined(JAK_TIME_OF_DAY) && JAK_TIME_OF_DAY
	if (gs_offscreen())
	{
#if defined(JAK_SKY) && JAK_SKY
		if (gs_bucket == 32 || gs_bucket == 39) sky_op_record(a, b);
#endif
		return;
	}
#endif
	gs_rawv c0 = *b, c1 = *b, c2 = *b, c3 = *b; /* colour/z from the 2nd vertex */
	c0.x = a->x; c0.y = a->y; c0.u = a->u; c0.v = a->v; c0.s = a->s; c0.t = a->t; c0.q = a->q;
	c1.x = b->x; c1.y = a->y; c1.u = b->u; c1.v = a->v; c1.s = b->s; c1.t = a->t;
	c2.x = a->x; c2.y = b->y; c2.u = a->u; c2.v = b->v; c2.s = a->s; c2.t = b->t;
	c3 = *b;
	draw_key_check();
	if (gs.out->verts + 6 > GS_MAX_VERTS)
	{
		gs.out->dropped++;
		return;
	}
	emit_vert(&c0, &c3); emit_vert(&c1, &c3); emit_vert(&c2, &c3);
	emit_vert(&c1, &c3); emit_vert(&c3, &c3); emit_vert(&c2, &c3);
}

static void vertex_kick(uint32_t x, uint32_t y, uint32_t z, int draw)
{
	gs_rawv v;
	v.x = x; v.y = y; v.z = z;
	v.r = gs.r; v.g = gs.g; v.b = gs.b; v.a = gs.a;
	v.s = gs.s; v.t = gs.t; v.q = gs.q;
	v.u = gs.u; v.v = gs.v;
#if defined(JAK_OCEAN) && JAK_OCEAN
	v.f = gs.f;
#endif
	unsigned kind = (unsigned)(gs.prim & 7u);
	gs.out->verts += 0; /* (counted per emitted vertex) */
	switch (kind)
	{
	case 3: /* triangle */
		gs.q3[gs.nq++] = v;
		if (gs.nq == 3)
		{
			if (draw) { emit_tri(&gs.q3[0], &gs.q3[1], &gs.q3[2]); gs.out->prims++; gs.out->prim_kind[3]++; }
			gs.nq = 0;
		}
		break;
	case 4: /* triangle strip */
		if (gs.nq < 3) gs.q3[gs.nq++] = v;
		else { gs.q3[0] = gs.q3[1]; gs.q3[1] = gs.q3[2]; gs.q3[2] = v; }
		if (gs.nq == 3 && draw) { emit_tri(&gs.q3[0], &gs.q3[1], &gs.q3[2]); gs.out->prims++; gs.out->prim_kind[4]++; }
		break;
	case 5: /* triangle fan */
		if (gs.nq < 3) gs.q3[gs.nq++] = v;
		else { gs.q3[1] = gs.q3[2]; gs.q3[2] = v; }
		if (gs.nq == 3 && draw) { emit_tri(&gs.q3[0], &gs.q3[1], &gs.q3[2]); gs.out->prims++; gs.out->prim_kind[5]++; }
		break;
	case 6: /* sprite */
		gs.q3[gs.nq++] = v;
		if (gs.nq == 2)
		{
			if (draw) { emit_sprite(&gs.q3[0], &gs.q3[1]); gs.out->prims++; gs.out->prim_kind[6]++; }
			gs.nq = 0;
		}
		break;
	default: /* points and lines: counted, not drawn */
		if (draw) { gs.out->prims++; gs.out->prim_kind[kind]++; }
		gs.nq = 0;
		break;
	}
}

/* ---- IMAGE (host -> local) transfers ---- */
static void xfer_word(uint32_t w)
{
	uint32_t dbp = (uint32_t)((gs.bitbltbuf >> 32) & 0x3FFF);
	uint32_t dbw = (uint32_t)((gs.bitbltbuf >> 48) & 0x3F);
	uint32_t psm = (uint32_t)((gs.bitbltbuf >> 56) & 0x3F);
	uint32_t dsax = (uint32_t)((gs.trxpos >> 32) & 0x7FF), dsay = (uint32_t)((gs.trxpos >> 48) & 0x7FF);
	uint32_t rrw = (uint32_t)(gs.trxreg & 0xFFF), rrh = (uint32_t)((gs.trxreg >> 32) & 0xFFF);
	uint8_t* m = gs_vram();
	if (!m || !rrw || !dbw)
	{
		gs.xfer_on = 0;
		return;
	}
	uint32_t width = dbw * 64u, base = dbp * 256u;
	int per = psm == 0x00 ? 1 : psm == 0x02 ? 2 : psm == 0x13 ? 4 : psm == 0x14 ? 8 : 1;
	for (int i = 0; i < per && gs.xfer_on; i++)
	{
		uint32_t x = dsax + gs.xfer_x, y = dsay + gs.xfer_y;
		if (psm == 0x00)
		{
			uint32_t a = base + gs_addr32(x, y, width);
			if (a + 4 <= GS_VRAM_BYTES) { memcpy(m + a, &w, 4); vram_mark(a); }
		}
		else if (psm == 0x02)
		{
			uint32_t a = base + gs_addr16(x, y, width);
			uint16_t h = (uint16_t)(w >> (16 * i));
			if (a + 2 <= GS_VRAM_BYTES) { memcpy(m + a, &h, 2); vram_mark(a); }
		}
		else if (psm == 0x13)
		{
			uint32_t a = base + gs_addr8(x, y, width < 128 ? 128 : width);
			if (a < GS_VRAM_BYTES) { m[a] = (uint8_t)(w >> (8 * i)); vram_mark(a); }
		}
		else if (psm == 0x14)
		{
			uint32_t na = base * 2u + gs_addr4(x, y, width < 128 ? 128 : width);
			uint8_t nib = (uint8_t)((w >> (4 * i)) & 0xF);
			vram_mark(na / 2);
			if (na / 2 < GS_VRAM_BYTES)
				m[na / 2] = (na & 1) ? (uint8_t)((m[na / 2] & 0x0F) | (nib << 4)) : (uint8_t)((m[na / 2] & 0xF0) | nib);
		}
		if (++gs.xfer_x >= rrw)
		{
			gs.xfer_x = 0;
			if (++gs.xfer_y >= rrh)
				gs.xfer_on = 0;
		}
	}
}

static void gs_write(uint32_t reg, uint64_t d)
{
	switch (reg)
	{
	case GS_PRIM: gs.prim = d & 0x7FF; gs.nq = 0; gs.strip_n = 0; break;
	case GS_RGBAQ:
#if defined(JAK_SHADOW) && JAK_SHADOW
		if (gs_bucket == 47) gs_shadow_rgba = (uint32_t)d;
#endif
		gs.r = (uint8_t)d; gs.g = (uint8_t)(d >> 8); gs.b = (uint8_t)(d >> 16); gs.a = (uint8_t)(d >> 24);
		{ uint32_t qb = (uint32_t)(d >> 32); memcpy(&gs.q, &qb, 4); }
		break;
	case GS_ST:
		{ uint32_t sb = (uint32_t)d, tb = (uint32_t)(d >> 32); memcpy(&gs.s, &sb, 4); memcpy(&gs.t, &tb, 4); }
		break;
	case GS_UV: gs.u = (uint32_t)(d & 0x3FFF); gs.v = (uint32_t)((d >> 16) & 0x3FFF); break;
	case GS_XYZF2:
#if defined(JAK_OCEAN) && JAK_OCEAN
		gs.f = (uint8_t)(d >> 56);
#endif
		vertex_kick((uint32_t)(d & 0xFFFF), (uint32_t)((d >> 16) & 0xFFFF), (uint32_t)((d >> 32) & 0xFFFFFF) << 8, 1); break;
	case GS_XYZ2: vertex_kick((uint32_t)(d & 0xFFFF), (uint32_t)((d >> 16) & 0xFFFF), (uint32_t)(d >> 32), 1); break;
	case GS_XYZF3: vertex_kick((uint32_t)(d & 0xFFFF), (uint32_t)((d >> 16) & 0xFFFF), (uint32_t)((d >> 32) & 0xFFFFFF) << 8, 0); break;
	case GS_XYZ3: vertex_kick((uint32_t)(d & 0xFFFF), (uint32_t)((d >> 16) & 0xFFFF), (uint32_t)(d >> 32), 0); break;
	case GS_TEX0_1: gs.tex0 = d; break;
#if GS_RASTER || (defined(JAK_DIRECT) && JAK_DIRECT)
	case 0x14: gs.tex1 = d; break; /* TEX1_1 */
#endif
#if (defined(JAK_OCEAN) && JAK_OCEAN) || (defined(JAK_GENERIC) && JAK_GENERIC)
	case 0x4E: gs.zbuf = d; break; /* ZBUF_1 */
#endif
	case GS_CLAMP_1: gs.clamp = d; break;
	case GS_XYOFFSET_1: gs.xyoffset = d; break;
	case GS_PRMODECONT: gs.prmodecont = (int)(d & 1u); break;
	case GS_PRMODE: gs.prmode = d & 0x7F8; break;
	case GS_SCISSOR_1:
		gs.scissor = d;
		{
			uint32_t w = (uint32_t)((d >> 16) & 0x7FF) + 1u, h = (uint32_t)((d >> 48) & 0x7FF) + 1u;
			/* The picture's size is the window the draw environment opens:
			 * from 0,0 and 512 wide (display.gc). The eyes' texture slots
			 * (eye.gc) are scissored too, down to line 351; taken for the
			 * window's height, they squeezed everything 2D (letterbox bars,
			 * text, HUD) into the top two thirds of the screen. */
			if (!(d & 0x7FF) && !((d >> 32) & 0x7FF) && w >= 512u) { gs.out->frame_w = w; gs.out->frame_h = h; }
		}
		break;
	case GS_ALPHA_1: gs.alpha = d; break;
	case GS_TEST_1: gs.test = d; break;
	case GS_FRAME_1: gs.frame = d; break;
	case GS_BITBLTBUF: gs.bitbltbuf = d; break;
	case GS_TRXPOS: gs.trxpos = d; break;
	case GS_TRXREG: gs.trxreg = d; break;
	case GS_TRXDIR:
		gs.xfer_on = ((d & 3u) == 0); gs.xfer_x = 0; gs.xfer_y = 0;
		if (gs.xfer_on)
		{
			gs.out->tex_uploads++; gs_vram_gen++;
			const uint32_t psm = (uint32_t)((gs.bitbltbuf >> 56) & 0x3F);
			vram_need((uint32_t)((gs.bitbltbuf >> 32) & 0x3FFF) * 256u,
			          vram_span(psm, (uint32_t)((gs.bitbltbuf >> 48) & 0x3F) * 64u,
			                    (uint32_t)((gs.trxpos >> 48) & 0x7FF) + (uint32_t)((gs.trxreg >> 32) & 0xFFF)) + 8192u);
		}
		break;
	default: break;
	}
}

/* ------------------------------------------------------------------ */
/* GIF: tags and packets, fed one qword at a time                      */

typedef struct {
	uint32_t nloop, nreg, flg, eop, reg_i, active;
	uint64_t regs;
	uint32_t pending_lo; /* REGLIST: a 64-bit half carried to the next qword */
} gif_state;
static gif_state gif;

static void gif_packed(uint32_t r, const uint32_t* w)
{
	uint64_t lo = (uint64_t)w[0] | ((uint64_t)w[1] << 32);
	switch (r)
	{
	case 0x0: gs_write(GS_PRIM, lo); break;
	case 0x1:
		gs.r = (uint8_t)w[0]; gs.g = (uint8_t)w[1]; gs.b = (uint8_t)w[2]; gs.a = (uint8_t)w[3];
		break;
	case 0x2: memcpy(&gs.s, &w[0], 4); memcpy(&gs.t, &w[1], 4); memcpy(&gs.q, &w[2], 4); break;
	case 0x3: gs.u = w[0] & 0x3FFF; gs.v = w[1] & 0x3FFF; break;
	case 0x4:
#if defined(JAK_OCEAN) && JAK_OCEAN
		gs.f = (uint8_t)(w[3] >> 4);
#endif
		vertex_kick(w[0] & 0xFFFF, w[1] & 0xFFFF, ((w[2] >> 4) & 0xFFFFFF) << 8, !((w[3] >> 15) & 1u));
		break;
	case 0x5:
		vertex_kick(w[0] & 0xFFFF, w[1] & 0xFFFF, w[2], !((w[3] >> 15) & 1u));
		break;
	case 0xC: vertex_kick(w[0] & 0xFFFF, w[1] & 0xFFFF, ((w[2] >> 4) & 0xFFFFFF) << 8, 0); break;
	case 0xD: vertex_kick(w[0] & 0xFFFF, w[1] & 0xFFFF, w[2], 0); break;
	case 0xE: gs_write(w[2] & 0xFF, lo); break;
	case 0xF: break; /* NOP */
	case 0xA: break; /* FOG */
	default: gs_write(r, lo); break; /* 6..9: TEX0/CLAMP straight */
	}
}

static void gif_qword(const uint32_t* w)
{
	gs_frame* f = gs.out;
	if (!gif.active)
	{
		gif.nloop = w[0] & 0x7FFF;
		gif.eop = (w[0] >> 15) & 1u;
		uint32_t pre = (w[1] >> 14) & 1u;
		uint32_t prim = (w[1] >> 15) & 0x7FF;
		gif.flg = (w[1] >> 26) & 3u;
		gif.nreg = (w[1] >> 28) & 0xF;
		if (gif.nreg == 0) gif.nreg = 16;
		gif.regs = (uint64_t)w[2] | ((uint64_t)w[3] << 32);
		gif.reg_i = 0;
		f->gif_tags++;
		if (gif.flg == 0) f->gif_packed++; else if (gif.flg == 1) f->gif_reglist++; else f->gif_image++;
		if (pre && gif.flg == 0) gs_write(GS_PRIM, prim);
		gif.active = gif.nloop != 0;
		return;
	}
	if (gif.flg == 0) /* PACKED: one register per qword */
	{
		gif_packed((uint32_t)((gif.regs >> (4 * gif.reg_i)) & 0xF), w);
		if (++gif.reg_i >= gif.nreg) { gif.reg_i = 0; if (--gif.nloop == 0) gif.active = 0; }
	}
	else if (gif.flg == 1) /* REGLIST: two 64-bit register values per qword */
	{
		for (int h = 0; h < 2 && gif.active; h++)
		{
			uint64_t d = (uint64_t)w[2 * h] | ((uint64_t)w[2 * h + 1] << 32);
			uint32_t r = (uint32_t)((gif.regs >> (4 * gif.reg_i)) & 0xF);
			if (r == 0xE || r == 0xF) { /* no A+D in reglist */ }
			else if (r == 0x1) gs_write(GS_RGBAQ, d);
			else if (r == 0x2) gs_write(GS_ST, d);
			else if (r == 0x3) gs_write(GS_UV, d);
			else if (r == 0x4) gs_write(GS_XYZF2, d);
			else if (r == 0x5) gs_write(GS_XYZ2, d);
			else gs_write(r, d);
			if (++gif.reg_i >= gif.nreg) { gif.reg_i = 0; if (--gif.nloop == 0) gif.active = 0; }
		}
		/* an odd nloop*nreg leaves the last 64 bits as padding */
	}
	else /* IMAGE: nloop qwords of pixel data */
	{
		for (int i = 0; i < 4; i++)
			if (gs.xfer_on) xfer_word(w[i]);
		if (--gif.nloop == 0) gif.active = 0;
	}
}

#if GS_FAST_CHAIN
#if defined(JAK_OCEAN) && JAK_OCEAN
/* A whole PACKED tag of one shaded strip or fan in an ocean bucket (ST,
 * RGBAQ, XYZF2 or XYZ2 for each vertex: all the ocean's VU1 programs kick),
 * with its vertices taken in one pass. Leaves the GS and GIF models as
 * gif_qword, vertex_kick and ocean_tri would. Returns the quadwords used, 0
 * when the tag is another kind. */
#define OCEAN_RUN_VERTS 72u
static uint32_t ocean_gif_run(const uint32_t* w, uint32_t avail)
{
	const uint32_t nloop = w[0] & 0x7FFFu, prim = (w[1] >> 15) & 0x7FFu, kind = prim & 7u, regs = w[2] & 0xFFFu;
	/* PRE, PACKED, three registers */
	if ((w[1] & 0xFC004000u) != 0x30004000u || !nloop || nloop > OCEAN_RUN_VERTS || avail < 1u + 3u * nloop) return 0;
	if ((regs != 0x412u && regs != 0x512u) || (kind != 4u && kind != 5u) || !((prim >> 3) & 1u) || !gs.prmodecont ||
	    !gs_ocean_bucket())
		return 0;
	gs_frame* f = gs.out;
	gif.nloop = 0; gif.eop = (w[0] >> 15) & 1u; gif.flg = 0; gif.nreg = 3; gif.reg_i = 0; gif.active = 0;
	gif.regs = (uint64_t)w[2] | ((uint64_t)w[3] << 32);
	f->gif_tags++; f->gif_packed++;
	gs.prim = prim; gs.nq = 0; gs.strip_n = 0;
	const int fogged = regs == 0x412u;
	const int offscreen = gs_display_fbp != 0xFFFFFFFFu && (uint32_t)(gs.frame & 0x1FFu) != gs_display_fbp;
	const uint32_t* q = w + 4;
	uint32_t kicked = 0;
	if (offscreen)
	{
		static gs_otex_vert v[OCEAN_RUN_VERTS];
		int sid = -2;
		for (uint32_t i = 0; i < nloop; i++, q += 12)
		{
			gs_otex_vert* o = &v[i];
			memcpy(&o->s, q, 12);
			o->r = (uint8_t)q[4]; o->g = (uint8_t)q[5]; o->b = (uint8_t)q[6]; o->a = (uint8_t)q[7];
			o->x = (uint16_t)q[8]; o->y = (uint16_t)q[9];
			o->u = (uint16_t)gs.u; o->v = (uint16_t)gs.v;
			if (i < 2u || ((q[11] >> 15) & 1u)) continue;
			kicked++;
			if (gs_otex_open < 0 || gs_otex_tri_n >= GS_MAX_OTEX_TRIS || (sid == -2 && (sid = otex_state_index()) < 0) || sid < 0)
			{
				gs_ocean_tex_dropped++;
				continue;
			}
			gs_otex_tri* t = &gs_otex_tris[gs_otex_tri_n++];
			t->v[0] = v[kind == 4u ? i - 2u : 0u]; t->v[1] = v[i - 1u]; t->v[2] = *o;
			t->state = (uint8_t)sid;
			t->gouraud = 1;
		}
	}
	else
	{
		static gs_ocean_vert v[OCEAN_RUN_VERTS];
		int sid = -2;
		for (uint32_t i = 0; i < nloop; i++, q += 12)
		{
			gs_ocean_vert* o = &v[i];
			memcpy(&o->s, q, 12);
			o->r = (uint8_t)q[4]; o->g = (uint8_t)q[5]; o->b = (uint8_t)q[6]; o->a = (uint8_t)q[7];
			o->x = (uint16_t)q[8]; o->y = (uint16_t)q[9];
			if (fogged) { o->z = ((q[10] >> 4) & 0xFFFFFFu) << 8; o->f = (uint8_t)(q[11] >> 4); }
			else { o->z = q[10]; o->f = gs.f; }
			if (i < 2u || ((q[11] >> 15) & 1u)) continue;
			kicked++;
			if (gs_ocean_tri_count >= GS_MAX_OCEAN_TRIS) { gs_ocean_dropped++; continue; }
			if (sid == -2) sid = ocean_state_index();
			if (sid < 0) { gs_ocean_dropped++; continue; }
			gs_ocean_tri* t = &gs_ocean_tris[gs_ocean_tri_count++];
			t->v[0] = v[kind == 4u ? i - 2u : 0u]; t->v[1] = v[i - 1u]; t->v[2] = *o;
			t->state = (uint16_t)sid;
		}
	}
	f->prims += kicked; f->prim_kind[kind] += kicked;
	/* the registers and the vertex queue as the last vertices leave them */
	const uint32_t n3 = nloop < 3u ? nloop : 3u;
	for (uint32_t k = 0; k < n3; k++)
	{
		const uint32_t i = nloop <= 3u ? k : kind == 5u && k == 0u ? 0u : nloop - 3u + k;
		const uint32_t* p = w + 4u + 12u * i;
		gs_rawv* r = &gs.q3[k];
		memcpy(&r->s, p, 12);
		r->r = (uint8_t)p[4]; r->g = (uint8_t)p[5]; r->b = (uint8_t)p[6]; r->a = (uint8_t)p[7];
		r->x = p[8] & 0xFFFFu; r->y = p[9] & 0xFFFFu;
		r->z = fogged ? ((p[10] >> 4) & 0xFFFFFFu) << 8 : p[10];
		r->f = fogged ? (uint8_t)(p[11] >> 4) : gs.f;
		r->u = gs.u; r->v = gs.v;
	}
	gs.nq = (int)n3;
	const gs_rawv* l = &gs.q3[n3 - 1u];
	gs.r = l->r; gs.g = l->g; gs.b = l->b; gs.a = l->a; gs.s = l->s; gs.t = l->t; gs.q = l->q; gs.f = l->f;
	return 1u + 3u * nloop;
}
#endif
#endif

#if defined(JAK_OCEAN) && JAK_OCEAN
/* A GIF packet a VU1 program kicks (PATH1): n quadwords from its tag to
 * the end of its EOP tag's data. The GIF state of the PATH2 stream around
 * it is kept. */
void gs_gif_kick(const uint32_t (*qw)[4], uint32_t n)
{
	if (!gs.out) return;
	const gif_state saved = gif;
	memset(&gif, 0, sizeof gif);
	for (uint32_t i = 0; i < n;)
	{
#if GS_FAST_CHAIN
		const uint32_t used = gif.active ? 0u : ocean_gif_run(qw[i], n - i);
		if (used) i += used;
		else
#endif
		gif_qword(qw[i++]);
		if (!gif.active && gif.eop) break;
	}
	gif = saved;
}
#endif

/* ------------------------------------------------------------------ */
/* VIF1: commands, fed one 32-bit word at a time                        */

typedef struct {
	uint32_t skip_words;   /* data words of a skipped command */
	uint32_t direct_qw;    /* qwords of GIF data still to come */
	uint32_t qbuf[4];
	uint32_t qn;           /* words collected toward a qword */
	uint32_t align_pad;    /* words to drop before DIRECT data (qword align) */
	uint32_t wpos;         /* word position mod 4 in the stream */
	/* Build 84 (lane 2 measurement): payload-hash batch state */
	uint32_t batch_class;  /* 0 none, 1 UNPACK, 2 MPG */
	uint32_t batch_dest;   /* VU dest address from the UNPACK immediate */
	uint64_t batch_hash;
	uint32_t batch_words;
#if defined(JAK_SPRITE) && JAK_SPRITE
	uint32_t up_on;        /* UNPACK V4_32 (1) or V4_8 (2) being written into VU1 memory */
	uint32_t up_addr, up_wi, up_cyc, up_usn;
#endif
} vif_state;
static vif_state vif;

#if defined(JAK_SPRITE) && JAK_SPRITE
/* VU1 data memory and the VIF1 registers that address it. Like the PS2's,
 * they keep their contents from frame to frame: sprite-draw uploads the
 * hvdf table only with the HUD matrix, and the 3d chunks of the next frame
 * still read it. Only UNPACK V4_32 without a mask is written; that is the
 * only form sprite.gc uses. */
static struct {
	uint32_t mem[1024][4] __attribute__((aligned(16)));
	uint32_t cl, wl, base, ofst, tops, dbf;
	uint32_t ctx_dirty;
} vu1;
#if defined(JAK_SPRITE_DISTORT) && JAK_SPRITE_DISTORT
gs_distort_rec gs_distorts[GS_MAX_DISTORT];
uint32_t gs_distort_count, gs_distort_dropped, gs_distort_bad;
float gs_distort_entry[128][4];
uint32_t gs_distort_ientry[9], gs_distort_color[4];
uint64_t gs_distort_alpha;
#endif
gs_sprite_rec gs_sprites[GS_MAX_SPRITES];
gs_sprite_chunk gs_sprite_chunks[GS_MAX_SPRITE_CHUNKS];
gs_sprite_ctx gs_sprite_ctxs[GS_MAX_SPRITE_CTX];
uint32_t gs_sprite_count, gs_sprite_chunk_count, gs_sprite_ctx_count;
uint32_t gs_sprite_dropped, gs_sprite_bad_header, gs_sprite_masked_unpacks;

static void vu1_unpack_word(uint32_t w)
{
	vu1.mem[vif.up_addr & 1023u][vif.up_wi] = w;
	if (++vif.up_wi < 4u) return;
	vif.up_wi = 0;
	if ((vif.up_addr & 1023u) >= 800u) vu1.ctx_dirty = 1;
	vif.up_addr++;
	/* STCYCL CL > WL skips CL-WL quadwords after every WL written. */
	if (vu1.wl && vu1.cl > vu1.wl && ++vif.up_cyc == vu1.wl)
	{
		vif.up_cyc = 0;
		vif.up_addr += vu1.cl - vu1.wl;
	}
}

/* An MSCAL is about to start a VU1 program on the buffer at TOPS. */
static void vu1_mscal(uint32_t prog)
{
#if defined(JAK_SHADOW) && JAK_SHADOW
	if (gs_bucket == 47)
	{
		gs_shadow_mscals++;
		if (gs_shadow_hook) gs_shadow_hook(vu1.mem, prog);
	}
#endif
#if defined(JAK_OCEAN) && JAK_OCEAN
	if (gs_ocean_bucket())
	{
		gs_ocean_mscals++;
		if (gs_ocean_hook) (void)gs_ocean_hook(gs_bucket, vu1.ofst, vu1.mem, prog, vu1.tops & 1023u);
	}
	else
#endif
#if defined(JAK_SPRITE_DISTORT) && JAK_SPRITE_DISTORT
	if (prog == 0u && gs_bucket == 66)
	{
		const uint32_t n = vu1.mem[511][0];
		if (!n || n > 170u) gs_distort_bad++;
		else
		{
			memcpy(gs_distort_entry, &vu1.mem[352][0], sizeof gs_distort_entry);
			for (uint32_t k = 0; k < 9u; ++k) gs_distort_ientry[k] = vu1.mem[480u + k][0];
			memcpy(gs_distort_color, &vu1.mem[490][0], sizeof gs_distort_color);
			gs_distort_alpha = gs.alpha;
			for (uint32_t i = 0; i < n; ++i)
			{
				if (gs_distort_count >= GS_MAX_DISTORT) { gs_distort_dropped += n - i; break; }
				const uint32_t (*q)[4] = &vu1.mem[512u + 3u * i];
				gs_distort_rec* d = &gs_distorts[gs_distort_count++];
				memcpy(d->xyz, q[0], 12);
				memcpy(d->st, q[1], 8);
				d->flag = q[1][3];
				memcpy(d->r, q[2], 12);
			}
		}
	}
	else
#endif
	if (prog == 3u || prog == 109u || prog == 211u)
	{
		const uint32_t top = vu1.tops & 1023u;
		const int32_t n = (int32_t)vu1.mem[top][0];
		if (n <= 0 || n > 48) gs_sprite_bad_header++;
		else if (gs_sprite_chunk_count >= GS_MAX_SPRITE_CHUNKS ||
		         gs_sprite_count + (uint32_t)n > GS_MAX_SPRITES)
			gs_sprite_dropped += (uint32_t)n;
		else
		{
			if (vu1.ctx_dirty || !gs_sprite_ctx_count)
			{
				if (gs_sprite_ctx_count < GS_MAX_SPRITE_CTX)
				{
					memcpy(gs_sprite_ctxs[gs_sprite_ctx_count].qw, vu1.mem[GS_SPRITE_CTX_BASE],
					       sizeof(gs_sprite_ctxs[0].qw));
					gs_sprite_ctx_count++;
					vu1.ctx_dirty = 0;
				}
			}
			if (vu1.ctx_dirty) gs_sprite_dropped += (uint32_t)n; /* no room for its matrix */
			else
			{
				gs_sprite_chunk* c = &gs_sprite_chunks[gs_sprite_chunk_count++];
				c->program = (uint16_t)prog;
				c->ctx = (uint16_t)(gs_sprite_ctx_count - 1u);
				c->first = gs_sprite_count;
				c->count = (uint32_t)n;
				for (int32_t i = 0; i < n; i++)
				{
					gs_sprite_rec* r = &gs_sprites[gs_sprite_count++];
					for (unsigned q = 0; q < 3u; q++)
						memcpy(r->vec[q], vu1.mem[(top + 1u + 3u * (uint32_t)i + q) & 1023u], 16);
					for (unsigned q = 0; q < 5u; q++)
						memcpy(r->adgif[q], vu1.mem[(top + 145u + 5u * (uint32_t)i + q) & 1023u], 16);
				}
			}
		}
	}
	/* Double buffering: the next uploads go to the other half. */
	vu1.dbf ^= 1u;
	vu1.tops = vu1.base + (vu1.dbf ? vu1.ofst : 0u);
}
#endif

/* ------------------------------------------------------------------ */
/* Build 84 (lane 2, section 4): stream byte-stability measurement.   */
/* FNV-1a-64 over payload words only -- never DMA tag words, never    */
/* addresses. Per-VIF-batch records (UNPACK runs split by VU dest,    */
/* MPG runs) are compared frame N against N-1 and N-2 (the packet     */
/* double-buffer parity twin). Measurement only: no cache, no         */
/* behaviour change to the stream path.                               */

static uint32_t frame_count; /* defined with the frame buffers below */
#if !GS_FAST_CHAIN
#define B84_MAX_BATCHES 256
typedef struct { uint32_t cls, dest, words; uint64_t hash; } b84_batch;
static b84_batch b84_cur[B84_MAX_BATCHES], b84_p1[B84_MAX_BATCHES], b84_p2[B84_MAX_BATCHES];
static uint32_t b84_ncur, b84_np1, b84_np2;
static uint64_t b84_seg_hash;      /* per-frame: all feed_qwords payload words */
static uint64_t b84_seg_bytes;
static uint64_t b84_fnv_word(uint64_t h, uint32_t w)
{
	h ^= (uint64_t)w;
	h *= 1099511628211ULL;
	return h;
}

static void b84_close_batch(void)
{
	if (!vif.batch_class)
		return;
	if (b84_ncur < B84_MAX_BATCHES)
	{
		b84_batch* b = &b84_cur[b84_ncur++];
		b->cls = vif.batch_class;
		b->dest = vif.batch_dest;
		b->words = vif.batch_words;
		b->hash = vif.batch_hash;
	}
	vif.batch_class = 0;
	vif.batch_words = 0;
	vif.batch_hash = 1469598103934665603ULL;
}

static void b84_frame_rollup(void)
{
	uint32_t tot_w = 0, hit_w = 0;
	for (uint32_t i = 0; i < b84_ncur; i++)
	{
		tot_w += b84_cur[i].words;
		int hit = 0;
		if (i < b84_np1 && b84_p1[i].cls == b84_cur[i].cls &&
		    b84_p1[i].dest == b84_cur[i].dest && b84_p1[i].hash == b84_cur[i].hash &&
		    b84_p1[i].words == b84_cur[i].words)
			hit = 1;
		if (!hit && i < b84_np2 && b84_p2[i].cls == b84_cur[i].cls &&
		    b84_p2[i].dest == b84_cur[i].dest && b84_p2[i].hash == b84_cur[i].hash &&
		    b84_p2[i].words == b84_cur[i].words)
			hit = 1;
		if (hit)
			hit_w += b84_cur[i].words;
	}
	if (frame_count <= 60 || (frame_count % 60) == 0)
		gk_logf("BATCHSTAT frame=%lu batches=%lu bytes=%llu seghash=%016llx hitbytes=%lu/%lu",
		        (unsigned long)frame_count, (unsigned long)b84_ncur,
		        (unsigned long long)b84_seg_bytes,
		        (unsigned long long)b84_seg_hash,
		        (unsigned long)hit_w, (unsigned long)tot_w);
	memcpy(b84_p2, b84_p1, sizeof(b84_p1));
	b84_np2 = b84_np1;
	memcpy(b84_p1, b84_cur, sizeof(b84_cur));
	b84_np1 = b84_ncur;
	b84_ncur = 0;
	b84_seg_hash = 1469598103934665603ULL;
	b84_seg_bytes = 0;
}
#endif

#if GS_GENERIC
/* ------------------------------------------------------------------ */
/* The generic buckets (mercneric's output), kept as the generic VU1   */
/* program gets them (see gs_ps2.h). The unpacks of one fragment come  */
/* in this order: V4_32 header and adgifs, V3_32 positions, V4_8       */
/* colours, V2_16 texture coordinates, then MSCAL. A second fragment   */
/* can start in the same transfer with its colours and coordinates and */
/* get its positions in the next one, before its MSCAL. So: positions  */
/* go to the oldest fragment still without them, colours and           */
/* coordinates to the newest, and each MSCAL keeps every fragment that */
/* has all four.                                                       */
gs_gen_frag gs_gen_frags[GS_GEN_MAX_FRAGS];
gs_gen_adgif gs_gen_adgifs[GS_GEN_MAX_ADGIFS];
gs_gen_vtx gs_gen_verts[GS_GEN_MAX_VERTS];
gs_gen_bucket gs_gen_buckets[GS_GEN_MAX_BUCKETS];
uint32_t gs_gen_frag_count, gs_gen_adgif_count, gs_gen_vert_count, gs_gen_bucket_count;
uint32_t gs_gen_dropped, gs_gen_bad, gs_gen_incomplete;
#define GEN_MAX_FRAG_ADGIFS 16u
#define GEN_RAW_WORDS (4u * (7u + 5u * GEN_MAX_FRAG_ADGIFS))
typedef struct {
	uint32_t header[7][4];
	gs_gen_adgif adgif[GEN_MAX_FRAG_ADGIFS];
	gs_gen_vtx vtx[256];
	uint32_t n_adgif, n_vtx;
	uint8_t have_pos, have_col, have_st, bucket;
} gen_pending;
static gen_pending gen_pend[2];
static uint32_t gen_pend_n;
static struct { uint32_t on, kind, num, n_words, wi; } gen_up;
static uint32_t gen_raw[768]; /* the largest unpack: 256 V3_32 vertices */
#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
static uint32_t gs_tex_up_n; /* (defined with the texture uploads below) */
#endif

static int gen_bucket_now(void)
{
	switch (gs_bucket)
	{
	case 11: case 18: case 30: case 46: case 50: case 53: case 56: case 59: case 62: return 1;
	default: return 0;
	}
}
static void gen_reset(void)
{
	gs_gen_frag_count = gs_gen_adgif_count = gs_gen_vert_count = gs_gen_bucket_count = 0;
	gs_gen_dropped = gs_gen_bad = gs_gen_incomplete = 0;
	gen_pend_n = 0;
	gen_up.on = 0;
}
/* Fragments left over from another bucket, or at the end of the chain,
 * never got their MSCAL: the VU1 program never drew them. */
static void gen_drop_pending(void)
{
	gs_gen_incomplete += gen_pend_n;
	gen_pend_n = 0;
}
static int gen_bucket_index(void)
{
	for (uint32_t i = 0; i < gs_gen_bucket_count; i++)
		if (gs_gen_buckets[i].bucket == (uint8_t)gs_bucket) return (int)i;
	return -1;
}
static void gen_unpack_begin(uint32_t cmd, uint32_t num)
{
	gen_up.on = 0;
	if (!gen_bucket_now()) return;
	if (gen_pend_n && gen_pend[0].bucket != (uint8_t)gs_bucket) gen_drop_pending();
	if (cmd & 0x10u) { gs_gen_bad++; return; } /* masked: generic never masks */
	if (vif.skip_words > sizeof gen_raw / sizeof gen_raw[0]) { gs_gen_bad++; gen_drop_pending(); return; }
	gen_up.on = 1;
	gen_up.kind = cmd & 0x0Fu;
	gen_up.num = num;
	gen_up.n_words = vif.skip_words;
	gen_up.wi = 0;
}
static void gen_word(uint32_t w)
{
	if (gen_up.wi < gen_up.n_words) gen_raw[gen_up.wi++] = w;
}
static gen_pending* gen_need(int oldest, int what)
{
	for (uint32_t k = 0; k < gen_pend_n; k++)
	{
		gen_pending* p = &gen_pend[oldest ? k : gen_pend_n - 1u - k];
		const uint8_t have = what == 0 ? p->have_pos : what == 1 ? p->have_col : p->have_st;
		if (!have) return p;
	}
	return NULL;
}
static int gen_vtx_count(gen_pending* p, uint32_t n)
{
	if (!p->n_vtx) { p->n_vtx = n; return 1; }
	return p->n_vtx == n;
}
static void gen_unpack_end(void)
{
	if (!gen_up.on) return;
	gen_up.on = 0;
	const uint32_t n = gen_up.num;
	if (gen_up.wi != gen_up.n_words) { gs_gen_bad++; return; }
	switch (gen_up.kind)
	{
	case 0x0Cu: /* V4_32 */
		if (n == 10u)
		{
			/* generic-init-buf's constants: fog (pfog0, min, max), hvdf at qw 3 */
			int bi = gen_bucket_index();
			if (bi < 0)
			{
				if (gs_gen_bucket_count >= GS_GEN_MAX_BUCKETS) { gs_gen_bad++; return; }
				bi = (int)gs_gen_bucket_count++;
			}
			gs_gen_bucket* b = &gs_gen_buckets[bi];
			memcpy(&b->pfog0, &gen_raw[0], 4);
			memcpy(&b->fog_min, &gen_raw[1], 4);
			memcpy(&b->fog_max, &gen_raw[2], 4);
			memcpy(b->hvdf, &gen_raw[12], 16);
			b->bucket = (uint8_t)gs_bucket;
			b->zmsk = (uint8_t)((gs.zbuf >> 32) & 1u);
			b->valid = 1;
			return;
		}
		if (n < 12u || (n - 7u) % 5u || (n - 7u) / 5u > GEN_MAX_FRAG_ADGIFS) { gs_gen_bad++; return; }
		if (gen_pend_n == 2u)
		{
			/* the older one never got its MSCAL */
			gen_pend[0] = gen_pend[1];
			gen_pend_n = 1;
			gs_gen_incomplete++;
		}
		{
			gen_pending* p = &gen_pend[gen_pend_n++];
			memcpy(p->header, gen_raw, sizeof p->header);
			p->n_adgif = (n - 7u) / 5u;
			memcpy(p->adgif, gen_raw + 28, p->n_adgif * sizeof(gs_gen_adgif));
			p->n_vtx = 0;
			p->have_pos = p->have_col = p->have_st = 0;
			p->bucket = (uint8_t)gs_bucket;
		}
		return;
	case 0x08u: /* V3_32: positions */
	{
		gen_pending* p = gen_need(1, 0);
		if (!p || !gen_vtx_count(p, n)) { gs_gen_bad++; return; }
		for (uint32_t i = 0; i < n; i++) memcpy(p->vtx[i].xyz, &gen_raw[3u * i], 12);
		p->have_pos = 1;
		return;
	}
	case 0x0Eu: /* V4_8: colours */
	{
		gen_pending* p = gen_need(0, 1);
		if (!p || !gen_vtx_count(p, n)) { gs_gen_bad++; return; }
		for (uint32_t i = 0; i < n; i++) memcpy(p->vtx[i].rgba, &gen_raw[i], 4);
		p->have_col = 1;
		return;
	}
	case 0x05u: /* V2_16: texture coordinates */
	{
		gen_pending* p = gen_need(0, 2);
		if (!p || !gen_vtx_count(p, n)) { gs_gen_bad++; return; }
		for (uint32_t i = 0; i < n; i++)
		{
			p->vtx[i].s = (int16_t)(gen_raw[i] & 0xFFFFu);
			p->vtx[i].t = (int16_t)(gen_raw[i] >> 16);
		}
		p->have_st = 1;
		return;
	}
	default: gs_gen_bad++; return;
	}
}
static void gen_mscal(void)
{
	if (!gen_bucket_now()) return;
	uint32_t keep = 0;
	for (uint32_t k = 0; k < gen_pend_n; k++)
	{
		gen_pending* p = &gen_pend[k];
		if (!(p->have_pos && p->have_col && p->have_st))
		{
			gen_pend[keep++] = *p;
			continue;
		}
		/* each adgif's vertices must lie inside the fragment */
		int ok = 1;
		for (uint32_t a = 0; a < p->n_adgif && ok; a++)
		{
			const uint32_t first = (p->adgif[a].q[0][3] & 0xFFFFu) / 3u, count = p->adgif[a].q[1][3] & 0xFFFu;
			ok = first + count <= p->n_vtx;
		}
		const int bi = gen_bucket_index();
		if (!ok || bi < 0) { gs_gen_bad++; continue; }
		if (gs_gen_frag_count >= GS_GEN_MAX_FRAGS || gs_gen_adgif_count + p->n_adgif > GS_GEN_MAX_ADGIFS ||
		    gs_gen_vert_count + p->n_vtx > GS_GEN_MAX_VERTS)
		{
			gs_gen_dropped++;
			continue;
		}
		gs_gen_frag* f = &gs_gen_frags[gs_gen_frag_count++];
		memcpy(f->header, p->header, sizeof f->header);
		f->vtx_first = gs_gen_vert_count;
		f->vtx_count = (uint16_t)p->n_vtx;
		f->adgif_first = gs_gen_adgif_count;
		f->adgif_count = (uint16_t)p->n_adgif;
		f->bucket = p->bucket;
		f->gbucket = (uint8_t)bi;
#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
		f->tex_after = (uint16_t)gs_tex_up_n;
#else
		f->tex_after = 0;
#endif
		memcpy(&gs_gen_adgifs[gs_gen_adgif_count], p->adgif, p->n_adgif * sizeof(gs_gen_adgif));
		gs_gen_adgif_count += p->n_adgif;
		memcpy(&gs_gen_verts[gs_gen_vert_count], p->vtx, p->n_vtx * sizeof(gs_gen_vtx));
		gs_gen_vert_count += p->n_vtx;
	}
	gen_pend_n = keep;
}
#endif

/* The last data word of an UNPACK, an MPG or another skipped command. */
static void vif_skip_done(void)
{
#if defined(JAK_SPRITE) && JAK_SPRITE
	vif.up_on = 0;
#endif
#if GS_GENERIC
	gen_unpack_end();
#endif
#if !GS_FAST_CHAIN
	b84_close_batch();
#endif
}

static void vif_word(uint32_t w)
{
	gs_frame* f = gs.out;
	uint32_t pos = vif.wpos;
	vif.wpos = (vif.wpos + 1u) & 3u;
	if (vif.skip_words)
	{
#if !GS_FAST_CHAIN
		if (vif.batch_class)
		{
			vif.batch_hash = b84_fnv_word(vif.batch_hash, w);
			vif.batch_words++;
		}
#endif
#if defined(JAK_SPRITE) && JAK_SPRITE
#if GS_VU1_V48
		if (vif.up_on == 2u) /* V4_8: one word is a quadword of four bytes */
			for (unsigned k = 0; k < 4u; k++)
			{
				const uint32_t b = (w >> (8u * k)) & 0xFFu;
				vu1_unpack_word(vif.up_usn ? b : (uint32_t)(int32_t)(int8_t)b);
			}
		else
#endif
		if (vif.up_on) vu1_unpack_word(w);
#endif
#if GS_GENERIC
		if (gen_up.on) gen_word(w);
#endif
		vif.skip_words--;
		if (!vif.skip_words) vif_skip_done();
		return;
	}
	if (vif.direct_qw)
	{
		if (vif.qn == 0 && pos != 0) return; /* padding up to the qword boundary */
		vif.qbuf[vif.qn++] = w;
		if (vif.qn == 4)
		{
			vif.qn = 0;
			gif_qword(vif.qbuf);
			f->vif_direct_qw++;
			vif.direct_qw--;
		}
		return;
	}
	uint32_t cmd = (w >> 24) & 0x7F, imm = w & 0xFFFF, num = (w >> 16) & 0xFF;
#if GS_GENERIC
	if (cmd == 0x14 || cmd == 0x15 || cmd == 0x17) gen_mscal();
#endif
	if (cmd == 0x50 || cmd == 0x51) /* DIRECT / DIRECTHL */
	{
		vif.direct_qw = imm ? imm : 65536u;
		vif.qn = 0;
	}
	else if (cmd == 0x20) vif.skip_words = 1;       /* STMASK */
	else if (cmd == 0x30 || cmd == 0x31) vif.skip_words = 4; /* STROW / STCOL */
	else if (cmd == 0x4A)
	{
		vif.skip_words = (num ? num : 256u) * 2u; f->vif_mpg++;
#if !GS_FAST_CHAIN
		vif.batch_class = 2; vif.batch_dest = imm; vif.batch_words = 0; vif.batch_hash = 1469598103934665603ULL;
#endif
	}
	else if (cmd >= 0x60)
	{
		uint32_t vn = (cmd >> 2) & 3u, vl = cmd & 3u, n = num ? num : 256u;
		uint32_t bits = (vn == 3 && vl == 3) ? 16u : (32u >> vl) * (vn + 1u);
		vif.skip_words = (n * bits + 31u) / 32u;
		f->vif_unpack++;
#if GS_GENERIC
		gen_unpack_begin(cmd, n);
#endif
#if !GS_FAST_CHAIN
		vif.batch_class = 1; vif.batch_dest = imm; vif.batch_words = 0; vif.batch_hash = 1469598103934665603ULL;
#endif
#if defined(JAK_SPRITE) && JAK_SPRITE
		vif.up_on = 0;
		if ((cmd & 0x0Fu) == 0x0Cu) /* V4_32 */
		{
			if (cmd & 0x10u) gs_sprite_masked_unpacks++;
			else
			{
				vif.up_on = 1;
				vif.up_addr = (imm & 0x3FFu) + ((imm & 0x8000u) ? vu1.tops : 0u);
				vif.up_wi = 0;
				vif.up_cyc = 0;
			}
		}
#if GS_VU1_V48
		else if ((cmd & 0x1Fu) == 0x0Eu) /* V4_8 without a mask: shadow indices, ocean vertex data */
		{
			vif.up_on = 2;
			vif.up_usn = (imm >> 14) & 1u;
			vif.up_addr = (imm & 0x3FFu) + ((imm & 0x8000u) ? vu1.tops : 0u);
			vif.up_wi = 0;
			vif.up_cyc = 0;
		}
#endif
#endif
	}
#if defined(JAK_SPRITE) && JAK_SPRITE
	else if (cmd == 0x14 || cmd == 0x15 || cmd == 0x17)
	{
		f->vif_mscal++;
#if !GS_FAST_CHAIN
		b84_close_batch();
#endif
		/* MSCNT continues at the last address; sprite.gc never uses it. */
		vu1_mscal(cmd == 0x17 ? 0xFFFFu : imm);
	}
	else if (cmd == 0x01) { vu1.cl = imm & 0xFFu; vu1.wl = (imm >> 8) & 0xFFu; f->vif_other++; } /* STCYCL */
	else if (cmd == 0x02) { vu1.ofst = imm & 0x3FFu; vu1.dbf = 0; vu1.tops = vu1.base; f->vif_other++; } /* OFFSET */
	else if (cmd == 0x03) { vu1.base = imm & 0x3FFu; f->vif_other++; } /* BASE */
#else
	else if (cmd == 0x14 || cmd == 0x15 || cmd == 0x17)
	{
		f->vif_mscal++;
#if !GS_FAST_CHAIN
		b84_close_batch();
#endif
	}
#endif
	else if (cmd != 0) f->vif_other++;
}

/* ------------------------------------------------------------------ */
/* DMA chain                                                            */

static uint32_t ee_word(const uint8_t* ee, uint32_t ee_size, uint32_t a)
{
	if (a + 4 > ee_size) return 0;
	uint32_t v;
	memcpy(&v, ee + a, 4);
	return v;
}

#if GS_FAST_CHAIN
/* n words (1 or more, no more than vif.skip_words) of an UNPACK or a
 * skipped command's data, at p: what vif_word does for each of them. */
static void vif_skip_run(const uint8_t* p, uint32_t n)
{
#if defined(JAK_SPRITE) && JAK_SPRITE
	if (vif.up_on == 1u) /* V4_32 */
	{
		uint32_t i = 0;
		while (i < n)
		{
			if (vif.up_wi || n - i < 4u)
			{
				uint32_t w;
				memcpy(&w, p + 4u * i++, 4);
				vu1_unpack_word(w);
				continue;
			}
			uint32_t qw = (n - i) / 4u;
			const uint32_t at = vif.up_addr & 1023u;
			if (vu1.wl && vu1.cl > vu1.wl) qw = 1; /* a skipping write: a quadword at a time */
			else if (qw > 1024u - at) qw = 1024u - at;
			memcpy(vu1.mem[at], p + 4u * i, 16u * qw);
			if (at + qw > 800u) vu1.ctx_dirty = 1;
			vif.up_addr += qw;
			i += 4u * qw;
			if (vu1.wl && vu1.cl > vu1.wl && ++vif.up_cyc == vu1.wl)
			{
				vif.up_cyc = 0;
				vif.up_addr += vu1.cl - vu1.wl;
			}
		}
	}
#if GS_VU1_V48
	else if (vif.up_on == 2u) /* V4_8: one word is a quadword of four bytes */
	{
		const uint32_t skip = vu1.wl && vu1.cl > vu1.wl ? vu1.cl - vu1.wl : 0u;
		for (uint32_t i = 0; i < n; i++, p += 4)
		{
			const uint32_t at = vif.up_addr & 1023u;
			uint32_t* o = vu1.mem[at];
			if (vif.up_usn) { o[0] = p[0]; o[1] = p[1]; o[2] = p[2]; o[3] = p[3]; }
			else for (unsigned k = 0; k < 4u; k++) o[k] = (uint32_t)(int32_t)(int8_t)p[k];
			if (at >= 800u) vu1.ctx_dirty = 1;
			vif.up_addr++;
			if (skip && ++vif.up_cyc == vu1.wl) { vif.up_cyc = 0; vif.up_addr += skip; }
		}
		p -= 4u * n;
	}
#endif
#endif
#if GS_GENERIC
	if (gen_up.on)
	{
		uint32_t k = gen_up.n_words - gen_up.wi;
		if (k > n) k = n;
		memcpy(&gen_raw[gen_up.wi], p, 4u * k);
		gen_up.wi += k;
	}
#endif
	(void)p;
	vif.wpos = (vif.wpos + n) & 3u;
	vif.skip_words -= n;
	if (!vif.skip_words) vif_skip_done();
}

static int feed_qwords(const uint8_t* ee, uint32_t ee_size, uint32_t a, uint32_t qwc)
{
	gs_frame* f = gs.out;
	if ((uint64_t)a + (uint64_t)qwc * 16u > ee_size) { f->dma_bad++; return 0; }
	const uint32_t words = qwc * 4u;
	const uint8_t* p = ee + a; /* (every DMA address is a quadword's) */
	for (uint32_t i = 0; i < words;)
	{
		if (vif.skip_words)
		{
			const uint32_t n = vif.skip_words < words - i ? vif.skip_words : words - i;
			vif_skip_run(p + 4u * i, n);
			i += n;
		}
		else if (vif.direct_qw && !vif.qn && !vif.wpos && words - i >= 4u)
		{
			uint32_t n = (words - i) / 4u;
			if (n > vif.direct_qw) n = vif.direct_qw;
			for (uint32_t k = 0; k < n; k++) gif_qword((const uint32_t*)(const void*)(p + 4u * i + 16u * k));
			f->vif_direct_qw += n;
			vif.direct_qw -= n;
			i += 4u * n;
		}
		else
		{
			uint32_t w;
			memcpy(&w, p + 4u * i++, 4);
			vif_word(w);
		}
	}
	f->dma_qw += qwc;
	return 1;
}
#else
static int feed_qwords(const uint8_t* ee, uint32_t ee_size, uint32_t a, uint32_t qwc)
{
	gs_frame* f = gs.out;
	if ((uint64_t)a + (uint64_t)qwc * 16u > ee_size) { f->dma_bad++; return 0; }
	const uint32_t words = qwc * 4u;
	for (uint32_t i = 0; i < words;)
	{
		/* Payload was checked as one span.  With an empty, aligned
		 * DIRECT buffer, these are exactly the next four VIF words.
		 * Retain the original rolling hash and GIF callback ordering. */
		if (vif.direct_qw && !vif.skip_words && !vif.qn && !vif.wpos && words-i>=4u)
		{
			memcpy(vif.qbuf, ee+a+i*4u, sizeof(vif.qbuf));
			for (unsigned j=0; j<4; ++j)
				b84_seg_hash = b84_fnv_word(b84_seg_hash, vif.qbuf[j]);
			gif_qword(vif.qbuf);
			++f->vif_direct_qw;
			--vif.direct_qw;
			i += 4;
			continue;
		}
		uint32_t w;
		memcpy(&w, ee+a+i*4u, sizeof(w));
		b84_seg_hash = b84_fnv_word(b84_seg_hash, w);
		vif_word(w);
		++i;
	}
	b84_seg_bytes += (uint64_t)qwc * 16u;
	f->dma_qw += qwc;
	return 1;
}
#endif

static gs_frame frames[2];
gs_frame* gs_last_frame(void) { return frame_count ? &frames[(frame_count - 1) & 1] : NULL; }
uint32_t gs_frames_submitted(void) { return frame_count; }
#if defined(JAK_SPRITE) && JAK_SPRITE
void gs_screen_offset(float* x, float* y)
{
	*x = (float)(gs.xyoffset & 0xFFFF) / 16.0f;
	*y = (float)((gs.xyoffset >> 32) & 0xFFFF) / 16.0f;
}
#endif

#if defined(JAK_MERC) && JAK_MERC
gs_merc_req gs_merc_reqs[GS_MAX_MERC_REQ];
uint32_t gs_merc_req_count, gs_merc_req_dropped;
/* The chain the game last sent and how many it has sent: the merc report
 * pairs these with frames that have or lack Jak's request. */
uint32_t gs_last_chain, gs_chain_sends, gs_pcport_other;
#endif

#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
/* The texture uploads of the game's draw hook (texture.gc upload-vram-pages
 * under PC_PORT): a cnt packet, VIF pc-port then 3, whose quadword holds
 * the texture page and the mode. Kept in chain order and applied after the
 * chain, as the GS VRAM would stand when the last bucket draws: an upload
 * that a later one in the same frame overwrites completely is skipped, and
 * one whose pages still hold what it put there last frame is not copied
 * again. */
#define GS_MAX_TEX_UPLOADS 64
typedef struct { uint32_t page, id, data, lo, hi; int32_t mode; } gs_tex_upload;
static gs_tex_upload gs_tex_up[GS_MAX_TEX_UPLOADS];
static uint32_t gs_tex_up_n;
uint32_t gs_tex_uploads_seen, gs_tex_uploads_copied, gs_tex_uploads_kept, gs_tex_uploads_covered,
    gs_tex_uploads_dropped, gs_tex_uploads_bad;
typedef struct { uint32_t page, id, data, lo, hi, stamp; int32_t mode; } gs_tex_resident;
#define GS_TEX_RESIDENT 32
static gs_tex_resident gs_tex_res[GS_TEX_RESIDENT];
static uint32_t gs_tex_res_next;

/* The VRAM bytes gs_texture_page_upload writes for (page, mode). */
static int tex_upload_range(const uint8_t* ee, uint32_t ee_size, uint32_t page, int32_t mode,
                            uint32_t* lo, uint32_t* hi, uint32_t* data)
{
	if (page < 4 || page + 64 > ee_size) return 0;
	const uint32_t seg = page + 24u;
	uint32_t total;
	if (mode == -2) total = ee_word(ee, ee_size, seg + 4) + ee_word(ee, ee_size, seg + 16);
	else if (mode == -1) total = ee_word(ee, ee_size, page + 20);
	else if (mode >= 0 && mode <= 2) total = ee_word(ee, ee_size, seg + 12u * (uint32_t)mode + 4);
	else return 0;
	const uint32_t start = mode > 0 ? (uint32_t)mode : 0u;
	const uint32_t dest_words = ee_word(ee, ee_size, seg + 12u * start + 8);
	const uint32_t rows = ((total / 64u + 63u) / 64u) * 32u;
	*lo = (dest_words >> 6) * 256u;
	*hi = *lo + rows * 512u;
	*data = ee_word(ee, ee_size, seg + 12u * start);
	return *hi > *lo;
}

static gs_tex_upload gs_tex_last[GS_MAX_TEX_UPLOADS];
static uint32_t gs_tex_last_n, gs_tex_last_stamp;

static uint32_t tex_uploads_stamp(void)
{
	uint32_t st = 0;
	for (uint32_t i = 0; i < gs_tex_up_n; i++)
	{
		const uint32_t x = gs_vram_range_stamp(gs_tex_up[i].lo, gs_tex_up[i].hi - gs_tex_up[i].lo);
		if (x > st) st = x;
	}
	return st;
}

#if defined(JAK_OCEAN) && JAK_OCEAN && !GS_LAZY_UPLOAD
/* Can the ocean texture batches use the VRAM as the last frame's uploads
 * left it? Only when no upload at or after a batch's place in the chain
 * writes where that batch reads its texture (or its CLUT). */
static int otex_final_vram_ok(void)
{
	for (uint32_t bi = 0; bi < gs_otex_batch_n; bi++)
	{
		const gs_otex_batch* b = &gs_otex_batches[bi];
		for (uint32_t i = 0; i < b->count; i++)
		{
			const gs_otex_state* st = &gs_otex_states[gs_otex_tris[b->first + i].state];
			if (!((st->prim >> 4) & 1u)) continue;
			const uint32_t tbp = (uint32_t)(st->tex0 & 0x3FFF), tbw = (uint32_t)((st->tex0 >> 14) & 0x3F);
			const uint32_t th = 1u << ((st->tex0 >> 30) & 0xF), psm = (uint32_t)((st->tex0 >> 20) & 0x3F);
			const uint32_t cbp = (uint32_t)((st->tex0 >> 37) & 0x3FFF);
			const uint32_t lo = tbp * 256u, hi = lo + (tbw ? tbw : 1u) * 64u * th * 4u;
			for (uint32_t k = b->after; k < gs_tex_up_n; k++)
			{
				if (gs_tex_up[k].lo < hi && gs_tex_up[k].hi > lo) return 0;
				if ((psm == 0x13 || psm == 0x14) && gs_tex_up[k].lo < cbp * 256u + 1024u &&
				    gs_tex_up[k].hi > cbp * 256u)
					return 0;
			}
		}
	}
	return 1;
}
#endif

#if GS_EYE_OPS
#if !GS_LAZY_UPLOAD
/* Can the eye sprites read the VRAM as the last frame's uploads left it?
 * Only when no upload at or after a sprite's place in the chain writes
 * where it reads its texture or its CLUT. */
static int eye_ops_final_vram_ok(void)
{
    for(uint32_t i=0;i<eye_op_n;++i){
        const uint64_t t=eye_ops[i].s.tex0;
        const uint32_t tbp=(uint32_t)(t&0x3FFF),tbw=(uint32_t)((t>>14)&0x3F);
        const uint32_t th=1u<<((t>>30)&0xF),psm=(uint32_t)((t>>20)&0x3F),cbp=(uint32_t)((t>>37)&0x3FFF);
        const uint32_t lo=tbp*256u,hi=lo+(tbw?tbw:1u)*64u*th*4u;
        for(uint32_t k=eye_ops[i].after;k<gs_tex_up_n;++k){
            if(gs_tex_up[k].lo<hi&&gs_tex_up[k].hi>lo)return 0;
            if((psm==0x13||psm==0x14)&&gs_tex_up[k].lo<cbp*256u+1024u&&gs_tex_up[k].hi>cbp*256u)return 0;
        }
    }
    return 1;
}
#endif
/* Does an eye sprite sit between upload i and upload j (i < j)? */
static int eye_ops_between(uint32_t i, uint32_t j)
{
	for (uint32_t k = 0; k < eye_op_n; k++)
		if (eye_ops[k].after > i && eye_ops[k].after <= j) return 1;
	return 0;
}
#endif

#if GS_LAZY_UPLOAD
static void note_page_textures(const uint8_t* ee, uint32_t ee_size, uint32_t page);
/* Upload u takes its place: its 8 KiB pages hold it from here, copied when
 * something needs them. Each 32 rows of its 128-wide data are two pages.
 * Returns 0 when it has to be copied at once (it does not start on a page
 * or runs past the EE memory). */
static int tex_upload_place(const gs_tex_upload* u, gs_tex_resident* r)
{
	const uint32_t rows = (u->hi - u->lo) / 512u;
	if ((u->lo & 8191u) || u->hi > GS_VRAM_BYTES || !u->data || (uint64_t)u->data + rows * 512u > vram_ee_size) return 0;
	if (!r->stamp)
	{
		r->stamp = ++gs_vram_gen;
		gs_vram_gen++; /* the stamp is this content's alone */
	}
	int changed = 0;
	for (uint32_t p = u->lo / 8192u, k = 0; p < u->hi / 8192u; p++, k++)
	{
		vram_pend* q = &vram_pending[p];
		if (vram_page_stamp[p] == r->stamp)
		{
			q->seen = vram_submit; /* in place, or still waiting */
			continue;
		}
		if (!q->src) vram_pending_n++;
		q->src = u->data + (k >> 1) * 32u * 512u + (k & 1u) * 256u;
		q->page = u->page; q->id = u->id; q->data = u->data; q->seen = vram_submit;
		vram_page_stamp[p] = r->stamp;
		vram_page_written[p] = 1;
		changed = 1;
	}
	if (changed)
	{
		gs_vram_gen++;
		note_page_textures(vram_ee, vram_ee_size, u->page);
		gs_tex_uploads_copied++;
	}
	else gs_tex_uploads_kept++;
	return 1;
}
#endif

static void tex_uploads_apply(const uint8_t* ee, uint32_t ee_size)
{
#if GS_LAZY_UPLOAD
	vram_ee = ee; vram_ee_size = ee_size;
	vram_submit++;
#else
	/* The same uploads as last frame, and nothing has written their VRAM
	 * since: it already holds what they would put there. */
	if (gs_tex_up_n && gs_tex_up_n == gs_tex_last_n &&
#if defined(JAK_SKY) && JAK_SKY
	    !gs_sky_op_n && /* the sky blends need the VRAM as it stands between uploads */
#endif
#if defined(JAK_OCEAN) && JAK_OCEAN
	    otex_final_vram_ok() &&
#endif
#if GS_EYE_OPS
	    eye_ops_final_vram_ok() &&
#endif
	    !memcmp(gs_tex_up, gs_tex_last, gs_tex_up_n * sizeof(gs_tex_upload)) &&
	    tex_uploads_stamp() == gs_tex_last_stamp)
	{
		gs_tex_uploads_kept += gs_tex_up_n;
		gs_tex_up_n = 0;
#if GS_RASTER
		vram_ops_run_upto(0xFFFFFFFFu);
#elif GS_EYE_OPS
		eye_op_run_upto(0xFFFFFFFFu);
#endif
		return;
	}
#endif
	for (uint32_t i = 0; i < gs_tex_up_n; i++)
	{
		const gs_tex_upload* u = &gs_tex_up[i];
#if GS_RASTER
		vram_ops_run_upto(i);
#elif GS_EYE_OPS
		eye_op_run_upto(i);
#endif
		int covered = 0;
		for (uint32_t j = i + 1; j < gs_tex_up_n && !covered; j++)
			covered = gs_tex_up[j].lo <= u->lo && gs_tex_up[j].hi >= u->hi
#if GS_RASTER
			          && !vram_ops_between(i, j)
#endif
#if GS_EYE_OPS
			          && !eye_ops_between(i, j)
#endif
			          ;
		if (covered) { gs_tex_uploads_covered++; continue; }
		gs_tex_resident* r = NULL;
		for (uint32_t k = 0; k < GS_TEX_RESIDENT; k++)
			if (gs_tex_res[k].page == u->page && gs_tex_res[k].mode == u->mode && gs_tex_res[k].id == u->id &&
			    gs_tex_res[k].data == u->data && gs_tex_res[k].lo == u->lo && gs_tex_res[k].hi == u->hi)
				r = &gs_tex_res[k];
#if GS_LAZY_UPLOAD
		if (!r)
		{
			r = &gs_tex_res[gs_tex_res_next];
			gs_tex_res_next = (gs_tex_res_next + 1u) % GS_TEX_RESIDENT;
			r->page = u->page; r->mode = u->mode; r->id = u->id; r->data = u->data; r->lo = u->lo; r->hi = u->hi;
			r->stamp = 0;
		}
		if (tex_upload_place(u, r)) continue;
#endif
		if (r && r->stamp && gs_vram_range_stamp(u->lo, u->hi - u->lo) == r->stamp)
		{
			gs_tex_uploads_kept++;
			continue;
		}
		gs_texture_page_upload(ee, ee_size, u->page, u->mode);
		gs_tex_uploads_copied++;
		if (!r)
		{
			r = &gs_tex_res[gs_tex_res_next];
			gs_tex_res_next = (gs_tex_res_next + 1u) % GS_TEX_RESIDENT;
		}
		r->page = u->page; r->mode = u->mode; r->id = u->id; r->data = u->data; r->lo = u->lo; r->hi = u->hi;
		r->stamp = gs_vram_range_stamp(u->lo, u->hi - u->lo);
	}
#if GS_RASTER
	vram_ops_run_upto(gs_tex_up_n);
#elif GS_EYE_OPS
	eye_op_run_upto(gs_tex_up_n);
#endif
#if GS_LAZY_UPLOAD
	/* pages this frame did not upload again keep what they hold on the
	 * PS2: copied now, while their texture page still stands */
	for (uint32_t p = 0; vram_pending_n && p < GS_VRAM_BYTES / 8192u; p++)
		if (vram_pending[p].src && vram_pending[p].seen != vram_submit) vram_page_fill(p);
#endif
	memcpy(gs_tex_last, gs_tex_up, gs_tex_up_n * sizeof(gs_tex_upload));
	gs_tex_last_n = gs_tex_up_n;
	gs_tex_last_stamp = tex_uploads_stamp();
	gs_tex_up_n = 0;
}
#endif

#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
uint32_t gs_frame_tex_uploads(gs_tex_up_rec* out, uint32_t max)
{
	uint32_t n = gs_tex_last_n < max ? gs_tex_last_n : max;
	for (uint32_t i = 0; i < n; i++)
	{
		out[i].page = gs_tex_last[i].page; out[i].lo = gs_tex_last[i].lo; out[i].hi = gs_tex_last[i].hi;
		out[i].mode = gs_tex_last[i].mode;
	}
	return n;
}
#endif

void gs_frame_submit(const uint8_t* ee, uint32_t ee_size, uint32_t chain, gs_frame* out)
{
#if defined(JAK_MERC) && JAK_MERC
	gs_merc_req_count = 0;
#endif
#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
	gs_tex_up_n = 0;
#endif
#if GS_GENERIC
	gen_reset();
#endif
#if defined(JAK_SPRITE) && JAK_SPRITE
	gs_sprite_count = gs_sprite_chunk_count = gs_sprite_ctx_count = 0;
	gs_sprite_dropped = gs_sprite_bad_header = gs_sprite_masked_unpacks = 0;
	vu1.ctx_dirty = 1; /* each frame starts its own matrix snapshot */
#endif
#if defined(JAK_SPRITE_DISTORT) && JAK_SPRITE_DISTORT
	gs_distort_count = gs_distort_dropped = gs_distort_bad = 0;
#endif
#if GS_BUCKET_TAGS
	gs_bucket = -1;
#endif
#if defined(JAK_SHADOW) && JAK_SHADOW
	gs_shadow_mscals = 0;
#endif
#if defined(JAK_SKY) && JAK_SKY
	gs_submits++;
	gs_sky_tri_count = gs_sky_tri_dropped = 0;
	gs_sky_op_n = gs_sky_op_done = 0;
	gs_sky_ops_seen = gs_sky_ops_run = gs_sky_ops_dropped = gs_sky_ops_unsupported = gs_sky_pixels = 0;
#endif
#if GS_RASTER
	gs_vop_seq = 0;
#endif
#if defined(JAK_OCEAN) && JAK_OCEAN
	gs_ocean_tri_count = gs_ocean_state_count = gs_ocean_dropped = gs_ocean_mscals = 0;
	gs_ocean_tex_batches = gs_ocean_tex_tris = gs_ocean_tex_pixels = gs_ocean_tex_unsupported = 0;
	gs_ocean_tex_dropped = 0;
	gs_otex_tri_n = gs_otex_state_n = gs_otex_batch_n = gs_otex_batch_done = 0;
	gs_otex_open = -1;
#endif
	uint32_t keep_w = out->frame_w, keep_h = out->frame_h;
	memset(out, 0, (size_t)((uint8_t*)&out->verts_buf - (uint8_t*)out));
	out->frame_w = keep_w; out->frame_h = keep_h;
	gs.out = out;
	gs.nq = 0;
	if (gs.xyoffset == 0)
	{
		/* The PC-port game skips put-draw-env (display.gc returns early
		 * under PC_PORT), so the draw environment never reaches the GS.
		 * Use the one set-draw-env builds: window centre at (2048, 2048)
		 * on a 512x224 field -> offset (1792, 1936). */
		gs.xyoffset = ((uint64_t)(1936u * 16u) << 32) | (1792u * 16u);
		gs.prmodecont = 1;
	}
	if (!out->frame_w) { out->frame_w = 512; out->frame_h = 224; }
	memset(&vif, 0, sizeof(vif));
	memset(&gif, 0, sizeof(gif));
#if defined(JAK_TIME_OF_DAY) && JAK_TIME_OF_DAY
	/* On the PS2 put-draw-env points the GS at this frame's framebuffer
	 * before the chain is sent; the PC-port game leaves that out. FRAME then
	 * still held the last frame's, the other one of the two that take turns, and what the
	 * chain draws before it first sets FRAME itself, which is the sky (bucket
	 * 3), counted as drawn off the screen: run 7 had no sky anywhere but at
	 * Geyser Rock, which has its own. */
	if (gs_display_fbp != 0xFFFFFFFFu)
		gs.frame = (gs.frame & ~0x1FFull) | gs_display_fbp;
#endif
	uint32_t stack[2] = {0, 0};
	int sp = 0;
	uint32_t tag = chain & 0x7FFFFFF0u;
	for (int guard = 0; guard < 400000 && tag; guard++)
	{
		if (tag + 16 > ee_size) { out->dma_bad++; break; }
		uint32_t w0 = ee_word(ee, ee_size, tag), w1 = ee_word(ee, ee_size, tag + 4);
		uint32_t qwc = w0 & 0xFFFF, id = (w0 >> 28) & 7u, addr = w1 & 0x7FFFFFF0u;
		out->dma_tags++;
#if GS_BUCKET_TAGS
		if (gs_bucket_group && tag >= gs_bucket_group && tag < gs_bucket_group + 16u * GS_BUCKETS &&
		    !((tag - gs_bucket_group) & 15u))
		{
#if GS_BUCKET_TIMES
			gs_bucket_lap();
#endif
			gs_bucket = (int)((tag - gs_bucket_group) / 16u);
		}
#endif
		/* the tag's upper 64 bits go to the VIF as two command words */
		vif.wpos = 2;
		vif_word(ee_word(ee, ee_size, tag + 8));
		vif_word(ee_word(ee, ee_size, tag + 12));
		uint32_t next = 0;
		switch (id)
		{
		case 0: feed_qwords(ee, ee_size, addr, qwc); next = 0; break;          /* refe */
		case 1: /* cnt */
#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
			if (((ee_word(ee, ee_size, tag + 8) >> 24) & 0x7Fu) == 8u && ee_word(ee, ee_size, tag + 12) == 3u &&
			    qwc == 1u)
			{
				gs_tex_uploads_seen++;
				const uint32_t page = ee_word(ee, ee_size, tag + 16);
				const int32_t mode = (int32_t)ee_word(ee, ee_size, tag + 24);
				uint32_t lo, hi, data;
				if (mode != -3 && !tex_upload_range(ee, ee_size, page, mode, &lo, &hi, &data)) gs_tex_uploads_bad++;
				else if (mode != -3)
				{
					if (gs_tex_up_n < GS_MAX_TEX_UPLOADS)
					{
						gs_tex_upload* u = &gs_tex_up[gs_tex_up_n++];
						u->page = page; u->mode = mode; u->id = ee_word(ee, ee_size, page + 8);
						u->data = data; u->lo = lo; u->hi = hi;
					}
					else gs_tex_uploads_dropped++;
				}
				next = tag + 32;
				break;
			}
#endif
#if (defined(JAK_MERC) && JAK_MERC) || (defined(JAK_TIME_OF_DAY) && JAK_TIME_OF_DAY) || \
    (defined(JAK_SPRITE) && JAK_SPRITE) || (defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD)
			/* pc-merc-draw-request (bones.gc): VIF1 cmd pc-port. Its payload
			 * is for the port's merc renderer, not VIF commands. The draw
			 * tail's render enables (any of its steps) let draw-bones send
			 * these; without the merc renderer they are skipped, never fed
			 * to the GS as if they were GIF data. */
			if (((ee_word(ee, ee_size, tag + 12) >> 24) & 0x7Fu) == 8u && qwc)
			{
#if !(defined(JAK_MERC) && JAK_MERC)
				next = tag + 16 + qwc * 16;
				break;
#else
				/* pc-merc-draw-request writes at least 26 quadwords (name 8,
				 * lights 7, water 1, matrix slots 8, flags 2). Shorter
				 * pc-port packets are other renderers' data (tie envmap
				 * colour, an inactive level's vis-bits, the distorter's
				 * aspect): skipped, not merc requests. */
				if (qwc < 26u) { gs_pcport_other++; next = tag + 16 + qwc * 16; break; }
				if (gs_merc_req_count < GS_MAX_MERC_REQ)
				{
					gs_merc_reqs[gs_merc_req_count].data = tag + 16;
					gs_merc_reqs[gs_merc_req_count].qwc = qwc;
#if GS_BUCKET_TAGS
					gs_merc_reqs[gs_merc_req_count].bucket = gs_bucket < 0 ? 255u : (uint32_t)gs_bucket;
#else
					gs_merc_reqs[gs_merc_req_count].bucket = 255u;
#endif
					gs_merc_req_count++;
				}
				else gs_merc_req_dropped++;
				next = tag + 16 + qwc * 16;
				break;
#endif
			}
#endif
			feed_qwords(ee, ee_size, tag + 16, qwc); next = tag + 16 + qwc * 16; break;
		case 2: feed_qwords(ee, ee_size, tag + 16, qwc); next = addr; break;  /* next */
		case 3: case 4: feed_qwords(ee, ee_size, addr, qwc); next = tag + 16; break; /* ref/refs */
		case 5: /* call */
			feed_qwords(ee, ee_size, tag + 16, qwc);
			if (sp < 2) stack[sp++] = tag + 16 + qwc * 16; else out->dma_bad++;
			next = addr;
			break;
		case 6: /* ret */
			feed_qwords(ee, ee_size, tag + 16, qwc);
			next = sp ? stack[--sp] : 0;
			break;
		default: feed_qwords(ee, ee_size, tag + 16, qwc); next = 0; break; /* end */
		}
		tag = next;
	}
#if GS_GENERIC
	gen_drop_pending();
#endif
#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
	tex_uploads_apply(ee, ee_size);
#endif
#if GS_RASTER
	vram_ops_run_upto(0xFFFFFFFFu);
#endif
}

/* A bare GIF packet (tag + data, ending at the EOP tag), as the kernel's
 * put-draw-env sends the frame's draw environment: FRAME, ZBUF,
 * XYOFFSET, SCISSOR, TEST... The registers persist into later frames. */
void gs_gif_run(const uint8_t* ee, uint32_t ee_size, uint32_t addr)
{
	static gs_frame scratch; /* environment packets draw nothing */
	gs_frame* keep = gs.out;
	if (!keep)
		gs.out = &scratch;
	memset(&gif, 0, sizeof(gif));
	uint32_t a = addr & ~15u;
	for (int q = 0; q < 4096 && a + 16 <= ee_size; q++, a += 16)
	{
		uint32_t w[4];
		memcpy(w, ee + a, 16);
		int was_tag = !gif.active;
		uint32_t eop = was_tag ? ((w[0] >> 15) & 1u) : 0u;
		gif_qword(w);
		if (was_tag && eop && !gif.active)
			break;
		if (!gif.active && gif.eop)
			break;
	}
	if (keep)
		gs.out = keep;
}

/* ------------------------------------------------------------------ */
/* Textures                                                             */

/* Textures the uploaded pages describe, by VRAM block: what a later
 * __pc-texture-relocate (fonts) needs to find the original again. */
typedef struct { uint16_t dest, clutdest; uint8_t width, psm, clutpsm, used; uint16_t w, h; } tex_rec;
#define TEX_RECS 4096
static tex_rec tex_recs[TEX_RECS];
static int tex_rec_n;
#if GS_FAST_CHAIN
/* The records by VRAM block, newest first (index + 1, 0 ends a list): a
 * level's pages note over a thousand textures, every time one is uploaded. */
#define TEX_REC_HASH(d) (((d) ^ ((d) >> 8)) & 255u)
static uint16_t tex_rec_head[256], tex_rec_next[TEX_RECS];
#endif
/* The game copies its font's textures into the spare bits of the depth
 * buffer, which nothing else writes, and then gives the page they came from
 * back to its texture pool (setup-font-texture!): the levels' pages land
 * there next. So the texels are kept here from the moment of the copy: 4-bit
 * ones, two a byte, and the 16 colours. Without that (idx NULL: it was not a
 * 4-bit texture, or no memory) the source is read each time, as before. */
typedef struct {
	uint32_t dst, fmt, src;
	uint8_t* idx;
	uint32_t w, h, pal[16], gen;
} reloc_rec;
static reloc_rec relocs[16];
static int reloc_n;

static const tex_rec* tex_rec_find(uint32_t dest)
{
#if GS_FAST_CHAIN
	for (uint32_t i = tex_rec_head[TEX_REC_HASH(dest)]; i; i = tex_rec_next[i - 1u])
		if (tex_recs[i - 1u].dest == dest)
			return &tex_recs[i - 1u];
	return NULL;
#endif
	for (int i = tex_rec_n - 1; i >= 0; i--)
		if (tex_recs[i].dest == dest)
			return &tex_recs[i];
	return NULL;
}

void gs_note_texture(uint32_t dest, uint32_t width, uint32_t psm, uint32_t clutpsm,
                     uint32_t clutdest, uint32_t w, uint32_t h)
{
	/* Build 83: replace the record with the same dest+psm IN PLACE. B79-B82
	 * cut the list there (tex_rec_n = i), which dropped every record noted
	 * after it: the level's pages share VRAM blocks, so each later page
	 * upload wiped the ones before -- including the font page's, and the
	 * font relocate found "known=0" (text stayed a bar). */
	tex_rec* r = NULL;
#if GS_FAST_CHAIN
	for (uint32_t i = tex_rec_head[TEX_REC_HASH(dest)]; i && !r; i = tex_rec_next[i - 1u])
		if (tex_recs[i - 1u].dest == dest && tex_recs[i - 1u].psm == psm) r = &tex_recs[i - 1u];
#else
	for (int i = 0; i < tex_rec_n; i++)
		if (tex_recs[i].dest == dest && tex_recs[i].psm == psm) { r = &tex_recs[i]; break; }
#endif
	if (!r)
	{
		if (tex_rec_n >= TEX_RECS)
			return;
		r = &tex_recs[tex_rec_n++];
#if GS_FAST_CHAIN
		tex_rec_next[tex_rec_n - 1] = tex_rec_head[TEX_REC_HASH(dest)];
		tex_rec_head[TEX_REC_HASH(dest)] = (uint16_t)tex_rec_n;
#endif
	}
	r->dest = (uint16_t)dest; r->width = (uint8_t)width; r->psm = (uint8_t)psm;
	r->clutpsm = (uint8_t)clutpsm; r->clutdest = (uint16_t)clutdest;
	r->w = (uint16_t)w; r->h = (uint16_t)h; r->used = 1;
}

static reloc_rec* reloc_find(uint32_t dst, uint32_t fmt)
{
	for (int i = 0; i < reloc_n; i++)
		if (relocs[i].dst == dst && relocs[i].fmt == fmt) return &relocs[i];
	return NULL;
}
static int eye_decode(uint64_t tex0,uint32_t* dst,uint32_t* w_out,uint32_t* h_out,int raw_alpha);

void gs_texture_relocate(uint32_t dst, uint32_t src, uint32_t fmt)
{
	reloc_rec* r = reloc_find(dst, fmt);
	if (!r)
	{
		if (reloc_n >= 16) return;
		r = &relocs[reloc_n++];
		memset(r, 0, sizeof *r);
	}
	gs_vram_gen++;
	r->dst = dst; r->fmt = fmt; r->src = src;
	free(r->idx);
	r->idx = NULL;
	r->gen++;
	const tex_rec* t = tex_rec_find(src);
	if (!t || t->psm != 0x14 || !t->w || !t->h || t->w > 1024u || t->h > 1024u) return;
	uint32_t lw = 0, lh = 0, w = 0, h = 0;
	while ((1u << lw) < t->w) lw++;
	while ((1u << lh) < t->h) lh++;
	const uint32_t n = 1u << (lw + lh);
	uint32_t* px = malloc(4u * n);
	uint8_t* idx = n >= 2u ? calloc(1, n / 2u) : NULL;
	uint32_t colours = 0;
	int ok = px && idx && eye_decode((uint64_t)t->dest | ((uint64_t)t->width << 14) | (0x14ull << 20) | ((uint64_t)lw << 26) |
	                                 ((uint64_t)lh << 30) | ((uint64_t)t->clutdest << 37) |
	                                 ((uint64_t)(t->clutpsm & 0xF) << 51), px, &w, &h, 1);
	for (uint32_t i = 0; ok && i < n; i++)
	{
		uint32_t c = 0;
		while (c < colours && r->pal[c] != px[i]) c++;
		if (c == 16u) ok = 0;
		else
		{
			if (c == colours) r->pal[colours++] = px[i];
			idx[i >> 1] |= (uint8_t)(c << ((i & 1u) * 4u));
		}
	}
	free(px);
	if (!ok) { free(idx); return; }
	r->idx = idx; r->w = w; r->h = h;
}

/* texture-page: length +12, data[] (texture pointers) at +124; texture:
 * w +0 h +2 psm +6 clutpsm +8 dest[0] +10 clutdest +24 width[0] +26 */
static void note_page_textures(const uint8_t* ee, uint32_t ee_size, uint32_t page)
{
	uint32_t n = ee_word(ee, ee_size, page + 12);
	if (n > 4096) return;
	for (uint32_t i = 0; i < n; i++)
	{
		uint32_t t = ee_word(ee, ee_size, page + 124 + i * 4);
		if (t < 0x1000 || t + 32 > ee_size || (t & 3u) != 0)
			continue; /* #f entries */
		uint16_t w16, h16, cp, dst, cd;
		memcpy(&w16, ee + t, 2); memcpy(&h16, ee + t + 2, 2);
		memcpy(&cp, ee + t + 8, 2); memcpy(&dst, ee + t + 10, 2); memcpy(&cd, ee + t + 24, 2);
		gs_note_texture(dst, ee[t + 26], ee[t + 6], cp, cd, w16, h16);
	}
}

uint32_t gs_texture_page_upload(const uint8_t* ee, uint32_t ee_size, uint32_t page, int mode)
{
	/* texture-page fields (offsets from the object pointer, GOAL layout):
	 * size +20, segment[3] at +24 (block-data +0, size +4, dest +8) */
	uint8_t* m = gs_vram();
	if (!m || page < 4 || page + 64 > ee_size)
		return 0;
	uint32_t seg = page + 24u;
	uint32_t total;
	if (mode == -3) total = 0;
	else if (mode == -2) total = ee_word(ee, ee_size, seg + 4) + ee_word(ee, ee_size, seg + 16);
	else if (mode == -1) total = ee_word(ee, ee_size, page + 20);
	else if (mode >= 0 && mode <= 2) total = ee_word(ee, ee_size, seg + 12u * (uint32_t)mode + 4);
	else return 0;
	uint32_t start = mode > 0 ? (uint32_t)mode : 0u;
	uint32_t dest_words = ee_word(ee, ee_size, seg + 12u * start + 8);
	uint32_t data = ee_word(ee, ee_size, seg + 12u * start);
	uint32_t rows = ((total / 64u + 63u) / 64u) * 32u;
	uint32_t base = (dest_words >> 6) * 256u;
	uint32_t n = 0;
	vram_need(base, rows * 512u);
	gs_vram_gen++;
	note_page_textures(ee, ee_size, page);
#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
	/* The same bytes as the texel loop below, an 8x8 block at a time: a
	 * PSMCT32 block is 256 contiguous bytes in one 8 KiB page, and in it
	 * each even/odd texel pair of a row is two adjacent words, so a row is
	 * four 8-byte copies at fixed offsets (gs_col32). With the upload now
	 * every frame (JAK_TEX_UPLOAD), the texel loop was most of the frame
	 * time it added on the PC run. A block that would read past the EE
	 * memory or write past the VRAM goes texel by texel, as before. */
	for (uint32_t by = 0; by < rows; by += 8u)
		for (uint32_t bx = 0; bx < 128u; bx += 8u)
		{
			const uint32_t a0 = base + gs_addr32(bx, by, 128u);
			const uint32_t s_last = data + ((by + 7u) * 128u + bx + 7u) * 4u;
			if (by + 8u <= rows && s_last >= data && s_last + 4u <= ee_size && a0 + 256u <= GS_VRAM_BYTES)
			{
				vram_put_block32(m + a0, ee + data + (by * 128u + bx) * 4u, 512u);
				vram_mark(a0);
				n += 256u;
				continue;
			}
			for (uint32_t y = by; y < by + 8u && y < rows; y++)
				for (uint32_t x = bx; x < bx + 8u; x++)
				{
					uint32_t src = data + (y * 128u + x) * 4u;
					uint32_t a = base + gs_addr32(x, y, 128u);
					if (src + 4 > ee_size || a + 4 > GS_VRAM_BYTES)
						continue;
					memcpy(m + a, ee + src, 4);
					vram_mark(a);
					n += 4;
				}
		}
#else
	for (uint32_t y = 0; y < rows; y++)
		for (uint32_t x = 0; x < 128u; x++)
		{
			uint32_t src = data + (y * 128u + x) * 4u;
			uint32_t a = base + gs_addr32(x, y, 128u);
			if (src + 4 > ee_size || a + 4 > GS_VRAM_BYTES)
				continue;
			memcpy(m + a, ee + src, 4);
			vram_mark(a);
			n += 4;
		}
#endif
	return n;
}

static uint32_t c16to32(uint16_t c)
{
	uint32_t r = (c & 0x1Fu) << 3, g = ((c >> 5) & 0x1Fu) << 3, b = ((c >> 10) & 0x1Fu) << 3;
	uint32_t a = (c & 0x8000u) ? 0x80u : 0u;
	return r | (g << 8) | (b << 16) | (a << 24);
}

static uint32_t clut_lookup(uint32_t idx, uint32_t cbp, uint32_t cpsm, uint32_t csa, int is4)
{
	uint8_t* m = gs_vram();
	uint32_t base = cbp * 256u;
	uint32_t cx, cy;
	if (is4)
	{
		/* CSM1 4-bit: 16 entries, an 8x2 block; CSA picks the 16-entry set */
		uint32_t e = idx + (cpsm == 0x00 ? (csa & 15u) * 16u : (csa & 31u) * 16u);
		cx = e % 8u; cy = e / 8u;
		if (cpsm == 0x00) { cx = (e & 7u); cy = (e >> 3) & 1u; cx += 8u * ((e >> 4) & 1u); cy += 2u * (e >> 5); }
	}
	else
	{
		/* CSM1 8-bit: 256 entries as 16x16, 8x2 strips interleaved */
		uint32_t chunk = idx / 16u, off = idx % 16u;
		cx = (chunk & 1u) ? 8u : 0u;
		cy = (chunk >> 1) * 2u;
		if (off >= 8u) { off -= 8u; cy++; }
		cx += off;
	}
	if (cpsm == 0x00)
	{
		uint32_t a = base + gs_addr32(cx, cy, 64u), v;
		if (a + 4 > GS_VRAM_BYTES) return 0;
		memcpy(&v, m + a, 4);
		return v;
	}
	uint32_t a = base + gs_addr16(cx, cy, 64u);
	uint16_t h;
	if (a + 2 > GS_VRAM_BYTES) return 0;
	memcpy(&h, m + a, 2);
	return c16to32(h);
}

/* Not 0 for a relocated texture whose texels are kept above: a number that
 * changes only when the game copies it again. */
uint32_t gs_tex0_kept(uint64_t tex0)
{
	const reloc_rec* l = reloc_find((uint32_t)(tex0 & 0x3FFF), (uint32_t)((tex0 >> 20) & 0x3F));
	return l && l->idx ? l->gen : 0u;
}

int gs_tex0_available(uint64_t tex0)
{
	uint32_t tbp = (uint32_t)(tex0 & 0x3FFF), psm = (uint32_t)((tex0 >> 20) & 0x3F);
	if (psm == 0x24 || psm == 0x2C)
	{
		const reloc_rec* l = reloc_find(tbp, psm);
		return l && (l->idx || tex_rec_find(l->src) != NULL);
	}
	return gs_vram_page_written(tbp * 256u);
}

#if GS_FAST_CHAIN
static inline uint32_t tex_alpha(uint32_t c, int raw)
{
	if (raw) return c;
	const uint32_t a = c >> 24;
	return (c & 0x00FFFFFFu) | ((a >= 0x80u ? 255u : a * 2u) << 24);
}
/* The texel loop below a GS block at a time, with the palette read once:
 * the same texels. 0 when a block lies past the end of the VRAM or the
 * format is another one (the texel loop takes those). */
static int tex_decode_blocks(uint32_t* dst, const uint8_t* m, uint32_t base, uint32_t width, uint32_t tw, uint32_t th,
                             uint32_t psm, uint32_t cbp, uint32_t cpsm, uint32_t csa, int raw)
{
	static uint8_t at8[16][16];
	static uint16_t at4[16][32];
	static uint8_t at16[8][16], at32[8][8];
	if (!at32[0][1])
	{
		for (uint32_t y = 0; y < 16u; y++)
		{
			for (uint32_t x = 0; x < 16u; x++) at8[y][x] = (uint8_t)gs_addr8(x, y, 128u);
			for (uint32_t x = 0; x < 32u; x++) at4[y][x] = (uint16_t)gs_addr4(x, y, 128u);
		}
		for (uint32_t y = 0; y < 8u; y++)
		{
			for (uint32_t x = 0; x < 16u; x++) at16[y][x] = (uint8_t)(gs_addr16(x, y, 64u) / 2u);
			for (uint32_t x = 0; x < 8u; x++) at32[y][x] = (uint8_t)(gs_addr32(x, y, 64u) / 4u);
		}
	}
	uint32_t bw, bh;
	switch (psm)
	{
	case 0x00: case 0x01: bw = 8; bh = 8; break;
	case 0x02: case 0x0A: bw = 16; bh = 8; break;
	case 0x13: bw = 16; bh = 16; if (width < 128u) width = 128u; break;
	case 0x14: bw = 32; bh = 16; if (width < 128u) width = 128u; break;
	default: return 0;
	}
	uint32_t pal[256];
	if (psm == 0x13)
	{
		for (uint32_t i = 0; i < 256u; i++) pal[i] = tex_alpha(clut_lookup(i, cbp, cpsm, csa, 0), raw);
	}
	else if (psm == 0x14)
		for (uint32_t i = 0; i < 16u; i++) pal[i] = tex_alpha(clut_lookup(i, cbp, cpsm, csa, 1), raw);
	for (uint32_t by = 0; by < th; by += bh)
		for (uint32_t bx = 0; bx < tw; bx += bw)
		{
			const uint32_t a0 = base + (bw == 8u ? gs_addr32(bx, by, width) : psm == 0x13 ? gs_addr8(bx, by, width) :
			                            psm == 0x14 ? gs_addr4(bx, by, width) / 2u : gs_addr16(bx, by, width));
			if (a0 + 256u > GS_VRAM_BYTES) return 0;
			const uint8_t* b = m + a0;
			const uint32_t ex = tw - bx < bw ? tw - bx : bw, ey = th - by < bh ? th - by : bh;
			for (uint32_t y = 0; y < ey; y++)
			{
				uint32_t* d = dst + (by + y) * tw + bx;
				if (psm == 0x13)
				{
					const uint8_t* o = at8[y];
					for (uint32_t x = 0; x < ex; x++) d[x] = pal[b[o[x]]];
				}
				else if (psm == 0x14)
				{
					const uint16_t* o = at4[y];
					for (uint32_t x = 0; x < ex; x++) d[x] = pal[(b[o[x] >> 1] >> ((o[x] & 1u) * 4u)) & 0xFu];
				}
				else if (bw == 8u)
				{
					const uint8_t* o = at32[y];
					for (uint32_t x = 0; x < ex; x++)
					{
						uint32_t c;
						memcpy(&c, b + 4u * o[x], 4);
						if (psm == 0x01) c |= 0x80000000u;
						d[x] = tex_alpha(c, raw);
					}
				}
				else
				{
					const uint8_t* o = at16[y];
					for (uint32_t x = 0; x < ex; x++)
					{
						uint16_t h;
						memcpy(&h, b + 2u * o[x], 2);
						d[x] = tex_alpha(c16to32(h), raw);
					}
				}
			}
		}
	return 1;
}
#endif

static int eye_decode(uint64_t tex0,uint32_t* dst,uint32_t* w_out,uint32_t* h_out,int raw_alpha)
{
	uint8_t* m = gs_vram();
	if (!m) return 0;
	uint32_t tbp = (uint32_t)(tex0 & 0x3FFF);
	uint32_t tbw = (uint32_t)((tex0 >> 14) & 0x3F);
	uint32_t psm = (uint32_t)((tex0 >> 20) & 0x3F);
	uint32_t tw = 1u << ((tex0 >> 26) & 0xF), th = 1u << ((tex0 >> 30) & 0xF);
	uint32_t cbp = (uint32_t)((tex0 >> 37) & 0x3FFF);
	uint32_t cpsm = (uint32_t)((tex0 >> 51) & 0xF);
	uint32_t csa = (uint32_t)((tex0 >> 56) & 0x1F);
	if (tw > 1024 || th > 1024) return 0;
	if (psm == 0x24 || psm == 0x2C) /* PSMT4HL/HH: a texture the game relocated (fonts) */
	{
		const reloc_rec* l = reloc_find(tbp, psm);
		if (!l) return 0;
		if (l->idx)
		{
			*w_out = tw; *h_out = th;
			for (uint32_t y = 0; y < th; y++)
				for (uint32_t x = 0; x < tw; x++)
				{
					const uint32_t k = (y % l->h) * l->w + x % l->w;
					uint32_t c = l->pal[(l->idx[k >> 1] >> ((k & 1u) * 4u)) & 0xFu], a8 = c >> 24;
					if (!raw_alpha) a8 = a8 >= 0x80 ? 255u : a8 * 2u;
					dst[y * tw + x] = (c & 0x00FFFFFFu) | (a8 << 24);
				}
			return 1;
		}
		const tex_rec* r = tex_rec_find(l->src);
		if (!r || r->psm == 0x24 || r->psm == 0x2C) return 0;
		uint64_t t2 = (uint64_t)r->dest | ((uint64_t)r->width << 14) | ((uint64_t)r->psm << 20) |
		              (tex0 & (0xFull << 26)) | (tex0 & (0xFull << 30)) | (tex0 & (3ull << 34)) |
		              ((uint64_t)r->clutdest << 37) | ((uint64_t)(r->clutpsm & 0xF) << 51);
		return eye_decode(t2,dst,w_out,h_out,raw_alpha);
	}
	uint32_t width = tbw * 64u;
	if (!width) width = 64;
	uint32_t base = tbp * 256u;
	*w_out = tw; *h_out = th;
	vram_need(base, vram_span(psm, width < tw ? tw : width, th) + 8192u);
	if (psm == 0x13 || psm == 0x14) vram_need(cbp * 256u, 8192u + 8192u);
#if GS_FAST_CHAIN
	if (tex_decode_blocks(dst, m, base, width, tw, th, psm, cbp, cpsm, csa, raw_alpha)) return 1;
#endif
	for (uint32_t y = 0; y < th; y++)
		for (uint32_t x = 0; x < tw; x++)
		{
			uint32_t c = 0;
			if (psm == 0x00 || psm == 0x01)
			{
				uint32_t a = base + gs_addr32(x, y, width);
				if (a + 4 <= GS_VRAM_BYTES) memcpy(&c, m + a, 4);
				if (psm == 0x01) c |= 0x80000000u;
			}
			else if (psm == 0x02 || psm == 0x0A)
			{
				uint16_t h = 0;
				uint32_t a = base + gs_addr16(x, y, width);
				if (a + 2 <= GS_VRAM_BYTES) memcpy(&h, m + a, 2);
				c = c16to32(h);
			}
			else if (psm == 0x13)
			{
				uint32_t a = base + gs_addr8(x, y, width < 128 ? 128 : width);
				c = clut_lookup(a < GS_VRAM_BYTES ? m[a] : 0, cbp, cpsm, csa, 0);
			}
			else if (psm == 0x14)
			{
				uint32_t na = base * 2u + gs_addr4(x, y, width < 128 ? 128 : width);
				uint8_t b = na / 2 < GS_VRAM_BYTES ? m[na / 2] : 0;
				c = clut_lookup((na & 1) ? (b >> 4) : (b & 0xF), cbp, cpsm, csa, 1);
			}
			else
				return 0;
			uint32_t a8 = (c >> 24) & 0xFF;
			if(!raw_alpha)a8 = a8 >= 0x80 ? 255u : a8 * 2u;
			dst[y * tw + x] = (c & 0x00FFFFFFu) | (a8 << 24);
		}
	return 1;
}

#if GS_LAZY_UPLOAD
/* Tells the texels of tex0 (and its CLUT) apart: the same while the VRAM
 * they are read from holds the same. A relocated texture's follow its
 * original. */
uint32_t gs_tex0_stamp(uint64_t tex0)
{
	uint32_t tbp = (uint32_t)(tex0 & 0x3FFF), tbw = (uint32_t)((tex0 >> 14) & 0x3F), psm = (uint32_t)((tex0 >> 20) & 0x3F);
	uint32_t cbp = (uint32_t)((tex0 >> 37) & 0x3FFF), mix = 0;
	const uint32_t tw = 1u << ((tex0 >> 26) & 0xF), th = 1u << ((tex0 >> 30) & 0xF);
	if (psm == 0x24 || psm == 0x2C)
	{
		const reloc_rec* l = reloc_find(tbp, psm);
		if (l && l->idx) return l->gen;
		const tex_rec* r = l ? tex_rec_find(l->src) : NULL;
		if (!r) return gs_vram_gen;
		tbp = r->dest; tbw = r->width; psm = r->psm; cbp = r->clutdest;
		mix = ((uint32_t)r->clutpsm << 24) ^ ((uint32_t)r->psm << 16) ^ ((uint32_t)r->width << 8) ^ ((uint32_t)r->dest << 4) ^ cbp;
	}
	uint32_t width = tbw * 64u;
	if (width < tw) width = tw;
	uint32_t h = gs_vram_range_stamp(tbp * 256u, vram_span(psm, width, th) + 8192u) + mix * 0x9E3779B1u;
	if (psm == 0x13 || psm == 0x14) h = (h ^ gs_vram_range_stamp(cbp * 256u, 8192u)) * 0x01000193u;
	return h;
}
#endif
/* ------------------------------------------------------------------ */
int gs_decode_tex0(uint64_t t,uint32_t* d,uint32_t* w,uint32_t* h){return eye_decode(t,d,w,h,0);}
/* GOAL bridges                                                         */

#ifndef GS_NO_GKLITE
#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
/* Time the game's send-gfx-dma-chain spends in the chain walk (the GS
 * model, the VU1 models the walk calls, VRAM draws), summed until the
 * frame report reads and clears it. */
uint64_t gs_submit_ticks;
#endif
uint32_t bridge_send_gfx_dma_chain(uint32_t bank, uint32_t chain)
{
	(void)bank;
	gs_frame* f = &frames[frame_count & 1];
#ifdef GS_DUMP
	if (frame_count < 2)
		for (uint32_t i = 0; i < 24; i++)
		{
			const uint32_t* q = (const uint32_t*)(gk_ee_base + (chain & ~15u) + i * 16u);
			gk_logf("GSDUMP %lx: %08lx %08lx %08lx %08lx", (unsigned long)((chain & ~15u) + i * 16u),
			        (unsigned long)q[0], (unsigned long)q[1], (unsigned long)q[2], (unsigned long)q[3]);
		}
#endif
#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
	const uint64_t submit_t0 = gs_perf_now();
#endif
#if GS_BUCKET_TIMES
	gs_bucket_from = submit_t0;
#endif
#if defined(JAK_MERC) && JAK_MERC
	gs_last_chain = chain;
	gs_chain_sends++;
#endif
	eye_chain_begin();
	gs_frame_submit(gk_ee_base, GK_EE_SIZE, chain, f);
	eye_chain_end();
#if GS_BUCKET_TIMES
	gs_bucket_lap();
#endif
#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
	gs_submit_ticks += gs_perf_now() - submit_t0;
#endif
	frame_count++;
#if !GS_FAST_CHAIN
	b84_close_batch();
	b84_frame_rollup(); /* Build 84 lane 2: BATCHSTAT receipts (sampled) */
#endif
	if (frame_count <= 3 || (frame_count % 60u) == 0)
		gk_logf("GS frame=%lu tags=%lu qw=%lu bad=%lu direct=%lu mscal=%lu unpack=%lu gif=%lu/%lu/%lu prims=%lu tri=%lu strip=%lu fan=%lu sprite=%lu verts=%lu draws=%lu xfer=%lu drop=%lu fb=%lux%lu",
		        (unsigned long)frame_count, (unsigned long)f->dma_tags, (unsigned long)f->dma_qw,
		        (unsigned long)f->dma_bad, (unsigned long)f->vif_direct_qw, (unsigned long)f->vif_mscal,
		        (unsigned long)f->vif_unpack, (unsigned long)f->gif_packed, (unsigned long)f->gif_reglist,
		        (unsigned long)f->gif_image, (unsigned long)f->prims, (unsigned long)f->prim_kind[3],
		        (unsigned long)f->prim_kind[4], (unsigned long)f->prim_kind[5], (unsigned long)f->prim_kind[6],
		        (unsigned long)f->verts, (unsigned long)f->draws, (unsigned long)f->tex_uploads,
		        (unsigned long)f->dropped, (unsigned long)f->frame_w, (unsigned long)f->frame_h);
	return 0;
}

uint32_t bridge_put_draw_env(uint32_t packet)
{
	gs_gif_run(gk_ee_base, GK_EE_SIZE, packet);
	static uint32_t n;
	if (n++ < 2u)
		gk_logf("GS put-draw-env packet=0x%lx xyoffset=(%lu,%lu) scissor=0x%llx",
		        (unsigned long)packet, (unsigned long)((gs.xyoffset & 0xFFFF) >> 4),
		        (unsigned long)(((gs.xyoffset >> 32) & 0xFFFF) >> 4), (unsigned long long)gs.scissor);
	return 0;
}

uint32_t bridge_pc_texture_relocate(uint32_t dst, uint32_t src, uint32_t fmt)
{
	gs_texture_relocate(dst, src, fmt);
	const reloc_rec* l = reloc_find(dst, fmt);
	gk_logf("GS texture-relocate dst=0x%lx src=0x%lx fmt=0x%lx known=%d recs=%d kept=%lux%lu",
	        (unsigned long)dst, (unsigned long)src, (unsigned long)fmt, tex_rec_find(src) != NULL, tex_rec_n,
	        l && l->idx ? (unsigned long)l->w : 0ul, l && l->idx ? (unsigned long)l->h : 0ul);
	if (!tex_rec_find(src))
	{
		/* Build 83: if this still happens, say what the page notes held */
		int shown = 0;
		for (int i = 0; i < tex_rec_n && shown < 12; i++)
			if (tex_recs[i].psm == 0x14 || tex_recs[i].psm == 0x13)
			{
				gk_logf("GS   rec[%d] dest=0x%x psm=0x%x %ux%u", i, tex_recs[i].dest, tex_recs[i].psm,
				        tex_recs[i].w, tex_recs[i].h);
				shown++;
			}
	}
	return 0;
}

static uint32_t tex_upload_count;
uint32_t bridge_pc_texture_upload_now(uint32_t page, uint32_t mode)
{
	uint32_t n = gs_texture_page_upload(gk_ee_base, GK_EE_SIZE, page, (int)mode);
	if (tex_upload_count++ < 16u)
		gk_logf("GS texture-page upload page=0x%lx mode=%ld bytes=%lu",
		        (unsigned long)page, (long)(int32_t)mode, (unsigned long)n);
	return 0;
}
#endif
