// hostgate_r3.c -- Build 24 host gate for the INTEGRATED skinning
// round-3 code (spike2-b30/source/skin_opt.h). Not part of the
// device build. Verifies, on synthetic models:
//   1. skinopt_layout_sort_runs + run tables: running the C bucket
//      loops on the SORTED layout produces, per source vertex,
//      bit-identical output to the unsorted reference layout
//      (compared through perm with memcmp -- the sort may only
//      change visit order, never a value).
//   2. Run-table integrity: run lengths sum to the bucket sizes
//      and run keys equal the sorted segment's keys in order.
//   3. The walk stage's affine multiplies (copied verbatim from
//      main.c) are bit-identical to mMul on affine inputs.
// Build: gcc -O2 -o hostgate_r3 hostgate_r3.c -lm
#include <stdio.h>
#include <stdint.h>
#include <math.h>
#include "source/skin_opt.h"

static uint32_t rng_state = 0xC0FFEE11u;
static uint32_t rnd(void)
{
	rng_state = rng_state * 1664525u + 1013904223u;
	return rng_state >> 8;
}
static float frand(float lo, float hi)
{
	return lo + (hi - lo) * ((rnd() & 0xFFFFFF) / 16777216.0f);
}

// mMul + affine variants, verbatim from spike2-b24/source/main.c.
static void mMul(float* o, const float* a, const float* b)
{
	float r[16];
	for (int i = 0; i < 4; i++)
		for (int j = 0; j < 4; j++)
		{
			float s = 0.0f;
			for (int k = 0; k < 4; k++)
				s += a[i * 4 + k] * b[k * 4 + j];
			r[i * 4 + j] = s;
		}
	memcpy(o, r, sizeof(r));
}
static void mMul_affine_aL(float* o, const float* a, const float* b)
{
	float r[16];
	for (int i = 0; i < 3; i++)
		for (int j = 0; j < 4; j++)
		{
			float s = 0.0f;
			for (int k = 0; k < 4; k++)
				s += a[i * 4 + k] * b[k * 4 + j];
			r[i * 4 + j] = s;
		}
	r[12] = 0.0f; r[13] = 0.0f; r[14] = 0.0f; r[15] = 1.0f;
	memcpy(o, r, sizeof(r));
}

static int failures = 0;
#define CHECK(cond, ...) do { if (!(cond)) { failures++; \
	printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); \
	printf("\n"); } } while (0)

