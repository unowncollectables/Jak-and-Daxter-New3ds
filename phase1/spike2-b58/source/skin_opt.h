// skin_opt.h -- optimised merc skinning path (Jak 1 New 3DS port, Phase 1).
//
// Written for Build 10 as a pure optimisation of Build 9's skinMerc():
// same scene, same bone matrices (composeBones is unchanged), same
// output values up to float rounding in the matrix composition (see
// phase1/merc/skin-optimisation.md for the host diff evidence).
//
// What changed vs Build 9, and why (Build 9 measured 2.237 ms/frame for
// sage-lod0's 4,156 verts at 804 MHz = ~433 cycles/vertex):
//   1. Load-time layout conversion. Build 9 streamed the 52 B AoS
//      source record per vertex per frame (216 KB), re-testing every
//      weight against 0.0f and re-deriving uv/colour (three float
//      DIVIDES per vertex for rgba/255) every frame. Here the source
//      is converted ONCE at load into bucket-ordered structure-of-
//      arrays form: bind positions in one tight float stream, and
//      per-influence-count buckets (1/2/3 nonzero weights, stored in
//      the original k order so accumulation order is preserved).
//      uv/colour never change; the caller writes them once at load
//      (using layout->perm to place them) and per frame only the
//      12 B position of each vertex is produced.
//   2. Precomposed 3x4 palette. Build 9 applied the model->world
//      matrix W to every skinned vertex (18 flops/vertex). Here
//      pal[i] = (W * B[i]) rows 0..2 is composed once per frame
//      (75 bones x 48 mults -- noise) and the vertex loops consume
//      12-float matrices directly: denser in cache (48 B vs 64 B per
//      bone; the whole 75-bone palette is 3.6 KB, L1-resident) and
//      one transform per influence with no second pass.
//   3. Bucket loops have no branches and no zero-weight tests; the
//      1-influence bucket (61% of sage-lod0, all weights exactly 1.0)
//      is a single matrix transform per vertex.
//   4. Vertex order is permuted to bucket order at load (the caller
//      remaps the index buffer with the same permutation), so both
//      the position reads and the position writes stream linearly.
//      The caller's dynamic position buffer is 12 B/vertex (49.9 KB
//      for sage-lod0) instead of the 32 B interleaved record
//      (133 KB), so the per-frame data-cache flush covers ~2.7x
//      fewer bytes; uv/colour live in a separate static buffer that
//      is flushed once at load.
//
// The arithmetic per influence keeps Build 9's expression shape
// (w * (M0 x + M1 y + M2 z + M3) per row, accumulated in k order);
// the only rounding difference vs Build 9 is that W is folded into
// the palette before the blend instead of applied after it. The host
// bench (bench_skin.c) diffs old vs new over the full 90 s idle
// cycle: max deviation is at float-ULP scale (see the work log).

#ifndef SKIN_OPT_H
#define SKIN_OPT_H

#include <stdlib.h>
#include <string.h>

// Source vertex record: byte-identical to the harness's merc_vert
// (J3DM v1 OutVert, 52 B). The includer passes its own array cast to
// this type; the static assert pins the layout.
typedef struct {
	float pos[3], normal[3], uv[2];
	unsigned char rgba[4], mats[3], pad;
	float weights[3];
} skinopt_srcvert;
typedef char skinopt_srcvert_must_be_52[(sizeof(skinopt_srcvert) == 52) ? 1 : -1];

#define SKINOPT_MAX_BONES 128

