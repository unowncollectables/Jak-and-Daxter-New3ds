/* gmath_ref.c -- x86-64 reference for the PROPER-3 game-math checks
 * (AI-assisted). Each function is a line-by-line transliteration of
 * the goal_src/jak1/engine/math body, in the same operation order,
 * using the semantics PC OpenGOAL compiles those forms to on x86-64
 * (SSE scalar / packed single precision, round-to-nearest, no FMA,
 * cvttss2si truncation, cvtsi2ss, float literals read as double then
 * narrowed). It is NOT the PC OpenGOAL binary itself: building gk +
 * the x86 goalc and running these through the REPL is the stronger
 * check and is listed as follow-up work.
 *
 * Build + run (host): gcc -O0 -msse2 -mfpmath=sse -ffp-contract=off \
 *   -I ../source -o /tmp/gmath_ref gmath_ref.c && /tmp/gmath_ref > ../source/gmath_expect.h
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include "gmath_cases.h"

static uint32_t U(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static float F(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }
#define C(d) ((float)(d)) /* GOAL reader: double literal narrowed to float */

static float g_sin(float a0)
{
	int16_t w = (int16_t)(int32_t)a0; /* (sar (shl (the int x) 48) 48) */
	float f2_0 = C(0.000095873795) * (float)w;
	float f1_4 = C(0.999998) * f2_0;
	float f0_3 = f2_0 * f2_0;
	float f2_1 = f2_0 * f0_3;
	float f1_5 = f1_4 + C(-0.16666014) * f2_1;
	float f2_2 = f2_1 * f0_3;
	float f1_6 = f1_5 + C(0.008326521) * f2_2;
	float f2_3 = f2_2 * f0_3;
	float f1_7 = f1_6 + C(-0.0001956241) * f2_3;
	float f0_4 = f2_3 * f0_3;
	return f1_7 + C(0.0000023042373) * f0_4;
}
static float g_cos(float a) { return g_sin(C(16384.0) + a); }
static float g_tan(float a) { return g_sin(a) / g_cos(a); }
static float g_sin_rad(float a0)
{
	float f1 = a0 * a0, f7 = F(0x3f7fffde), f8 = F(0xbe2aa8f5);
	float f2 = a0 * f1, f3 = f1 * f1, f9 = F(0x3c086bf6);
	float f4 = f2 * f1, f5 = f3 * f2, f10 = F(0xb94d2072);
	float f6 = f4 * f3, f11 = F(0x361aa27f);
	float acc = a0 * f7;
	acc = acc + f2 * f8;
	acc = acc + f4 * f9;
	acc = acc + f5 * f10;
	return acc + f6 * f11;
}
static float g_cos_rad(float a0)
{
	float f1 = a0 * a0, f7 = C(1.0), f8 = F(0xbefffd62);
	float f3 = f1 * f1, f9 = F(0x3d2a7a28), f10 = F(0xbab2bc31);
	float f4 = f3 * f1, f5 = f3 * f3, f11 = F(0x37a933eb);
	float acc = f7 * f7;
	acc = acc + f8 * f1;
	acc = acc + f9 * f3;
	acc = acc + f10 * f4;
	return acc + f11 * f5;
}
static float g_radmod(float a0)
{
	float PI = F(0x40490fda), MPI = F(0xc0490fda);
	float f0 = PI + a0;
	float k = (float)(int32_t)(f0 / C(6.283185)) * C(6.283185);
	if (0.0f < f0) return MPI + (f0 - k);
	return PI + (f0 - k);
}
static float g_degm(float a, float b) { return (float)(int16_t)((int32_t)a - (int32_t)b); }
static float g_degdiff(float a, float b) { return (float)(int16_t)((int32_t)b - (int32_t)a); }
static float g_seek(float value, float target, float max_step, float alpha, float deadband)
{
	float diff = target - value;
	if (deadband >= fabsf(diff)) return target;
	float step = diff * alpha;
	float min_step = -max_step;
	if (step < min_step) step = min_step;
	else if (max_step < step) step = max_step;
	return step + value;
}

