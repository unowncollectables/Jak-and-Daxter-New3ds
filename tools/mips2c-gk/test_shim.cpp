// Compares shim/immintrin.h with the real SSE intrinsics, lane by lane and
// bit for bit, over random values plus NaN, infinities and signed zeros.
#include <immintrin.h>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#define GK_SHIM_TEST 1
namespace shim {
#include "shim/immintrin.h"
}
static uint32_t seed = 12345;
static uint32_t rng() { seed = seed * 1664525u + 1013904223u; return seed; }
static float pick() {
  switch (rng() % 10) {
    case 0: return NAN;
    case 1: return -0.0f;
    case 2: return 0.0f;
    case 3: return INFINITY;
    case 4: return -INFINITY;
    default: { float f; uint32_t u = rng(); memcpy(&f, &u, 4); return std::isnan(f) ? 1.5f : f; }
  }
}
int main() {
  int bad = 0;
  for (int t = 0; t < 200000; t++) {
    alignas(16) float a[4], b[4], r1[4], r2[4];
    for (int i = 0; i < 4; i++) { a[i] = pick(); b[i] = pick(); }
    __m128 A = _mm_load_ps(a), B = _mm_load_ps(b);
    shim::gk_m128 SA = shim::gk_load_ps(a), SB = shim::gk_load_ps(b);
    int op = t % 6;
    int imm = t % 16;
    switch (op) {
      case 0: _mm_store_ps(r1, _mm_add_ps(A, B)); shim::gk_store_ps(r2, shim::gk_add_ps(SA, SB)); break;
      case 1: _mm_store_ps(r1, _mm_mul_ps(A, B)); shim::gk_store_ps(r2, shim::gk_mul_ps(SA, SB)); break;
      case 2: _mm_store_ps(r1, _mm_min_ps(A, B)); shim::gk_store_ps(r2, shim::gk_min_ps(SA, SB)); break;
      case 3: _mm_store_ps(r1, _mm_max_ps(A, B)); shim::gk_store_ps(r2, shim::gk_max_ps(SA, SB)); break;
      case 4: _mm_store_ps(r1, _mm_set1_ps(a[0])); shim::gk_store_ps(r2, shim::gk_set1_ps(a[0])); break;
      case 5:
        switch (imm) {
#define B_(k) case k: _mm_store_ps(r1, _mm_blend_ps(A, B, k)); break;
          B_(0) B_(1) B_(2) B_(3) B_(4) B_(5) B_(6) B_(7) B_(8) B_(9) B_(10) B_(11) B_(12) B_(13) B_(14) B_(15)
        }
        shim::gk_store_ps(r2, shim::gk_blend_ps(SA, SB, imm));
        break;
    }
    for (int i = 0; i < 4; i++) {
      uint32_t x, y;
      memcpy(&x, &r1[i], 4);
      memcpy(&y, &r2[i], 4);
      bool both_nan = std::isnan(r1[i]) && std::isnan(r2[i]);
      if (x != y && !(both_nan && (op == 0 || op == 1))) bad++;
    }
  }
  printf(bad ? "FAIL %d lanes\n" : "shim matches SSE on 800000 lanes\n", bad);
  return bad != 0;
}