typedef struct {
	int n;                    // vertex count
	int n1, n2, n3;           // bucket sizes; segments in output order:
	                          // [0, n1) 1-influence, [n1, n1+n2) 2, rest 3
	float* pos;               // 3n bind positions, bucket order
	unsigned char* b1;        // n1 bone indices
	float* w1;                // n1 weights
	unsigned char* b2;        // 2*n2 bone indices (k order per vertex)
	float* w2;                // 2*n2 weights
	unsigned char* b3;        // 3*n3 bone indices
	float* w3;                // 3*n3 weights
	int* perm;                // perm[new_slot] = source vertex index
	int b1_unit;              // Lane C round 2: 1 iff every bucket-1
	                          // weight is exactly 1.0f (unit asm path)
	// Build 24 (skinning round 3, phase1/skinning-r3/): run tables
	// over the (optionally bone-sorted) segment order, built by
	// skinopt_layout_sort_runs(). One run = a maximal consecutive
	// span of vertices sharing one bone key; the run loops hoist
	// the palette load out of the per-vertex loop. has_runs = 0
	// means "no tables" and the caller must use the round-2 path.
	int nruns1; unsigned char* r1_bone; int* r1_len;
	int nruns2; unsigned char* r2_a; unsigned char* r2_b; int* r2_len;
	int nruns3; unsigned char* r3_a; unsigned char* r3_b;
	unsigned char* r3_c; int* r3_len;
	int has_runs;
} skinopt_layout;

static void skinopt_layout_free(skinopt_layout* L)
{
	if (!L) return;
	free(L->pos); free(L->b1); free(L->w1); free(L->b2); free(L->w2);
	free(L->b3); free(L->w3); free(L->perm);
	free(L->r1_bone); free(L->r1_len);
	free(L->r2_a); free(L->r2_b); free(L->r2_len);
	free(L->r3_a); free(L->r3_b); free(L->r3_c); free(L->r3_len);
	memset(L, 0, sizeof(*L));
}

// Build the layout from n source verts. Returns 0 on success.
// Nonzero weights are collected in original k order (Build 9's loop
// skipped w == 0.0f entries in k order; the same subsequence is what
// gets accumulated here, in the same order).
static int skinopt_layout_build(skinopt_layout* L, const skinopt_srcvert* src, int n)
{
	memset(L, 0, sizeof(*L));
	L->n = n;
	for (int i = 0; i < n; i++)
	{
		int c = (src[i].weights[0] != 0.0f) + (src[i].weights[1] != 0.0f) +
		        (src[i].weights[2] != 0.0f);
		if (c == 1) L->n1++;
		else if (c == 2) L->n2++;
		else if (c == 3) L->n3++;
		else return -1; // a vertex with no influences has no defined image
	}
	L->pos = (float*)malloc(sizeof(float) * 3 * (size_t)n);
	L->b1 = (unsigned char*)malloc((size_t)(L->n1 > 0 ? L->n1 : 1));
	L->w1 = (float*)malloc(sizeof(float) * (size_t)(L->n1 > 0 ? L->n1 : 1));
	L->b2 = (unsigned char*)malloc((size_t)(L->n2 > 0 ? 2 * L->n2 : 1));
	L->w2 = (float*)malloc(sizeof(float) * (size_t)(L->n2 > 0 ? 2 * L->n2 : 1));
	L->b3 = (unsigned char*)malloc((size_t)(L->n3 > 0 ? 3 * L->n3 : 1));
	L->w3 = (float*)malloc(sizeof(float) * (size_t)(L->n3 > 0 ? 3 * L->n3 : 1));
	L->perm = (int*)malloc(sizeof(int) * (size_t)n);
	if (!L->pos || !L->b1 || !L->w1 || !L->b2 || !L->w2 || !L->b3 || !L->w3 || !L->perm)
	{
		skinopt_layout_free(L);
		return -2;
	}
	L->b1_unit = 1; // cleared below if any bucket-1 weight != 1.0f
	int s1 = 0, s2 = 0, s3 = 0;
	for (int i = 0; i < n; i++)
	{
		int cnt = (src[i].weights[0] != 0.0f) + (src[i].weights[1] != 0.0f) +
		          (src[i].weights[2] != 0.0f);
		int slot;
		if (cnt == 1) slot = s1++;
		else if (cnt == 2) slot = L->n1 + s2++;
		else slot = L->n1 + L->n2 + s3++;
		L->perm[slot] = i;
		L->pos[3 * slot + 0] = src[i].pos[0];
		L->pos[3 * slot + 1] = src[i].pos[1];
		L->pos[3 * slot + 2] = src[i].pos[2];
		int r = 0;
		for (int k = 0; k < 3; k++)
		{
			float w = src[i].weights[k];
			if (w == 0.0f)
				continue;
			if (cnt == 1)
			{
				L->b1[slot] = src[i].mats[k];
				L->w1[slot] = w;
				if (w != 1.0f)
					L->b1_unit = 0;
			}
			else if (cnt == 2)
			{
				int j = (slot - L->n1) * 2 + r;
				L->b2[j] = src[i].mats[k];
				L->w2[j] = w;
			}
			else
			{
				int j = (slot - L->n1 - L->n2) * 3 + r;
				L->b3[j] = src[i].mats[k];
				L->w3[j] = w;
			}
			r++;
		}
	}
	return 0;
}

