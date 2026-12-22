// Host test for the port's xgkick in shadow_vu1_gk.cpp: a triangle fan
// kicked from VU1 memory, its vertices put on screen the way the shadow
// program does (k * (M p).xyz / (M p).w + off, ftoi4, XYZF2 PACKED),
// comes back as the world points it started from.
#include <cmath>
#include <cstdio>
#include <cstring>

#include "game/graphics/opengl_renderer/ShadowRenderer.h"

extern "C" {
typedef struct {
  float p[3][3];
  uint32_t back;
} gk_shadow_tri;
extern gk_shadow_tri gk_shadow_tris[];
extern uint32_t gk_shadow_tri_count, gk_shadow_bad_vertex;
void gk_logf(const char* fmt, ...) { (void)fmt; }
}
[[noreturn]] void private_assert_failed(const char*, const char*, int, const char*, const char*) { __builtin_trap(); }
[[noreturn]] void private_assert_failed(const char*, const char*, int, const char*, const std::string_view&) {
  __builtin_trap();
}

struct ShadowRendererTest {
  static void kick(ShadowRenderer& r, u16 imm) { r.xgkick(imm); }
};

static Vf vu[1024];
static void put(int qw, u32 a, u32 b, u32 c, u32 d) {
  u32 w[4] = {a, b, c, d};
  memcpy(&vu[qw], w, 16);
}
static void putf(int qw, float a, float b, float c, float d) {
  float w[4] = {a, b, c, d};
  memcpy(&vu[qw], w, 16);
}

int main() {
  int fails = 0;
  // a camera-like matrix: columns are vf06..vf09 (p.x, p.y, p.z, 1)
  const float M[4][4] = {{-1.2f, 0.1f, 0.0f, 0.02f},   // column for p.x: (r0, r1, r2, r3)
                         {0.05f, -1.4f, 0.3f, 0.01f},  // p.y
                         {0.2f, 0.0f, 1.1f, 1.0f},     // p.z
                         {30.f, -12.f, -400.f, 50.f}}; // 1
  for (int c = 0; c < 4; c++) putf(c, M[c][0], M[c][1], M[c][2], M[c][3]);
  const float k = 512.f;
  putf(885, k, 0, 0, 0);
  putf(884, 2048.f, 2048.f, 8388608.f, 0.f);
  const float world[4][3] = {{10.f, 4.f, 300.f}, {60.f, 2.f, 320.f}, {40.f, -30.f, 280.f}, {-5.f, -10.f, 350.f}};
  // fan of four: tag, then (RGBAQ, XYZF2) per vertex
  const int at = 500;
  put(at, 4u | (1u << 15), (1u << 14) | (5u << 15) | (2u << 28), 0x41, 0);
  for (int i = 0; i < 4; i++) {
    double c[4];
    for (int r = 0; r < 4; r++)
      c[r] = M[0][r] * world[i][0] + M[1][r] * world[i][1] + M[2][r] * world[i][2] + M[3][r];
    const double sx = k * c[0] / c[3] + 2048.0, sy = k * c[1] / c[3] + 2048.0, sz = k * c[2] / c[3] + 8388608.0;
    put(at + 1 + 2 * i, 1, 0, 0, 0x80);  // red 1: a back fan
    put(at + 2 + 2 * i, (u32)lround(sx * 16), (u32)lround(sy * 16), (u32)lround(sz) << 4, 0);
  }
  ShadowRenderer r(vu);
  gk_shadow_tri_count = 0;
  ShadowRendererTest::kick(r, at);
  if (gk_shadow_tri_count != 2) { printf("FAIL tris %u\n", gk_shadow_tri_count); fails++; }
  if (gk_shadow_bad_vertex) { printf("FAIL bad vertices %u\n", gk_shadow_bad_vertex); fails++; }
  double worst = 0;
  const int want[2][3] = {{0, 1, 2}, {0, 2, 3}};
  for (u32 t = 0; t < gk_shadow_tri_count && t < 2; t++) {
    if (!gk_shadow_tris[t].back) { printf("FAIL tri %u not marked back\n", t); fails++; }
    for (int v = 0; v < 3; v++)
      for (int a = 0; a < 3; a++) {
        const double e = std::fabs(gk_shadow_tris[t].p[v][a] - world[want[t][v]][a]);
        if (e > worst) worst = e;
      }
  }
  // 1/16 pixel and one depth unit at ~300 units out
  if (worst > 0.5) { printf("FAIL worst world error %g\n", worst); fails++; }
  printf("shadow kick: worst world error %.4f units\n", worst);
  printf("shadow kick: %s\n", fails ? "FAIL" : "ALL PASS");
  return fails ? 1 : 0;
}
