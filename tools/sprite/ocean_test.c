/* Host test for the JAK_OCEAN parts of source-64966/source/gs_ps2.c:
 *  - an MSCAL in an ocean bucket calls the ocean hook with the bucket, the
 *    VIF1 OFFSET, VU1 memory, the program and TOPS;
 *  - the GIF packet the hook kicks (gs_gif_kick) between
 *    gs_ocean_tex_begin and gs_ocean_tex_end, drawn to the ocean's page,
 *    is drawn into the VRAM model: a textured triangle strip, MODULATE,
 *    nearest sampling, the top-left rule, SCISSOR_1;
 *  - the batch's snapshot holds the page as drawn;
 *  - gs_display_reset puts back the frame reset-display-gs-state sets, and
 *    the triangle drawn on screen after it is kept for the port (with the
 *    batch it samples), not put in the frame's draw list;
 *  - with JAK_TEX_UPLOAD, the batch samples its texture as it stands at
 *    its place in the chain, before a later upload overwrites it, in both
 *    the first frame and a second one with the same uploads. */
#include <stdio.h>
#include <string.h>
#include "gs_ps2.h"
#include "texview_gs.h"

uint8_t* gk_ee_base;
void gk_logf(const char* fmt, ...) { (void)fmt; }

static uint8_t ee[1 << 20];
static gs_frame out;
static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)
static void put(uint32_t a, uint32_t v) { memcpy(ee + a, &v, 4); }
static void put64(uint32_t a, uint64_t v) { put(a, (uint32_t)v); put(a + 4, (uint32_t)(v >> 32)); }

#define GROUP 0x30000u
static uint32_t at, open_tag;
static void bucket_tags(void)
{
	for (uint32_t i = 0; i < 70u; i++)
	{
		put(GROUP + 16u * i, (2u << 28));
		put(GROUP + 16u * i + 4, i + 1u < 70u ? GROUP + 16u * (i + 1u) : 0x2F000u);
		put(GROUP + 16u * i + 8, 0); put(GROUP + 16u * i + 12, 0);
	}
	put(0x2F000u, 7u << 28); put(0x2F004u, 0); put(0x2F008u, 0); put(0x2F00Cu, 0);
}
static void bucket_begin(uint32_t b) { put(GROUP + 16u * b + 4, at); }
static void bucket_end(uint32_t b)
{
	put(at, 2u << 28); put(at + 4, GROUP + 16u * (b + 1u)); put(at + 8, 0); put(at + 12, 0);
	at += 16;
}
static void direct_begin(void) { open_tag = at; at += 16; }
static void direct_end(void)
{
	const uint32_t qwc = (at - open_tag - 16u) / 16u;
	put(open_tag, qwc | (1u << 28)); put(open_tag + 4, 0);
	put(open_tag + 8, 0); put(open_tag + 12, (0x50u << 24) | qwc);
}
static void vif2(uint32_t a, uint32_t b) /* a cnt tag of qwc 0 carrying two VIF commands */
{
	put(at, 1u << 28); put(at + 4, 0); put(at + 8, a); put(at + 12, b);
	at += 16;
}
static void ad(uint32_t n)
{
	put(at, n | (1u << 15)); put(at + 4, 1u << 28); put(at + 8, 0xE); put(at + 12, 0);
	at += 16;
}
static void ad_reg(uint32_t reg, uint64_t v) { put64(at, v); put(at + 8, reg); put(at + 12, 0); at += 16; }
static uint64_t tex0(uint32_t tbp, uint32_t tbw, uint32_t lw, uint32_t lh, uint32_t tcc, uint32_t tfx)
{
	return (uint64_t)tbp | ((uint64_t)tbw << 14) | ((uint64_t)lw << 26) | ((uint64_t)lh << 30) |
	       ((uint64_t)tcc << 34) | ((uint64_t)tfx << 35);
}
static uint64_t frame_reg(uint32_t fbp, uint32_t fbw, uint32_t fbmsk)
{
	return (uint64_t)fbp | ((uint64_t)fbw << 16) | ((uint64_t)fbmsk << 32);
}
static uint32_t vram_px(uint32_t fbp, uint32_t fbw, uint32_t x, uint32_t y)
{
	uint32_t v;
	memcpy(&v, gs_vram() + fbp * 8192u + gs_addr32(x, y, fbw * 64u), 4);
	return v;
}
static void vram_put(uint32_t tbp, uint32_t tbw, uint32_t x, uint32_t y, uint32_t v)
{
	memcpy(gs_vram() + tbp * 256u + gs_addr32(x, y, tbw * 64u), &v, 4);
}