// Build 30: the bucket stage is OUT. Two hardware data sets
// convicted it (phase1/hardware-verdict-build5.md: lavatube B25
// flat-to-worse, village1 B29 flat -- bucket dominant for 11/13
// mercs at 3-8x sub_walk, in the same 0.43-0.78 ms band the
// round-2 loops already read in Builds 19/20). With the stage
// off, skinopt_layout_sort_runs() is a no-op: the layout stays
// in source order, has_runs stays 0, and skinChar runs the
// round-2 dispatch exactly as Build 23 shipped it. The walk
// stage (stage 2) is untouched -- its gains are proven on both
// levels. The sort/run code below stays in the tree behind this
// flag for the record (and the host gate still exercises it);
// flipping the flag to 1 restores the Build 24-29 behaviour.
#ifndef SKINOPT_R3_BUCKET
#define SKINOPT_R3_BUCKET 0
#endif

// Build 24 (skinning round 3): bone-sort each bucket segment by
// its bone key, then build the run tables the run loops consume.
// Adapted from skinning-r3/skin_r3.h (skinr3_build, sort=1) to
// operate on skinopt_layout directly. Sorting permutes pos/bone/
// weight/perm together within each segment; the caller places
// static attributes and remaps indices through perm AFTER this
// call, so any within-segment order stays consistent. Bit-exact:
// no arithmetic is touched, only the visit order (the gate,
// skinning-r3/bench_r3.c, memcmp-verifies the run loops against
// the unsorted C buckets over the whole cast). If the sort's
// scratch allocation fails the layout is left in source order and
// the run tables are still built over it (shorter runs, same
// values); if the table allocation fails, has_runs stays 0 and
// the caller keeps the round-2 path.
static void skinopt_r3_sort_idx(int* idx, int m, const unsigned char* key0,
                                const unsigned char* key1, const unsigned char* key2)
{
	int* tmp = (int*)malloc(sizeof(int) * (size_t)(m > 0 ? m : 1));
	if (!tmp) return;
	const unsigned char* keys[3] = { key2, key1, key0 }; // LSD first
	for (int pass = 0; pass < 3; pass++)
	{
		const unsigned char* k = keys[pass];
		int cnt[256] = { 0 };
		for (int i = 0; i < m; i++) cnt[k ? k[idx[i]] : 0]++;
		int sum = 0;
		for (int i = 0; i < 256; i++) { int c = cnt[i]; cnt[i] = sum; sum += c; }
		for (int i = 0; i < m; i++) tmp[cnt[k ? k[idx[i]] : 0]++] = idx[i];
		memcpy(idx, tmp, sizeof(int) * (size_t)m);
	}
	free(tmp);
}

