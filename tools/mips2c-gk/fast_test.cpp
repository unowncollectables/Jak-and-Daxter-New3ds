// fast_gk.cpp against OpenGOAL's translations of the same two functions, on
// the same random game memory: every byte of it, the results and the calls
// back into the game must agree. Runs as an ARM program (check.sh), so
// both use the console's own float arithmetic. With "old" or "new" it runs
// one side alone between roi_begin and roi_end, for tools/speed/armcount.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "game/mips2c/mips2c_private.h"
#include "game/kernel/jak1/kscheme.h"
#include "fast_gk.h"

namespace Mips2C::jak1 {
namespace sp_process_block_2d { u64 execute(void*); void link(); }
namespace render_ocean_quad { u64 execute(void*); void link(); }
namespace init_ocean_far_regs { u64 execute(void*); void link(); }
namespace draw_large_polygon_ocean { void link(); }
}  // namespace Mips2C::jak1
extern "C" __attribute__((noinline)) void roi_begin() { asm volatile(""); }
extern "C" __attribute__((noinline)) void roi_end() { asm volatile(""); }

constexpr u32 kSize = 0x40000, kCells = 0x1000, kStack = 0x3f000, kSt = 0x147d24, kPp = 0x2000;
constexpr u32 kFrame = 0x3000, kInfo = 0x4000, kSprites = 0x14000, kCam = 0x20004, kSky = 0x20804, kSpad = 0x21000,
              kVerts = 0x28000, kDma = 0x28800, kOut = 0x29000;
alignas(16) static u8 mem_a[kSize], mem_b[kSize], start[kSize];
u8* g_ee_main_mem = mem_a;
u8* g_ee_main_mem_exec = mem_a;
extern "C" void gk_logf(const char*, ...) {}
extern "C" void gk_m2c_misaligned(unsigned, void*) { printf("misaligned\n"); exit(1); }
[[noreturn]] void private_assert_failed(const char* e, const char*, int l, const char*, const char*) { printf("assert %s %d\n", e, l); exit(1); }
[[noreturn]] void private_assert_failed(const char* e, const char*, int l, const char*, const std::string_view&) { printf("assert %s %d\n", e, l); exit(1); }
extern "C" int _getentropy(void*, unsigned) { return -1; }
namespace Mips2C {
LinkedFunctionTable gLinkedFunctionTable;
void LinkedFunctionTable::reg(const std::string&, u64 (*)(void*), u32) {}
}  // namespace Mips2C
static const char* const names[] = {"*sp-frame-time*", "sp-free-particle", "sp-orbiter", "sp-relaunch-particle-2d",
                                    "*math-camera*", "*sky-tng-data*", "*fake-scratchpad-data*"};
static const u32 values[] = {kFrame, 0x100004, 0x100008, 0x10000c, kCam, kSky, kSpad};
namespace jak1 {
// cells in both memories at the same place: the pointers the functions keep
// are to mem_a, whose cells nothing writes
GkSymRef intern_from_c(const char* name) {
  for (u32 i = 0; i < 7; i++)
    if (!strcmp(name, names[i])) return {mem_a + kCells + 8 * i};
  return {mem_a + kCells + 0x800};
}
}  // namespace jak1

