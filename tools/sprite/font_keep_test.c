/* The font's textures after the game gives their page back: setup-font-texture!
 * copies them to the depth buffer's spare bits (__pc-texture-relocate) and the
 * next page takes the place they came from. They must read the same as
 * before. No game data: the texels are made up. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gs_ps2.h"

uint8_t* gk_ee_base;
void gk_logf(const char* fmt, ...) { (void)fmt; }

static uint8_t ee[4u << 20] __attribute__((aligned(16)));
static void put(uint32_t a, uint32_t v) { memcpy(ee + a, &v, 4); }
#define PAGE 0x2000u
#define TEX 0x2800u
#define DATA 0x100000u
static uint32_t seed = 7;
static uint32_t rnd(void) { seed = seed * 1664525u + 1013904223u; return seed >> 8; }
/* one page of 0x8000 words at VRAM word 0x40000 with one 256x128 4-bit texture */
static void page(uint32_t psm)
{
	memset(ee + PAGE, 0, 0x1000);
	put(PAGE + 12, 1); put(PAGE + 20, 0x8000);
	put(PAGE + 24, DATA); put(PAGE + 28, 0x8000); put(PAGE + 32, 0x40000);
	put(PAGE + 124, TEX);
	uint16_t v[2] = {256, 128}, dest = 0x40000 >> 6, clut = (0x40000 >> 6) + 0x100;
	memcpy(ee + TEX, v, 4); ee[TEX + 6] = (uint8_t)psm;
	memcpy(ee + TEX + 10, &dest, 2); memcpy(ee + TEX + 24, &clut, 2); ee[TEX + 26] = 4;
	for (uint32_t i = 0; i < 0x8000; i++) put(DATA + 4 * i, rnd() ^ (rnd() << 16));
	gs_texture_page_upload(ee, sizeof ee, PAGE, -1);
}

int main(void)
{
	static uint32_t a[256 * 128], b[256 * 128];
	uint32_t w, h;
	const uint64_t tex0 = 0x3800ull | (4ull << 14) | (0x24ull << 20) | (8ull << 26) | (7ull << 30) | (1ull << 34);
	const uint64_t other = tex0 ^ ((0x24ull ^ 0x2Cull) << 20);
	gk_ee_base = ee;
	page(0x14);
	const uint64_t source = (0x40000ull >> 6) | (4ull << 14) | (0x14ull << 20) | (8ull << 26) | (7ull << 30) |
	                        (((0x40000ull >> 6) + 0x100) << 37);
	int bad = 0;
	if (!gs_decode_tex0(source, a, &w, &h)) bad |= 1;
	gs_texture_relocate(0x3800, 0x40000 >> 6, 0x24);
	if (!gs_tex0_available(tex0) || gs_tex0_available(other) || !gs_tex0_kept(tex0)) bad |= 2;
	const uint32_t kept = gs_tex0_kept(tex0);
	page(0x13); /* the next level's page, in the same place */
	if (!gs_decode_tex0(tex0, b, &w, &h) || w != 256 || h != 128 || memcmp(a, b, sizeof a)) bad |= 4;
	if (gs_tex0_kept(tex0) != kept) bad |= 8;
	gs_decode_tex0(source, b, &w, &h);
	if (!memcmp(a, b, sizeof a)) bad |= 16; /* (its old place did change) */
	printf(bad ? "font texels: FAIL %d\n" : "font texels: the same after their page's place was taken\n", bad);
	return bad;
}