static void skinopt_layout_sort_runs(skinopt_layout* L)
{
#if !SKINOPT_R3_BUCKET
	// Build 30: bucket stage out (see the flag block above).
	// Source order, no run tables; the round-2 dispatch in
	// skinChar is the whole bucket story again.
	L->has_runs = 0;
	(void)L;
	return;
#endif
	int n = L->n;
	int* idx = (int*)malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
	float* npos = (float*)malloc(sizeof(float) * 3 * (size_t)(n > 0 ? n : 1));
	int* nperm = (int*)malloc(sizeof(int) * (size_t)(n > 0 ? n : 1));
	if (idx && npos && nperm)
	{
		// bucket 1 segment [0, n1): key = b1[slot]
		{
			int m = L->n1;
			for (int i = 0; i < m; i++) idx[i] = i;
			skinopt_r3_sort_idx(idx, m, L->b1, NULL, NULL);
			unsigned char* nb = (unsigned char*)malloc((size_t)(m > 0 ? m : 1));
			float* nw = (float*)malloc(sizeof(float) * (size_t)(m > 0 ? m : 1));
			if (nb && nw)
			{
				for (int s = 0; s < m; s++)
				{
					int o = idx[s];
					memcpy(npos + 3 * s, L->pos + 3 * o, 3 * sizeof(float));
					nb[s] = L->b1[o]; nw[s] = L->w1[o]; nperm[s] = L->perm[o];
				}
				memcpy(L->pos, npos, 3 * sizeof(float) * (size_t)m);
				memcpy(L->b1, nb, (size_t)m); memcpy(L->w1, nw, sizeof(float) * (size_t)m);
				memcpy(L->perm, nperm, sizeof(int) * (size_t)m);
			}
			free(nb); free(nw);
		}
		// bucket 2 segment [n1, n1+n2): key = (b2[2j], b2[2j+1])
		{
			int m = L->n2, base = L->n1;
			for (int i = 0; i < m; i++) idx[i] = i;
			unsigned char* ka = (unsigned char*)malloc((size_t)(m > 0 ? m : 1));
			unsigned char* kb = (unsigned char*)malloc((size_t)(m > 0 ? m : 1));
			if (ka && kb)
			{
				for (int i = 0; i < m; i++) { ka[i] = L->b2[2 * i]; kb[i] = L->b2[2 * i + 1]; }
				skinopt_r3_sort_idx(idx, m, ka, kb, NULL);
				unsigned char* nb = (unsigned char*)malloc((size_t)(m > 0 ? 2 * m : 1));
				float* nw = (float*)malloc(sizeof(float) * (size_t)(m > 0 ? 2 * m : 1));
				if (nb && nw)
				{
					for (int s = 0; s < m; s++)
					{
						int o = idx[s];
						memcpy(npos + 3 * (base + s), L->pos + 3 * (base + o), 3 * sizeof(float));
						nb[2 * s] = L->b2[2 * o]; nb[2 * s + 1] = L->b2[2 * o + 1];
						nw[2 * s] = L->w2[2 * o]; nw[2 * s + 1] = L->w2[2 * o + 1];
						nperm[base + s] = L->perm[base + o];
					}
					memcpy(L->pos + 3 * base, npos + 3 * base, 3 * sizeof(float) * (size_t)m);
					memcpy(L->b2, nb, 2 * (size_t)m); memcpy(L->w2, nw, sizeof(float) * 2 * (size_t)m);
					memcpy(L->perm + base, nperm + base, sizeof(int) * (size_t)m);
				}
				free(nb); free(nw);
			}
			free(ka); free(kb);
		}
		// bucket 3 segment [n1+n2, n): key = (b3[3j], b3[3j+1], b3[3j+2])
		{
			int m = L->n3, base = L->n1 + L->n2;
			for (int i = 0; i < m; i++) idx[i] = i;
			unsigned char* ka = (unsigned char*)malloc((size_t)(m > 0 ? m : 1));
			unsigned char* kb = (unsigned char*)malloc((size_t)(m > 0 ? m : 1));
			unsigned char* kc = (unsigned char*)malloc((size_t)(m > 0 ? m : 1));
			if (ka && kb && kc)
			{
				for (int i = 0; i < m; i++) { ka[i] = L->b3[3 * i]; kb[i] = L->b3[3 * i + 1]; kc[i] = L->b3[3 * i + 2]; }
				skinopt_r3_sort_idx(idx, m, ka, kb, kc);
				unsigned char* nb = (unsigned char*)malloc((size_t)(m > 0 ? 3 * m : 1));
				float* nw = (float*)malloc(sizeof(float) * (size_t)(m > 0 ? 3 * m : 1));
				if (nb && nw)
				{
					for (int s = 0; s < m; s++)
					{
						int o = idx[s];
						memcpy(npos + 3 * (base + s), L->pos + 3 * (base + o), 3 * sizeof(float));
						nb[3 * s] = L->b3[3 * o]; nb[3 * s + 1] = L->b3[3 * o + 1]; nb[3 * s + 2] = L->b3[3 * o + 2];
						nw[3 * s] = L->w3[3 * o]; nw[3 * s + 1] = L->w3[3 * o + 1]; nw[3 * s + 2] = L->w3[3 * o + 2];
						nperm[base + s] = L->perm[base + o];
					}
					memcpy(L->pos + 3 * base, npos + 3 * base, 3 * sizeof(float) * (size_t)m);
					memcpy(L->b3, nb, 3 * (size_t)m); memcpy(L->w3, nw, sizeof(float) * 3 * (size_t)m);
					memcpy(L->perm + base, nperm + base, sizeof(int) * (size_t)m);
				}
				free(nb); free(nw);
			}
			free(ka); free(kb); free(kc);
		}
	}
	free(idx); free(npos); free(nperm);
	// run tables over the final segment order
	{
		int c = 0;
		for (int s = 0; s < L->n1; s++) if (s == 0 || L->b1[s] != L->b1[s - 1]) c++;
		L->nruns1 = c;
		L->r1_bone = (unsigned char*)malloc((size_t)(c > 0 ? c : 1));
		L->r1_len = (int*)malloc(sizeof(int) * (size_t)(c > 0 ? c : 1));
		if (!L->r1_bone || !L->r1_len) goto runs_fail;
		c = -1;
		for (int s = 0; s < L->n1; s++)
		{
			if (s == 0 || L->b1[s] != L->b1[s - 1]) { c++; L->r1_bone[c] = L->b1[s]; L->r1_len[c] = 0; }
			L->r1_len[c]++;
		}
	}
	{
		int c = 0;
		for (int s = 0; s < L->n2; s++)
			if (s == 0 || L->b2[2 * s] != L->b2[2 * s - 2] || L->b2[2 * s + 1] != L->b2[2 * s - 1]) c++;
		L->nruns2 = c;
		L->r2_a = (unsigned char*)malloc((size_t)(c > 0 ? c : 1));
		L->r2_b = (unsigned char*)malloc((size_t)(c > 0 ? c : 1));
		L->r2_len = (int*)malloc(sizeof(int) * (size_t)(c > 0 ? c : 1));
		if (!L->r2_a || !L->r2_b || !L->r2_len) goto runs_fail;
		c = -1;
		for (int s = 0; s < L->n2; s++)
		{
			if (s == 0 || L->b2[2 * s] != L->b2[2 * s - 2] || L->b2[2 * s + 1] != L->b2[2 * s - 1])
			{ c++; L->r2_a[c] = L->b2[2 * s]; L->r2_b[c] = L->b2[2 * s + 1]; L->r2_len[c] = 0; }
			L->r2_len[c]++;
		}
	}
	{
		int c = 0;
		for (int s = 0; s < L->n3; s++)
			if (s == 0 || L->b3[3 * s] != L->b3[3 * s - 3] || L->b3[3 * s + 1] != L->b3[3 * s - 2] ||
			    L->b3[3 * s + 2] != L->b3[3 * s - 1]) c++;
		L->nruns3 = c;
		L->r3_a = (unsigned char*)malloc((size_t)(c > 0 ? c : 1));
		L->r3_b = (unsigned char*)malloc((size_t)(c > 0 ? c : 1));
		L->r3_c = (unsigned char*)malloc((size_t)(c > 0 ? c : 1));
		L->r3_len = (int*)malloc(sizeof(int) * (size_t)(c > 0 ? c : 1));
		if (!L->r3_a || !L->r3_b || !L->r3_c || !L->r3_len) goto runs_fail;
		c = -1;
		for (int s = 0; s < L->n3; s++)
		{
			if (s == 0 || L->b3[3 * s] != L->b3[3 * s - 3] || L->b3[3 * s + 1] != L->b3[3 * s - 2] ||
			    L->b3[3 * s + 2] != L->b3[3 * s - 1])
			{ c++; L->r3_a[c] = L->b3[3 * s]; L->r3_b[c] = L->b3[3 * s + 1]; L->r3_c[c] = L->b3[3 * s + 2]; L->r3_len[c] = 0; }
			L->r3_len[c]++;
		}
	}
	L->has_runs = 1;
	return;
runs_fail:
	free(L->r1_bone); free(L->r1_len);
	free(L->r2_a); free(L->r2_b); free(L->r2_len);
	free(L->r3_a); free(L->r3_b); free(L->r3_c); free(L->r3_len);
	L->r1_bone = NULL; L->r1_len = NULL;
	L->r2_a = NULL; L->r2_b = NULL; L->r2_len = NULL;
	L->r3_a = NULL; L->r3_b = NULL; L->r3_c = NULL; L->r3_len = NULL;
	L->nruns1 = L->nruns2 = L->nruns3 = 0;
	L->has_runs = 0;
}

