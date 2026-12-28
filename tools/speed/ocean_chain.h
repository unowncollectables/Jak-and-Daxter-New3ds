/* A DMA chain shaped like the one the game's draw-ocean sends (ocean-
 * texture.gc, ocean-mid.gc, ocean-near.gc and math-camera.gc give the
 * packets and constants), with made-up terrain: a camera 12 m above the
 * sea, the 6x6 grid of mid tiles, a ring of seam tables, 16 near tiles and
 * a smooth wave field. For the speed tests in this folder: no game data. */
#ifndef OCEAN_CHAIN_H
#define OCEAN_CHAIN_H
#include <math.h>
#include <stdint.h>
#include <string.h>

#define OC_EE_SIZE (2u << 20)
#define OC_GROUP 0x30000u
#define OC_WAVES 0x20000u  /* 4096 bytes: 32x32 heights */
#define OC_VERTS 0x21000u  /* 11 x 192 quadwords for the texture program */
#define OC_COLORS 0x2B000u
#define OC_TABLE 0x2D000u
static uint8_t oc_ee[OC_EE_SIZE] __attribute__((aligned(16)));
static uint32_t oc_at;
static void oc_w(uint32_t a, uint32_t v) { memcpy(oc_ee + a, &v, 4); }
static void oc_f(uint32_t a, float v) { memcpy(oc_ee + a, &v, 4); }
static void oc_qw(uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
	oc_w(oc_at, a); oc_w(oc_at + 4, b); oc_w(oc_at + 8, c); oc_w(oc_at + 12, d); oc_at += 16;
}
static void oc_v(float a, float b, float c, float d)
{
	oc_f(oc_at, a); oc_f(oc_at + 4, b); oc_f(oc_at + 8, c); oc_f(oc_at + 12, d); oc_at += 16;
}
static void oc_q64(uint64_t a, uint64_t b) { oc_qw((uint32_t)a, (uint32_t)(a >> 32), (uint32_t)b, (uint32_t)(b >> 32)); }
static void oc_cnt(uint32_t qwc, uint32_t v0, uint32_t v1) { oc_qw((1u << 28) | qwc, 0, v0, v1); }
static void oc_ref(uint32_t addr, uint32_t qwc, uint32_t v0, uint32_t v1) { oc_qw((3u << 28) | qwc, addr, v0, v1); }
#define OC_STCYCL(cl, wl) ((1u << 24) | ((wl) << 8) | (cl))
#define OC_UNPACK(num, imm) ((0x6Cu << 24) | ((num) << 16) | (imm))
#define OC_UNPACK8(num, imm) ((0x6Eu << 24) | ((num) << 16) | (imm))
#define OC_MSCALF(i) ((0x15u << 24) | (i))
#define OC_DIRECT(n) ((0x50u << 24) | (n))
/* giftag: nloop, eop, pre, prim, nreg, regs */
static void oc_tag(uint32_t nloop, uint32_t eop, uint32_t pre, uint32_t prim, uint32_t nreg, uint32_t regs)
{
	oc_qw(nloop | (eop << 15), (pre << 14) | (prim << 15) | (nreg << 28), regs, 0);
}
static uint64_t oc_tex0(uint32_t tbp, uint32_t tbw, uint32_t psm, uint32_t lw, uint32_t lh, uint32_t tcc, uint32_t cbp)
{
	return (uint64_t)tbp | ((uint64_t)tbw << 14) | ((uint64_t)psm << 20) | ((uint64_t)lw << 26) |
	       ((uint64_t)lh << 30) | ((uint64_t)tcc << 34) | ((uint64_t)cbp << 37);
}
#define OC_PAGE 200u
#define OC_ENV_TBP 0x900u
#define OC_ENV_CBP 0xA00u
static float oc_rot[4][4], oc_persp[4][4], oc_hmge[4], oc_ihmge[4], oc_hvdf[4], oc_trans[3], oc_corner[3];
static float oc_pfog, oc_camtemp[4][4];
static void oc_mul(float o[4][4], float a[4][4], float b[4][4])
{
	for (int i = 0; i < 4; i++)
		for (int j = 0; j < 4; j++)
			o[i][j] = a[i][0] * b[0][j] + a[i][1] * b[1][j] + a[i][2] * b[2][j] + a[i][3] * b[3][j];
}
static void oc_camera(float yaw, float pitch)
{
	const float d = 1024.f, f = 40960000.f, xr = tanf(0.5f * 11650.845f * 6.2831853f / 65536.f), yr = 0.75f * xr;
	const float mind = 100.f, maxd = 16760631.f, fs = 40960.f, fe = 819200.f, fmax = 255.f, fmin = 150.f;
	const float slope = d * (fmin - fmax) / (fe - fs), half = -0.5f * (maxd - mind), hs = half / (d * (f - d));
	memset(oc_persp, 0, sizeof oc_persp);
	oc_persp[0][0] = -(256.f / (xr * d)); oc_persp[1][1] = -(112.f / (yr * d));
	oc_persp[2][2] = (f + d) * hs; oc_persp[2][3] = slope / d; oc_persp[3][2] = -2.f * hs * f * d;
	const float hm[4] = {1.f / 1024.f, 1.f / 448.f, 1.f / half, 1.f / slope}, ih[4] = {1024.f, 448.f, half, slope};
	const float hv[4] = {2048.f, 2048.f, 0.5f * (maxd + mind), (fe * fmax - fs * fmin) / (fe - fs)};
	memcpy(oc_hmge, hm, 16); memcpy(oc_ihmge, ih, 16); memcpy(oc_hvdf, hv, 16);
	oc_pfog = slope;
	/* world to camera: yaw about y, then pitch about x; row vectors */
	const float cy = cosf(yaw), sy = sinf(yaw), cp = cosf(pitch), sp = sinf(pitch);
	float ry[4][4] = {{cy, 0, sy, 0}, {0, 1, 0, 0}, {-sy, 0, cy, 0}, {0, 0, 0, 1}};
	float rx[4][4] = {{1, 0, 0, 0}, {0, cp, sp, 0}, {0, -sp, cp, 0}, {0, 0, 0, 1}};
	oc_mul(oc_rot, ry, rx);
	oc_trans[0] = 1000.f; oc_trans[1] = 12.f * 4096.f; oc_trans[2] = -3000.f;
	for (int j = 0; j < 3; j++)
		oc_rot[3][j] = -(oc_trans[0] * oc_rot[0][j] + oc_trans[1] * oc_rot[1][j] + oc_trans[2] * oc_rot[2][j]);
	oc_mul(oc_camtemp, oc_rot, oc_persp);
	oc_corner[0] = -3.f * 3145728.f; oc_corner[1] = 0.f; oc_corner[2] = -3.f * 3145728.f;
}
static void oc_matrices(float x, float y, float z)
{
	float m[4][4], p[4][4];
	memcpy(m, oc_rot, sizeof m);
	for (int j = 0; j < 3; j++) m[3][j] = x * oc_rot[0][j] + y * oc_rot[1][j] + z * oc_rot[2][j] + oc_rot[3][j];
	oc_mul(p, m, oc_persp);
	oc_cnt(8, OC_STCYCL(4, 4), OC_UNPACK(8u, 0x8000u));
	for (int i = 0; i < 4; i++) oc_v(m[i][0], m[i][1], m[i][2], m[i][3]);
	for (int i = 0; i < 4; i++) oc_v(p[i][0], p[i][1], p[i][2], p[i][3]);
}
static int oc_in_view(float x, float z, float r) /* a sphere on the water */
{
	const float cz = x * oc_rot[0][2] + z * oc_rot[2][2] + oc_rot[3][2];
	const float cx = x * oc_rot[0][0] + z * oc_rot[2][0] + oc_rot[3][0];
	return cz > -r && fabsf(cx) < cz * 0.63f + r * 1.18f;
}
#define OC_PRIM_FAN 5u
#define OC_PRIM_STRIP 4u
#define OC_STQ 0x412u
static void oc_adgif(uint64_t tex0, uint64_t tex1, uint64_t alpha)
{
	oc_q64(tex0, 6); oc_q64(tex1, 0x14); oc_q64(0, 0x34); oc_q64(0, 8); oc_q64(alpha, 0x42);
}
static uint32_t oc_mid_tiles, oc_mid_env, oc_seams, oc_near;
static void oc_seam(float x, float z, int kind) /* kind 0..3: down, right, up, left table; 7 vertices, call 275 */
{
	static const float st[4][4] = {{0, 0, 1, 0}, {1, 0, 1, 0}, {0, 1, 1, 0}, {1, 1, 1, 0}};
	oc_matrices(x, 0.f, z);
	oc_cnt(9, OC_STCYCL(4, 4), OC_UNPACK(9u, 0x8008u));
	oc_qw(7, 0, 0, 0);
	for (int i = 0; i < 4; i++) oc_v(st[i][0], st[i][1], st[i][2], st[i][3]);
	for (int i = 0; i < 4; i++) oc_v(90.f + 5.f * (float)i, 110.f, 120.f, 128.f);
	oc_ref(OC_TABLE + 112u * (uint32_t)kind, 7, OC_STCYCL(4, 4), OC_UNPACK(7u, 0x8011u));
	oc_cnt(0, OC_STCYCL(4, 4), OC_MSCALF(275u));
	oc_seams++;
}
/* one frame; returns the chain's start */
static uint32_t ocean_chain(float yaw, float pitch, uint32_t seed)
{
	const float PI2 = 6.2831853f;
	memset(oc_ee + OC_GROUP, 0, OC_EE_SIZE - OC_GROUP);
	oc_camera(yaw, pitch);
	oc_mid_tiles = oc_mid_env = oc_seams = oc_near = 0;
	for (uint32_t y = 0; y < 32; y++)
		for (uint32_t x = 0; x < 32; x++)
			oc_f(OC_WAVES + 4u * (y * 32u + x),
			     1800.f * sinf(PI2 * (float)(x + seed) / 32.f) + 900.f * cosf(PI2 * (float)(2u * y + 3u * x) / 32.f));
	for (uint32_t i = 0; i < 192u * 11u; i++)
	{
		const uint32_t row = i / 64u, col = i % 64u;
		if (!(i & 1u)) /* a vertex is its colour, then its normal */
		{
			oc_f(OC_VERTS + 16u * i, 60.f + 40.f * sinf(PI2 * (float)(col + seed) / 32.f));
			oc_f(OC_VERTS + 16u * i + 4, 110.f + 30.f * cosf(PI2 * (float)(col + 3u * row) / 32.f));
			oc_f(OC_VERTS + 16u * i + 8, 120.f);
			/* w is 1 / (the normal's z - 1), as ocean-generate-verts has it (the reflection is
			   divided by it); the alpha is the program's own 0x80 */
			oc_f(OC_VERTS + 16u * i + 12, 1.f / (0.2f * cosf(PI2 * (float)row / 11.f) - 1.f));
			continue;
		}
		oc_f(OC_VERTS + 16u * i, 0.2f * sinf(PI2 * (float)(col + seed) / 32.f));
		oc_f(OC_VERTS + 16u * i + 4, 0.95f);
		oc_f(OC_VERTS + 16u * i + 8, 0.2f * cosf(PI2 * (float)row / 11.f));
		oc_f(OC_VERTS + 16u * i + 12, 0.f);
	}
	for (uint32_t i = 0; i < 52u * 49u; i++)
		oc_w(OC_COLORS + 4u * i, 0x80000000u | ((90u + i % 40u) << 16) | ((80u + i % 31u) << 8) | (30u + i % 17u));
	static const float table[4][28] = {
		{0,1,0,0, 1,0,0,0, 0,0,1,0, 0,0,.75f,.25f, 0,0,.5f,.5f, 0,0,.25f,.75f, 0,0,0,1},
		{0,0,1,0, 1,0,0,0, 0,1,0,0, 0,0,0,1, 0,.25f,0,.75f, 0,.5f,0,.5f, 0,1,0,0},
		{0,0,1,0, 0,0,0,1, 0,1,0,0, .25f,.75f,0,0, .5f,.5f,0,0, .75f,.25f,0,0, 1,0,0,0},
		{0,1,0,0, 0,0,0,1, 0,0,1,0, .25f,0,.75f,0, .5f,0,.5f,0, .75f,0,.25f,0, 1,0,0,0}};
	memcpy(oc_ee + OC_TABLE, table, sizeof table);
	for (uint32_t i = 0; i < 70u; i++)
	{
		oc_w(OC_GROUP + 16u * i, 2u << 28);
		oc_w(OC_GROUP + 16u * i + 4, i + 1u < 70u ? OC_GROUP + 16u * (i + 1u) : 0x2F000u);
	}
	oc_w(0x2F000u, 7u << 28); oc_w(0x2F004u, 0); oc_w(0x2F008u, 0); oc_w(0x2F00Cu, 0);
	oc_at = 0x40000u;
	/* ---- bucket 4 ---- */
	oc_w(OC_GROUP + 16u * 4u + 4, oc_at);
	oc_cnt(9, 0, OC_DIRECT(9u)); /* the ocean page's draw environment, with the envmap's adgif */
	oc_tag(8, 1, 0, 0, 1, 0xE);
	oc_q64(((uint64_t)127u << 16) | ((uint64_t)127u << 48), 0x40);
	oc_q64(0, 0x18);
	oc_q64((uint64_t)OC_PAGE | (2ull << 16), 0x4C);
	oc_q64((1u << 16) | (1u << 17), 0x47);
	oc_q64(oc_tex0(OC_ENV_TBP, 1, 0x13, 6, 6, 1, OC_ENV_CBP), 6);
	oc_q64(0x60, 0x14); oc_q64(0, 8); oc_q64(0, 0x42);
	oc_cnt(0, 3u << 24, (2u << 24) | 0xC0u);
	oc_cnt(7, OC_STCYCL(4, 4), OC_UNPACK(7u, 985u));
	oc_tag(66, 1, 1, OC_PRIM_STRIP | (1u << 3) | (1u << 4), 3, 0x512);
	oc_qw(384, 583, 384, 583); oc_qw(782, 881, 782, 881); /* (as integers: the PC program keeps its own buffers) */
	oc_v(0.f, 0.f, 1048575.94f, 0.f); oc_v(4.f, 8.f, 12.f, 16.f); oc_v(0.5f, 0.5f, 0.f, 0.f);
	oc_v(-oc_rot[0][2], -oc_rot[1][2], -oc_rot[2][2], 0.f);
	for (uint32_t k = 0; k < 11u; k++)
	{
		oc_ref(OC_VERTS + 3072u * k, 192, OC_STCYCL(4, 4), OC_UNPACK(192u, 0x8000u));
		oc_cnt(0, 0, OC_MSCALF(k ? 2u : 0u));
	}
	oc_cnt(0, 0, OC_MSCALF(4u));
	/* the mid ocean */
	oc_cnt(0, 3u << 24, (2u << 24) | 0x76u);
	oc_cnt(36, OC_STCYCL(4, 4), OC_UNPACK(36u, 0x2DDu));
	oc_v(oc_hmge[0], oc_hmge[1], oc_hmge[2], oc_hmge[3]);
	oc_v(oc_ihmge[0], oc_ihmge[1], oc_ihmge[2], oc_ihmge[3]);
	oc_v(oc_hvdf[0], oc_hvdf[1], oc_hvdf[2], oc_hvdf[3]);
	oc_v(oc_pfog, 150.f, 255.f, 3072.f);
	oc_v(0.5f, 0.5f, 0.f, 393216.f); oc_v(0.5f, 0.5f, 1.f, 0.f);
	const uint32_t IIP = 1u << 3, TME = 1u << 4, FGE = 1u << 5, ABE = 1u << 6;
	oc_tag(4, 1, 1, OC_PRIM_FAN | IIP | TME | FGE, 3, OC_STQ);
	oc_tag(4, 1, 1, OC_PRIM_FAN | IIP | TME | ABE, 3, OC_STQ);
	const uint64_t page_tex0 = oc_tex0(OC_PAGE * 32u, 2, 0, 7, 7, 1, 0);
	const uint64_t env_tex0 = oc_tex0(OC_ENV_TBP, 1, 0x13, 6, 6, 1, OC_ENV_CBP);
	oc_tag(5, 0, 0, 0, 1, 0xE); oc_adgif(page_tex0, 0x60, 0);
	oc_tag(18, 0, 1, OC_PRIM_STRIP | IIP | TME | FGE, 3, OC_STQ);
	oc_tag(18, 1, 1, OC_PRIM_STRIP | IIP | TME | FGE, 3, OC_STQ);
	oc_tag(5, 0, 0, 0, 1, 0xE); oc_adgif(env_tex0, 0x60, 2u << 2 | 1u << 4 | 1u << 6);
	oc_tag(18, 1, 1, OC_PRIM_STRIP | IIP | TME | ABE, 3, OC_STQ);
	oc_v(100.f, 96.f, 90.f, 128.f);
	static const uint32_t idx[8][3] = {{63,84,66},{54,72,57},{45,60,48},{36,48,39},{27,36,30},{18,24,21},{9,12,12},{0,0,3}};
	for (int i = 0; i < 8; i++) oc_qw(idx[i][0], idx[i][1], idx[i][2], 0);
	oc_v(0, 0, 0, 1); oc_v(393216.f, 0, 0, 1); oc_v(0, 0, 393216.f, 1); oc_v(393216.f, 0, 393216.f, 1);
	oc_cnt(0, OC_STCYCL(4, 4), OC_MSCALF(0u));
	for (uint32_t i = 0; i < 6; i++)
		for (uint32_t j = 0; j < 6; j++)
		{
			const float x = oc_corner[0] + 3145728.f * (float)j, z = oc_corner[2] + 3145728.f * (float)i;
			const float cx = x + 1572864.f, cz = z + 1572864.f, r = 2224366.f;
			if (!oc_in_view(cx, cz, r)) continue;
			oc_matrices(x, 0.f, z);
			uint32_t c = OC_COLORS + (416u * i + 8u * j) * 4u;
			for (uint32_t k = 0; k < 9u; k++, c += 208u)
				oc_ref(c & ~15u, 3, OC_STCYCL(4, 4), OC_UNPACK8(12u, ((12u * k + 8u) & 0x3FFu) | 0xC000u));
			oc_cnt(1, OC_STCYCL(4, 2), OC_UNPACK8(2u, 0xC074u));
			/* mid-camera-masks: the subtiles within the near ocean are left out */
			uint8_t mask[16] = {0};
			for (uint32_t sz = 0; sz < 8u; sz++)
				for (uint32_t sx = 0; sx < 8u; sx++)
				{
					const float px = x + 393216.f * ((float)sx + 0.5f) - oc_trans[0];
					const float pz = z + 393216.f * ((float)sz + 0.5f) - oc_trans[2];
					if (px * px + pz * pz < 393216.f * 393216.f) mask[sz] |= (uint8_t)(1u << sx);
				}
			memcpy(oc_ee + oc_at, mask, 16); oc_at += 16;
			const float dist = sqrtf((cx - oc_trans[0]) * (cx - oc_trans[0]) + (cz - oc_trans[2]) * (cz - oc_trans[2])) - r;
			const int env = dist < 786432.f;
			oc_cnt(0, OC_STCYCL(4, 4), OC_MSCALF(env ? 73u : 46u));
			oc_mid_tiles++; oc_mid_env += (uint32_t)env;
		}
	oc_cnt(0, OC_MSCALF(41u), 0x13u << 24);
	oc_cnt(0, OC_MSCALF(43u), 0x13u << 24);
	oc_cnt(4, OC_STCYCL(4, 4), OC_UNPACK(4u, 0x2FDu));
	oc_v(0, 0, 0, 1); oc_v(393216.f, 0, 0, 1); oc_v(0, 0, 393216.f, 1); oc_v(393216.f, 0, 393216.f, 1);
	for (int i = -2; i <= 1; i++)
		for (int j = -2; j <= 1; j++)
		{
			const float x = 393216.f * (float)j, z = 393216.f * (float)i;
			const int edge = i == -2 || i == 1 || j == -2 || j == 1;
			if (!edge || !oc_in_view(x + 196608.f, z + 196608.f, 278045.7f)) continue;
			oc_seam(x, z, i == -2 ? 0 : i == 1 ? 2 : j == -2 ? 1 : 3);
		}
	oc_cnt(0, OC_MSCALF(41u), 0x13u << 24);
	oc_qw(2u << 28, OC_GROUP + 16u * 5u, 0, 0);
	/* ---- bucket 63: the near ocean ---- */
	oc_w(OC_GROUP + 16u * 63u + 4, oc_at);
	oc_cnt(2, 0, OC_DIRECT(2u));
	oc_tag(1, 1, 0, 0, 1, 0xE);
	oc_q64(1u | (1u << 12) | (1u << 16) | (2u << 17), 0x47);
	oc_cnt(0, 3u << 24, (2u << 24) | 0x10u);
	oc_cnt(36, OC_STCYCL(4, 4), OC_UNPACK(36u, 0x3B7u));
	oc_v(oc_hmge[0], oc_hmge[1], oc_hmge[2], oc_hmge[3]);
	oc_v(oc_ihmge[0], oc_ihmge[1], oc_ihmge[2], oc_ihmge[3]);
	oc_v(oc_hvdf[0], oc_hvdf[1], oc_hvdf[2], oc_hvdf[3]);
	oc_v(oc_pfog, 150.f, 255.f, 3072.f);
	oc_v(0.5f, 0.5f, 0.f, 0.000010172526f); oc_v(0.5f, 0.5f, 1.f, 128.f);
	oc_v(12288.f, 0.125f, 2.f, 0.03125f); oc_v(2.f, 255.f, 3.f, 0.0078125f);
	oc_tag(4, 1, 1, OC_PRIM_FAN | IIP | TME | FGE | ABE, 3, OC_STQ);
	oc_tag(4, 1, 1, OC_PRIM_FAN | IIP | TME | ABE, 3, OC_STQ);
	oc_tag(4, 1, 1, OC_PRIM_FAN | IIP | TME | ABE, 3, OC_STQ);
	oc_tag(5, 0, 0, 0, 1, 0xE); oc_adgif(page_tex0, 0x60, 1u << 2 | 1u << 6);
	oc_tag(18, 1, 1, OC_PRIM_STRIP | IIP | TME | FGE | ABE, 3, OC_STQ);
	oc_tag(5, 0, 0, 0, 1, 0xE); oc_adgif(env_tex0, 0x60, 2u << 2 | 1u << 4 | 1u << 6);
	oc_tag(18, 1, 1, OC_PRIM_STRIP | IIP | TME | ABE, 3, OC_STQ);
	oc_v(100.f, 96.f, 90.f, 128.f);
	oc_tag(2, 1, 0, 0, 1, 0xE);
	oc_q64(page_tex0, 6); oc_q64(0x00FFFFFF00080000ull, 0x4C);
	oc_tag(18, 1, 1, OC_PRIM_STRIP | IIP | TME | ABE, 3, OC_STQ);
	oc_tag(1, 1, 0, 0, 1, 0xE); oc_q64(0x80000u, 0x4C);
	static const uint32_t nidx[4][2] = {{81, 189}, {54, 162}, {27, 135}, {0, 108}};
	for (int i = 0; i < 4; i++) oc_qw(nidx[i][0], nidx[i][1], 0, 0);
	oc_ref(OC_WAVES, 128, OC_STCYCL(4, 4), OC_UNPACK(128u, 0x20u));
	oc_ref(OC_WAVES + 2048u, 128, OC_STCYCL(4, 4), OC_UNPACK(128u, 0xA0u));
	oc_cnt(0, OC_MSCALF(0u), 5u << 24);
	for (int i = -4; i < 4; i++)
		for (int j = -4; j < 4; j++)
		{
			const float x = 98304.f * (float)j, z = 98304.f * (float)i;
			if (!oc_in_view(x + 49152.f, z + 49152.f, 69511.f)) continue;
			const uint32_t a = (uint32_t)j & 3u, b = (uint32_t)i & 3u;
			oc_matrices(x, 0.f, z);
			oc_cnt(8, OC_STCYCL(4, 4), OC_UNPACK(8u, 0x8008u));
			oc_qw(0, 0, 0, 0); oc_qw(0, 0, 0, 0);
			oc_qw(b * 64u + a * 2u, b * 64u + ((a + 1u) & 3u) * 2u, ((b + 1u) & 3u) * 64u + a * 2u,
			      ((b + 1u) & 3u) * 64u + ((a + 1u) & 3u) * 2u);
			oc_v(0.25f * (float)a, 0.25f * (float)b, 1.f, 0.f);
			for (int k = 0; k < 4; k++) oc_v(60.f + 4.f * (float)k, 90.f, 100.f, 60.f + 10.f * (float)k);
			oc_cnt(0, OC_MSCALF(39u), 5u << 24);
			oc_near++;
		}
	oc_qw(2u << 28, OC_GROUP + 16u * 64u, 0, 0);
	return OC_GROUP;
}
#endif
