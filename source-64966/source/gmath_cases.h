/* gmath_cases.h -- Build 41 / PROPER-3 rung-3 game-math checks
 * (AI-assisted; extended from Build 40's 25 by the G1 gap functions:
 * matrix-transpose!, vector-deg-diff, vector-rad<-vector-deg!).
 * Inputs shared by the device harness, the qemu host gate and the x86
 * reference generator (gmath/gmath_ref.c). Each case calls one REAL
 * OpenGOAL engine/math function (compiled from
 * goal_src/jak1/engine/math by the ARMv6 goalc) and compares every
 * output word bit-for-bit against the reference.
 *
 * Kinds (args travel as GOAL scalars / EE offsets):
 *   K_F1   float f(float)                 in: s[0]
 *   K_F2   float f(float, float)          in: s[0..1]
 *   K_F5   float f(float x5)              in: s[0..4]
 *   K_VVV  dst = f(dst, a, b)             in: a, b         out: 4 words
 *   K_VVF  dst = f(dst, a, s)             in: a, s[0]      out: 4
 *   K_VVVF dst = f(dst, a, b, s)          in: a, b, s[0]   out: 4
 *   K_VV   dst = f(dst, a)                in: a            out: 4
 *   K_RV   float f(a)                     in: a
 *   K_RVV  float f(a, b)                  in: a, b
 *   K_Q    f(a) in place                  in: a            out: 4
 *   K_RM   float f(m)                     in: m (16)
 *   K_MF   f(dst-matrix, s)               in: s[0]         out: 16
 *   K_MS   f(dst-matrix, src-matrix)      in: a (16)       out: 16
 */
#pragma once
enum { K_F1, K_F2, K_F5, K_VVV, K_VVF, K_VVVF, K_VV, K_RV, K_RVV, K_Q, K_RM, K_MF, K_MS };

typedef struct {
	const char* fn;
	int kind;
	float s[5];
	float a[4];
	float b[4];
	float m[16];
} gmath_case;

static const gmath_case gmath_cases[] = {
	{ "sin", K_F1, { 8192.0f } },
	{ "sin", K_F1, { -40000.5f } },
	{ "cos", K_F1, { 12345.0f } },
	{ "tan", K_F1, { 3000.0f } },
	{ "sin-rad", K_F1, { 1.0f } },
	{ "cos-rad", K_F1, { 0.75f } },
	{ "radmod", K_F1, { 7.0f } },
	{ "deg-", K_F2, { 1000.0f, 64000.0f } },
	{ "deg-diff", K_F2, { 1000.0f, 64000.0f } },
	{ "seek-with-smooth", K_F5, { 1.0f, 10.0f, 0.75f, 0.3f, 0.01f } },
	{ "vector+float!", K_VVF, { 0.75f }, { 1.5f, -2.25f, 3.0f, 9.0f } },
	{ "vector*!", K_VVV, { 0 }, { 1.5f, -2.25f, 3.1f, 9.0f }, { 0.3f, 7.0f, -1.7f, 2.0f } },
	{ "vector-*!", K_VVVF, { 0.37f }, { 1.5f, -2.25f, 3.1f, 9.0f }, { 0.3f, 7.0f, -1.7f, 2.0f } },
	{ "vector/!", K_VVV, { 0 }, { 1.0f, 2.0f, 3.0f, 9.0f }, { 3.0f, 7.0f, -1.7f, 2.0f } },
	{ "vector-float/!", K_VVF, { 3.0f }, { 1.0f, 2.0f, -5.5f, 9.0f } },
	{ "vector-average!", K_VVV, { 0 }, { 1.1f, 2.2f, 3.3f, 4.4f }, { -0.7f, 5.0f, 0.01f, 8.0f } },
	{ "vector-negate!", K_VV, { 0 }, { 1.1f, -2.2f, 0.0f, 4.4f } },
	{ "vector-lerp!", K_VVVF, { 0.3f }, { 1.1f, 2.2f, 3.3f, 4.4f }, { -0.7f, 5.0f, 0.01f, 8.0f } },
	{ "vector-length-squared", K_RV, { 0 }, { 1.1f, -2.2f, 3.3f, 99.0f } },
	{ "vector-xz-length", K_RV, { 0 }, { 1.1f, -2.2f, 3.3f, 99.0f } },
	{ "vector-vector-distance", K_RVV, { 0 }, { 1.1f, 2.2f, 3.3f, 4.4f }, { -0.7f, 5.0f, 0.01f, 8.0f } },
	{ "quaternion-dot", K_RVV, { 0 }, { 0.1f, 0.2f, 0.3f, 0.9f }, { 0.5f, -0.5f, 0.25f, 0.6f } },
	{ "quaternion-normalize!", K_Q, { 0 }, { 0.1f, 0.2f, 0.3f, 0.9f } },
	{ "matrix-3x3-determinant", K_RM, { 0 }, { 0 }, { 0 },
	  { 2.0f, 0.5f, 1.25f, 0.0f, -1.0f, 3.0f, 0.75f, 0.0f, 0.3f, -2.0f, 1.5f, 0.0f, 0, 0, 0, 1.0f } },
	{ "matrix-rotate-y!", K_MF, { 4000.0f } },
	/* ---- Build 41 / G1 gap functions ---- */
	{ "matrix-transpose!", K_MS, { 0 }, { 0 }, { 0 },
	  { 1.0f, 2.0f, 3.0f, 0.0f, 4.0f, 5.0f, 6.0f, 0.0f, 7.0f, 8.0f, 9.0f, 0.0f, 0.25f, 0.5f, 0.75f, 1.0f } },
	{ "vector-deg-diff", K_VVV, { 0 }, { 1000.0f, 64000.0f, 250.5f, 1.0f }, { 64000.0f, 1000.0f, 64000.5f, 0.0f } },
	{ "vector-rad<-vector-deg!", K_VV, { 0 }, { 180.0f, -180.0f, 3600.0f, 1.0f } },
};
#define PROPER3_GMATH_CHECKS 28 /* == entries below; gmath.c asserts it */

static inline int gmath_out_words(int kind)
{
	switch (kind) {
	case K_VVV: case K_VVF: case K_VVVF: case K_VV: case K_Q: return 4;
	case K_MF: case K_MS: return 16;
	default: return 1;
	}
}