// Per-frame skinning. bones16: nbones 4x4 row-major matrices (the
// harness's composeBones output). W: model->world 4x4 row-major.
// out: 3n floats in bucket order (the device position buffer).
static float skinopt_pal[SKINOPT_MAX_BONES * 12];

// Precompose the 3x4 palette: pal[i] = rows 0..2 of (W * B[i]).
static void skinopt_palette(const float* bones16, int nbones, const float* W)
{
	if (nbones > SKINOPT_MAX_BONES)
		nbones = SKINOPT_MAX_BONES;
	for (int i = 0; i < nbones; i++)
	{
		const float* B = bones16 + (size_t)i * 16;
		float* P = skinopt_pal + (size_t)i * 12;
		for (int j = 0; j < 3; j++)
		{
			const float* wrow = W + j * 4;
			for (int c = 0; c < 4; c++)
				P[j * 4 + c] = wrow[0] * B[0 * 4 + c] + wrow[1] * B[1 * 4 + c] +
				               wrow[2] * B[2 * 4 + c] + wrow[3] * B[3 * 4 + c];
		}
	}
}

// The bucket loops are separate functions so the device build can
// substitute the VFP assembly path (skin_asm.s) for buckets 1+2 --
// the two hot buckets, 98.3% of sage-lod0 -- while bucket 3 (71
// verts) always runs this C. The assembly reproduces these exact
// expression trees with vmul/vmla/vadd; on the ARM11's VFPv2, vmla
// is a rounded multiply followed by a rounded add (NOT fused -- the
// fused VFMA does not exist on this core), so the asm and C results
// are bit-identical, which the qemu-arm bench verifies over the
// full idle cycle (bench_skin.c, -DSKINOPT_ASM).
static void skinopt_bucket1_c(const skinopt_layout* L, float* out)
{
	const float* pos = L->pos;

	// Bucket 1: single influence. (In sage-lod0 every such weight is
	// exactly 1.0; the multiply is kept anyway so the value is the
	// data's, not an assumption baked into the fast path.)
	{
		const unsigned char* bb = L->b1;
		const float* ww = L->w1;
		for (int s = 0; s < L->n1; s++)
		{
			const float* M = skinopt_pal + (size_t)bb[s] * 12;
			const float* p = pos + (size_t)s * 3;
			float* o = out + (size_t)s * 3;
			float x = p[0], y = p[1], z = p[2];
			float w = ww[s];
			o[0] = w * (M[0] * x + M[1] * y + M[2] * z + M[3]);
			o[1] = w * (M[4] * x + M[5] * y + M[6] * z + M[7]);
			o[2] = w * (M[8] * x + M[9] * y + M[10] * z + M[11]);
		}
	}
}

