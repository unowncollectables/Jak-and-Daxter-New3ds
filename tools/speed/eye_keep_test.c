/* The game's eye pass over many frames: eleven rows of made-up sprites, some
 * the same as the frame before and some not, their textures in pages that
 * uploads write over between them. Writes every row's texels to a file, for
 * check.sh to compare the build that keeps unchanged rows (JAK_VRAM_KEEP)
 * with the one that makes them all. No game data. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gs_ps2.h"
uint8_t* gk_ee_base;
void gk_logf(const char* fmt, ...) { (void)fmt; }
static uint8_t ee[4u << 20];
static uint32_t seed = 99;
static uint32_t rnd(uint32_t n) { seed = seed * 1664525u + 1013904223u; return (seed >> 8) % n; }
static void put(uint32_t a, uint32_t v) { memcpy(ee + a, &v, 4); }
static uint32_t at, ad_at, ad_n;
static void upload(uint32_t pg)
{
	put(at, 1u | (1u << 28)); put(at + 4, 0); put(at + 8, 8u << 24); put(at + 12, 3);
	put(at + 16, pg); put(at + 20, 0); put(at + 24, 0); put(at + 28, 0);
	at += 32;
}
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
static void eyes(uint32_t row, uint32_t script)
{
	const uint32_t keep = seed;
	seed = script;
	const uint32_t n = rnd(12) ? 7u : 6u + rnd(3);
	ad_begin();
	ad(0x4C, EYEPAGE | (1u << 16) | (rnd(9) ? 0ull : 0xFF000000ull << 32));
	ad(0x18, 0);
	for (uint32_t i = 0; i < n; i++)
	{
		const uint32_t side = i ? (i - 1u) & 1u : 0u, x0 = side * 32u, x1 = i ? x0 + 31u : 63u, y0 = row * 32u;
		static const uint64_t alphas[4] = {1u << 2 | 1u << 6, 2u << 2 | 1u << 6, 1u << 2 | 1u << 6 | 2u << 4 | (0x60ull << 32),
		                                   1u << 2 | 1u << 4 | 1u << 6};
		static const uint64_t tests[5] = {0, 1u | 1u << 1, 1u | 5u << 1 | 0x40u << 4, 1u | 6u << 1 | 3u << 12, 1u << 14};
		ad(0x40, (uint64_t)x0 | (uint64_t)x1 << 16 | (uint64_t)y0 << 32 | (uint64_t)(y0 + 31u) << 48);
		ad(0x47, rnd(3) ? 0 : tests[rnd(5)]);
		ad(0x42, alphas[rnd(3) ? 0 : rnd(4)]);
		ad(0x08, rnd(4) ? 5u : 0u);
		ad(0x06, (uint64_t)rnd(20) | (1ull << 14) | (0x13ull << 20) | (4ull << 26) | (4ull << 30) | (1ull << 34) |
		             ((uint64_t)(32u + rnd(4) * 8u) << 37));
		ad(0x01, rnd(3) ? 0x80808080u : rnd(1u << 16) * 0x8001u);
		ad(0x00, 6u | (1u << 4) | (1u << 8) | (i && rnd(4) ? 64u : 0u));
		const uint32_t cx = (side * 32u + 16u) * 16u + rnd(100) + 2048u, cy = (y0 + 16u) * 16u + rnd(100) + 2048u, r = 100u + rnd(260);
		ad(0x18, (uint64_t)2048u | (uint64_t)2048u << 32);
		ad(0x03, 0);
		ad(0x05, (cx - r) | (uint64_t)(cy - r) << 16);
		ad(0x03, 256u | (256u << 16));
		ad(0x05, (cx + r) | (uint64_t)(cy + r) << 16);
	}
	ad_end();
	seed = keep;
}
int main(int argc, char** argv)
{
	FILE* f = fopen(argc > 1 ? argv[1] : "/dev/null", "wb");
	uint32_t script[11], rows = 0;
	gk_ee_base = ee;
	(void)gs_vram();
	for (uint32_t p = 0; p < 3; p++)
	{
		const uint32_t pg = 0x1000u * (p + 1u), data = 0x100000u + 0x10000u * p;
		put(pg + 8, 11u * (p + 1u)); put(pg + 20, 4096);
		put(pg + 24, data); put(pg + 28, 4096); put(pg + 32, p == 2 ? 2048 : 0);
		for (uint32_t i = 0; i < 4096; i++) put(data + 4 * i, rnd(1u << 24) ^ rnd(256) << 24);
	}
	for (uint32_t i = 0; i < 11; i++) script[i] = rnd(1u << 20);
	uint32_t where = 0;
	for (int fr = 0; fr < 600; fr++)
	{
		at = 0x40000;
		const uint32_t chain = at;
		if (!rnd(3)) script[rnd(11)] = rnd(1u << 20);
		if (!rnd(20)) where = rnd(1u << 16);
		upload(0x1000u * (1u + where % 3u));
		uint32_t mask = 0;
		for (uint32_t i = 0; i < 11; i++)
		{
			if (where >> 4 & 1u && i == where % 11u) upload(0x1000u * (1u + (where >> 6) % 3u));
			if ((where >> 5) % 11u == i) continue;
			mask |= 1u << i;
			eyes(i, script[i]);
		}
		if (where >> 9 & 1u) upload(0x2000u);
		put(at, 7u << 28); put(at + 4, 0); put(at + 8, 0); put(at + 12, 0);
		gs_hero_eye_request(rnd(30) ? mask : mask & 0x155u, EYEPAGE);
		bridge_send_gfx_dma_chain(0, chain);
		for (uint32_t i = 0; i < 22; i++)
		{
			uint32_t seq = 0;
			const uint32_t* p = gs_hero_eye_pixels(i >> 1, i & 1u, &seq);
			const uint32_t have = p != NULL;
			rows += have;
			fwrite(&have, 4, 1, f);
			if (p) { fwrite(&seq, 4, 1, f); fwrite(p, 4, 1024, f); }
		}
	}
	fclose(f);
#if defined(JAK_VRAM_KEEP) && JAK_VRAM_KEEP
	extern uint32_t gs_kept_eyes, gs_made_eyes;
	printf("eye rows: %u made, %u kept\n", (unsigned)gs_made_eyes, (unsigned)gs_kept_eyes);
	return !gs_kept_eyes || !gs_made_eyes || !rows;
#else
	printf("eye rows shown: %u\n", (unsigned)rows / 2u);
	return !rows;
#endif
}
