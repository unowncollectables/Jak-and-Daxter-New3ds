// bg3_tie_geom against the game's own choice of a tie instance's model:
// OpenGOAL's translation of draw-inline-array-instance-tie
// (game/mips2c/jak1_functions/tie_methods.cpp, compiled from the pinned
// checkout by tie_rule_test.sh, never copied here), which its PC version
// never calls. Random cameras, guard planes, prototypes and instances; each
// instance has a prototype of its own, so the prototype's count of
// instances per model (count, and generic-count for the shiny ones) says
// which model the game took. No game data.
#include "game/mips2c/mips2c_private.h"

#include <cstdio>
#include <random>

#include "game/kernel/jak1/kscheme.h"
extern "C" {
#include "bg3_runtime.h"
}

[[noreturn]] void private_assert_failed(const char* e, const char* f, int l, const char*, const char*) {
  printf("assert %s at %s:%d\n", e, f, l);
  __builtin_trap();
}
[[noreturn]] void private_assert_failed(const char* e, const char* f, int l, const char*, const std::string_view&) {
  printf("assert %s at %s:%d\n", e, f, l);
  __builtin_trap();
}

alignas(64) static u8 ee[1 << 22];
u8* g_ee_main_mem = ee;
u8* g_ee_main_mem_exec = ee;

enum : u32 {
  SYMS = 0x1000,
  WORK = 0x4000,      // *instance-tie-work-copy*, a structure
  CAMERA = 0x6004,    // *math-camera*, a basic
  WIND = 0x8000,
  SPAD = 0x10000,     // *fake-scratchpad-data*
  PROTOS = 0x20004,   // basics, 256 bytes apart
  INST = 0x40000,     // the inline array's first instance, 64 bytes each
  VIS = 0x60000,
  DMABUF = 0x70004,   // a dma-buffer basic
  DMAOUT = 0x100000,
  STACK = 0x300000,
};
static void put32(u32 a, u32 v) { memcpy(ee + a, &v, 4); }
static void putf(u32 a, float v) { memcpy(ee + a, &v, 4); }
static void put4f(u32 a, const float* v) { memcpy(ee + a, v, 16); }
static u16 get16(u32 a) {
  u16 v;
  memcpy(&v, ee + a, 2);
  return v;
}

namespace jak1 {
static const char* g_names[32];
static int g_nnames;
Ptr<Symbol> intern_from_c(const char* name) {
  int i = 0;
  while (i < g_nnames && strcmp(g_names[i], name)) i++;
  if (i == g_nnames) g_names[g_nnames++] = name;
  return Ptr<Symbol>(SYMS + 4u * (u32)i);
}
}  // namespace jak1
static void set_symbol(const char* name, u32 v) { memcpy(jak1::intern_from_c(name).c(), &v, 4); }

static u64 (*g_execute)(void*);
namespace Mips2C {
LinkedFunctionTable gLinkedFunctionTable;
void LinkedFunctionTable::reg(const std::string& name, u64 (*exec)(void*), u32) {
  if (name == "draw-inline-array-instance-tie") g_execute = exec;
}
u32 LinkedFunctionTable::get(const std::string&) { return 0; }
namespace jak1 {
namespace draw_inline_array_instance_tie { void link(); }
}  // namespace jak1
}  // namespace Mips2C