static void test_model(int n, int nbones, int shape, const char* label)
{
	skinopt_srcvert* src = malloc(sizeof(skinopt_srcvert) * n);
	for (int i = 0; i < n; i++)
	{
		memset(&src[i], 0, sizeof(src[i]));
		src[i].pos[0] = frand(-50, 50); src[i].pos[1] = frand(-50, 50);
		src[i].pos[2] = frand(-50, 50);
		int cnt;
		if (shape == 1) cnt = 1;            // all bucket 1
		else if (shape == 2) cnt = 2;       // all bucket 2
		else if (shape == 3) cnt = 3;       // all bucket 3
		else cnt = 1 + (rnd() % 3);         // mixed
		// weights: unit for bucket 1 half the time (b1_unit path),
		// general otherwise
		float w[3] = { 0, 0, 0 };
		if (cnt == 1) w[0] = (rnd() & 1) ? 1.0f : frand(0.2f, 1.5f);
		else if (cnt == 2) { w[0] = frand(0.1f, 0.9f); w[1] = 1.0f - w[0]; }
		else { w[0] = frand(0.1f, 0.6f); w[1] = frand(0.1f, 0.5f); w[2] = 1.0f - w[0] - w[1]; }
		for (int k = 0; k < cnt; k++)
		{
			src[i].weights[k] = w[k];
			src[i].mats[k] = (unsigned char)(rnd() % nbones);
		}
	}
	// random palette inputs
	float bones16[SKINOPT_MAX_BONES * 16], W[16];
	for (int i = 0; i < nbones * 16; i++) bones16[i] = frand(-2, 2);
	for (int i = 0; i < 16; i++) W[i] = frand(-2, 2);

	skinopt_layout A, B;
	CHECK(skinopt_layout_build(&A, src, n) == 0, "%s: build A", label);
	CHECK(skinopt_layout_build(&B, src, n) == 0, "%s: build B", label);
	skinopt_layout_sort_runs(&B);
	CHECK(B.has_runs == 1, "%s: has_runs", label);
	CHECK(A.n1 == B.n1 && A.n2 == B.n2 && A.n3 == B.n3, "%s: bucket sizes", label);

	// run-table integrity
	int sum = 0; for (int r = 0; r < B.nruns1; r++) sum += B.r1_len[r];
	CHECK(sum == B.n1, "%s: r1 lens sum %d != n1 %d", label, sum, B.n1);
	sum = 0; for (int r = 0; r < B.nruns2; r++) sum += B.r2_len[r];
	CHECK(sum == B.n2, "%s: r2 lens sum %d != n2 %d", label, sum, B.n2);
	sum = 0; for (int r = 0; r < B.nruns3; r++) sum += B.r3_len[r];
	CHECK(sum == B.n3, "%s: r3 lens sum %d != n3 %d", label, sum, B.n3);
	{
		int s = 0;
		for (int r = 0; r < B.nruns1; r++)
			for (int k = 0; k < B.r1_len[r]; k++, s++)
				CHECK(B.b1[s] == B.r1_bone[r], "%s: r1 key at %d", label, s);
		s = 0;
		for (int r = 0; r < B.nruns2; r++)
			for (int k = 0; k < B.r2_len[r]; k++, s++)
				CHECK(B.b2[2*s] == B.r2_a[r] && B.b2[2*s+1] == B.r2_b[r],
					"%s: r2 key at %d", label, s);
		s = 0;
		for (int r = 0; r < B.nruns3; r++)
			for (int k = 0; k < B.r3_len[r]; k++, s++)
				CHECK(B.b3[3*s] == B.r3_a[r] && B.b3[3*s+1] == B.r3_b[r] &&
					B.b3[3*s+2] == B.r3_c[r], "%s: r3 key at %d", label, s);
		// sorted order within segments (non-decreasing keys)
		for (int s2 = 1; s2 < B.n1; s2++)
			CHECK(B.b1[s2] >= B.b1[s2-1], "%s: b1 sorted", label);
	}

	float* outA = malloc(sizeof(float) * 3 * n);
	float* outB = malloc(sizeof(float) * 3 * n);
	skinopt_palette(bones16, nbones, W);
	skinopt_buckets_c(&A, outA);
	skinopt_palette(bones16, nbones, W);
	skinopt_buckets_c(&B, outB);
	// per source vertex: A's slot for src v is invpermA[v]; B's is invpermB[v]
	int* invA = malloc(sizeof(int) * n);
	int* invB = malloc(sizeof(int) * n);
	for (int s = 0; s < n; s++) { invA[A.perm[s]] = s; invB[B.perm[s]] = s; }
	int diffs = 0;
	for (int v = 0; v < n; v++)
		if (memcmp(outA + 3 * invA[v], outB + 3 * invB[v], 3 * sizeof(float)) != 0)
			diffs++;
	CHECK(diffs == 0, "%s: %d/%d verts differ after sort", label, diffs, n);
	printf("model %-22s n=%5d n1=%5d n2=%5d n3=%4d runs=%d/%d/%d diffs=%d\n",
		label, n, B.n1, B.n2, B.n3, B.nruns1, B.nruns2, B.nruns3, diffs);
	free(invA); free(invB); free(outA); free(outB); free(src);
	skinopt_layout_free(&A); skinopt_layout_free(&B);
}

int main(void)
{
	test_model(4156, 75, 0, "sage-like mixed");
	test_model(3000, 84, 0, "eichar-like mixed");
	test_model(977, 40, 1, "bucket1 only");
	test_model(1234, 40, 2, "bucket2 only");
	test_model(555, 40, 3, "bucket3 only");
	test_model(1, 4, 0, "single vertex");
	test_model(64, 128, 0, "max bones");
	// affine walk math: random affine a, b -> mMul vs affine variant
	for (int trial = 0; trial < 20000; trial++)
	{
		float a[16], b[16], o1[16], o2[16];
		for (int i = 0; i < 16; i++) { a[i] = frand(-3, 3); b[i] = frand(-3, 3); }
		a[12] = 0; a[13] = 0; a[14] = 0; a[15] = 1;
		b[12] = 0; b[13] = 0; b[14] = 0; b[15] = 1;
		mMul(o1, a, b);
		mMul_affine_aL(o2, a, b);
		if (memcmp(o1, o2, sizeof(o1)) != 0)
		{
			CHECK(0, "affine mismatch trial %d", trial);
			break;
		}
	}
	printf("affine walk: 20000 trials memcmp-clean\n");
	printf(failures ? "GATE: FAIL (%d)\n" : "GATE: PASS\n", failures);
	return failures ? 1 : 0;
}
