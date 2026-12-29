/* bg3_tod_blend (the ground's eight time-of-day palettes) against its plain
 * definition, OpenGOAL's 16-bit sums, for weights like the game's and for
 * ones that wrap round. */
#include "../bg3/bg3_runtime.c"
#include <stdio.h>
#include <stdlib.h>
static void plain(const uint8_t *tod, uint32_t colors, const int32_t itimes[4][4], uint8_t *out)
{
	for (uint32_t i = 0; i < colors; i++)
	{
		uint16_t sum[4] = {0};
		for (uint32_t c = 0; c < 8; c++)
			for (uint32_t ch = 0; ch < 4; ch++)
			{
				const uint32_t w = (uint32_t)itimes[c / 2][c % 2 * 2 + ch / 2] >> (ch % 2 * 16) & 0xffu;
				sum[ch] = (uint16_t)(sum[ch] + w * tod[i / 4 * 128 + c * 16 + i % 4 * 4 + ch]);
			}
		for (uint32_t ch = 0; ch < 4; ch++)
		{
			const uint32_t v = sum[ch] >> 6, most = ch == 3 ? 128 : 255;
			out[i * 4 + ch] = (uint8_t)(v > most ? most : v);
		}
	}
}
int main(void)
{
	static uint8_t tod[128 * 64], a[1024], b[1024];
	static const int limits[] = {256, 65, 33, 9};
	unsigned bad = 0;
	srand(1);
	for (int n = 0; n < 100000; n++)
	{
		int32_t it[4][4];
		const int most = limits[n % 4];
		for (int i = 0; i < 16; i++)
			it[i / 4][i % 4] = rand() % 3 ? (rand() % most) | (rand() % most) << 16 | (n % 7 ? 0 : 0xff00) : 0;
		if (n % 50 == 0) for (unsigned i = 0; i < sizeof tod; i++) tod[i] = (uint8_t)(n % 3 ? rand() : 255);
		const uint32_t colors = 1 + (uint32_t)rand() % 255;
		bg3_tod_blend(tod, colors, (const int32_t (*)[4])it, a);
		plain(tod, colors, (const int32_t (*)[4])it, b);
		bad += memcmp(a, b, colors * 4) != 0;
	}
	printf("time-of-day palettes: 100000 blends, %u differ\n", bad);
	/* and blending again only what a change of weights can change: a lamp in
	 * palette 5, alphas of a few kinds or of many, both weights' channels */
	static uint8_t mask[256], got[1024];
	unsigned wrong = 0, whole = 0, parts_seen = 0;
	for (int n = 0; n < 40000; n++)
	{
		const uint32_t colors = 1 + (uint32_t)rand() % 255;
		if (n % 40 == 0)
			for (unsigned i = 0; i < sizeof tod; i++)
			{
				const unsigned k = i % 128 / 16;
				tod[i] = (uint8_t)(i % 4 == 3 ? (n % 3 ? (n % 3 == 1 ? 128 : (k + n / 40) % 3 * 64) : rand())
				                              : (k > 3 && rand() % 6) ? 0 : rand());
			}
		int32_t was[4][4], now[4][4];
		for (int i = 0; i < 16; i++) was[i / 4][i % 4] = (rand() % (n % 9 ? 33 : 200)) * (n % 5 ? 0x10001 : 1);
		memcpy(now, was, sizeof now);
		for (int k = rand() % 3; k >= 0; k--) now[rand() % 4][rand() % 4] = (rand() % 33) * 0x10001;
		if (n % 2) now[2][2] = now[2][3] = (rand() % 65) * 0x10001;
		Bg3TodParts p;
		bg3_tod_parts(tod, colors, &p, mask);
		plain(tod, colors, (const int32_t (*)[4])was, got);
		plain(tod, colors, (const int32_t (*)[4])now, b);
		const uint32_t parts = bg3_tod_changed(&p, (const int32_t (*)[4])was, (const int32_t (*)[4])now);
		if (parts == BG3_TOD_ALL) { whole++; continue; }
		parts_seen++;
		bg3_tod_blend_parts(tod, colors, (const int32_t (*)[4])now, mask, parts, got);
		wrong += memcmp(got, b, colors * 4) != 0;
	}
	printf("only what changed: %u blends, %u differ (%u whole ones)\n", parts_seen, wrong, whole);
	/* the grass: every base with every colour */
	unsigned grass = 0;
	{
		static uint32_t file[2 * 65536], pal[256], out[65536];
		static uint16_t ci[65536];
		Bg3Segment sg;
		memset(&sg, 0, sizeof sg);
		memset(file, 0, 256);
		for (uint32_t i = 0; i < 65536; i++) file[4096 + i] = (i & 255u) | (255u - (i & 255u)) << 8 | ((i * 7u) & 255u) << 16 | 0x55000000u;
		for (uint32_t i = 0; i < 65536; i++) ci[i] = (uint16_t)(i >> 8);
		for (uint32_t i = 0; i < 256; i++) pal[i] = i * 0x01010101u;
		sg.base_rgb = 4096 * 4; sg.color_index = (4096 + 65536) * 4; sg.num_verts = 50000;
		memcpy(file + 4096 + 65536, ci, 50000 * 2);
		bg3_expand_colors((const uint8_t *)file, &sg, (const uint8_t *)pal, (uint8_t *)out);
		for (uint32_t i = 0; i < 50000; i++)
			for (int ch = 0; ch < 4; ch++)
			{
				const uint32_t base = file[4096 + i] >> (8 * ch) & 255u, c = pal[ci[i]] >> (8 * ch) & 255u;
				uint32_t x = (base * c * 2u + 127u) / 255u;
				if (x > 255u) x = 255u;
				grass += (out[i] >> (8 * ch) & 255u) != (ch == 3 ? c : x);
			}
	}
	for (uint32_t i = 0; i <= 65025u; i++)
	{
		const uint32_t y = i * 2u + 128u, x = (y + (y << 8)) >> 16, z = (i * 2u + 127u) / 255u;
		grass += (x > 255u ? 255u : x) != (z > 255u ? 255u : z);
	}
	printf("grass colours: %u differ\n", grass);
	return grass != 0 || bad != 0 || wrong != 0 || parts_seen < 1000;
}