#define PAGE 200u   /* the ocean's page: 128x128 CT32, fbw 2 */
#define SRC 0x900u  /* the envmap texture: 8x8 CT32 */
static uint32_t texel(uint32_t x, uint32_t y, uint32_t gen)
{
	return 0x40000000u | ((x * 20u + gen) << 16) | ((y * 20u) << 8) | (uint32_t)(100 + x + y);
}

/* the hook: on the texture program's DONE (prog 4, OFFSET 0xc0), kick one
 * strip of four vertices (a quad from (0,0) to (64,64) pixels, S T over
 * the whole texture, colour 0x80 halving nothing) */
static int hook_calls, hook_bucket, hook_ofst, hook_prog, hook_top;
static int hook(int bucket, uint32_t ofst, void* vu_mem, uint32_t prog, uint32_t top)
{
	(void)vu_mem;
	hook_calls++; hook_bucket = bucket; hook_ofst = (int)ofst; hook_prog = (int)prog; hook_top = (int)top;
	if (ofst != 0xC0u || prog != 4u) return 0;
	static uint32_t pkt[13][4];
	/* giftag: nloop 4, EOP, PRE, prim tri-strip IIP TME, 3 regs ST RGBAQ XYZ2 */
	const uint32_t prim = 4u | (1u << 3) | (1u << 4);
	pkt[0][0] = 4u | (1u << 15); pkt[0][1] = (1u << 14) | (prim << 15) | (3u << 28); pkt[0][2] = 0x512; pkt[0][3] = 0;
	const float st[4][2] = {{0, 0}, {0, 1}, {1, 0}, {1, 1}};
	const uint32_t xy[4][2] = {{0, 0}, {0, 64}, {64, 0}, {64, 64}};
	const float q = 1.f;
	for (int i = 0; i < 4; i++)
	{
		memcpy(&pkt[1 + 3 * i][0], &st[i][0], 4); memcpy(&pkt[1 + 3 * i][1], &st[i][1], 4);
		memcpy(&pkt[1 + 3 * i][2], &q, 4); pkt[1 + 3 * i][3] = 0;
		pkt[2 + 3 * i][0] = 0x80; pkt[2 + 3 * i][1] = 0x80; pkt[2 + 3 * i][2] = 0x80; pkt[2 + 3 * i][3] = 0x80;
		pkt[3 + 3 * i][0] = xy[i][0] * 16u; pkt[3 + 3 * i][1] = xy[i][1] * 16u; pkt[3 + 3 * i][2] = 0xFFFFFFu;
		pkt[3 + 3 * i][3] = 0;
	}
	gs_ocean_tex_begin();
	gs_gif_kick((const uint32_t (*)[4])pkt, 13);
	gs_ocean_tex_end();
	gs_display_reset();
	return 1;
}

#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
static void upload_packet(uint32_t pg, int32_t mode)
{
	put(at, 1u | (1u << 28)); put(at + 4, 0); put(at + 8, 8u << 24); put(at + 12, 3);
	put(at + 16, pg); put(at + 20, 0); put(at + 24, (uint32_t)mode); put(at + 28, 0);
	at += 32;
}
/* a texture page whose one segment overwrites the envmap's blocks */
static void page(uint32_t pg, uint32_t id, uint32_t data, uint32_t words, uint32_t dest_words, uint32_t fill)
{
	put(pg + 8, id); put(pg + 20, words);
	put(pg + 24, data); put(pg + 28, words); put(pg + 32, dest_words);
	for (uint32_t i = 0; i < words; i++) put(data + 4u * i, fill);
}
#endif