static u32 seed = 1;
static u32 rnd() { return seed = seed * 1664525u + 1013904223u, seed >> 8; }
static float frnd(float lo, float hi) { return lo + (hi - lo) * (float)(rnd() & 0xffff) / 65535.f; }
static u32 call_hash, calls;
static u32& word(u32 at) { return *(u32*)(g_ee_main_mem + at); }
static float& real(u32 at) { return *(float*)(g_ee_main_mem + at); }
// what the game's functions do to a particle, as far as the caller can tell
extern "C" unsigned long long gk_m2c_call_goal8(unsigned fn, const unsigned long long* a, unsigned pp, unsigned st) {
  const u32 n = fn == 0x100004 || fn == 0x10000c ? 4 : 3;
  calls++;
  call_hash = call_hash * 31u + fn + pp + st;
  for (u32 i = 0; i < n; i++) call_hash = call_hash * 31u + (u32)a[i];
  const u32 info = fn == 0x10000c || fn == 0x100004 ? (u32)a[2] : (u32)a[1];
  const u32 sprite = (u32)a[n - 1];
  u32 h = call_hash;
  if (fn == 0x100004) word(info + 128) = st;
  if (fn == 0x100008) { real(sprite + 0) += 3.f; real(sprite + 12) = -1.f; if (h & 1) real(sprite + 44) = 0.f; }
  if (fn == 0x10000c) { real(info + 16) = (float)(h & 255); word(info + 100) = h & 1023; word(info + 104) ^= h & 7; }
  if (fn == 0x100010) { real(info + 24) = (float)(h & 63); if (h & 4) word(info + 120) = 0; if (h & 8) word(info + 104) |= 128; }
  return 0;
}
static u32 slow(u64 (*f)(void*), const u32* args) {
  static Mips2C::ExecutionContext c;
  memset(&c, 0, sizeof c);
  static const int regs[8] = {4, 5, 6, 7, 8, 9, 10, 11};
  for (int i = 0; i < 8; i++) c.gprs[regs[i]].ds64[0] = (s32)args[i];
  c.gprs[Mips2C::s6].du64[0] = kPp;
  c.gprs[Mips2C::s7].du64[0] = kSt;
  c.gprs[Mips2C::sp].du64[0] = kStack;
  f(&c);
  return c.gprs[Mips2C::v0].du32[0];
}
constexpr u32 kCount = 64;
static void particles(u32 busy, u32 calls_too) {
  word(kFrame) = 5 * (1 + rnd() % 4);
  real(kFrame + 4) = frnd(.8f, 4.f);
  real(kFrame + 8) = real(kFrame + 4);
  real(kFrame + 12) = real(kFrame + 4);
  for (u32 i = 0; i < kCount; i++) {
    const u32 p = kInfo + 144 * i, v = kSprites + 48 * i;
    for (u32 k = 0; k < 24; k++) real(p + 4 * k) = frnd(-50.f, 50.f);
    for (u32 k = 0; k < 12; k++) real(v + 4 * k) = frnd(-400.f, 4000.f);
    for (u32 k = 8; k < 12; k++) real(v + 4 * k) = rnd() & 3 ? frnd(0.f, 128.f) : rnd() & 1 ? 0.f : -0.f;
    for (u32 k = 12; k < 16; k++) real(p + 4 * k) = rnd() & 1 ? 0.f : frnd(-2.f, .5f);
    if (!(rnd() & 7)) real(v + 24) = frnd(-90000.f, 90000.f);
    real(p + 96) = rnd() & 1 ? 0.f : frnd(.9f, 1.f);
    word(p + 100) = rnd() & 7 ? rnd() % 600 : rnd() & 1 ? 0xffffffffu : 0;
    word(p + 104) = rnd() & (1 | 2 | 4 | 64 | (calls_too ? 128 : 0) | (rnd() & 1 ? 8192 : 0));
    word(p + 112) = calls_too && !(rnd() & 7) ? 0x100010 : 0;
    word(p + 116) = rnd() % 60 - 5;
    word(p + 120) = calls_too && !(rnd() & 3) ? 0x5000 : 0;
    word(p + 128) = rnd() % 100 < busy ? kSt + 8 : kSt;
  }
}
static void camera() {
  // a camera's matrix over the sea, as math-camera keeps it
  const float a = frnd(0.f, 6.28f), s = sinf(a), c = cosf(a), t = frnd(-.5f, .3f), st = sinf(t), ct = cosf(t);
  const float n = 409.6f, sx = 1.1f * n, sy = -1.5f * n;
  const float m[4][4] = {{c * sx, s * st * sy, 1.0001f * s * ct, s * ct},
                         {0, ct * sy, -1.0001f * st, -st},
                         {-s * sx, c * st * sy, 1.0001f * c * ct, c * ct},
                         {frnd(-9e6f, 9e6f), frnd(1e4f, 3e6f), -9e3f, frnd(-9e4f, 9e4f)}};
  for (u32 i = 0; i < 4; i++)
    for (u32 k = 0; k < 4; k++) real(kCam + 572 + 16 * i + 4 * k) = m[i][k];
  const float v700[4] = {1.f / 512, 1.f / 448, 1.f, 1.f}, v716[4] = {256.f, 112.f, 8e6f, 200.f}, v732[4] = {2048.f, 2048.f, 8e6f, 200.f};
  for (u32 k = 0; k < 4; k++) {
    real(kCam + 700 + 4 * k) = v700[k];
    real(kCam + 716 + 4 * k) = v716[k];
    real(kCam + 732 + 4 * k) = v732[k];
    word(kSky + 44 + 4 * k) = 0x30000000 + rnd();
  }
  real(kCam + 828) = 409.6f;
  real(kCam + 124) = 255.f;
  real(kCam + 128) = 150.f;
}
static void quad() {
  const float x = frnd(-2e6f, 2e6f), z = frnd(-2e6f, 2e6f), e = frnd(1e5f, 9e5f);
  for (u32 k = 0; k < 4; k++) {
    const u32 at = kVerts + 48 * k;
    real(at) = x + (k & 1 ? e : 0.f);
    real(at + 4) = 0.f;
    real(at + 8) = z + (k & 2 ? e : 0.f);
    real(at + 12) = 1.f;
    for (u32 i = 4; i < 8; i++) real(at + 4 * i) = frnd(0.f, 2.f);
    for (u32 i = 8; i < 12; i++) real(at + 4 * i) = frnd(0.f, 255.f);
  }
  word(kDma + 4) = kOut;
}
// a corner that was not cut keeps its colours, and four of them make a quad
static bool is_whole() {
  if (word(kOut) != 4) return false;
  for (u32 k = 0; k < 4; k++)
    for (u32 i = 0; i < 4; i++)
      if ((s32)word(kOut + 32 + 48 * k + 4 * i) != (s32)real(kVerts + 48 * k + 32 + 4 * i)) return false;
  return true;
}
static u64 (*const init_regs)(void*) = Mips2C::jak1::init_ocean_far_regs::execute;
int main(int argc, char** argv) {
  const int side = argc < 2 ? 0 : !strcmp(argv[1], "old") ? 1 : 2;  // 0: compare
  const bool sea = argc > 2 && !strcmp(argv[2], "sea");
  for (u32 i = 0; i < 7; i++) word(kCells + 8 * i) = values[i];
  memcpy(mem_b + kCells, mem_a + kCells, 64);
  Mips2C::jak1::sp_process_block_2d::link();
  Mips2C::jak1::render_ocean_quad::link();
  Mips2C::jak1::init_ocean_far_regs::link();
  Mips2C::jak1::draw_large_polygon_ocean::link();
  gk_fast_link();
  u32 total = 0, whole = 0, none = 0, cut = 0, bad = 0;
  if (side == 0 || !sea) {
    const u32 args[8] = {0x7000, kInfo, kSprites, 9, kCount, kSt, 0, 0};
    for (u32 round = 0; round < (side ? 8u : 400u); round++) {
      g_ee_main_mem = mem_a;
      particles(side ? 60 : 90, side == 0);
      u32 a2[8];
      memcpy(a2, args, sizeof a2);
      if (side == 0 && round % 5 == 4) a2[5] = kSt + 8;
      memcpy(start, mem_a, kSize);
      u32 r1 = 0, r2 = 0;
      if (side == 1) { roi_begin(); r1 = slow(Mips2C::jak1::sp_process_block_2d::execute, a2); roi_end(); continue; }
      if (side == 2) { roi_begin(); gk_fast_sp_process_block_2d(a2, kPp, kSt, &r2); roi_end(); continue; }
      call_hash = 0;
      const u32 before = calls;
      r1 = slow(Mips2C::jak1::sp_process_block_2d::execute, a2);
      const u32 h1 = call_hash, n1 = calls - before;
      memcpy(mem_b, start, kSize);
      g_ee_main_mem = mem_b;
      call_hash = 0;
      const int ok = gk_fast_sp_process_block_2d(a2, kPp, kSt, &r2);
      total += n1;
      // but for the stack the translation saves its registers on
      if (!ok || r1 != r2 || h1 != call_hash || calls - before != 2 * n1 || memcmp(mem_a, mem_b, kStack - 0x1000)) bad++;
    }
    if (!side) printf("sp-process-block-2d: 400 blocks, %lu calls back, %lu differ\n", (unsigned long)total, (unsigned long)bad);
  }
  if (side == 0 || sea) {
    const u32 args[8] = {kVerts, kDma, kSt, 0, 0, 0, 0, 0};
    u32 wrong = 0;
    for (u32 round = 0; round < (side ? 300u : 20000u); round++) {
      g_ee_main_mem = mem_a;
      if (round % 40 == 0) { camera(); slow(init_regs, args); }
      quad();
      memcpy(start + kVerts, mem_a + kVerts, 0x2000);
      u32 r1 = 0, r2 = 0;
      if (side == 1) { roi_begin(); r1 = slow(Mips2C::jak1::render_ocean_quad::execute, args); roi_end(); continue; }
      if (side == 2) { roi_begin(); gk_fast_render_ocean_quad(args, kPp, kSt, &r2); roi_end(); continue; }
      r1 = slow(Mips2C::jak1::render_ocean_quad::execute, args);
      memcpy(mem_b + kVerts, start + kVerts, 0x2000);
      g_ee_main_mem = mem_b;
      const int ok = gk_fast_render_ocean_quad(args, kPp, kSt, &r2);
      if (r1 == kSt) none++; else if (is_whole()) whole++; else cut++;
      if (!ok || r1 != r2 || memcmp(mem_a + kVerts, mem_b + kVerts, 0x2000)) wrong++;
    }
    if (!side) printf("render-ocean-quad: %lu whole, %lu out of sight, %lu cut, %lu differ\n",
                      (unsigned long)whole, (unsigned long)none, (unsigned long)cut, (unsigned long)wrong);
    bad += wrong;
    if (!side && (!whole || !none || !cut)) bad++;
  }
  if (!side && total < 1000) bad++;
  if (!side) puts(bad ? "FAILED" : "fast mips2c functions: PASS");
  return bad != 0;
}
