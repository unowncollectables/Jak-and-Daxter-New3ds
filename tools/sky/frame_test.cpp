// The whole sky on the host: the port's render-sky-tng calls OpenGOAL's own
// sky functions (sky_tng.cpp, from the pinned checkout) as the console build
// does, gs_ps2.c walks the DMA they make, and native-sky.inc's own code
// (taken out by check.sh) turns each kept triangle back into the game's
// space. There every vertex must lie on the polygon of the sky it came from,
// in front of the camera, with that polygon's texture coordinates, and
// nothing in view may be left without sky.
#include "game/mips2c/mips2c_private.h"

#include <sys/mman.h>

#include <cmath>
#include <cstdio>

#include "game/kernel/jak1/kscheme.h"
#include "game/runtime.h"
extern "C" {
#include "gs_ps2.h"
uint8_t* gk_ee_base;
void gk_logf(const char* f, ...) { if (strstr(f, "cannot")) printf("%s\n", f); }
bool gk_render_sky_tng(uint32_t pp);
}
[[noreturn]] void private_assert_failed(const char* e, const char* f, int l, const char*, const char*) {
  printf("assert %s at %s:%d\n", e, f, l); __builtin_trap();
}
[[noreturn]] void private_assert_failed(const char* e, const char* f, int l, const char*, const std::string_view&) {
  printf("assert %s at %s:%d\n", e, f, l); __builtin_trap();
}
u8 *g_ee_main_mem, *g_ee_main_mem_exec;
#include "sky_regs.h"
static float roof[12][12], base[12][12];  // check.sh: from sky-tng.gc
#include "sky_polygons.h"

enum : u32 { SYMS = 0x1000, CAM = 0x20004, DISP = 0x21004, DATA = 0x22004, FRAME = 0x23004, BUF = 0x24004,
  GROUP = 0x25000, ROOF = 0x30000, CLOUD = 0x31000, BASE = 0x33000, SPAD = 0x40000, STACK = 0x5F000, FN = 0x60000, DMA = 0x80000 };
static void w32(u32 a, u32 v) { memcpy(gk_ee_base + a, &v, 4); }
static u32 r32(u32 a) { u32 v; memcpy(&v, gk_ee_base + a, 4); return v; }
static void wf(u32 a, double v) { const float f = (float)v; memcpy(gk_ee_base + a, &f, 4); }
namespace jak1 {
static const char* names[32]; static int n_names;
Ptr<Symbol> intern_from_c(const char* n) {
  int i = 0;
  while (i < n_names && strcmp(names[i], n)) i++;
  if (i == n_names) names[n_names++] = n;
  return Ptr<Symbol>(SYMS + 8u * (u32)i);
}
}
static u64 (*exec[8])(void*);
static const char* const fns[8] = {"init-sky-regs", "set-sky-vf27", "set-sky-vf23-value", "set-tex-offset",
  "render-sky-tri", "render-sky-quad", "close-sky-buffer", "dma-bucket-insert-tag"};
