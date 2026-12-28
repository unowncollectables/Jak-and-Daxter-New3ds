/* What native-ocean.inc has the PICA draw for the ocean's texture, worked
 * out on the CPU (pixel centres, perspective-correct interpolation,
 * bilinear filter, the combiner), to compare with the GS model's picture of
 * the same batch (gs_otex_gpu.check): chain_bench.c prints the difference.
 * `shift` is how far the window is moved, in pixels: the GS samples a pixel
 * at its corner, the PICA at its middle. A negative shift is what the port
 * does: OTEX_SHIFT, with otex_corner's texture coordinates. */
#include <math.h>
#include <string.h>
#include "otex_corner.h"
static uint32_t oc_gpu_px[128 * 128];
static float oc_f255(uint32_t c, int k) { return (float)((c >> (8 * k)) & 0xFFu); }
static uint32_t oc_gpu_texel(const gs_otex_gpu* g, int x, int y)
{
	const int w = (int)g->tw, h = (int)g->th;
	x = (g->clamp & 3u) ? (x < 0 ? 0 : x >= w ? w - 1 : x) : (x & (w - 1));
	y = ((g->clamp >> 2) & 3u) ? (y < 0 ? 0 : y >= h ? h - 1 : y) : (y & (h - 1));
	return g->src[y * w + x];
}
/* mean difference per channel against g->check, in 0..255 steps */
static void oc_gpu_compare(const gs_otex_gpu* g, float shift, float alpha_scale, double mean[4])
{
	memset(oc_gpu_px, 0, sizeof oc_gpu_px);
	const float ox = (float)(g->xyoffset & 0xFFFFu), oy = (float)((g->xyoffset >> 32) & 0xFFFFu);
	const int fst = (int)((g->prim >> 8) & 1u), decal = ((g->tex0 >> 35) & 3u) == 1u;
	const int linear = (int)((g->tex1 >> 5) & 1u), tcc = (int)((g->tex0 >> 34) & 1u);
	for (uint32_t i = 0; i < g->count; i++)
	{
		const gs_otex_vert* v = g->tris[i].v;
		float x[3], y[3], q[3], s[3], t[3];
		for (int k = 0; k < 3; k++)
		{
			x[k] = ((float)v[k].x - ox) / 16.f; y[k] = ((float)v[k].y - oy) / 16.f;
			q[k] = fst ? 1.f : v[k].q;
			s[k] = fst ? (float)v[k].u / 16.f / (float)g->tw : v[k].s;
			t[k] = fst ? (float)v[k].v / 16.f / (float)g->th : v[k].t;
		}
		const float move = shift < 0.f ? OTEX_SHIFT : shift;
		if (shift < 0.f) otex_corner(x, y, s, t, q);
		for (int k = 0; k < 3; k++) { x[k] += move; y[k] += move; }
		const float area = (x[1] - x[0]) * (y[2] - y[0]) - (y[1] - y[0]) * (x[2] - x[0]);
		if (area == 0.f) continue;
		const int x0 = (int)floorf(fminf(x[0], fminf(x[1], x[2]))), x1 = (int)ceilf(fmaxf(x[0], fmaxf(x[1], x[2])));
		const int y0 = (int)floorf(fminf(y[0], fminf(y[1], y[2]))), y1 = (int)ceilf(fmaxf(y[0], fmaxf(y[1], y[2])));
		for (int py = y0 < 0 ? 0 : y0; py < y1 && py < (int)g->h; py++)
			for (int px = x0 < 0 ? 0 : x0; px < x1 && px < (int)g->w; px++)
			{
				const float cx = (float)px + 0.5f, cy = (float)py + 0.5f;
				float l[3];
				int in = 1;
				for (int k = 0; k < 3; k++)
				{
					const int a = (k + 1) % 3, b = (k + 2) % 3;
					l[k] = ((x[b] - x[a]) * (cy - y[a]) - (y[b] - y[a]) * (cx - x[a])) / area;
					in &= l[k] >= 0.f;
				}
				if (!in) continue;
				const float iq = l[0] * q[0] + l[1] * q[1] + l[2] * q[2];
				const float u = (l[0] * s[0] + l[1] * s[1] + l[2] * s[2]) / iq * (float)g->tw - (linear ? 0.5f : 0.f);
				const float w = (l[0] * t[0] + l[1] * t[1] + l[2] * t[2]) / iq * (float)g->th - (linear ? 0.5f : 0.f);
				const int ix = (int)floorf(u), iy = (int)floorf(w);
				const float fx = linear ? u - (float)ix : 0.f, fy = linear ? w - (float)iy : 0.f;
				const uint32_t c[4] = {oc_gpu_texel(g, ix, iy), oc_gpu_texel(g, ix + 1, iy), oc_gpu_texel(g, ix, iy + 1),
				                       oc_gpu_texel(g, ix + 1, iy + 1)};
				uint32_t out = 0;
				for (int k = 0; k < 4; k++)
				{
					const float tx = (oc_f255(c[0], k) * (1.f - fx) + oc_f255(c[1], k) * fx) * (1.f - fy) +
					                 (oc_f255(c[2], k) * (1.f - fx) + oc_f255(c[3], k) * fx) * fy;
					const uint8_t* vc[3] = {&v[0].r, &v[1].r, &v[2].r};
					/* the PICA interpolates colours with the perspective too */
					const float col = (l[0] * q[0] * vc[0][k] + l[1] * q[1] * vc[1][k] + l[2] * q[2] * vc[2][k]) / iq;
					float r = decal ? tx : tx * col * 2.f / 255.f;
					if (k == 3) r = (tcc ? r : decal ? col * 2.f : col * 2.f) * alpha_scale;
					out |= (uint32_t)(r < 0.f ? 0.f : r > 255.f ? 255.f : r + 0.5f) << (8 * k);
				}
				oc_gpu_px[py * 128 + px] = out;
			}
	}
	for (int k = 0; k < 4; k++) mean[k] = 0;
	for (uint32_t y = 0; y < g->h; y++)
		for (uint32_t x = 0; x < g->w; x++)
			for (int k = 0; k < 4; k++)
				mean[k] += fabs((double)oc_f255(oc_gpu_px[y * 128 + x], k) - oc_f255(g->check[y * g->w + x], k)) / (g->w * g->h);
}
