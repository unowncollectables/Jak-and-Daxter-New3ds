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
	return bad != 0;
}