namespace Mips2C {
LinkedFunctionTable gLinkedFunctionTable;
void LinkedFunctionTable::reg(const std::string& n, u64 (*e)(void*), u32) { for (int i = 0; i < 6; i++) if (n == fns[i]) exec[i] = e; }
u32 LinkedFunctionTable::get(const std::string&) { return 0; }
namespace jak1 {
#define L(x) namespace x { void link(); }
L(init_sky_regs) L(set_tex_offset) L(clip_polygon_against_positive_hyperplane) L(clip_polygon_against_negative_hyperplane)
L(draw_large_polygon) L(render_sky_quad) L(render_sky_tri) L(set_sky_vf27) L(set_sky_vf23_value)
}
}
static u32 call(const void* f, const u32* a) {
  const u32 k = ((u32)(uintptr_t)f - (u32)(uintptr_t)gk_ee_base - FN) / 16;
  if (k < 6) {  // gk_m2c_dispatch: a new, cleared context
    Mips2C::ExecutionContext c;
    memset((void*)&c, 0, sizeof c);
    c.gprs[Mips2C::a0].ds64[0] = (s32)a[0]; c.gprs[Mips2C::a1].ds64[0] = (s32)a[1];
    c.gprs[Mips2C::sp].du64[0] = STACK;
    gk_sky_regs_enter(exec[k], &c);
    exec[k](&c);
  } else if (k == 6) {
    const u32 at = r32(a[0] + 4);
    w32(at, 0x8000); w32(at + 4, 0); w32(at + 8, 0); w32(at + 12, 0); w32(a[0] + 4, at + 16);
  } else {
    w32(GROUP + 16 * a[1] + 4, a[2]); w32(a[3] + 4, GROUP + 16 * (a[1] + 1));
  }
  return 0;
}
extern "C" {
uint32_t gk_call1(const void* f, const void*, uint32_t, uint32_t, uint32_t a) { u32 v[4] = {a}; return call(f, v); }
uint32_t gk_call2(const void* f, const void*, uint32_t, uint32_t, uint32_t a, uint32_t b) { u32 v[4] = {a, b}; return call(f, v); }
uint32_t gk_call4(const void* f, const void*, uint32_t, uint32_t, uint32_t a, uint32_t b, uint32_t c, uint32_t d) { u32 v[4] = {a, b, c, d}; return call(f, v); }
uint32_t gk_sym_value(const char* n) {
  if (!strcmp(n, "*math-camera*")) return CAM;
  if (!strcmp(n, "*display*")) return DISP;
  if (!strcmp(n, "*sky-tng-data*")) return DATA;
  if (!strcmp(n, "*sky-base-block*")) return 8064;
  if (!strcmp(n, "sky-roof-polygons")) return ROOF;
  if (!strcmp(n, "sky-cloud-polygons")) return CLOUD;
  if (!strcmp(n, "sky-base-polygons")) return BASE;
  return 1;  // *sky-drawn*, *cloud-drawn*: not #f
}
uint32_t gk_game_function(const char* n) { for (u32 i = 0; i < 8; i++) if (!strcmp(n, fns[i])) return FN + 16 * i; return 0; }
uint32_t gk_type_offset(const char*) { return 0x5000; }
}
static bool source_vs_span(u32, u32) { return true; }
static u32 source_vs_word(u32 a) { return r32(a); }
using std::isfinite;
#include "sky_unproject.h"

