/* gs_ps2.c -- the game's own draw commands, interpreted (Build 79).
 * See gs_ps2.h. Written from the PS2 hardware documentation (DMAC
 * chain tags, VIF1 command set, GIF tag/packing formats, GS register
 * map); no disc data and no upstream renderer code. */
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#if defined(JAK_SKY) && JAK_SKY
#include <math.h>
#endif
#include "gs_ps2.h"
#include "texview_gs.h"

#ifndef GS_NO_GKLITE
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
#if defined(JAK_SKY) && JAK_SKY
	uint64_t tex1;
#endif
} gs_state;

static gs_state gs;

static uint64_t prim_bits(void)
{
	/* PRMODECONT=1: PRIM's attribute bits apply; else PRMODE's */
	return gs.prmodecont ? gs.prim : ((gs.prim & 7u) | (gs.prmode & ~7ull));
}

static void draw_key_check(void)
{
	gs_frame* f = gs.out;
	uint64_t p = prim_bits();
	uint8_t tme = (uint8_t)((p >> 4) & 1u), abe = (uint8_t)((p >> 6) & 1u), fst = (uint8_t)((p >> 8) & 1u);
	uint64_t tex0 = tme ? (gs.tex0 & ~(7ull << 61)) : 0;
	uint64_t alpha = abe ? gs.alpha : 0;
	uint8_t zte = (uint8_t)((gs.test >> 16) & 1u);
	uint16_t clamp = (uint16_t)(gs.clamp & 0xF);
	if (f->draws)
	{
		gs_draw* d = &f->draws_buf[f->draws - 1];
		if (d->tex0 == tex0 && d->alpha == alpha && d->abe == abe && d->tme == tme &&
		    d->zte == zte && d->fst == fst && d->clamp == clamp)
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
#if GS_BUCKET_TAGS
/* Which bucket of the frame's bucket tags the chain walk is in (-1: none
 * yet, or a chain whose bucket tags were not given). */
#define GS_BUCKETS 70u
static uint32_t gs_bucket_group;
static int gs_bucket = -1;
void gs_set_bucket_group(uint32_t addr) { gs_bucket_group = addr & 0x7FFFFFF0u; }
#endif
#if defined(JAK_SHADOW) && JAK_SHADOW
#if !(defined(JAK_SPRITE) && JAK_SPRITE)
#error "JAK_SHADOW needs JAK_SPRITE (its VU1 data memory model)"
#endif
static void (*gs_shadow_hook)(void* vu_mem, uint32_t prog);
uint32_t gs_shadow_mscals, gs_shadow_rgba;
void gs_set_shadow_hook(void (*hook)(void* vu_mem, uint32_t prog)) { gs_shadow_hook = hook; }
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
	uint32_t after;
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
#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
	o->after = gs_tex_up_n;
#else
	o->after = 0;
#endif
}

static int eye_decode(uint64_t,uint32_t*,uint32_t*,uint32_t*,int);
static uint32_t* sky_src;
static uint32_t sky_src_px;

static inline int sky_clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
static uint32_t sky_texel(const uint32_t* src, int tw, int th, int x, int y, unsigned wms, unsigned wmt)
{
	x = wms == 0u ? (x & (tw - 1)) : sky_clampi(x, 0, tw - 1);
	y = wmt == 0u ? (y & (th - 1)) : sky_clampi(y, 0, th - 1);
	return src[y * tw + x];
}
/* Texel at (u, v) in texels: nearest takes the texel the point falls in,
 * linear blends the four around (u - 0.5, v - 0.5), as the GS does. */
static uint32_t sky_sample(const uint32_t* src, int tw, int th, float u, float v, int linear, unsigned wms, unsigned wmt)
{
	if (!linear) return sky_texel(src, tw, th, (int)floorf(u), (int)floorf(v), wms, wmt);
	const float fu = u - 0.5f, fv = v - 0.5f;
	const int x = (int)floorf(fu), y = (int)floorf(fv);
	const int ax = (int)((fu - (float)x) * 256.0f), ay = (int)((fv - (float)y) * 256.0f);
	const uint32_t c00 = sky_texel(src, tw, th, x, y, wms, wmt), c10 = sky_texel(src, tw, th, x + 1, y, wms, wmt);
	const uint32_t c01 = sky_texel(src, tw, th, x, y + 1, wms, wmt), c11 = sky_texel(src, tw, th, x + 1, y + 1, wms, wmt);
	uint32_t out = 0;
	for (unsigned k = 0; k < 32u; k += 8u)
	{
		const int a = (int)((c00 >> k) & 0xFF), b = (int)((c10 >> k) & 0xFF);
		const int c = (int)((c01 >> k) & 0xFF), d = (int)((c11 >> k) & 0xFF);
		const int top = a * (256 - ax) + b * ax, bot = c * (256 - ax) + d * ax;
		const int v8 = (top * (256 - ay) + bot * ay) >> 16;
		out |= (uint32_t)sky_clampi(v8, 0, 255) << k;
	}
	return out;
}
static int sky_atest(unsigned atst, unsigned a, unsigned ref)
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
/* One GS sprite drawn into the VRAM model: the pixels whose integer
 * position lies inside it (top-left rule) and inside SCISSOR_1, texture
 * function TEX0 TFX/TCC, alpha test TEST_1, blending ALPHA_1
 * ((A - B) * C >> 7) + D with colour clamping, FRAME_1 FBMSK. */
static void sky_op_run(const gs_sky_op* o)
{
	uint8_t* m = gs_vram();
	if (!m) return;
	const uint32_t fbp = (uint32_t)(o->frame & 0x1FFu), fbw = (uint32_t)((o->frame >> 16) & 0x3Fu);
	const uint32_t fpsm = (uint32_t)((o->frame >> 24) & 0x3Fu), fbmsk = (uint32_t)(o->frame >> 32);
	const unsigned tme = (unsigned)((o->prim >> 4) & 1u), abe = (unsigned)((o->prim >> 6) & 1u);
	const unsigned fst = (unsigned)((o->prim >> 8) & 1u);
	if (!fbw || (fpsm != 0u && fpsm != 1u) || ((o->prim & 7u) != 6u)) { gs_sky_ops_unsupported++; return; }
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
	int tw = 0, th = 0;
	if (tme)
	{
		const uint32_t w = 1u << ((o->tex0 >> 26) & 0xF), h = 1u << ((o->tex0 >> 30) & 0xF);
		if (w > 1024u || h > 1024u) { gs_sky_ops_unsupported++; return; }
		if (sky_src_px < w * h)
		{
			free(sky_src);
			sky_src = (uint32_t*)malloc(4u * w * h);
			sky_src_px = sky_src ? w * h : 0u;
			if (!sky_src) { gs_sky_ops_unsupported++; return; }
		}
		uint32_t dw = 0, dh = 0;
		if (!eye_decode(o->tex0, sky_src, &dw, &dh, 1) || dw != w || dh != h) { gs_sky_ops_unsupported++; return; }
		tw = (int)w; th = (int)h;
	}
	const unsigned tcc = (unsigned)((o->tex0 >> 34) & 1u), tfx = (unsigned)((o->tex0 >> 35) & 3u);
	const int linear = (int)((o->tex1 >> 5) & 1u);
	const unsigned wms = (unsigned)(o->clamp & 3u), wmt = (unsigned)((o->clamp >> 2) & 3u);
	const unsigned sa = (unsigned)(o->alpha & 3u), sb = (unsigned)((o->alpha >> 2) & 3u);
	const unsigned sc = (unsigned)((o->alpha >> 4) & 3u), sd = (unsigned)((o->alpha >> 6) & 3u);
	const int fix = (int)((o->alpha >> 32) & 0xFFu);
	const unsigned ate = (unsigned)(o->test & 1u), atst = (unsigned)((o->test >> 1) & 7u);
	const unsigned aref = (unsigned)((o->test >> 4) & 0xFFu), afail = (unsigned)((o->test >> 12) & 3u);
	/* the sprite's colour is its second vertex's (as emit_sprite) */
	const int fr = b->r, fg = b->g, fb = b->b, fa = b->a;
	const uint32_t width = fbw * 64u, base = fbp * 8192u;
	gs_vram_gen++;
	gs_sky_ops_run++;
	for (int py = py0; py < py1; py++)
	{
		const float ty = ((float)py - y0) / (y1 - y0);
		for (int px = px0; px < px1; px++)
		{
			const float tx = ((float)px - x0) / (x1 - x0);
			int cr = fr, cg = fg, cb = fb, ca = fa;
			if (tme)
			{
				float u, v;
				if (fst)
				{
					u = ((float)a->u + ((float)b->u - (float)a->u) * tx) / 16.0f;
					v = ((float)a->v + ((float)b->v - (float)a->v) * ty) / 16.0f;
				}
				else
				{
					/* a sprite has one Q, its second vertex's */
					const float s = a->s + (b->s - a->s) * tx, t = a->t + (b->t - a->t) * ty;
					u = b->q != 0.0f ? s / b->q * (float)tw : 0.0f;
					v = b->q != 0.0f ? t / b->q * (float)th : 0.0f;
				}
				const uint32_t tc = sky_sample(sky_src, tw, th, u, v, linear, wms, wmt);
				const int tr = (int)(tc & 0xFF), tg = (int)((tc >> 8) & 0xFF), tb = (int)((tc >> 16) & 0xFF);
				const int ta = (int)(tc >> 24);
				if (tfx == 1u) { cr = tr; cg = tg; cb = tb; ca = tcc ? ta : fa; }
				else
				{
					cr = (tr * fr) >> 7; cg = (tg * fg) >> 7; cb = (tb * fb) >> 7;
					if (tfx >= 2u) { cr += fa; cg += fa; cb += fa; }
					ca = tcc ? (tfx == 2u ? ta + fa : tfx == 3u ? ta : (ta * fa) >> 7) : fa;
				}
				cr = sky_clampi(cr, 0, 255); cg = sky_clampi(cg, 0, 255); cb = sky_clampi(cb, 0, 255);
				ca = sky_clampi(ca, 0, 255);
			}
			int write_rgb = 1, write_a = 1;
			if (ate && !sky_atest(atst, (unsigned)ca, aref))
			{
				if (afail == 0u || afail == 2u) continue;
				if (afail == 3u) write_a = 0;
			}
			const uint32_t at = base + gs_addr32((uint32_t)px, (uint32_t)py, width);
			if (at + 4u > GS_VRAM_BYTES) continue;
			uint32_t old;
			memcpy(&old, m + at, 4);
			if (abe)
			{
				const int dr = (int)(old & 0xFF), dg = (int)((old >> 8) & 0xFF), db = (int)((old >> 16) & 0xFF);
				const int da = fpsm == 1u ? 0x80 : (int)(old >> 24);
				const int cf = sc == 0u ? ca : sc == 1u ? da : fix;
				const int s3[3] = {cr, cg, cb}, d3[3] = {dr, dg, db};
				int o3[3];
				for (int k = 0; k < 3; k++)
				{
					const int A = sa == 0u ? s3[k] : sa == 1u ? d3[k] : 0;
					const int B = sb == 0u ? s3[k] : sb == 1u ? d3[k] : 0;
					const int D = sd == 0u ? s3[k] : sd == 1u ? d3[k] : 0;
					o3[k] = sky_clampi((((A - B) * cf) >> 7) + D, 0, 255);
				}
				cr = o3[0]; cg = o3[1]; cb = o3[2];
			}
			uint32_t nw = (uint32_t)cr | ((uint32_t)cg << 8) | ((uint32_t)cb << 16) | ((uint32_t)ca << 24);
			uint32_t keep = fbmsk;
			if (!write_rgb) keep |= 0x00FFFFFFu;
			if (!write_a || fpsm == 1u) keep |= 0xFF000000u;
			nw = (nw & ~keep) | (old & keep);
			memcpy(m + at, &nw, 4);
			vram_mark(at);
			gs_sky_pixels++;
		}
	}
}
/* Draw the recorded ops that came before upload number `upto`. */
static void sky_ops_run_upto(uint32_t upto)
{
	while (gs_sky_op_done < gs_sky_op_n && gs_sky_ops[gs_sky_op_done].after <= upto)
		sky_op_run(&gs_sky_ops[gs_sky_op_done++]);
}
#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
/* Does any recorded op sit between upload i and upload j (i < j)? */
static int sky_ops_between(uint32_t i, uint32_t j)
{
	for (uint32_t k = 0; k < gs_sky_op_n; k++)
		if (gs_sky_ops[k].after > i && gs_sky_ops[k].after <= j) return 1;
	return 0;
}
#endif
#endif

static void emit_tri(const gs_rawv* a, const gs_rawv* b, const gs_rawv* c)
{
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
	case GS_XYZF2: vertex_kick((uint32_t)(d & 0xFFFF), (uint32_t)((d >> 16) & 0xFFFF), (uint32_t)((d >> 32) & 0xFFFFFF) << 8, 1); break;
	case GS_XYZ2: vertex_kick((uint32_t)(d & 0xFFFF), (uint32_t)((d >> 16) & 0xFFFF), (uint32_t)(d >> 32), 1); break;
	case GS_XYZF3: vertex_kick((uint32_t)(d & 0xFFFF), (uint32_t)((d >> 16) & 0xFFFF), (uint32_t)((d >> 32) & 0xFFFFFF) << 8, 0); break;
	case GS_XYZ3: vertex_kick((uint32_t)(d & 0xFFFF), (uint32_t)((d >> 16) & 0xFFFF), (uint32_t)(d >> 32), 0); break;
	case GS_TEX0_1: gs.tex0 = d; break;
#if defined(JAK_SKY) && JAK_SKY
	case 0x14: gs.tex1 = d; break; /* TEX1_1 */
#endif
	case GS_CLAMP_1: gs.clamp = d; break;
	case GS_XYOFFSET_1: gs.xyoffset = d; break;
	case GS_PRMODECONT: gs.prmodecont = (int)(d & 1u); break;
	case GS_PRMODE: gs.prmode = d & 0x7F8; break;
	case GS_SCISSOR_1:
		gs.scissor = d;
		{
			uint32_t w = (uint32_t)((d >> 16) & 0x7FF) + 1u, h = (uint32_t)((d >> 48) & 0x7FF) + 1u;
			if (w > gs.out->frame_w) gs.out->frame_w = w;
			if (h > gs.out->frame_h) gs.out->frame_h = h;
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
		if (gs.xfer_on) { gs.out->tex_uploads++; gs_vram_gen++; }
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

static void vif_word(uint32_t w)
{
	gs_frame* f = gs.out;
	uint32_t pos = vif.wpos;
	vif.wpos = (vif.wpos + 1u) & 3u;
	if (vif.skip_words)
	{
		if (vif.batch_class)
		{
			vif.batch_hash = b84_fnv_word(vif.batch_hash, w);
			vif.batch_words++;
		}
#if defined(JAK_SPRITE) && JAK_SPRITE
#if defined(JAK_SHADOW) && JAK_SHADOW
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
		vif.skip_words--;
		if (!vif.skip_words)
		{
#if defined(JAK_SPRITE) && JAK_SPRITE
			vif.up_on = 0;
#endif
			b84_close_batch();
		}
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
	if (cmd == 0x50 || cmd == 0x51) /* DIRECT / DIRECTHL */
	{
		vif.direct_qw = imm ? imm : 65536u;
		vif.qn = 0;
	}
	else if (cmd == 0x20) vif.skip_words = 1;       /* STMASK */
	else if (cmd == 0x30 || cmd == 0x31) vif.skip_words = 4; /* STROW / STCOL */
	else if (cmd == 0x4A) { vif.skip_words = (num ? num : 256u) * 2u; f->vif_mpg++; vif.batch_class = 2; vif.batch_dest = imm; vif.batch_words = 0; vif.batch_hash = 1469598103934665603ULL; }
	else if (cmd >= 0x60)
	{
		uint32_t vn = (cmd >> 2) & 3u, vl = cmd & 3u, n = num ? num : 256u;
		uint32_t bits = (vn == 3 && vl == 3) ? 16u : (32u >> vl) * (vn + 1u);
		vif.skip_words = (n * bits + 31u) / 32u;
		f->vif_unpack++;
		vif.batch_class = 1; vif.batch_dest = imm; vif.batch_words = 0; vif.batch_hash = 1469598103934665603ULL;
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
#if defined(JAK_SHADOW) && JAK_SHADOW
		else if ((cmd & 0x1Fu) == 0x0Eu) /* V4_8 without a mask: the shadow program's indices */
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
		b84_close_batch();
		/* MSCNT continues at the last address; sprite.gc never uses it. */
		vu1_mscal(cmd == 0x17 ? 0xFFFFu : imm);
	}
	else if (cmd == 0x01) { vu1.cl = imm & 0xFFu; vu1.wl = (imm >> 8) & 0xFFu; f->vif_other++; } /* STCYCL */
	else if (cmd == 0x02) { vu1.ofst = imm & 0x3FFu; vu1.dbf = 0; vu1.tops = vu1.base; f->vif_other++; } /* OFFSET */
	else if (cmd == 0x03) { vu1.base = imm & 0x3FFu; f->vif_other++; } /* BASE */
#else
	else if (cmd == 0x14 || cmd == 0x15 || cmd == 0x17) { f->vif_mscal++; b84_close_batch(); }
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

static void tex_uploads_apply(const uint8_t* ee, uint32_t ee_size)
{
	/* The same uploads as last frame, and nothing has written their VRAM
	 * since: it already holds what they would put there. */
	if (gs_tex_up_n && gs_tex_up_n == gs_tex_last_n &&
#if defined(JAK_SKY) && JAK_SKY
	    !gs_sky_op_n && /* the sky blends need the VRAM as it stands between uploads */
#endif
	    !memcmp(gs_tex_up, gs_tex_last, gs_tex_up_n * sizeof(gs_tex_upload)) &&
	    tex_uploads_stamp() == gs_tex_last_stamp)
	{
		gs_tex_uploads_kept += gs_tex_up_n;
		gs_tex_up_n = 0;
		return;
	}
	for (uint32_t i = 0; i < gs_tex_up_n; i++)
	{
		const gs_tex_upload* u = &gs_tex_up[i];
#if defined(JAK_SKY) && JAK_SKY
		sky_ops_run_upto(i);
#endif
		int covered = 0;
		for (uint32_t j = i + 1; j < gs_tex_up_n && !covered; j++)
			covered = gs_tex_up[j].lo <= u->lo && gs_tex_up[j].hi >= u->hi
#if defined(JAK_SKY) && JAK_SKY
			          && !sky_ops_between(i, j)
#endif
			          ;
		if (covered) { gs_tex_uploads_covered++; continue; }
		gs_tex_resident* r = NULL;
		for (uint32_t k = 0; k < GS_TEX_RESIDENT; k++)
			if (gs_tex_res[k].page == u->page && gs_tex_res[k].mode == u->mode && gs_tex_res[k].id == u->id &&
			    gs_tex_res[k].data == u->data && gs_tex_res[k].lo == u->lo && gs_tex_res[k].hi == u->hi)
				r = &gs_tex_res[k];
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
#if defined(JAK_SKY) && JAK_SKY
	sky_ops_run_upto(gs_tex_up_n);
#endif
	memcpy(gs_tex_last, gs_tex_up, gs_tex_up_n * sizeof(gs_tex_upload));
	gs_tex_last_n = gs_tex_up_n;
	gs_tex_last_stamp = tex_uploads_stamp();
	gs_tex_up_n = 0;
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
#if defined(JAK_SPRITE) && JAK_SPRITE
	gs_sprite_count = gs_sprite_chunk_count = gs_sprite_ctx_count = 0;
	gs_sprite_dropped = gs_sprite_bad_header = gs_sprite_masked_unpacks = 0;
	vu1.ctx_dirty = 1; /* each frame starts its own matrix snapshot */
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
			gs_bucket = (int)((tag - gs_bucket_group) / 16u);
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
#if defined(JAK_MERC) && JAK_MERC
			/* pc-merc-draw-request (bones.gc): VIF1 cmd pc-port. Its payload
			 * is for the port's merc renderer, not VIF commands. */
			if (((ee_word(ee, ee_size, tag + 12) >> 24) & 0x7Fu) == 8u && qwc)
			{
				if (gs_merc_req_count < GS_MAX_MERC_REQ)
				{
					gs_merc_reqs[gs_merc_req_count].data = tag + 16;
					gs_merc_reqs[gs_merc_req_count].qwc = qwc;
					gs_merc_req_count++;
				}
				else gs_merc_req_dropped++;
				next = tag + 16 + qwc * 16;
				break;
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
#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
	tex_uploads_apply(ee, ee_size);
#endif
#if defined(JAK_SKY) && JAK_SKY
	sky_ops_run_upto(0xFFFFFFFFu);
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
typedef struct { uint32_t dst; uint32_t fmt; uint32_t src; } reloc_rec;
static reloc_rec relocs[16];
static int reloc_n;

static const tex_rec* tex_rec_find(uint32_t dest)
{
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
	for (int i = 0; i < tex_rec_n; i++)
		if (tex_recs[i].dest == dest && tex_recs[i].psm == psm) { r = &tex_recs[i]; break; }
	if (!r)
	{
		if (tex_rec_n >= TEX_RECS)
			return;
		r = &tex_recs[tex_rec_n++];
	}
	r->dest = (uint16_t)dest; r->width = (uint8_t)width; r->psm = (uint8_t)psm;
	r->clutpsm = (uint8_t)clutpsm; r->clutdest = (uint16_t)clutdest;
	r->w = (uint16_t)w; r->h = (uint16_t)h; r->used = 1;
}

void gs_texture_relocate(uint32_t dst, uint32_t src, uint32_t fmt)
{
	for (int i = 0; i < reloc_n; i++)
		if (relocs[i].dst == dst && relocs[i].fmt == fmt) { relocs[i].src = src; gs_vram_gen++; return; }
	if (reloc_n < 16) { relocs[reloc_n].dst = dst; relocs[reloc_n].fmt = fmt; relocs[reloc_n].src = src; reloc_n++; }
	gs_vram_gen++;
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
	gs_vram_gen++;
	note_page_textures(ee, ee_size, page);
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

int gs_tex0_available(uint64_t tex0)
{
	uint32_t tbp = (uint32_t)(tex0 & 0x3FFF), psm = (uint32_t)((tex0 >> 20) & 0x3F);
	if (psm == 0x24 || psm == 0x2C)
	{
		for (int i = 0; i < reloc_n; i++)
			if (relocs[i].dst == tbp && relocs[i].fmt == psm)
				return tex_rec_find(relocs[i].src) != NULL;
		return 0;
	}
	return gs_vram_page_written(tbp * 256u);
}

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
		for (int i = 0; i < reloc_n; i++)
			if (relocs[i].dst == tbp && relocs[i].fmt == psm)
			{
				const tex_rec* r = tex_rec_find(relocs[i].src);
				if (!r || r->psm == 0x24 || r->psm == 0x2C) return 0;
				uint64_t t2 = (uint64_t)r->dest | ((uint64_t)r->width << 14) | ((uint64_t)r->psm << 20) |
				              (tex0 & (0xFull << 26)) | (tex0 & (0xFull << 30)) | (tex0 & (3ull << 34)) |
				              ((uint64_t)r->clutdest << 37) | ((uint64_t)(r->clutpsm & 0xF) << 51);
				return eye_decode(t2,dst,w_out,h_out,raw_alpha);
			}
		return 0;
	}
	uint32_t width = tbw * 64u;
	if (!width) width = 64;
	uint32_t base = tbp * 256u;
	*w_out = tw; *h_out = th;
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

/* ------------------------------------------------------------------ */
int gs_decode_tex0(uint64_t t,uint32_t* d,uint32_t* w,uint32_t* h){return eye_decode(t,d,w,h,0);}
/* GOAL bridges                                                         */

#ifndef GS_NO_GKLITE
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
	eye_chain_begin();
	gs_frame_submit(gk_ee_base, GK_EE_SIZE, chain, f);
	eye_chain_end();
	frame_count++;
	b84_close_batch();
	b84_frame_rollup(); /* Build 84 lane 2: BATCHSTAT receipts (sampled) */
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
	gk_logf("GS texture-relocate dst=0x%lx src=0x%lx fmt=0x%lx known=%d recs=%d",
	        (unsigned long)dst, (unsigned long)src, (unsigned long)fmt, tex_rec_find(src) != NULL, tex_rec_n);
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
