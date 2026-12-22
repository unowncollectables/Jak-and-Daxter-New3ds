/* Host test for the eye sprites with the draw hook's own texture uploads
 * (JAK_TEX_UPLOAD) in source-64966/source/gs_ps2.c. The game draws a
 * level's eyes in the middle of the chain, right after that level's upload,
 * and a later upload writes over the same VRAM. The eye rows must come out
 * as the VRAM stood where the eye sprites sit in the chain, also when the
 * upload list is the same as last frame's and when a later upload covers
 * the earlier one completely. */
#include <stdio.h>
#include <string.h>
#include "gs_ps2.h"

uint8_t* gk_ee_base;
void gk_logf(const char* fmt, ...) { (void)fmt; }

static uint8_t ee[4u << 20];
static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)
static void put(uint32_t a, uint32_t v) { memcpy(ee + a, &v, 4); }

/* texture-page: id +8, size +20, segment[3] at +24 (data, size, dest) */
static void page(uint32_t at, uint32_t id, uint32_t s0data, uint32_t s0size, uint32_t fill)
{
	put(at + 8, id); put(at + 20, s0size);
	put(at + 24, s0data); put(at + 28, s0size); put(at + 32, 0);
	put(at + 36, 0); put(at + 40, 0); put(at + 44, 0);
	for (uint32_t i = 0; i < s0size; i++) put(s0data + 4 * i, fill ^ (i * 0x9E3779B1u));
}
static uint32_t at;
static void upload(uint32_t pg)
{
	put(at, 1u | (1u << 28)); put(at + 4, 0); put(at + 8, 8u << 24); put(at + 12, 3);
	put(at + 16, pg); put(at + 20, 0); put(at + 24, 0); put(at + 28, 0);
	at += 32;
}
/* One DIRECT packet of A+D writes. */
static uint32_t ad_n, ad_at;
static void ad_begin(void) { ad_at = at; at += 32; ad_n = 0; }
static void ad(uint32_t reg, uint64_t v)
{
	put(at, (uint32_t)v); put(at + 4, (uint32_t)(v >> 32)); put(at + 8, reg); put(at + 12, 0);
	at += 16; ad_n++;
}
static void ad_end(void)
{
	const uint32_t qwc = ad_n + 1u;
	put(ad_at, qwc | (1u << 28)); put(ad_at + 4, 0); put(ad_at + 8, 0); put(ad_at + 12, (0x50u << 24) | qwc);
	put(ad_at + 16, ad_n | (1u << 15)); put(ad_at + 20, 1u << 28); put(ad_at + 24, 0xE); put(ad_at + 28, 0);
}
#define EYEPAGE 100u
/* Seven 16x16 PSMT8 sprites into row 0 of the eye page, left eye: the
 * texture at VRAM 0, its CLUT at block 32 (byte 8192). */
static void eyes(void)
{
	ad_begin();
	ad(0x4C, EYEPAGE | (1u << 16));                                /* FRAME_1: FBW 1, CT32 */
	ad(0x40, (uint64_t)0 | ((uint64_t)31 << 16) | ((uint64_t)0 << 32) | ((uint64_t)31 << 48)); /* SCISSOR_1 */
	ad(0x18, 0);                                                     /* XYOFFSET_1 */
	ad(0x47, 0);                                                     /* TEST_1 */
	ad(0x42, 0);                                                     /* ALPHA_1 */
	ad(0x08, 0);                                                     /* CLAMP_1 */
	ad(0x06, (uint64_t)0 | (1ull << 14) | (0x13ull << 20) | (4ull << 26) | (4ull << 30) | (1ull << 34) |
	             (32ull << 37));                                     /* TEX0_1 */
	ad(0x01, 0x80808080u);                                           /* RGBAQ */
	for (int i = 0; i < 7; i++)
	{
		ad(0x00, 6u | (1u << 4) | (1u << 8));                        /* PRIM: sprite, TME, FST */
		ad(0x03, 0);                                                 /* UV */
		ad(0x05, 0);                                                 /* XYZ2 */
		ad(0x03, 256u | (256u << 16));
		ad(0x05, (32u * 16u) | ((32u * 16u) << 16));
	}
	ad_end();
}
static void frame(void (*build)(void))
{
	at = 0x40000;
	const uint32_t chain = at;
	build();
	put(at, 7u << 28); put(at + 4, 0); put(at + 8, 0); put(at + 12, 0);
	gs_hero_eye_request(1u, EYEPAGE);
	bridge_send_gfx_dma_chain(0, chain);
}
#define A 0x1000u
#define B 0x2000u
static void f_a_eyes(void) { upload(A); eyes(); }
static void f_a_eyes_b(void) { upload(A); eyes(); upload(B); }
static void f_b_eyes(void) { upload(B); eyes(); }

static uint32_t row_x[1024], row_y[1024];
static int row(uint32_t* dst)
{
	uint32_t seq = 0;
	const uint32_t* p = gs_hero_eye_pixels(0, 0, &seq);
	if (!p) return 0;
	memcpy(dst, p, sizeof row_x);
	return 1;
}

int main(void)
{
	gk_ee_base = ee;
	(void)gs_vram();
	page(A, 11, 0x10000, 4096, 0xA5000000u);
	page(B, 22, 0x20000, 4096, 0x3C000000u);
	frame(f_a_eyes);
	CHECK(row(row_x));
	frame(f_b_eyes);
	CHECK(row(row_y));
	CHECK(memcmp(row_x, row_y, sizeof row_x) != 0); /* the two pages give different eyes */
	uint32_t got[1024];
	frame(f_a_eyes_b); /* B covers A completely, but the eyes read A in between */
	CHECK(row(got) && !memcmp(got, row_x, sizeof got));
	frame(f_a_eyes_b); /* the same uploads as last frame: the VRAM B left is not what the eyes read */
	CHECK(row(got) && !memcmp(got, row_x, sizeof got));
	frame(f_b_eyes);
	CHECK(row(got) && !memcmp(got, row_y, sizeof got));
	frame(f_b_eyes); /* nothing after the eyes: the kept VRAM is the right one */
	CHECK(row(got) && !memcmp(got, row_y, sizeof got));
	printf(fails ? "eyes with texture uploads: %d FAIL\n" : "eyes with texture uploads: ALL PASS\n", fails);
	return fails != 0;
}