static void build_frame(void)
{
	memset(ee, 0, sizeof(ee));
	bucket_tags();
	at = 0x40000;
#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
	bucket_begin(3);
	upload_packet(0x81000u, -1); /* before the ocean: the envmap's page */
	bucket_end(3);
#endif
	bucket_begin(4);
	direct_begin();
	/* set-display-gs-state for the ocean page, then the envmap adgif */
	ad(8);
	ad_reg(0x40, (uint64_t)127u << 16 | (uint64_t)127u << 48);
	ad_reg(0x18, 0);
	ad_reg(0x4C, frame_reg(PAGE, 2, 0));
	ad_reg(0x47, (1u << 16) | (1u << 17));                 /* zte, ztst always */
	ad_reg(0x06, tex0(SRC, 1, 3, 3, 1, 0));                /* 8x8, tcc, modulate */
	ad_reg(0x14, 0);                                       /* nearest */
	ad_reg(0x08, 0);                                       /* repeat */
	ad_reg(0x42, 0);
	direct_end();
	vif2(0x03u << 24, (0x02u << 24) | 0xC0u);              /* BASE 0, OFFSET 0xc0 */
	vif2(0, (0x15u << 24) | 0u);                           /* MSCALF 0 */
	vif2(0, (0x15u << 24) | 2u);                           /* MSCALF 2 */
	vif2(0, (0x15u << 24) | 4u);                           /* MSCALF 4: DONE */
	/* the far ocean: one triangle on screen */
	direct_begin();
	put(at, 3u | (1u << 15)); put(at + 4, (1u << 14) | ((3u | (1u << 4) | (1u << 6)) << 15) | (3u << 28));
	put(at + 8, 0x412); put(at + 12, 0); at += 16;
	for (int i = 0; i < 3; i++)
	{
		const float stq[3] = {0.1f * (float)i, 0.2f, 0.5f};
		memcpy(ee + at, stq, 12); put(at + 12, 0); at += 16;
		put(at, 50u + (uint32_t)i); put(at + 4, 60); put(at + 8, 70); put(at + 12, 0x80); at += 16;
		put(at, (2000u + 10u * (uint32_t)i) * 16u); put(at + 4, 2040u * 16u); put(at + 8, (1234u << 4)); put(at + 12, (7u << 4)); at += 16;
	}
	direct_end();
#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
	upload_packet(0x80000u, -1); /* after the ocean: another page over the envmap's blocks */
#endif
	bucket_end(4);
}

static uint32_t uniform; /* with uploads: every texel of the envmap is this */
static uint32_t want_texel(uint32_t x, uint32_t y, uint32_t gen) { return uniform ? uniform : texel(x, y, gen); }
static void check_page(uint32_t gen)
{
	/* pixel (x, y) of the 64x64 quad samples texel (x / 8, y / 8): S T run
	   0..1 over 64 pixels of an 8 texel texture, nearest */
	CHECK(vram_px(PAGE, 2, 0, 0) == want_texel(0, 0, gen));
	CHECK(vram_px(PAGE, 2, 10, 20) == want_texel(1, 2, gen));
	CHECK(vram_px(PAGE, 2, 63, 63) == want_texel(7, 7, gen));
	CHECK(vram_px(PAGE, 2, 63, 0) == want_texel(7, 0, gen));
	/* the right and bottom edges (x = 64, y = 64) are not drawn */
	CHECK(vram_px(PAGE, 2, 64, 10) == 0x11111111u);
	CHECK(vram_px(PAGE, 2, 10, 64) == 0x11111111u);
	uint32_t tbp = 0, w = 0, h = 0;
	const uint32_t* snap = gs_ocean_snapshot(0, &tbp, &w, &h);
	CHECK(snap != NULL && tbp == PAGE * 32u && w == 128 && h == 128);
	if (snap)
	{
		/* the snapshot doubles alpha (0x40 -> 0x80), as the port's decoder */
		const uint32_t want = (want_texel(1, 2, gen) & 0x00FFFFFFu) | 0x80000000u;
		CHECK(snap[20 * 128 + 10] == want);
	}
}