static void skinopt_bucket2_c(const skinopt_layout* L, float* out)
{
	const float* pos = L->pos;

	// Bucket 2: two influences, accumulated in k order.
	{
		const unsigned char* bb = L->b2;
		const float* ww = L->w2;
		int base = L->n1;
		for (int s = 0; s < L->n2; s++)
		{
			const float* p = pos + (size_t)(base + s) * 3;
			float* o = out + (size_t)(base + s) * 3;
			float x = p[0], y = p[1], z = p[2];
			const float* A = skinopt_pal + (size_t)bb[2 * s + 0] * 12;
			const float* B = skinopt_pal + (size_t)bb[2 * s + 1] * 12;
			float wa = ww[2 * s + 0], wb = ww[2 * s + 1];
			o[0] = wa * (A[0] * x + A[1] * y + A[2] * z + A[3]) +
			       wb * (B[0] * x + B[1] * y + B[2] * z + B[3]);
			o[1] = wa * (A[4] * x + A[5] * y + A[6] * z + A[7]) +
			       wb * (B[4] * x + B[5] * y + B[6] * z + B[7]);
			o[2] = wa * (A[8] * x + A[9] * y + A[10] * z + A[11]) +
			       wb * (B[8] * x + B[9] * y + B[10] * z + B[11]);
		}
	}
}

