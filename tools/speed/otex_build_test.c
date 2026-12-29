/* The ocean texture's triangles built fast (otex_build.h) against the plain
 * formulas: every bit the same. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gs_ps2.h"
#include "otex_build.h"
__attribute__((noinline)) void roi_begin(void) { __asm__ volatile(""); }
__attribute__((noinline)) void roi_end(void) { __asm__ volatile(""); }
static gs_otex_tri tris[2048];
static OtexVtx a[3 * 2048], b[3 * 2048];
static float r(float lo, float hi) { return lo + (hi - lo) * (float)rand() / (float)RAND_MAX; }
int main(int argc, char **argv)
{
	int bad = 0;
	const int runs = argc > 1 ? atoi(argv[1]) : 200, plain = argc > 2;
	for (int run = 0; run < runs; run++)
	{
		const uint32_t odd = run % 4;
		gs_otex_gpu g;
		memset(&g, 0, sizeof g);
		g.tris = tris; g.count = 2048; g.prim = 4u | 8u | 16u; g.tw = g.th = 32; g.w = 128; g.h = odd == 2 ? 64 : 128;
		g.xyoffset = (uint64_t)(2048u * 16u) | (uint64_t)(2048u * 16u) << 32;
		if (run % 7 == 6) g.prim |= 1u << 8;
		for (uint32_t i = 0; i < 2048; i++)
		{
			const uint32_t cell = i / 2u, cx = cell % 32u, cy = cell / 32u, up = i & 1u;
			for (uint32_t k = 0; k < 3; k++)
			{
				gs_otex_vert *v = &tris[i].v[k];
				const uint32_t dx = up ? k != 1 : k == 1, dy = up ? k != 0 : k == 2;
				v->x = (uint16_t)(2048u * 16u + (cx + dx) * 64u + (odd == 1 ? rand() % 9 : 0));
				v->y = (uint16_t)(2048u * 16u + (cy + dy) * 64u);
				v->u = (uint16_t)(rand() % 512); v->v = (uint16_t)(rand() % 512);
				v->s = r(-1, 2); v->t = r(-1, 2); v->q = odd == 3 && !(rand() % 50) ? r(-.1f, .1f) : r(.5f, 1.5f);
				v->r = (uint8_t)rand(); v->g = (uint8_t)rand(); v->b = (uint8_t)rand(); v->a = (uint8_t)rand();
			}
			if (odd == 1 && !(rand() % 40)) tris[i].v[1] = tris[i].v[0];
		}
		memset(a, 0, sizeof a); memset(b, 0, sizeof b);
		roi_begin();
		const uint32_t n = plain ? otex_build_plain(a, &g) : otex_build(a, &g);
		roi_end();
		const uint32_t m = otex_build_plain(b, &g);
		if (n != m || memcmp(a, b, 3u * n * sizeof *a)) bad++;
	}
	printf(bad ? "ocean texture triangles: %d FAIL\n" : "ocean texture triangles: the same bits: ALL PASS\n", bad);
	return bad != 0;
}