int main(void)
{
	(void)gs_vram();
	gs_set_display_fbp(0);
	gs_set_bucket_group(GROUP);
	gs_set_ocean_hook(hook);
	const uint64_t reset_scissor = (uint64_t)0x1FFu << 16 | (uint64_t)223u << 48;
	const uint64_t reset_xyoff = 0x7000u | ((uint64_t)(1936u * 16u) << 32);
	const uint64_t reset_frame = frame_reg(0, 8, 0);
	const uint64_t reset_test = (7u << 1) | (1u << 16) | (2u << 17);
	gs_set_display_reset(reset_scissor, reset_xyoff, reset_frame, reset_test, 0x1C0u | (1u << 24));
	for (uint32_t y = 0; y < 8; y++)
		for (uint32_t x = 0; x < 8; x++) vram_put(SRC, 1, x, y, texel(x, y, 0));
	memset(gs_vram() + PAGE * 8192u, 0x11, 8u * 8192u); /* 128x128 CT32: 8 pages */
#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
	/* two pages over the envmap's blocks: one uploaded before the ocean,
	   one after it */
	build_frame();
	uniform = 0x40332211u;
	page(0x81000u, 8, 0x98000u, 4096u, SRC * 64u, uniform);
	page(0x80000u, 7, 0x90000u, 4096u, SRC * 64u, 0x7FADBEEFu);
#else
	build_frame();
#endif
	gs_frame_submit(ee, sizeof(ee), GROUP, &out);
	CHECK(hook_calls == 3 && hook_bucket == 4 && hook_ofst == 0xC0 && hook_prog == 4);
	CHECK(gs_ocean_mscals == 3);
	CHECK(gs_ocean_tex_batches == 1 && gs_ocean_tex_tris == 2 && gs_ocean_tex_unsupported == 0);
	CHECK(gs_ocean_tex_pixels == 64u * 64u);
	check_page(0);
	/* on screen after the reset: kept for the port, not in the draw list */
	CHECK(gs_ocean_tri_count == 1 && gs_ocean_dropped == 0);
	CHECK(out.verts == 0);
	if (gs_ocean_tri_count)
	{
		const gs_ocean_tri* t = &gs_ocean_tris[0];
		const gs_ocean_state* s = &gs_ocean_states[t->state];
		CHECK(s->bucket == 4 && s->snap == 0 && (s->frame & 0x1FFu) == 0);
		CHECK(s->zbuf == (0x1C0u | (1u << 24))); /* the reset's ZBUF: depth written */
		CHECK((s->prim & 7u) == 3u && ((s->prim >> 4) & 1u) && ((s->prim >> 6) & 1u));
		CHECK(t->v[1].x == 2010u * 16u && t->v[2].y == 2040u * 16u && t->v[0].z == (1234u << 8));
		CHECK(t->v[2].s == 0.2f && t->v[0].q == 0.5f && t->v[1].r == 52 && t->v[2].a == 0x80); /* flat: the last colour */
		CHECK(t->v[0].f == 7);
	}
#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
	/* the page after the ocean landed after the batch drew */
	CHECK(vram_px(SRC / 32u, 1, 0, 0) == 0x7FADBEEFu);
	/* frame 2, the same uploads: the VRAM holds what they left last frame,
	   but the batch must still see the envmap as the first page leaves it,
	   not as the second one does */
	memset(gs_vram() + PAGE * 8192u, 0x11, 8u * 8192u); /* 128x128 CT32: 8 pages */
	gs_frame_submit(ee, sizeof(ee), GROUP, &out);
	CHECK(gs_ocean_tex_batches == 1 && gs_ocean_tex_tris == 2);
	check_page(1);
	CHECK(vram_px(SRC / 32u, 1, 0, 0) == 0x7FADBEEFu);
#endif
	printf("ocean %s: %s\n",
#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
	       "(with uploads)",
#else
	       "",
#endif
	       fails ? "FAIL" : "ALL PASS");
	return fails ? 1 : 0;
}
