// bench_skin.c -- host correctness + relative-cost bench for the
// Build 10 skinning optimisation (Jak 1 New 3DS port, Phase 1).
//
// Loads the real village1-merc.j3dm, extracts sage-lod0 exactly as the
// device loader does, then runs Build 9's skinning path (verbatim
// extract, skin_old_extract.h) and the optimised path (skin_opt.h --
// the same header the device build includes) over the full 90 s idle
// cycle at 60 steps/s, diffing every skinned position:
//   - bitwise-identical float count
//   - max absolute deviation (metres)
//   - max ULP distance
// Also times both paths on the host (RELATIVE signal only; the device
// verdict is Nate's hardware run) and times composeBones alone to
// size its share of the timed region.
//
// Build: gcc -O2 -ffp-contract=off -std=gnu11 -o bench_skin bench_skin.c -lm
// Run:   ./bench_skin [path-to-village1-merc.j3dm]

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;

// Harness types, byte-identical to spike2-b9/source/main.c.
typedef struct { float position[3]; float texcoord[2]; float color[3]; } vertex;
typedef struct {
	float pos[3], normal[3], uv[2];
	u8 rgba[4], mats[3], pad;
	float weights[3];
} merc_vert;
typedef struct { u32 index_start, index_count; int32_t tex_id; u32 flags; int32_t eye_id; } merc_draw;

#define MERC_MAX_BONES 128
static merc_vert* merc_src = NULL;
static vertex* merc_dyn = NULL;
static u32 merc_vcount = 0;
static int merc_bones = 0;

static const float SAGE_POS[3] = { 32.6f, -0.52f, -19.2f };
static const float SAGE_YAW = 0.0997f;

#define GSPGPU_FlushDataCache(addr, size) ((void)0)

#include "skin_old_extract.h" // composeBones() + skinMerc(), verbatim from Build 9
#include "skin_opt.h"         // the optimised path (shared with the device build)

// Build 10's composeBones (hoisted products), verbatim from
// spike2-b10/source/main.c, macro-renamed to write bonesF so the
// bench can memcmp the two palettes frame by frame.
static float bonesF[MERC_MAX_BONES][16];
#define bones bonesF
#define composeBones composeBonesFast
#include "skin_new_compose_extract.h"
#undef bones
#undef composeBones

static u32 rd32(const u8* p)
{
	u32 v;
	memcpy(&v, p, 4);
	return v;
}

static int loadSage(const char* path)
{
	FILE* f = fopen(path, "rb");
	if (!f) { fprintf(stderr, "cannot open %s\n", path); return -1; }
	fseek(f, 0, SEEK_END);
	long fsize = ftell(f);
	fseek(f, 0, SEEK_SET);
	u8* buf = (u8*)malloc((size_t)fsize);
	if (!buf || fread(buf, 1, (size_t)fsize, f) != (size_t)fsize)
	{
		free(buf); fclose(f); return -1;
	}
	fclose(f);
	if (fsize < 12 || memcmp(buf, "J3DM", 4) != 0 || rd32(buf + 4) != 1)
	{
		free(buf); return -1;
	}
	u32 nmodels = rd32(buf + 8);
	size_t off = 12;
	int found = 0;
	for (u32 mi = 0; mi < nmodels && !found; mi++)
	{
		u16 name_len;
		memcpy(&name_len, buf + off, 2);
		off += 2;
		const char* name = (const char*)(buf + off);
		off += name_len;
		u32 max_bones = rd32(buf + off), vc = rd32(buf + off + 4);
		u32 ic = rd32(buf + off + 8), dc = rd32(buf + off + 12);
		off += 16;
		if ((size_t)name_len == 9 && memcmp(name, "sage-lod0", 9) == 0)
		{
			merc_src = (merc_vert*)malloc(sizeof(merc_vert) * vc);
			merc_dyn = (vertex*)malloc(sizeof(vertex) * vc);
			memcpy(merc_src, buf + off, sizeof(merc_vert) * vc);
			merc_vcount = vc;
			merc_bones = (int)max_bones + 1;
			found = 1;
		}
		off += sizeof(merc_vert) * vc + sizeof(u16) * ic + sizeof(merc_draw) * dc;
	}
	free(buf);
	return found ? 0 : -1;
}

static int32_t ulpDist(float a, float b)
{
	int32_t ia, ib;
	memcpy(&ia, &a, 4);
	memcpy(&ib, &b, 4);
	// Map to monotonic order so the difference is a ULP count.
	int32_t oa = ia < 0 ? INT32_MIN - ia : ia;
	int32_t ob = ib < 0 ? INT32_MIN - ib : ib;
	int64_t d = (int64_t)oa - (int64_t)ob;
	return (int32_t)(d < 0 ? -d : d);
}

static double nowMs(void)
{
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return ts.tv_sec * 1000.0 + ts.tv_nsec / 1e6;
}