int main() {
  set_symbol("*instance-tie-work-copy*", WORK);
  set_symbol("*wind-work*", WIND);
  set_symbol("*math-camera*", CAMERA);
  set_symbol("*fake-scratchpad-data*", SPAD);
  Mips2C::jak1::draw_inline_array_instance_tie::link();
  if (!g_execute) {
    printf("draw-inline-array-instance-tie did not link\n");
    return 1;
  }
  std::mt19937 rng(20261229);
  auto uni = [&](float a, float b) { return std::uniform_real_distribution<float>(a, b)(rng); };
  int trials = 0, bad = 0, took[2][4] = {{0}};
  for (int round = 0; round < 3000; round++) {
    memset(ee + WORK, 0, 512);
    // the work's constants, as tie-work.gc has them
    const float wind_const[4] = {0.5f, 100.f, 0.0166f, -1.f}, constant[4] = {4096.f, 128.f, 0, 0},
                far_morph[4] = {1.f, 0, 0, 256.f};
    put4f(WORK + 0, wind_const);
    put4f(WORK + 64, constant);
    put4f(WORK + 80, far_morph);
    // the camera: a random turn and place; near distance d, 32 d for tie-near
    Bg3TieView view{};
    // one round in four: the camera at the origin looking down z, whole
    // numbers, and spheres right on the edges (near distance, mid- and
    // far-plane), where only the exact test gives the game's answer
    const bool exact = round % 4 == 0;
    {
      float a = exact ? 0.f : uni(0, 6.2832f), b = exact ? 0.f : uni(-1.2f, 1.2f);
      float fwd[3] = {cosf(b) * sinf(a), sinf(b), cosf(b) * cosf(a)};
      float right[3] = {cosf(a), 0, -sinf(a)};
      float up[3] = {fwd[1] * right[2] - fwd[2] * right[1], fwd[2] * right[0] - fwd[0] * right[2],
                     fwd[0] * right[1] - fwd[1] * right[0]};
      float pos[3] = {uni(-4e6f, 4e6f), uni(-2e5f, 2e5f), uni(-4e6f, 4e6f)};
      if (exact) pos[0] = pos[1] = pos[2] = 0.f;
      // camera-rot: rows x, y, z axes' components (camera space = world * rot), translation last
      for (int i = 0; i < 3; i++) {
        view.camera_rot[i][0] = right[i];
        view.camera_rot[i][1] = up[i];
        view.camera_rot[i][2] = fwd[i];
        view.camera_rot[i][3] = 0;
      }
      for (int j = 0; j < 3; j++) {
        const float* ax = j == 0 ? right : j == 1 ? up : fwd;
        view.camera_rot[3][j] = -(ax[0] * pos[0] + ax[1] * pos[1] + ax[2] * pos[2]);
      }
      view.camera_rot[3][3] = 1.f;
      const float d = exact ? (float)(512 + rng() % 1536) : uni(512.f, 2048.f);
      view.near_z = 32.f * d;
      // four guard planes through the camera, the view's sides widened
      const float sx = uni(1.f, 4.f), sy = uni(0.6f, 3.f);
      const float n[4][3] = {{1, 0, sx}, {-1, 0, sx}, {0, 1, sy}, {0, -1, sy}};
      for (int i = 0; i < 4; i++) {
        float w[3];
        for (int k = 0; k < 3; k++) w[k] = n[i][0] * right[k] + n[i][1] * up[k] + n[i][2] * fwd[k];
        const float l = sqrtf(w[0] * w[0] + w[1] * w[1] + w[2] * w[2]);
        for (int k = 0; k < 3; k++) view.guard[k][i] = w[k] / l;
        view.guard[3][i] = (w[0] * pos[0] + w[1] * pos[1] + w[2] * pos[2]) / l;
      }
      if (exact && round % 8 == 0)
        for (int i = 0; i < 4; i++) view.guard[3][i] = -1e9f;  // nothing reaches them
      float hmge[4] = {uni(0, 1e5f), uni(1e5f, 1e6f), view.near_z, 1.f};
      put4f(WORK + 16, hmge);
      for (int i = 0; i < 4; i++) put4f(WORK + 128 + 16 * i, view.guard[i]);
      // *math-camera*: plane (all four accept everything), camera-rot
      const float accept[4][4] = {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {-1e30f, -1e30f, -1e30f, -1e30f}};
      for (int i = 0; i < 4; i++) {
        put4f(CAMERA + 860 + 16 * i, accept[i]);
        put4f(CAMERA + 364 + 16 * i, view.camera_rot[i]);
      }
      // where an instance's centre may be: around the camera, often in front
      for (int i = 0; i < 4; i++) (void)i;
      const int n_inst = 1 + (int)(rng() % 32);
      std::vector<Bg3TieInstance> inst(n_inst);
      std::vector<Bg3TieProto> proto(n_inst);
      memset(ee + PROTOS - 4, 0, 256 * 32);
      memset(ee + INST, 0, 64 * 32);
      memset(ee + VIS, 0xff, 64);
      for (int i = 0; i < n_inst; i++) {
        Bg3TieProto& p = proto[i];
        p.flags = (rng() % 3 == 0) ? 2u : 0u;
        float a0 = uni(0, 2e5f), a1 = a0 + uni(0, 2e5f), a2 = a1 + uni(0, 4e5f), a3 = a2 + uni(0, 8e5f);
        if (rng() % 8 == 0) a3 = a2;  // equal edges
        if (exact) {
          a0 = (float)(rng() % 100000);
          a1 = a0 + (float)(rng() % 100000);
          a2 = a1 + (float)(rng() % 300000);
          a3 = a2 + (float)(rng() % 600000);
        }
        p.dists[0] = a0;
        p.dists[1] = a1;
        p.dists[2] = a2;
        p.dists[3] = a3;
        p.envmap_fade_far = uni(0, 6e5f);
        p.envmap_rfade = uni(1e-5f, 1e-3f);
        const u32 pb = PROTOS + 256u * (u32)i;  // basic pointer: field f at pb + f - 4
        put32(pb + 8 - 4, p.flags);
        put4f(pb + 32 - 4, p.dists);
        const float rd[4] = {1.f / (a1 - a0 + 1.f), 1.f / (a2 - a1 + 1.f), 1.f / (a3 - a2 + 1.f), 0.f};
        put4f(pb + 48 - 4, rd);  // rdists, stiffness (w) 0: no wind
        putf(pb + 128 - 4, p.envmap_rfade);
        putf(pb + 132 - 4, p.envmap_fade_far);
        for (int g = 0; g < 4; g++) {
          ee[pb + 112 - 4 + g] = 1;      // frag-count
          ee[pb + 116 - 4 + g] = (u8)g;  // index-start
        }
        for (int k = 0; k < 8; k++) ee[pb + 148 - 4 + k] = 1;  // color-index-qwc
        Bg3TieInstance& in = inst[i];
        // a sphere at a random place in the camera's space
        const float cz = rng() % 4 == 0 ? uni(-2e5f, 2e5f) : uni(0, 1.2e6f);
        const float cx = uni(-1.f, 1.f) * (fabsf(cz) * 4.f + 1e5f), cy = uni(-1.f, 1.f) * (fabsf(cz) * 3.f + 1e5f);
        const float r = rng() % 5 == 0 ? uni(0, 2e5f) : uni(0, 4e4f);
        for (int k = 0; k < 3; k++) in.sphere[k] = pos[k] + right[k] * cx + up[k] * cy + fwd[k] * cz;
        in.sphere[3] = r;
        if (exact) {
          const float er = (float)(rng() % 3 * 4096);
          const float edge[5] = {a2, a3, view.near_z, (float)(rng() % 1000000), a2 + 1.f};
          in.sphere[0] = (float)((int)(rng() % 2000) - 1000);
          in.sphere[1] = (float)((int)(rng() % 2000) - 1000);
          in.sphere[2] = edge[rng() % 5] + er;
          in.sphere[3] = er;
          if (rng() % 3 == 0) p.envmap_fade_far = in.sphere[2] - er + (float)(rng() % 3) - 1.f;
          putf(pb + 132 - 4, p.envmap_fade_far);
        }
        in.proto = (u16)i;
        const u32 ib = INST + 64u * (u32)i;
        put32(ib + 12, pb);
        put4f(ib + 16, in.sphere);
        put32(ib + 8, DMAOUT);  // colours: only an address for the DMA list
      }
      put32(DMABUF + 4, DMAOUT);
      Mips2C::ExecutionContext ctx;
      memset(&ctx, 0, sizeof ctx);
      ctx.gprs[Mips2C::a0].du64[0] = VIS;
      ctx.gprs[Mips2C::a1].du64[0] = INST + 4;
      ctx.gprs[Mips2C::a2].du64[0] = (u64)n_inst;
      ctx.gprs[Mips2C::a3].du64[0] = DMABUF;
      ctx.gprs[Mips2C::sp].du64[0] = STACK;
      ctx.gprs[Mips2C::s7].du64[0] = SYMS + 0x800;
      put32(WORK + 436, SYMS + 0x800);  // paused: #f
      g_execute(&ctx);
      for (int i = 0; i < n_inst; i++) {
        const u32 pb = PROTOS + 256u * (u32)i;
        int game = -1, generic = 0, seen = 0;
        for (int g = 0; g < 4; g++) {
          if (get16(pb + 80 - 4 + 2 * g)) game = g, seen++;
          if (get16(pb + 88 - 4 + 2 * g)) game = g, generic = 1, seen++;
        }
        const int ours = bg3_tie_geom(&view, &inst[i], &proto[i]);
        trials++;
        if (seen != 1 || ours != game) {
          if (bad++ < 10)
            printf("instance %d: the game took model %d%s (%d counts), bg3_tie_geom %d\n", i, game,
                   generic ? " with generic" : "", seen, ours);
        } else {
          took[generic][game]++;
        }
      }
    }
  }
  printf("tie models: %d instances, %d differ; the game took tie 0..3: %d %d %d %d, generic 1..3: %d %d %d\n",
         trials, bad, took[0][0], took[0][1], took[0][2], took[0][3], took[1][1], took[1][2], took[1][3]);
  const bool all = took[0][0] && took[0][1] && took[0][2] && took[0][3] && took[1][1] && took[1][2] && took[1][3];
  if (!all) printf("not every way was taken\n");
  printf(!bad && all ? "tie rule: ALL PASS\n" : "tie rule: FAIL\n");
  return !bad && all ? 0 : 1;
}