static void skinopt_bucket3_c(const skinopt_layout* L, float* out)
{
	const float* pos = L->pos;

	// Bucket 3: three influences, accumulated in k order.
	{
		const unsigned char* bb = L->b3;
		const float* ww = L->w3;
		int base = L->n1 + L->n2;
		for (int s = 0; s < L->n3; s++)
		{
			const float* p = pos + (size_t)(base + s) * 3;
			float* o = out + (size_t)(base + s) * 3;
			float x = p[0], y = p[1], z = p[2];
			const float* A = skinopt_pal + (size_t)bb[3 * s + 0] * 12;
			const float* B = skinopt_pal + (size_t)bb[3 * s + 1] * 12;
			const float* C = skinopt_pal + (size_t)bb[3 * s + 2] * 12;
			float wa = ww[3 * s + 0], wb = ww[3 * s + 1], wc = ww[3 * s + 2];
			o[0] = wa * (A[0] * x + A[1] * y + A[2] * z + A[3]) +
			       wb * (B[0] * x + B[1] * y + B[2] * z + B[3]) +
			       wc * (C[0] * x + C[1] * y + C[2] * z + C[3]);
			o[1] = wa * (A[4] * x + A[5] * y + A[6] * z + A[7]) +
			       wb * (B[4] * x + B[5] * y + B[6] * z + B[7]) +
			       wc * (C[4] * x + C[5] * y + C[6] * z + C[7]);
			o[2] = wa * (A[8] * x + A[9] * y + A[10] * z + A[11]) +
			       wb * (B[8] * x + B[9] * y + B[10] * z + B[11]) +
			       wc * (C[8] * x + C[9] * y + C[10] * z + C[11]);
		}
	}
}

// All three buckets, C only.
static void skinopt_buckets_c(const skinopt_layout* L, float* out)
{
	skinopt_bucket1_c(L, out);
	skinopt_bucket2_c(L, out);
	skinopt_bucket3_c(L, out);
}

// Full C frame: palette + all buckets. The host bench validates this
// against Build 9; the device build runs palette + asm buckets 1/2 +
// C bucket 3 (validated against Build 9 under qemu-arm), so this
// function is unused in the device TU -- hence the attribute.
static __attribute__((unused)) void skinopt_frame(const skinopt_layout* L, const float* bones16,
                          int nbones, const float* W, float* out)
{
	skinopt_palette(bones16, nbones, W);
	skinopt_buckets_c(L, out);
}

