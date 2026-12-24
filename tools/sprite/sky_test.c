/* Host test for the JAK_SKY capture in source-64966/source/gs_ps2.c:
 *  - the chain walk knows each packet's bucket from the frame's bucket tags;
 *  - sky-draw (bucket 3) triangles are kept raw (window position, S T Q,
 *    colour, state);
 *  - make-sky-textures' sprites into another framebuffer (buckets 32 and
 *    39) are drawn into the VRAM model: modulate, then Cs * FIX + Cd
 *    blending, FBMSK, scissor;
 *  - with JAK_TEX_UPLOAD, they sample the VRAM as it stands between the
 *    texture uploads around them, and an upload they read is not skipped
 *    because a later one overwrites it. */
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
static uint32_t at;
static uint32_t open_tag; /* the cnt tag of the DIRECT packet being written */

static void bucket_tags(void)
{
	for (uint32_t i = 0; i < 70u; i++)
	{
		put(GROUP + 16u * i, (2u << 28)); /* next, qwc 0 */
		put(GROUP + 16u * i + 4, i + 1u < 70u ? GROUP + 16u * (i + 1u) : 0x2F000u);
		put(GROUP + 16u * i + 8, 0); put(GROUP + 16u * i + 12, 0);
	}
	put(0x2F000u, 7u << 28); put(0x2F004u, 0); put(0x2F008u, 0); put(0x2F00Cu, 0); /* end */
}
/* Point bucket b at the data written from now on. */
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
static void ad(uint32_t n) /* GIF tag: n A+D registers */
{
	put(at, n | (1u << 15)); put(at + 4, 1u << 28); put(at + 8, 0xE); put(at + 12, 0);
	at += 16;
}
static void ad_reg(uint32_t reg, uint64_t v) { put64(at, v); put(at + 8, reg); put(at + 12, 0); at += 16; }
#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
static void upload_packet(uint32_t pg, int32_t mode)
{
	put(at, 1u | (1u << 28)); put(at + 4, 0); put(at + 8, 8u << 24); put(at + 12, 3);
	put(at + 16, pg); put(at + 20, 0); put(at + 24, (uint32_t)mode); put(at + 28, 0);
	at += 32;
}
static void page(uint32_t pg, uint32_t id, uint32_t data, uint32_t words, uint32_t dest_words, uint32_t fill)
{
	put(pg + 8, id); put(pg + 20, words);
	put(pg + 24, data); put(pg + 28, words); put(pg + 32, dest_words);
	for (uint32_t i = 0; i < words; i++) put(data + 4u * i, fill);
}
#endif