int main(int argc, char** argv)
{
	const char* path = argc > 1 ? argv[1] : "../village1-merc.j3dm";
	if (loadSage(path) != 0)
	{
		fprintf(stderr, "sage-lod0 not loaded from %s\n", path);
		return 1;
	}
	int n = (int)merc_vcount;
	printf("sage-lod0: %d verts, %d bones\n", n, merc_bones);

	skinopt_layout L;
	if (skinopt_layout_build(&L, (const skinopt_srcvert*)merc_src, n) != 0)
	{
		fprintf(stderr, "layout build failed\n");
		return 1;
	}
	printf("buckets: 1-inf %d, 2-inf %d, 3-inf %d (sum %d)\n",
	       L.n1, L.n2, L.n3, L.n1 + L.n2 + L.n3);

	float* out = (float*)malloc(sizeof(float) * 3 * (size_t)n);
#ifdef SKINOPT_ASM
	float* outAsm = (float*)malloc(sizeof(float) * 3 * (size_t)n);
	long long asmFloats = 0, asmDiffs = 0;
#endif

	// W exactly as Build 9's skinMerc composes it.
	float W[16], Ry[16], Tp[16];
	mRotY(Ry, SAGE_YAW);
	mTrans(Tp, SAGE_POS[0], SAGE_POS[1], SAGE_POS[2]);
	mMul(W, Tp, Ry);

	long long totalFloats = 0, bitExact = 0;
	double maxAbs = 0.0;
	int32_t maxUlp = 0, maxUlpBig = 0;
	long long over1e5 = 0;
	long long boneFloats = 0, boneDiffs = 0;
	int frames = 0;
	for (double td = 0.0; td < 90.0; td += 1.0 / 60.0)
	{
		float t = (float)td;
		composeBones(t);     // Build 9 compose -> bones
		composeBonesFast(t); // Build 10 compose -> bonesF
		for (int i = 0; i < merc_bones * 16; i++)
		{
			boneFloats++;
			if (memcmp(&bones[0][0] + i, &bonesF[0][0] + i, 4) != 0)
				boneDiffs++;
		}
		skinMerc(); // old path -> merc_dyn (source vertex order)
		skinopt_frame(&L, &bonesF[0][0], merc_bones, W, out); // new path (bucket order)
#ifdef SKINOPT_ASM
		// The exact device combination: palette + asm buckets 1/2 +
		// C bucket 3. Must match the C path bit for bit.
		skinopt_palette(&bonesF[0][0], merc_bones, W);
		skinopt_buckets12_asm(&L, skinopt_pal, outAsm);
		skinopt_bucket3_c(&L, outAsm);
		for (int i = 0; i < 3 * n; i++)
		{
			asmFloats++;
			if (memcmp(&out[i], &outAsm[i], 4) != 0)
				asmDiffs++;
		}
#endif
		for (int s = 0; s < n; s++)
		{
			const float* op = merc_dyn[L.perm[s]].position;
			const float* np = out + 3 * s;
			for (int c = 0; c < 3; c++)
			{
				totalFloats++;
				if (memcmp(&op[c], &np[c], 4) == 0)
					bitExact++;
				double d = fabs((double)op[c] - (double)np[c]);
				if (d > maxAbs) maxAbs = d;
				if (d > 1e-5) over1e5++;
				int32_t u = ulpDist(op[c], np[c]);
				if (u > maxUlp) maxUlp = u;
				if (fabsf(op[c]) >= 0.05f && u > maxUlpBig) maxUlpBig = u;
			}
		}
		frames++;
	}
#ifdef SKINOPT_ASM
	printf("asm buckets 1+2 vs C: %lld floats compared, %lld differ\n", asmFloats, asmDiffs);
#endif
	printf("bone palettes: %lld floats compared, %lld differ (Build 10 compose vs Build 9)\n",
	       boneFloats, boneDiffs);
	printf("diff over %d frames (%lld position floats):\n", frames, totalFloats);
	printf("  bitwise identical: %lld (%.4f%%)\n", bitExact,
	       100.0 * (double)bitExact / (double)totalFloats);
	printf("  max abs deviation: %.3e m\n", maxAbs);
	printf("  floats off by >1e-5 m: %lld\n", over1e5);
	printf("  max ULP distance:  %d (all), %d (for |value| >= 0.05 m)\n",
	       (int)maxUlp, (int)maxUlpBig);

	// Host relative timing (NOT a device prediction): fixed t, many reps.
#ifdef SKINOPT_BENCH_NOTIME
	printf("timing skipped in this build\n");
	return 0;
#endif
	const int REPS = 3000;
	float tfix = 13.7f;
	double t0 = nowMs();
	for (int r = 0; r < REPS; r++)
	{
		composeBones(tfix);
		skinMerc();
	}
	double oldMs = (nowMs() - t0) / REPS;
	t0 = nowMs();
	for (int r = 0; r < REPS; r++)
	{
		composeBonesFast(tfix);
		skinopt_frame(&L, &bonesF[0][0], merc_bones, W, out);
	}
	double newMs = (nowMs() - t0) / REPS;
	t0 = nowMs();
	for (int r = 0; r < REPS; r++)
		composeBones(tfix);
	double compMs = (nowMs() - t0) / REPS;
	t0 = nowMs();
	for (int r = 0; r < REPS; r++)
		composeBonesFast(tfix);
	double compFastMs = (nowMs() - t0) / REPS;
	printf("host timing (relative only): old %.4f ms, new %.4f ms\n", oldMs, newMs);
	printf("  composeBones alone: old %.4f ms, hoisted %.4f ms\n", compMs, compFastMs);
	printf("host ratio old/new: %.2fx\n", oldMs / newMs);
	// Keep outputs live so nothing is optimised away.
	printf("checksum: %.6f %.6f\n", merc_dyn[0].position[0], out[0]);
	return 0;
}
