// Host test for a whole shadow: OpenGOAL's own mips2c shadow functions
// (shadow.cpp, compiled from the pinned checkout) build the shadow of a
// box from the same memory the game gives them (a shadow-geo, the bones of
// two joints, the shadow settings and *math-camera*), the port's gs_ps2.c
// walks the DMA they and shadow-vu1-init-buffer make, the shadow VU1
// program runs on it, and the volume that comes back is checked against
// where the box's shadow has to be:
//  - every point, taken from the game's camera space back to the world,
//    is a corner of the box or its projection onto the bottom plane;
//  - for a grid of points on the ground, counting the volume's front
//    faces less its back faces in front of the point (what the stencil
//    buffer counts) is one exactly where the box hides the light, and zero
//    elsewhere: a shadowed pixel is one covered by a front face;
//  - merc_clip_matrix (taken from native-merc.inc by check.sh), which the
//    port draws the volumes with, puts each point where the port's own
//    projection and view put its world position.
#include "game/mips2c/mips2c_private.h"

#include <cstdio>

#include "game/kernel/jak1/kscheme.h"
#include "game/runtime.h"
extern "C" {
#include "gs_ps2.h"
typedef struct {
  float p[3][3];
  uint32_t back;
} gk_shadow_tri;
extern gk_shadow_tri gk_shadow_tris[];
extern uint32_t gk_shadow_tri_count, gk_shadow_tri_dropped, gk_shadow_bad_vertex;
void gk_shadow_vu1_mscal(void* vu_mem, uint32_t imm);
uint8_t* gk_ee_base;
void gk_logf(const char* fmt, ...) { (void)fmt; }
u64 _call_goal8_asm_systemv(void*, u64*, u64, u64, u64, void*) { return 0; }  // flush-cache
}
[[noreturn]] void private_assert_failed(const char* e, const char* f, int l, const char*, const char*) {
  printf("assert %s at %s:%d\n", e, f, l);
  __builtin_trap();
}
[[noreturn]] void private_assert_failed(const char* e, const char* f, int l, const char*, const std::string_view&) {
  printf("assert %s at %s:%d\n", e, f, l);
  __builtin_trap();
}

alignas(64) static u8 ee[1 << 20];
u8* g_ee_main_mem = ee;
u8* g_ee_main_mem_exec = ee;

// game memory
enum : u32 {
  SYMS = 0x1000,
  CODE = 0x2000,  // any function address
  CAMERA = 0x3004,  // the port's *math-camera*: 4 past a quadword, as a basic
  SHADOW_DATA = 0x4000,
  SPAD = 0x8000,
  GSF = 0x10000,
  GEO = 0x20000,
  BONES = 0x24000,
  PACKET = 0x28000,
  GROUP = 0x30000,
  DMA = 0x40000,
  STACK = 0x90000,
};
static void put32(u32 a, u32 v) { memcpy(ee + a, &v, 4); }
static void putf(u32 a, float x, float y, float z, float w) {
  const float v[4] = {x, y, z, w};
  memcpy(ee + a, v, 16);
}
static float getf(u32 a) {
  float v;
  memcpy(&v, ee + a, 4);
  return v;
}

namespace jak1 {
static const char* g_names[32];
static int g_nnames;
Ptr<Symbol> intern_from_c(const char* name) {
  int i = 0;
  while (i < g_nnames && strcmp(g_names[i], name)) i++;
  if (i == g_nnames) {
    g_names[g_nnames++] = name;
    put32(SYMS + 4u * (u32)i, CODE);
  }
  return Ptr<Symbol>(SYMS + 4u * (u32)i);
}
}  // namespace jak1
static void set_symbol(const char* name, u32 v) { memcpy(jak1::intern_from_c(name).c(), &v, 4); }

static u64 (*g_execute)(void*);
namespace Mips2C {
LinkedFunctionTable gLinkedFunctionTable;
void LinkedFunctionTable::reg(const std::string& name, u64 (*exec)(void*), u32) {
  if (name == "shadow-execute") g_execute = exec;
}
u32 LinkedFunctionTable::get(const std::string&) { return 0; }
namespace jak1 {
namespace shadow_xform_verts { void link(); }
namespace shadow_init_vars { void link(); }
namespace shadow_add_verts { void link(); }
namespace shadow_add_facing_single_tris { void link(); }
namespace shadow_add_single_edges { void link(); }
namespace shadow_add_double_tris { void link(); }
namespace shadow_add_double_edges { void link(); }
namespace shadow_execute { void link(); }
}  // namespace jak1
}  // namespace Mips2C