static uint64_t tex0(uint32_t tbp, uint32_t tbw, uint32_t lw, uint32_t lh, uint32_t tcc, uint32_t tfx)
{
	return (uint64_t)tbp | ((uint64_t)tbw << 14) | ((uint64_t)lw << 26) | ((uint64_t)lh << 30) |
	       ((uint64_t)tcc << 34) | ((uint64_t)tfx << 35);
}
static uint64_t frame_reg(uint32_t fbp, uint32_t fbw, uint32_t fbmsk)
{
	return (uint64_t)fbp | ((uint64_t)fbw << 16) | ((uint64_t)fbmsk << 32);
}
/* One make-sky-textures sprite: colour, UV and XYZF2 for both corners. */
static void sky_sprite(uint32_t abe, uint32_t c, uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1)
{
	ad(6);
	ad_reg(0x00, 6u | (1u << 4) | (abe << 6) | (1u << 8)); /* PRIM sprite, TME, ABE, FST */
	ad_reg(0x01, 0x80000000ull | ((uint64_t)c * 0x010101u));
	ad_reg(0x03, 0);
	ad_reg(0x04, (uint64_t)(x0 * 16u) | ((uint64_t)(y0 * 16u) << 16));
	ad_reg(0x03, (uint64_t)((x1 - x0) * 16u) | ((uint64_t)((y1 - y0) * 16u) << 16));
	ad_reg(0x04, (uint64_t)(x1 * 16u) | ((uint64_t)(y1 * 16u) << 16));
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
static void submit(void)
{
	gs_frame_submit(ee, sizeof(ee), GROUP, &out);
}

#define SKYFBP 40u   /* sky framebuffer page (64 wide, 96 high) */
#define SRC1 0x800u  /* a level's sky texture, 32x32, block address */
#define SRC2 0x840u

int main(void)
{
	(void)gs_vram();
	gs_set_display_fbp(0);
	gs_set_bucket_group(GROUP);

	/* ---- frame 1: the dome triangle and two sky blends ---- */
	for (uint32_t y = 0; y < 32; y++)
		for (uint32_t x = 0; x < 32; x++)
		{
			vram_put(SRC1, 1, x, y, 0x80000000u | (100u << 16) | (60u << 8) | 20u);
			vram_put(SRC2, 1, x, y, 0x40000000u | (10u << 16) | (200u << 8) | 40u);
		}
	memset(ee, 0, sizeof(ee));
	bucket_tags();
	at = 0x40000;
	bucket_begin(3);
	direct_begin();
	ad(1);
	ad_reg(0x14, 1u << 5); /* TEX1 linear, as render-sky-tng sets */
	/* sky-draw: a fan of three vertices with ST (S T Q), RGBAQ, XYZF2 */
	put(at, 3u | (1u << 15)); put(at + 4, (1u << 14) | ((5u | (1u << 3) | (1u << 4) | (1u << 6)) << 15) | (3u << 28));
	put(at + 8, 0x412); put(at + 12, 0); at += 16;
	const float stq[3][3] = {{0.25f, 0.5f, 0.001f}, {0.5f, 0.5f, 0.002f}, {0.75f, 0.25f, 0.004f}};
	const uint32_t xy[3][2] = {{1800u * 16u, 2000u * 16u}, {2300u * 16u, 1990u * 16u + 8u}, {2048u * 16u, 2100u * 16u}};
	for (int i = 0; i < 3; i++)
	{
		memcpy(ee + at, stq[i], 12); put(at + 12, 0); at += 16;
		put(at, 10u + (uint32_t)i); put(at + 4, 20); put(at + 8, 30); put(at + 12, 128); at += 16;
		put(at, xy[i][0]); put(at + 4, xy[i][1]); put(at + 8, 5u << 4); put(at + 12, 0); at += 16;
	}
	direct_end();
	bucket_end(3);

	bucket_begin(32);
	direct_begin();
	ad(5);
	ad_reg(0x40, (uint64_t)63u << 16 | (uint64_t)95u << 48);    /* SCISSOR 64x96 */
	ad_reg(0x18, 0);                                           /* XYOFFSET 0 */
	ad_reg(0x4C, frame_reg(SKYFBP, 1, 0));                     /* FRAME */
	ad_reg(0x47, 1u << 16);                                    /* TEST: zte, no alpha test */
	ad_reg(0x14, 1u << 5);                                     /* TEX1: linear */
	ad(3);
	ad_reg(0x06, tex0(SRC1, 1, 5, 5, 1, 0));                   /* modulate, tcc */
	ad_reg(0x08, 1u | (1u << 2));                              /* clamp */
	ad_reg(0x42, 2u << 2 | 2u << 4 | 1u << 6 | (0x80ull << 32)); /* Cs * FIX + Cd */
	sky_sprite(0, 64, 0, 0, 32, 32);   /* draw: half the texel colour */
	ad(1);
	ad_reg(0x06, tex0(SRC2, 1, 5, 5, 1, 0));
	sky_sprite(1, 128, 0, 0, 32, 32);  /* blend: add the full texel colour */
	ad(2);
	ad_reg(0x4C, frame_reg(SKYFBP, 1, 0xFF000000u));           /* keep alpha */
	ad_reg(0x06, tex0(SRC2, 1, 5, 5, 1, 0));
	sky_sprite(0, 128, 0, 32, 64, 96);
	ad(1);
	ad_reg(0x4C, frame_reg(0, 8, 0));                          /* back to the display */
	direct_end();
	bucket_end(32);

	/* a sprite into the sky frame from another bucket is not a sky blend */
	bucket_begin(40);
	direct_begin();
	ad(1);
	ad_reg(0x4C, frame_reg(SKYFBP, 1, 0));
	sky_sprite(0, 128, 40, 0, 48, 8);
	ad(1);
	ad_reg(0x4C, frame_reg(0, 8, 0));
	direct_end();
	bucket_end(40);
	memset(gs_vram() + SKYFBP * 8192u, 0x11, 2u * 8192u); /* old framebuffer contents */
	memset(gs_vram() + SKYFBP * 8192u + 8192u, 0x11, 8192u);
	submit();

	CHECK(gs_sky_tri_count == 1);
	CHECK(gs_sky_tri_dropped == 0);
	if (gs_sky_tri_count)
	{
		const gs_sky_tri* t = &gs_sky_tris[0];
		CHECK(t->tme == 1 && t->abe == 1 && t->fst == 0);
		CHECK(t->v[0].x == 1800.0f && t->v[1].y == 1990.5f && t->v[2].y == 2100.0f);
		CHECK(t->v[0].q == 0.001f && t->v[2].s == 0.75f && t->v[1].t == 0.5f);
		CHECK(t->v[0].r == 10 && t->v[1].r == 11 && t->v[2].r == 12 && t->v[2].a == 128);
		CHECK(t->tex1 == (1u << 5));
	}
	CHECK(gs_sky_ops_seen == 3 && gs_sky_ops_run == 3 && gs_sky_ops_unsupported == 0);
	/* sky: (src1 * 64 >> 7) then + (src2 * 128 >> 7); alpha from the last
	   sprite's modulated texel alpha (0x40 * 0x80 >> 7) */
	const uint32_t want_sky = (uint32_t)(10 + 40) | ((uint32_t)(30 + 200) << 8) | ((uint32_t)(50 + 10) << 16) | (0x40u << 24);
	CHECK(vram_px(SKYFBP, 1, 0, 0) == want_sky);
	CHECK(vram_px(SKYFBP, 1, 31, 31) == want_sky);
	CHECK(vram_px(SKYFBP, 1, 32, 0) == 0x11111111u);   /* outside the sprite */
	/* cloud area: src2 unblended, alpha kept by FBMSK */
	CHECK(vram_px(SKYFBP, 1, 10, 50) == ((40u | (200u << 8) | (10u << 16)) | 0x11000000u));
	CHECK(vram_px(SKYFBP, 1, 44, 4) == 0x11111111u);   /* bucket 40 was not drawn */
	CHECK(gs_sky_pixels == 32u * 32u * 2u + 64u * 64u);

	/* the choice the draw tail makes is current for this chain and the next */
	gs_set_sky_choice(2, 0x80402010u);
	uint32_t rgba = 0;
	CHECK(gs_sky_choice(&rgba) == 2 && rgba == 0x80402010u);
	submit();
	CHECK(gs_sky_choice(NULL) == 2);
	submit();
	CHECK(gs_sky_choice(NULL) == 0);

#if defined(JAK_TEX_UPLOAD) && JAK_TEX_UPLOAD
	/* ---- frame 2: upload A, a sky blend reads it, upload B covers A ---- */
	memset(ee, 0, sizeof(ee));
	bucket_tags();
	/* texture pages: 32-bit, 128 wide, at dest word 0x800 * 64 */
	page(0x1000u, 11, 0x10000u, 4096u, SRC1 * 64u, 0x80000000u | 77u);
	page(0x2000u, 22, 0x20000u, 4096u, SRC1 * 64u, 0x80000000u | 33u);
	at = 0x40000;
	bucket_begin(5);
	upload_packet(0x1000u, 0);
	bucket_end(5);
	bucket_begin(32);
	direct_begin();
	ad(5);
	ad_reg(0x40, (uint64_t)63u << 16 | (uint64_t)95u << 48);
	ad_reg(0x18, 0);
	ad_reg(0x4C, frame_reg(SKYFBP, 1, 0));
	ad_reg(0x06, tex0(SRC1, 2, 5, 5, 1, 1));                   /* decal, 128 wide */
	ad_reg(0x14, 0);                                           /* nearest */
	sky_sprite(0, 128, 0, 0, 8, 8);
	ad(1);
	ad_reg(0x4C, frame_reg(0, 8, 0));
	direct_end();
	bucket_end(32);
	bucket_begin(38);
	upload_packet(0x2000u, 0);
	bucket_end(38);
	submit();
	CHECK(gs_tex_uploads_covered == 0);
	CHECK((vram_px(SKYFBP, 1, 3, 3) & 0xFFu) == 77u);       /* read upload A */
	CHECK((vram_px(SRC1 / 32u, 2, 3, 3) & 0xFFu) == 33u);    /* VRAM ends as upload B left it */
	/* with no sky blend in between, A is skipped as covered */
	memset(ee, 0, sizeof(ee));
	bucket_tags();
	page(0x1000u, 12, 0x10000u, 4096u, SRC1 * 64u, 0x80000000u | 78u);
	page(0x2000u, 23, 0x20000u, 4096u, SRC1 * 64u, 0x80000000u | 34u);
	at = 0x40000;
	bucket_begin(5);
	upload_packet(0x1000u, 0);
	upload_packet(0x2000u, 0);
	bucket_end(5);
	gs_tex_uploads_covered = 0;
	submit();
	CHECK(gs_tex_uploads_covered == 1);
	CHECK((vram_px(SRC1 / 32u, 2, 3, 3) & 0xFFu) == 34u);
#endif

	/* the next frame draws into the other framebuffer, and nothing in the
	 * chain says so before the sky (the PC-port game has no put-draw-env) */
	memset(ee, 0, sizeof(ee));
	bucket_tags();
	at = 0x40000;
	bucket_begin(3);
	direct_begin();
	put(at, 3u | (1u << 15)); put(at + 4, (1u << 14) | ((5u | (1u << 3)) << 15) | (2u << 28));
	put(at + 8, 0x41); put(at + 12, 0); at += 16;
	for (int i = 0; i < 3; i++)
	{
		put(at, 10); put(at + 4, 20); put(at + 8, 30); put(at + 12, 128); at += 16;
		put(at, xy[i][0]); put(at + 4, xy[i][1]); put(at + 8, 5u << 4); put(at + 12, 0); at += 16;
	}
	direct_end();
	bucket_end(3);
	gs_set_display_fbp(320);
	submit();
	CHECK(gs_sky_tri_count == 1);
	gs_set_display_fbp(384);
	submit();
	CHECK(gs_sky_tri_count == 1);

	/* a chain without the bucket tags given keeps nothing */
	gs_set_bucket_group(0);
	submit();
	CHECK(gs_sky_tri_count == 0 && gs_sky_ops_seen == 0);

	printf("sky_test: %s\n", fails ? "FAIL" : "PASS");
	return fails ? 1 : 0;
}