static void run(const gmath_case* c, uint32_t* o)
{
	const float* a = c->a; const float* b = c->b; const float* s = c->s;
	float r[16] = { 0 };
	const char* n = c->fn;
	if (!strcmp(n, "sin")) r[0] = g_sin(s[0]);
	else if (!strcmp(n, "cos")) r[0] = g_cos(s[0]);
	else if (!strcmp(n, "tan")) r[0] = g_tan(s[0]);
	else if (!strcmp(n, "sin-rad")) r[0] = g_sin_rad(s[0]);
	else if (!strcmp(n, "cos-rad")) r[0] = g_cos_rad(s[0]);
	else if (!strcmp(n, "radmod")) r[0] = g_radmod(s[0]);
	else if (!strcmp(n, "deg-")) r[0] = g_degm(s[0], s[1]);
	else if (!strcmp(n, "deg-diff")) r[0] = g_degdiff(s[0], s[1]);
	else if (!strcmp(n, "seek-with-smooth")) r[0] = g_seek(s[0], s[1], s[2], s[3], s[4]);
	else if (!strcmp(n, "vector+float!")) { for (int i = 0; i < 3; i++) r[i] = a[i] + s[0]; r[3] = 1.0f + 0.0f; }
	else if (!strcmp(n, "vector*!")) { for (int i = 0; i < 3; i++) r[i] = a[i] * b[i]; r[3] = 1.0f; }
	else if (!strcmp(n, "vector-*!")) { for (int i = 0; i < 3; i++) { float acc = a[i] * 1.0f; r[i] = acc - b[i] * s[0]; } r[3] = 1.0f; }
	else if (!strcmp(n, "vector/!")) {
		r[0] = a[0] / b[0];
		r[1] = a[1] * (1.0f / b[1]);
		r[2] = a[2] * (1.0f / b[2]);
		r[3] = 1.0f;
	}
	else if (!strcmp(n, "vector-float/!")) { float q = 1.0f / s[0]; for (int i = 0; i < 3; i++) r[i] = a[i] * q; r[3] = 1.0f; }
	else if (!strcmp(n, "vector-average!")) { for (int i = 0; i < 3; i++) { float acc = a[i] * 0.5f; r[i] = acc + b[i] * 0.5f; } r[3] = 1.0f; }
	else if (!strcmp(n, "vector-negate!")) { for (int i = 0; i < 3; i++) r[i] = 0.0f - a[i]; r[3] = 1.0f; }
	else if (!strcmp(n, "vector-lerp!")) { for (int i = 0; i < 3; i++) { float d = (b[i] - a[i]) * s[0]; r[i] = a[i] + d; } r[3] = 1.0f; }
	else if (!strcmp(n, "vector-length-squared")) {
		float x = a[0] * a[0], y = a[1] * a[1], z = a[2] * a[2];
		float acc = 1.0f * x; acc = acc + 1.0f * y; r[0] = acc + 1.0f * z;
	}
	else if (!strcmp(n, "vector-xz-length")) r[0] = sqrtf(a[0] * a[0] + a[2] * a[2]);
	else if (!strcmp(n, "vector-vector-distance")) {
		float d[3]; for (int i = 0; i < 3; i++) { d[i] = b[i] - a[i]; d[i] = d[i] * d[i]; }
		float acc = 1.0f * d[0]; acc = acc + 1.0f * d[1]; float w = acc + 1.0f * d[2];
		float q = sqrtf(w); r[0] = (0.0f + 1.0f) * q;
	}
	else if (!strcmp(n, "quaternion-dot")) {
		float p[4]; for (int i = 0; i < 4; i++) p[i] = a[i] * b[i];
		float acc = p[3] + p[2]; acc = acc + 1.0f * p[1]; float w = acc + 1.0f * p[0];
		r[0] = 0.0f + w;
	}
	else if (!strcmp(n, "quaternion-normalize!")) {
		float p[4]; for (int i = 0; i < 4; i++) p[i] = a[i] * a[i];
		float acc = p[3] + p[2]; acc = acc + 1.0f * p[1]; float w = acc + 1.0f * p[0];
		float q = 1.0f / sqrtf(w);
		for (int i = 0; i < 4; i++) r[i] = a[i] * q;
	}
	else if (!strcmp(n, "matrix-3x3-determinant")) {
		const float* m = c->m;
		float f8 = m[0], f1 = m[1], f4 = m[2], f2 = m[4], f5 = m[5], f9 = m[6], f3 = m[8], f6 = m[9], f0 = m[10];
		r[0] = (((f8 * f5) * f0 + (f1 * f9) * f3) + (f4 * f2) * f6) -
		       (((f8 * f9) * f6 + (f4 * f5) * f3) + (f1 * f2) * f0);
	}
	else if (!strcmp(n, "matrix-rotate-y!")) {
		float sn = g_sin(s[0]), cs = g_cos(s[0]);
		r[0] = cs; r[2] = -sn; r[5] = 1.0f; r[8] = sn; r[10] = cs; r[15] = 1.0f;
	}
	else if (!strcmp(n, "matrix-transpose!")) {
		/* dst = src^T exactly as the GOAL body builds it via
		 * pextlw/pextuw/pcpyld/pcpyud: element r[i] = src[c*4+i]. */
		const float* m = c->m;
		for (int col = 0; col < 4; col++)
			for (int row = 0; row < 4; row++)
				r[col * 4 + row] = m[row * 4 + col];
	}
	else if (!strcmp(n, "vector-deg-diff")) {
		/* GOAL body: ftoi both, pslw 16, psubw (arg1 - arg2), psra 16,
		 * itof, svf — all four lanes. */
		for (int i = 0; i < 4; i++)
			r[i] = (float)(int16_t)((int32_t)a[i] - (int32_t)b[i]);
	}
	else if (!strcmp(n, "vector-rad<-vector-deg!")) {
		/* GOAL body: ftoi, pslw 16, psra 16 (== (int16)(int32) x),
		 * itof, * ROT_TO_RAD (0x38c90fda), svf — all four lanes. */
		float rot = F(0x38c90fda);
		for (int i = 0; i < 4; i++)
			r[i] = (float)(int16_t)(int32_t)a[i] * rot;
	}
	else { fprintf(stderr, "no reference for %s\n", n); }
	for (int i = 0; i < 16; i++) o[i] = U(r[i]);
}

int main(void)
{
	printf("/* generated by gmath/gmath_ref.c (AI-assisted); do not edit.\n"
	       " * x86-64 SSE reference words for gmath_cases.h, PC OpenGOAL float semantics. */\n"
	       "#pragma once\n#include <stdint.h>\n"
	       "static const uint32_t gmath_expect[%d][16] = {\n", PROPER3_GMATH_CHECKS);
	for (int i = 0; i < PROPER3_GMATH_CHECKS; i++) {
		uint32_t o[16];
		run(&gmath_cases[i], o);
		printf("\t{");
		for (int j = 0; j < 16; j++) printf(" 0x%08x,", o[j]);
		printf(" }, /* %s */\n", gmath_cases[i].fn);
	}
	printf("};\n");
	return 0;
}
