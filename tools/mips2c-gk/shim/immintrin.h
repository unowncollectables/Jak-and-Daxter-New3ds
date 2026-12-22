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
#endif
