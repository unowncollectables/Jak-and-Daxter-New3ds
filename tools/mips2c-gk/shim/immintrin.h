/* Scalar stand-in for the few SSE intrinsics OpenGOAL's vu.h and
 * mips2c_private.h use, for the ARMv6 3DS (no SSE, no NEON). Each one
 * follows Intel's definition lane by lane, including how min and max
 * treat NaN and signed zero (the second operand wins when the compare is
 * false). Checked against the real intrinsics by test_shim.cpp. */
#pragma once
#include <string.h>

typedef struct { float f[4]; } __attribute__((aligned(16))) gk_m128;

static inline gk_m128 gk_load_ps(const float *p) { gk_m128 r; memcpy(r.f, p, 16); return r; }
static inline void gk_store_ps(float *p, gk_m128 a) { memcpy(p, a.f, 16); }
static inline gk_m128 gk_set1_ps(float v) { gk_m128 r = {{v, v, v, v}}; return r; }
static inline gk_m128 gk_add_ps(gk_m128 a, gk_m128 b) {
    for (int i = 0; i < 4; i++) a.f[i] = a.f[i] + b.f[i];
    return a;
}
static inline gk_m128 gk_mul_ps(gk_m128 a, gk_m128 b) {
    for (int i = 0; i < 4; i++) a.f[i] = a.f[i] * b.f[i];
    return a;
}
static inline gk_m128 gk_min_ps(gk_m128 a, gk_m128 b) {
    for (int i = 0; i < 4; i++) a.f[i] = a.f[i] < b.f[i] ? a.f[i] : b.f[i];
    return a;
}
static inline gk_m128 gk_max_ps(gk_m128 a, gk_m128 b) {
    for (int i = 0; i < 4; i++) a.f[i] = a.f[i] > b.f[i] ? a.f[i] : b.f[i];
    return a;
}
/* bit i of imm set: lane i from b */
static inline gk_m128 gk_blend_ps(gk_m128 a, gk_m128 b, int imm) {
    for (int i = 0; i < 4; i++) if (imm & (1 << i)) a.f[i] = b.f[i];
    return a;
}

/* scalar lane 0 (OceanMid_PS2.cpp's ERLENG) */
static inline gk_m128 gk_set_ss(float v) { gk_m128 r = {{v, 0.f, 0.f, 0.f}}; return r; }
static inline float gk_cvtss_f32(gk_m128 a) { return a.f[0]; }
/* Intel's rsqrtss is an approximation (relative error at most 1.5 * 2^-12)
 * of 1 / sqrt; here it is the exact value, which is inside that bound and
 * closer to the VU's ERSQRT/ERLENG. Lanes 1 to 3 pass through. */
#include <math.h>
#include <float.h>
/* (like rsqrtss, a denormal input counts as a zero of its sign; the VU has
 * no denormals either) */
static inline gk_m128 gk_rsqrt_ss(gk_m128 a) {
    float x = a.f[0];
    if (x != 0.0f && fabsf(x) < FLT_MIN) x = copysignf(0.0f, x);
    a.f[0] = 1.0f / sqrtf(x);
    return a;
}

#ifndef GK_SHIM_TEST
#define __m128 gk_m128
#define _mm_load_ps gk_load_ps
#define _mm_store_ps gk_store_ps
#define _mm_set1_ps gk_set1_ps
#define _mm_add_ps gk_add_ps
#define _mm_mul_ps gk_mul_ps
#define _mm_min_ps gk_min_ps
#define _mm_max_ps gk_max_ps
#define _mm_blend_ps gk_blend_ps
#define _mm_set_ss gk_set_ss
#define _mm_cvtss_f32 gk_cvtss_f32
#define _mm_rsqrt_ss gk_rsqrt_ss
#endif