// the little of citro3d that merc_clip_matrix uses
union C3D_FVec {
  struct { float w, z, y, x; };
  float c[4];
};
struct C3D_Mtx { C3D_FVec r[4]; };
static void Mtx_Zeros(C3D_Mtx* m) { memset(m, 0, sizeof *m); }
static void Mtx_Multiply(C3D_Mtx* out, const C3D_Mtx* a, const C3D_Mtx* b) {
  C3D_Mtx o;
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++)
      o.r[i].c[3 - j] = a->r[i].x * b->r[0].c[3 - j] + a->r[i].y * b->r[1].c[3 - j] +
                        a->r[i].z * b->r[2].c[3 - j] + a->r[i].w * b->r[3].c[3 - j];
  *out = o;
}
using std::isfinite;
#include "merc_clip_matrix.h"

struct V3 {
  double x, y, z;
};
static V3 sub(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
static V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
static double dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static V3 norm(V3 a) {
  const double l = std::sqrt(dot(a, a));
  return {a.x / l, a.y / l, a.z / l};
}

// the segment a-b crosses the triangle
static bool crosses(V3 a, V3 b, const V3 t[3]) {
  const V3 d = sub(b, a), e1 = sub(t[1], t[0]), e2 = sub(t[2], t[0]), h = cross(d, e2);
  const double det = dot(e1, h);
  if (std::fabs(det) < 1e-9) return false;
  const V3 s = sub(a, t[0]), q = cross(s, e1);
  const double u = dot(s, h) / det, v = dot(d, q) / det, w = dot(e2, q) / det;
  return u >= 0 && v >= 0 && u + v <= 1 && w > 0 && w < 1;
}

static constexpr double M = 4096.0;  // game units in a meter
static int fails;
#define CHECK(c, ...) do { if (!(c)) { printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); printf("\n"); fails++; } } while (0)

static u32 at;
static void quad(u32 a, u32 b, u32 c, u32 d) {
  put32(at, a); put32(at + 4, b); put32(at + 8, c); put32(at + 12, d);
  at += 16;
}
static void copy_quad(u32 from) {
  memcpy(ee + at, ee + from, 16);
  at += 16;
}

static void run(const char* what, V3 eye, V3 target, bool flip, int box_joints) {
  memset(ee + SPAD, 0, 0x4000);
  memset(ee + GSF, 0, 0x10000);
  // The camera as the game holds it: x left, y up, z forward, camera-rot
  // the world to camera matrix in columns with the translation last.
  const V3 fwd = norm(sub(target, eye)), left = norm(cross({0, 1, 0}, fwd)), up = cross(fwd, left);
  const V3 ax[3] = {left, up, fwd};
  float rot[4][4] = {};
  for (int r = 0; r < 3; r++) {
    rot[0][r] = (float)ax[r].x;
    rot[1][r] = (float)ax[r].y;
    rot[2][r] = (float)ax[r].z;
    rot[3][r] = (float)-dot(ax[r], eye);
  }
  rot[3][3] = 1.f;
  memcpy(ee + CAMERA + 364, rot, sizeof rot);
  // update-math-camera's perspective, 4x3, 512x224, fov 64 degrees
  const double d = 1024, f = 40960000, xr = std::tan(0.5 * 64.0 * M_PI / 180.0), yr = 0.75 * xr;
  const double lo = 100, hi = 16760631, half = -0.5 * (hi - lo), slope = half / (d * (f - d));
  const double fog_slope = -100.0;  // any: it cancels
  memset(ee + CAMERA + 156, 0, 64);
  put32(CAMERA, 0);
  const float dn = (float)d;
  memcpy(ee + CAMERA, &dn, 4);
  putf(CAMERA + 156, (float)(-256 / (xr * d)), 0, 0, 0);
  putf(CAMERA + 172, 0, (float)(-112 / (yr * d)), 0, 0);
  putf(CAMERA + 188, 0, 0, (float)((f + d) * slope), (float)(fog_slope / d));
  putf(CAMERA + 204, 0, 0, (float)(-2.0 * slope * f * d), 0);

  // the box: 1 m x 2 m x 1 m standing 0.5 m off the ground at (100, 20, -30) m,
  // its lower half on joint 0 and its upper on joint 1, one edge blended
  const V3 mid = {100 * M, 21.5 * M, -30 * M};
  const float half_box[3] = {(float)(0.5 * M), (float)M, (float)(0.5 * M)};
  const u32 nv = 8, twos = 2, nt = 12, ne = 18;
  const u32 verts = 0x2C + 4, refs = verts + nv * 16, tris = refs + 32, edges = tris + nt * 4;
  const u32 qwc = (edges + ne * 4 + 15) / 16;
  put32(GEO, qwc);
  put32(GEO + 4, 2);
  put32(GEO + 8, nv | (twos << 16));
  put32(GEO + 12, nt | (ne << 16));
  put32(GEO + 16, 0);
  put32(GEO + 20, verts);
  put32(GEO + 24, refs);
  put32(GEO + 28, tris);
  put32(GEO + 32, edges);
  put32(GEO + 36, edges);
  put32(GEO + 40, edges);
  // two joints: turned a different way and set at different places, so a
  // wrong matrix order or a missing translation shows
  double joint[2][3][3];
  V3 jpos[2] = {{mid.x, mid.y - 0.5 * M, mid.z}, {mid.x + 300, mid.y + 0.5 * M, mid.z - 200}};
  for (int j = 0; j < 2; j++) {
    const double a = 0.4 + 0.9 * j, ca = std::cos(a), sa = std::sin(a);
    const double m[3][3] = {{ca, 0, sa}, {0, 1, 0}, {-sa, 0, ca}};
    memcpy(joint[j], m, sizeof m);
  }
  V3 corner[8];
  for (u32 v = 0; v < nv; v++) {
    corner[v] = {mid.x + ((v & 1) ? 1 : -1) * half_box[0], mid.y + ((v & 2) ? 1 : -1) * half_box[1],
                 mid.z + ((v & 4) ? 1 : -1) * half_box[2]};
    const int j = box_joints == 1 ? 0 : (v & 2) ? 1 : 0;
    const V3 l = sub(corner[v], jpos[j]);
    // the point in the joint's space (its rotation's transpose)
    const double p[3] = {joint[j][0][0] * l.x + joint[j][1][0] * l.y + joint[j][2][0] * l.z,
                         joint[j][0][1] * l.x + joint[j][1][1] * l.y + joint[j][2][1] * l.z,
                         joint[j][0][2] * l.x + joint[j][1][2] * l.y + joint[j][2][2] * l.z};
    putf(GEO + verts + 16 * v, (float)p[0], (float)p[1], (float)p[2], 1.f);
    ee[GEO + refs + 2 * v] = (u8)j;
    ee[GEO + refs + 2 * v + 1] = (u8)j;  // the last two are blended between two refs, the same here
  }
  // vertices 6 and 7: half and half (both refs name the same joint)
  for (u32 v = 6; v < 8; v++) {
    const float w = 0.25f;
    memcpy(ee + GEO + verts + 16 * v + 12, &w, 4);
  }
  static const u8 T[12][3] = {{0, 1, 3}, {0, 3, 2}, {4, 7, 5}, {4, 6, 7}, {0, 4, 5}, {0, 5, 1},
                              {2, 3, 7}, {2, 7, 6}, {0, 2, 6}, {0, 6, 4}, {1, 5, 7}, {1, 7, 3}};
  for (u32 t = 0; t < nt; t++) {
    ee[GEO + tris + 4 * t] = T[t][0];
    ee[GEO + tris + 4 * t + 1] = T[t][flip ? 2 : 1];
    ee[GEO + tris + 4 * t + 2] = T[t][flip ? 1 : 2];
    ee[GEO + tris + 4 * t + 3] = 0;
  }
  // each edge once: the vertices in the first triangle's order, then the
  // triangle that has it in that order and the one that has it reversed
  u32 found = 0;
  for (u32 t = 0; t < nt; t++)
    for (int k = 0; k < 3; k++) {
      const u8* a = ee + GEO + tris + 4 * t;
      const u8 i0 = a[k], i1 = a[(k + 1) % 3];
      for (u32 o = t + 1; o < nt; o++) {
        const u8* b = ee + GEO + tris + 4 * o;
        for (int q = 0; q < 3; q++)
          if (b[q] == i1 && b[(q + 1) % 3] == i0 && found < ne) {
            u8* e = ee + GEO + edges + 4 * found++;
            e[0] = i0; e[1] = i1; e[2] = (u8)t; e[3] = (u8)o;
          }
      }
    }
  CHECK(found == ne, "edges %u", found);

  // the bones as new-bones-mtx-calc-asm leaves them: camera-rot * joint
  for (int j = 0; j < 2; j++)
    for (int c = 0; c < 4; c++) {
      const double w[4] = {c < 3 ? joint[j][0][c] : jpos[j].x, c < 3 ? joint[j][1][c] : jpos[j].y,
                           c < 3 ? joint[j][2][c] : jpos[j].z, c < 3 ? 0. : 1.};
      float o[4];
      for (int r = 0; r < 4; r++)
        o[r] = (float)(rot[0][r] * w[0] + rot[1][r] * w[1] + rot[2][r] * w[2] + rot[3][r] * w[3]);
      memcpy(ee + BONES + 128 * (1 + j) + 16 * c, o, 16);
    }

  // draw-bones-shadow's packet: five settings, then the geo and the bones
  // by reference. The bottom plane is 1 m under the ground.
  const V3 light = {-0.4226, -0.9063, 0.0};
  const double ground = 20 * M, bottom = 19 * M;
  at = PACKET;
  quad(5u | (1u << 28), 0, 0, 0);
  putf(at, (float)mid.x, (float)mid.y, (float)mid.z, 0.f);
  put32(at + 12, 4);  // shadow-flags: the planes are the world's, as Jak's are
  at += 16;
  putf(at, (float)light.x, (float)light.y, (float)light.z, 409600.f); at += 16;
  putf(at, 0, 1, 0, (float)-bottom); at += 16;
  putf(at, 0, 1, 0, (float)-(ground + 3 * M)); at += 16;
  putf(at, 409600.f, 0, 0, 0); at += 16;
  quad(qwc | (3u << 28), GEO, 0, 0);
  quad(3u * 8u | (3u << 28), BONES, 0, 0);
  quad(7u << 28, 0, 0, 0);

  // *shadow-data* (shadow-cpu.gc)
  putf(SHADOW_DATA, 256.5f, 112.5f, 0, 0);
  putf(SHADOW_DATA + 16, 0.001953125f, 0.00390625f, 0, 0);
  at = SHADOW_DATA + 32;
  quad(0x80, 0, 0, 0x82);
  quad(0, 0x80, 0, 0x7f);
  quad(1u << 28, 0, 0x91000000u, 0x6C000000u);  // cnt; flusha; unpack-v4-32
  quad(1u << 28, 0, 0, 0x6E000000u);            // dma-cnt; nop, unpack-v4-8

  // the shadow bucket: shadow-vu1-init-buffer's DMA, then shadow-execute's
  for (u32 i = 0; i < 70; i++) {
    at = GROUP + 16 * i;
    quad(2u << 28, i + 1 < 70 ? GROUP + 16 * (i + 1) : 0x3F000u, 0, 0);
  }
  at = 0x3F000;
  quad(7u << 28, 0, 0, 0);
  put32(GROUP + 16 * 47 + 4, DMA);
  at = DMA;
  quad(13u | (1u << 28), 0, 0x01000404u, 0x6C000000u | (13u << 16) | 0x370u);
  putf(at, 1.f / 1024, 1.f / 512, (float)(1 / half), (float)(1 / fog_slope)); at += 16;
  putf(at, 1024, 512, (float)half, (float)fog_slope); at += 16;
  copy_quad(SHADOW_DATA);
  copy_quad(SHADOW_DATA + 16);
  putf(at, 2048, 2048, (float)(0.5 * (hi + lo)), 0); at += 16;
  putf(at, (float)fog_slope, 0, 0, 0); at += 16;
  copy_quad(SHADOW_DATA + 32);
  copy_quad(SHADOW_DATA + 48);
  quad(1, 1u << 28, 0xE, 0);
  quad(0, 0, 0x3F, 0);
  quad(0, 0x3F800000u, 0x01, 0);
  // *shadow-vu1-tri-template*: PRE, textured fans, rgbaq then st + xyzf2
  const u32 prim = (1u << 14) | ((5u | (1u << 4)) << 15);
  u64 tri = 1, four = 1;
  for (int i = 0; i < 4; i++) {
    if (i < 3) tri |= (u64)0x42 << (4 + 8 * i);
    four |= (u64)0x42 << (4 + 8 * i);
  }
  quad(1u | (1u << 15), prim | (7u << 28), (u32)tri, (u32)(tri >> 32));
  quad(1u | (1u << 15), prim | (9u << 28), (u32)four, (u32)(four >> 32));
  quad(4u | (1u << 28), 0, 0x01000404u, 0x6C000000u | (4u << 16) | 0x3ACu);
  quad(1, 2u << 28, 0x1E, 0);
  quad(0, 0, 0x3F, 0);
  quad(0, 0, 0, 0);
  quad(3u | (1u << 15), prim | (2u << 28), 0x42, 0);
  quad(4u | (1u << 28), 0, 0x01000404u, 0x6C000000u | (4u << 16));
  for (int i = 0; i < 4; i++) copy_quad(CAMERA + 156 + 16 * (u32)i);
  quad(1u << 28, 0, 0x95000000u | 0xAu, 0x90000000u);

  Mips2C::ExecutionContext ctx;
  memset(&ctx, 0, sizeof ctx);
  ctx.gprs[Mips2C::a0].du64[0] = PACKET;
  ctx.gprs[Mips2C::a1].du64[0] = at;
  ctx.gprs[Mips2C::sp].du64[0] = STACK;
  ctx.gprs[Mips2C::s7].du64[0] = SYMS + 0x800;
  g_execute(&ctx);
  const u32 end = ctx.gprs[Mips2C::v0].du32[0];
  CHECK(end > at && end < STACK - 0x1000, "shadow-execute returned %08x from %08x", end, at);
  at = end;
  quad(2u << 28, GROUP + 16 * 48, 0, 0);

  static gs_frame out;
  gs_frame_submit(ee, sizeof ee, GROUP, &out);

  // back to the world, as merc_clip_matrix does (camera-rot is a rotation)
  auto world = [&](const float* p) -> V3 {
    const double c[3] = {p[0] - rot[3][0], p[1] - rot[3][1], p[2] - rot[3][2]};
    return {ax[0].x * c[0] + ax[1].x * c[1] + ax[2].x * c[2], ax[0].y * c[0] + ax[1].y * c[1] + ax[2].y * c[2],
            ax[0].z * c[0] + ax[1].z * c[1] + ax[2].z * c[2]};
  };
  const V3 locus = {mid.x + light.x * 409600, mid.y + light.y * 409600, mid.z + light.z * 409600};
  V3 dual[8];
  for (int v = 0; v < 8; v++) {
    const V3 r = sub(locus, corner[v]);
    const double t = (bottom - corner[v].y) / r.y;
    dual[v] = {corner[v].x + r.x * t, bottom, corner[v].z + r.z * t};
  }
  const u32 n = gk_shadow_tri_count;
  CHECK(n > 0 && !gk_shadow_bad_vertex && !gk_shadow_tri_dropped, "tris %u bad %u dropped %u", n,
        gk_shadow_bad_vertex, gk_shadow_tri_dropped);
  // the port's camera: x right, looking down -z, meters
  C3D_Mtx proj, view, clip;
  Mtx_Zeros(&proj);
  Mtx_Zeros(&view);
  proj.r[0].x = 1.7f; proj.r[1].y = 2.3f; proj.r[2].z = 0.001f; proj.r[2].w = 0.1f; proj.r[3].z = -1.f;
  for (int c = 0; c < 3; c++) {
    const double sign = c == 1 ? 1 : -1;  // right = -left, back = -forward
    view.r[c].x = (float)(sign * ax[c].x);
    view.r[c].y = (float)(sign * ax[c].y);
    view.r[c].z = (float)(sign * ax[c].z);
    view.r[c].w = (float)(-sign * dot(ax[c], eye) / M);
  }
  view.r[3].w = 1.f;
  CHECK(merc_clip_matrix(&proj, &view, rot, &clip), "merc_clip_matrix refused the camera");
  double worst = 0, wrong_space = 0, worst_clip = 0;
  u32 front = 0;
  for (u32 t = 0; t < n; t++) {
    front += !gk_shadow_tris[t].back;
    for (int k = 0; k < 3; k++) {
      const float* p = gk_shadow_tris[t].p[k];
      const V3 w = world(p), raw = {p[0], p[1], p[2]};
      double best = 1e30, best_raw = 1e30;
      for (int v = 0; v < 8; v++)
        for (int s = 0; s < 2; s++) {
          const V3 e = sub(w, s ? dual[v] : corner[v]), er = sub(raw, s ? dual[v] : corner[v]);
          best = std::fmin(best, std::sqrt(dot(e, e)));
          best_raw = std::fmin(best_raw, std::sqrt(dot(er, er)));
        }
      C3D_Mtx pv;
      Mtx_Multiply(&pv, &proj, &view);
      for (int r = 0; r < 4; r++) {
        const double got = clip.r[r].x * raw.x + clip.r[r].y * raw.y + clip.r[r].z * raw.z + clip.r[r].w;
        const double want = pv.r[r].x * w.x / M + pv.r[r].y * w.y / M + pv.r[r].z * w.z / M + pv.r[r].w;
        worst_clip = std::fmax(worst_clip, std::fabs(got - want));
      }
      worst = std::fmax(worst, best);
      wrong_space = std::fmax(wrong_space, best_raw);
    }
  }
  CHECK(worst_clip < 1e-3, "merc_clip_matrix is %g off in clip space", worst_clip);
  CHECK(worst < 0.02 * M, "a volume point is %.1f units from where it belongs", worst);

  // the stencil's count on the ground
  int in_ok = 0, out_ok = 0, bad = 0, lo_count = 99, hi_count = -99;
  for (int i = -60; i <= 60; i++)
    for (int j = -40; j <= 40; j++) {
      const V3 g = {mid.x + i * 0.05 * M + 7, ground, mid.z + j * 0.05 * M + 3};
      // lit unless the line towards the locus's far side meets the box above it
      const V3 r = sub(g, locus);
      auto hit = [&](double grow) {
        double t0 = 1, t1 = 1e9;
        const double c[3] = {mid.x, mid.y, mid.z}, o[3] = {locus.x, locus.y, locus.z}, dd[3] = {r.x, r.y, r.z};
        for (int k = 0; k < 3; k++) {
          const double h = half_box[k] * grow;
          if (std::fabs(dd[k]) < 1e-9) {
            if (std::fabs(o[k] - c[k]) > h) return false;
            continue;
          }
          double a = (c[k] - h - o[k]) / dd[k], b = (c[k] + h - o[k]) / dd[k];
          if (a > b) std::swap(a, b);
          t0 = std::fmax(t0, a);
          t1 = std::fmin(t1, b);
        }
        return t0 < t1;
      };
      const bool dark = hit(0.97), maybe = hit(1.03);
      if (dark != maybe) continue;  // on the shadow's edge: rounding decides
      int count = 0;
      for (u32 t = 0; t < n; t++) {
        const V3 w[3] = {world(gk_shadow_tris[t].p[0]), world(gk_shadow_tris[t].p[1]), world(gk_shadow_tris[t].p[2])};
        if (crosses(eye, g, w)) count += gk_shadow_tris[t].back ? -1 : 1;
      }
      if (dark) {
        lo_count = count < lo_count ? count : lo_count;
        hi_count = count > hi_count ? count : hi_count;
      }
      if (count == (dark ? 1 : 0))
        (dark ? in_ok : out_ok)++;
      else
        bad++;
    }
  CHECK(!bad && in_ok > 50 && out_ok > 50, "ground points: %d in shadow and %d lit right, %d wrong", in_ok, out_ok, bad);
  printf("shadow frame, %s: %u triangles (%u front), worst point %.2f units off, ground %d dark / %d lit, %d wrong, "
         "count in the shadow %d..%d (unconverted: %.0f m off)\n",
         what, n, front, worst, in_ok, out_ok, bad, lo_count, hi_count, wrong_space / M);
}

int main() {
  (void)gs_vram();
  gk_ee_base = ee;
  using namespace Mips2C::jak1;
  shadow_xform_verts::link();
  shadow_init_vars::link();
  shadow_add_verts::link();
  shadow_add_facing_single_tris::link();
  shadow_add_single_edges::link();
  shadow_add_double_tris::link();
  shadow_add_double_edges::link();
  shadow_execute::link();
  set_symbol("*fake-scratchpad-data*", SPAD);
  set_symbol("*gsf-buffer*", GSF);
  set_symbol("*math-camera*", CAMERA);
  set_symbol("*shadow-data*", SHADOW_DATA);
  gs_set_shadow_hook(gk_shadow_vu1_mscal);
  gs_set_bucket_group(GROUP);
  const V3 at_box = {100 * M, 21 * M, -30 * M};
  run("from behind", {106 * M, 25 * M, -36 * M}, at_box, false, 2);
  run("from the side", {93 * M, 23 * M, -29 * M}, at_box, false, 2);
  run("other winding", {106 * M, 25 * M, -36 * M}, at_box, true, 2);
  printf("shadow frame: %s\n", fails ? "FAIL" : "ALL PASS");
  return fails ? 1 : 0;
}