// The assembly entry (skin_asm.s, ARM only). Arguments mirror the C
// bucket functions plus the palette pointer (skinopt_pal is static
// to the including TU, so its address is passed explicitly).
// Layout field offsets are asserted for 32-bit builds below.
void skinopt_buckets12_asm(const skinopt_layout* L, const float* pal, float* out);
// Lane C round 2 split entries: bucket 1 with all weights exactly 1.0
// (no weight load/multiply -- bit-identical, see skin-round2.md) and
// a standalone bucket 2 (same instruction sequence as in the combined
// entry above).
void skinopt_bucket1_unit_asm(const skinopt_layout* L, const float* pal, float* out);
void skinopt_bucket2_asm(const skinopt_layout* L, const float* pal, float* out);
// Build 24 (skinning round 3): run-loop entries over the sorted
// layout's run tables (skin_asm.s). Same (L, pal, out) ABI as the
// round-2 entries; bucket 1 unit-weight only (the caller keeps
// the round-2 dispatch for non-unit models), bucket 2 general.
// Bucket 3 stays skinopt_bucket3_c on the sorted layout.
void skinr3_b1_unit_asm(const skinopt_layout* L, const float* pal, float* out);
void skinr3_b2_asm(const skinopt_layout* L, const float* pal, float* out);

#if defined(__SIZEOF_POINTER__) && (__SIZEOF_POINTER__ == 4)
#include <stddef.h>
typedef char skinopt_off_n[(offsetof(skinopt_layout, n) == 0) ? 1 : -1];
typedef char skinopt_off_n1[(offsetof(skinopt_layout, n1) == 4) ? 1 : -1];
typedef char skinopt_off_n2[(offsetof(skinopt_layout, n2) == 8) ? 1 : -1];
typedef char skinopt_off_n3[(offsetof(skinopt_layout, n3) == 12) ? 1 : -1];
typedef char skinopt_off_pos[(offsetof(skinopt_layout, pos) == 16) ? 1 : -1];
typedef char skinopt_off_b1[(offsetof(skinopt_layout, b1) == 20) ? 1 : -1];
typedef char skinopt_off_w1[(offsetof(skinopt_layout, w1) == 24) ? 1 : -1];
typedef char skinopt_off_b2[(offsetof(skinopt_layout, b2) == 28) ? 1 : -1];
typedef char skinopt_off_w2[(offsetof(skinopt_layout, w2) == 32) ? 1 : -1];
typedef char skinopt_off_b3[(offsetof(skinopt_layout, b3) == 36) ? 1 : -1];
typedef char skinopt_off_w3[(offsetof(skinopt_layout, w3) == 40) ? 1 : -1];
typedef char skinopt_off_perm[(offsetof(skinopt_layout, perm) == 44) ? 1 : -1];
typedef char skinopt_off_b1_unit[(offsetof(skinopt_layout, b1_unit) == 48) ? 1 : -1];
typedef char skinopt_off_nruns1[(offsetof(skinopt_layout, nruns1) == 52) ? 1 : -1];
typedef char skinopt_off_r1_bone[(offsetof(skinopt_layout, r1_bone) == 56) ? 1 : -1];
typedef char skinopt_off_r1_len[(offsetof(skinopt_layout, r1_len) == 60) ? 1 : -1];
typedef char skinopt_off_nruns2[(offsetof(skinopt_layout, nruns2) == 64) ? 1 : -1];
typedef char skinopt_off_r2_a[(offsetof(skinopt_layout, r2_a) == 68) ? 1 : -1];
typedef char skinopt_off_r2_b[(offsetof(skinopt_layout, r2_b) == 72) ? 1 : -1];
typedef char skinopt_off_r2_len[(offsetof(skinopt_layout, r2_len) == 76) ? 1 : -1];
typedef char skinopt_off_nruns3[(offsetof(skinopt_layout, nruns3) == 80) ? 1 : -1];
typedef char skinopt_off_has_runs[(offsetof(skinopt_layout, has_runs) == 100) ? 1 : -1];
#endif

#endif // SKIN_OPT_H