static int fails;
#define CHECK(c, ...) do { if (!(c) && ++fails < 12) { printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)
struct V { double x, y, z; };
static double dot(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static V cross(V a, V b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
static V norm(V a) { const double l = std::sqrt(dot(a, a)); return {a.x / l, a.y / l, a.z / l}; }
// ray d through triangle t: barycentric weights
static bool weights(V d, const V* t, double* w) {
  const double det = dot(t[0], cross(t[1], t[2]));
  if (std::fabs(det) < 1e-20) return false;
  w[0] = dot(d, cross(t[1], t[2])) / det; w[1] = dot(d, cross(t[2], t[0])) / det; w[2] = dot(d, cross(t[0], t[1])) / det;
  return true;
}

static gs_frame frame;
static void run(V look, double eye_y, double fov_deg) {
  const V f = norm(look), l = norm(cross({0, 1, 0}, f)), u = cross(f, l);
  const V ax[3] = {l, u, f};
  const double xr = std::tan(fov_deg * M_PI / 360), yr = 0.75 * xr, d = 1024;
  const double slope = d * (150. - 255.) / ((600. - 60.) * 4096.);  // update-math-camera's fog-slope: below zero
  const double sx = -256 / (xr * d), sy = -112 / (yr * d), sw = slope / d;
  memset(gk_ee_base + CAM, 0, 900);
  w32(CAM - 4, 0x5000);
  for (int c = 0; c < 3; c++) {
    const double* a[3] = {&ax[0].x, &ax[1].x, &ax[2].x};
    wf(CAM + 572 + 16 * c, a[0][c] * sx); wf(CAM + 572 + 16 * c + 4, a[1][c] * sy);
    wf(CAM + 572 + 16 * c + 8, a[2][c] * 3); wf(CAM + 572 + 16 * c + 12, a[2][c] * sw);
  }
  const V eye = {5e5, eye_y, -3e5};
  wf(CAM + 620, -dot(l, eye) * sx); wf(CAM + 624, -dot(u, eye) * sy); wf(CAM + 632, -dot(f, eye) * sw);
  const double hmge[4] = {1 / 1024., 1 / 448., -1 / 8380265.5, 1 / slope}, hvdf[4] = {2048, 2048, 8380365.5, 266};
  for (int i = 0; i < 4; i++) { wf(CAM + 700 + 4 * i, hmge[i]); wf(CAM + 716 + 4 * i, 1 / hmge[i]); wf(CAM + 732 + 4 * i, hvdf[i]); }
  wf(CAM + 828, slope); wf(CAM + 124, 255); wf(CAM + 128, 150);  // (only the fog byte, which the sky does not use)
  wf(CAM + 844, eye.x); wf(CAM + 848, eye.y); wf(CAM + 852, eye.z);
  // frame, buffer, buckets
  w32(DISP + 556, 0); w32(DISP + 564 + 16, FRAME); w32(FRAME + 36, BUF); w32(FRAME + 40, GROUP); w32(BUF + 4, DMA);
  for (u32 i = 0; i < 70; i++) { w32(GROUP + 16 * i, i < 69 ? 2u << 28 : 7u << 28); w32(GROUP + 16 * i + 4, GROUP + 16 * (i + 1)); }
  CHECK(gk_render_sky_tng(0x77), "refused");
  gs_set_bucket_group(GROUP);
  gs_frame_submit(gk_ee_base, 64u << 20, GROUP, &frame);
  SkyCamera cam;
  CHECK(sky_camera(&cam), "no camera");
  u32 drawn[3] = {0, 0, 0}, bad = 0;
  static struct { V p[3]; int layer; } kept[GS_MAX_SKY_TRIS];
  u32 n = 0;
  for (u32 i = 0; i < gs_sky_tri_count; i++) {
    const gs_sky_tri* t = &gs_sky_tris[i];
    // which layer: the state says
    const int layer = !t->tme ? 2 : ((t->tex0 & 0x3FFF) == 8064 ? 0 : 1);
    V p[3]; bool ok = true;
    for (int k = 0; k < 3; k++) {
      double o[3];
      if (!sky_unproject(&cam, &t->v[k], t->tme, o)) { ok = false; break; }
      p[k] = {o[0], o[1], o[2]};
      if (!(dot(p[k], f) > 0)) ok = false;
    }
    if (!ok) { bad++; continue; }
    // the source polygon all three lie on
    const u32 at = layer == 0 ? ROOF : layer == 1 ? CLOUD : BASE, polys = layer == 1 ? 36 : 4;
    double best = 1e9;
    for (u32 q = 0; q < polys; q++) {
      float s[3][12];
      if (layer == 1) { const u32 a = at + 192 * (q / 2), idx[2][3] = {{0, 1, 2}, {0, 2, 3}};
        for (int k = 0; k < 3; k++) memcpy(s[k], gk_ee_base + a + 48 * idx[q & 1][k], 48); }
      else memcpy(s, gk_ee_base + at + 144 * q, 144);
      const V tri[3] = {{s[0][0], s[0][1], s[0][2]}, {s[1][0], s[1][1], s[1][2]}, {s[2][0], s[2][1], s[2][2]}};
      double worst = 0;
      for (int k = 0; k < 3; k++) {
        double w[3];
        if (!weights(p[k], tri, w)) { worst = 1e9; break; }
        // on the plane (weights add up to 1), inside it, and textured as it is;
        // below the horizon only the direction counts
        const double sum = w[0] + w[1] + w[2];
        if (layer == 2) for (double& x : w) x /= std::fabs(sum);
        else worst = std::fmax(worst, std::fabs(sum - 1));
        if (layer != 1) for (double x : w) worst = std::fmax(worst, -x);
        if (t->tme) for (int c = 0; c < 2; c++) {
          const double want = w[0] * s[0][4 + c] + w[1] * s[1][4 + c] + w[2] * s[2][4 + c], got = (c ? t->v[k].t : t->v[k].s) / t->v[k].q;
          const double off = layer == 0 ? 0 : (double)(int)((r32(DATA + 112 + 4 * (i * 0 + (q >= 18))) >> (16 * c)) & 0xffff) / 65536.;
          worst = std::fmax(worst, std::fabs(want + off - got));
        }
      }
      best = std::fmin(best, worst);
    }
    CHECK(best < 0.02, "triangle %u of layer %d is %g off its polygon", i, layer, best);
    memcpy(kept[n].p, p, sizeof p); kept[n++].layer = layer; drawn[layer]++;
  }
  CHECK(!bad, "%u of %u triangles thrown away", bad, gs_sky_tri_count);
  // the 3DS's view: 400 x 240 of the same height
  u32 open = 0, rays = 0;
  for (int y = -11; y <= 11; y++) for (int x = -19; x <= 19; x++) {
    const double a = x / 19.5 * yr * 400 / 240, b = y / 11.5 * yr;
    const V r = {f.x + l.x * a + u.x * b, f.y + l.y * a + u.y * b, f.z + l.z * a + u.z * b};
    bool hit = false;
    for (u32 i = 0; i < n && !hit; i++) { double w[3];
      hit = kept[i].layer != 1 && weights(r, kept[i].p, w) && std::fmin(w[0], std::fmin(w[1], w[2])) > -1e-3 * (std::fabs(w[0]) + std::fabs(w[1]) + std::fabs(w[2])); }
    rays++; open += !hit;
  }
  CHECK(!open, "%u of %u directions in view have no sky", open, rays);
  printf("look %.2f %.2f %.2f: dome %u, clouds %u, below the horizon %u triangles, %u thrown away, %u of %u directions open\n",
         f.x, f.y, f.z, drawn[0], drawn[1], drawn[2], bad, open, rays);
}

int main() {
  gk_ee_base = (u8*)mmap(nullptr, 64u << 20, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
  g_ee_main_mem = g_ee_main_mem_exec = gk_ee_base;
  { using namespace Mips2C::jak1;
    init_sky_regs::link(); set_tex_offset::link(); clip_polygon_against_positive_hyperplane::link(); clip_polygon_against_negative_hyperplane::link();
    draw_large_polygon::link(); render_sky_quad::link(); render_sky_tri::link(); set_sky_vf27::link(); set_sky_vf23_value::link(); }
  for (int i = 0; i < jak1::n_names; i++) {
    const char* n = jak1::names[i];
    w32(SYMS + 8 * i, !strcmp(n, "*math-camera*") ? CAM : !strcmp(n, "*sky-tng-data*") ? DATA : !strcmp(n, "*fake-scratchpad-data*") ? SPAD : 0);
  }
  memcpy(gk_ee_base + ROOF, roof, sizeof roof); memcpy(gk_ee_base + BASE, base, sizeof base);
  // two layers of nine quads, as sky-tng-setup-clouds lays them out (flat here)
  for (u32 q = 0; q < 18; q++) for (int k = 0; k < 4; k++) {
    const double x = (q % 9) % 3 + (k == 1 || k == 2), z = (q % 9) / 3 + (k > 1);
    const float v[12] = {(float)(x * 4 - 6), q < 9 ? 1.f : 1.2f, (float)(z * 4 - 6), 0, (float)(x / 3), (float)(z / 3), 1, 1, 20, 20, 20, 128};
    memcpy(gk_ee_base + CLOUD + 192 * q + 48 * k, v, 48);
  }
  // init-sky-tng-data's giftags: fans, three registers a vertex
  const u32 b[4] = {0x8001, (1u << 14) | (5u << 15) | (3u << 28), 0x412, 0}, r[4] = {0x8001, (1u << 14) | ((5u | 8 | 16 | 64) << 15) | (3u << 28), 0x412, 0};
  memcpy(gk_ee_base + DATA + 12, b, 16); memcpy(gk_ee_base + DATA + 28, r, 16);
  const uint16_t off[4] = {0x1000, 0x2000, 0xf000, 0x0800};
  memcpy(gk_ee_base + DATA + 112, off, 8);
  run({0, 0, 1}, 40960, 64); run({1, 0.2, 0.1}, 40960, 64); run({-0.5, 0.6, -0.7}, 40960, 64);
  run({0.3, -0.4, -1}, 40960, 64); run({-1, 0.05, 0.6}, -40960, 64); run({0.2, 0.9, 0.1}, 40960, 90);
  puts(fails ? "FAILED" : "sky frame: ALL PASS");
  return fails != 0;
}
