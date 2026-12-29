// The port's side of running OpenGOAL's mips2c functions (see README.md).
//
// The port calls a mips2c function like any GOAL function: arguments in
// r0..r7, the process in r9, the memory base in r10, the symbol table in
// r11, the result in r0 (tools/opengoal/armv6-goalc-target.patch). An entry
// stub per function (mips2c_gk_arm.s) passes those here; this builds the
// ExecutionContext the translated function expects (a0..a3, t0..t3, s6,
// s7, a stack in game memory) and runs it. Calls back into GOAL go through
// gk_m2c_call_goal8 with the same register mapping.
#include <cstdio>
#include "game/mips2c/mips2c_private.h"
#include "game/kernel/jak1/kscheme.h"
#include "sky_regs.h"
#include "fast_gk.h"

extern "C" {
extern uint8_t* gk_ee_base;
uint32_t gk_m2c_symbol_cell(const char* name);  // EE offset of the value cell, 0 if none
uint32_t gk_kmalloc_common(uint32_t bytes);     // EE offset, 0 when out of memory
void gk_logf(const char* fmt, ...);
uint32_t gk_m2c_dispatch(uint32_t index, const uint32_t* args, uint32_t pp, uint32_t st);
int gk_m2c_init(void);
int gk_m2c_count(void);
const char* gk_m2c_name(int index);
int gk_m2c_fast;  // the port sets it (JAK_MIPS2C_FAST): run fast_gk.cpp's functions
}

// timed on the 3DS only: under Linux (tools/level-code/test) its svc is another call
#if defined(__arm__) && !defined(__linux__)
#define GK_M2C_TICKS 1
#endif

u8* g_ee_main_mem;
u8* g_ee_main_mem_exec;

namespace {
constexpr int kMaxFuncs = 64;
struct Entry {
  const char* name;
  u64 (*exec)(void*);
  u32 stack;
};
Entry g_funcs[kMaxFuncs];
gk_m2c_fast_fn g_fast[kMaxFuncs];
int g_nfuncs;
u32 g_stack_base, g_stack_size;
u32 g_dummy_cell;  // for a symbol the port does not have (logged)
}  // namespace

namespace Mips2C {
LinkedFunctionTable gLinkedFunctionTable;
void LinkedFunctionTable::reg(const std::string& name, u64 (*exec)(void*), u32 goal_stack_size) {
  if (g_nfuncs >= kMaxFuncs) {
    gk_logf("MIPS2C table full at %s", name.c_str());
    return;
  }
  // link() passes string literals, so keeping c_str() of a copy alive is enough
  static std::string names[kMaxFuncs];
  names[g_nfuncs] = name;
  g_funcs[g_nfuncs] = {names[g_nfuncs].c_str(), exec, goal_stack_size};
  if (name == "sp-process-block-2d") g_fast[g_nfuncs] = gk_fast_sp_process_block_2d;
  if (name == "render-ocean-quad") g_fast[g_nfuncs] = gk_fast_render_ocean_quad;
  g_nfuncs++;
}
u32 LinkedFunctionTable::get(const std::string& name) {
  for (int i = 0; i < g_nfuncs; i++)
    if (name == g_funcs[i].name) return (u32)i;
  return 0;
}
}  // namespace Mips2C

// common/util/Assert.cpp's job: the translated files ASSERT on their DMA
// and scratchpad bounds. Like the PC port, a failed one stops the game.
[[noreturn]] void private_assert_failed(const char* expr, const char* file, int line, const char* function,
                                        const char* msg) {
  gk_logf("MIPS2C assert %s at %s:%d (%s) %s", expr, file, line, function, msg ? msg : "");
  __builtin_trap();
}
[[noreturn]] void private_assert_failed(const char* expr, const char* file, int line, const char* function,
                                        const std::string_view& msg) {
  gk_logf("MIPS2C assert %s at %s:%d (%s) %.*s", expr, file, line, function, (int)msg.size(), msg.data());
  __builtin_trap();
}

namespace jak1 {
GkSymRef intern_from_c(const char* name) {
  const u32 off = gk_m2c_symbol_cell(name);
  if (!off) {
    gk_logf("MIPS2C symbol %s not in the port's table", name);
    g_dummy_cell = 0;
    return {&g_dummy_cell};
  }
  return {g_ee_main_mem + off};
}
}  // namespace jak1

// The link() of each translated file the port builds. The list is the
// files compiled in (MIPS2C_FILES in check.sh / the Makefile).
namespace Mips2C::jak1 {
namespace particle_adgif { void link(); }
namespace sp_launch_particles_var { void link(); }
namespace sp_process_block_2d { void link(); }
namespace sp_process_block_3d { void link(); }
namespace calc_animation_from_spr { void link(); }
namespace cspace_parented_transformq_joint { void link(); }
namespace adgif_shader_texture_with_update { void link(); }
namespace init_sky_regs { void link(); }
namespace set_tex_offset { void link(); }
namespace clip_polygon_against_positive_hyperplane { void link(); }
namespace clip_polygon_against_negative_hyperplane { void link(); }
namespace draw_large_polygon { void link(); }
namespace render_sky_quad { void link(); }
namespace render_sky_tri { void link(); }
namespace set_sky_vf27 { void link(); }
namespace set_sky_vf23_value { void link(); }
namespace shadow_xform_verts { void link(); }
namespace shadow_calc_dual_verts { void link(); }
namespace shadow_scissor_edges { void link(); }
namespace shadow_scissor_top { void link(); }
namespace shadow_init_vars { void link(); }
namespace shadow_find_facing_single_tris { void link(); }
namespace shadow_find_single_edges { void link(); }
namespace shadow_find_facing_double_tris { void link(); }
namespace shadow_find_double_edges { void link(); }
namespace shadow_add_verts { void link(); }
namespace shadow_add_facing_single_tris { void link(); }
namespace shadow_add_single_edges { void link(); }
namespace shadow_add_double_tris { void link(); }
namespace shadow_add_double_edges { void link(); }
namespace shadow_execute { void link(); }
namespace init_ocean_far_regs { void link(); }
namespace draw_large_polygon_ocean { void link(); }
namespace render_ocean_quad { void link(); }
namespace ocean_interp_wave { void link(); }
namespace ocean_generate_verts { void link(); }
namespace ripple_execute_init { void link(); }
namespace ripple_create_wave_table { void link(); }
namespace ripple_apply_wave_table { void link(); }
namespace ripple_matrix_scale { void link(); }
namespace generic_prepare_dma_double { void link(); }
namespace generic_prepare_dma_single { void link(); }
namespace generic_light_proc { void link(); }
namespace generic_envmap_proc { void link(); }
namespace generic_merc_init_asm { void link(); }
namespace generic_merc_execute_asm { void link(); }
namespace mercneric_convert { void link(); }
namespace high_speed_reject { void link(); }
namespace method_11_collide_mesh { void link(); }
namespace method_12_collide_mesh { void link(); }
namespace method_14_collide_mesh { void link(); }
namespace method_15_collide_mesh { void link(); }
namespace method_9_collide_puss_work { void link(); }
namespace method_10_collide_puss_work { void link(); }
}  // namespace Mips2C::jak1

extern "C" int gk_m2c_init(void) {
  g_ee_main_mem = gk_ee_base;
  g_ee_main_mem_exec = gk_ee_base;
  g_stack_size = 64u * 1024u;
  // The common heap only aligns to 8 bytes, but the functions store whole
  // quadwords to their stack frames (sqc2 to sp asserts 16-byte alignment),
  // as the PS2's stacks always are: take 16 more and round the base up.
  const u32 raw = gk_kmalloc_common(g_stack_size + 16u);
  if (!raw) {
    gk_logf("MIPS2C no game memory for its stack");
    return 0;
  }
  g_stack_base = (raw + 15u) & ~15u;
  Mips2C::jak1::particle_adgif::link();
  Mips2C::jak1::sp_launch_particles_var::link();
  Mips2C::jak1::sp_process_block_2d::link();
  Mips2C::jak1::sp_process_block_3d::link();
  Mips2C::jak1::calc_animation_from_spr::link();
  Mips2C::jak1::cspace_parented_transformq_joint::link();
  Mips2C::jak1::adgif_shader_texture_with_update::link();
  Mips2C::jak1::init_sky_regs::link();
  Mips2C::jak1::set_tex_offset::link();
  Mips2C::jak1::clip_polygon_against_positive_hyperplane::link();
  Mips2C::jak1::clip_polygon_against_negative_hyperplane::link();
  Mips2C::jak1::draw_large_polygon::link();
  Mips2C::jak1::render_sky_quad::link();
  Mips2C::jak1::render_sky_tri::link();
  Mips2C::jak1::set_sky_vf27::link();
  Mips2C::jak1::set_sky_vf23_value::link();
  Mips2C::jak1::shadow_xform_verts::link();
  Mips2C::jak1::shadow_calc_dual_verts::link();
  Mips2C::jak1::shadow_scissor_edges::link();
  Mips2C::jak1::shadow_scissor_top::link();
  Mips2C::jak1::shadow_init_vars::link();
  Mips2C::jak1::shadow_find_facing_single_tris::link();
  Mips2C::jak1::shadow_find_single_edges::link();
  Mips2C::jak1::shadow_find_facing_double_tris::link();
  Mips2C::jak1::shadow_find_double_edges::link();
  Mips2C::jak1::shadow_add_verts::link();
  Mips2C::jak1::shadow_add_facing_single_tris::link();
  Mips2C::jak1::shadow_add_single_edges::link();
  Mips2C::jak1::shadow_add_double_tris::link();
  Mips2C::jak1::shadow_add_double_edges::link();
  Mips2C::jak1::shadow_execute::link();
  Mips2C::jak1::init_ocean_far_regs::link();
  Mips2C::jak1::draw_large_polygon_ocean::link();
  Mips2C::jak1::render_ocean_quad::link();
  Mips2C::jak1::ocean_interp_wave::link();
  Mips2C::jak1::ocean_generate_verts::link();
  Mips2C::jak1::ripple_execute_init::link();
  Mips2C::jak1::ripple_create_wave_table::link();
  Mips2C::jak1::ripple_apply_wave_table::link();
  Mips2C::jak1::ripple_matrix_scale::link();
  Mips2C::jak1::generic_prepare_dma_double::link();
  Mips2C::jak1::generic_prepare_dma_single::link();
  Mips2C::jak1::generic_light_proc::link();
  Mips2C::jak1::generic_envmap_proc::link();
  Mips2C::jak1::generic_merc_init_asm::link();
  Mips2C::jak1::generic_merc_execute_asm::link();
  Mips2C::jak1::mercneric_convert::link();
  Mips2C::jak1::high_speed_reject::link();
  // named "(method N type)": the port puts these in the type's own slot
  // (gk_bind_mips2c_methods). The rest of collide_cache.cpp stays out: the
  // port has its own for those (gk-native-background.c, gk-rope-foreground.c,
  // gk-native-primitive-sweep.c).
  Mips2C::jak1::method_11_collide_mesh::link();
  Mips2C::jak1::method_12_collide_mesh::link();
  Mips2C::jak1::method_14_collide_mesh::link();
  Mips2C::jak1::method_15_collide_mesh::link();
  Mips2C::jak1::method_9_collide_puss_work::link();
  Mips2C::jak1::method_10_collide_puss_work::link();
  gk_fast_link();
  gk_logf("MIPS2C ready functions=%d stack=%08lx fast=%d", g_nfuncs, (unsigned long)g_stack_base, gk_m2c_fast);
  return g_nfuncs;
}
extern "C" uint32_t gk_m2c_stack_room(void);
extern "C" void gk_m2c_misaligned(unsigned addr, void* from) {
  static unsigned n;
  if (n < 32u) {
    n++;
    gk_logf("MIPS2C quadword access off alignment addr=%08x from=%p (%u so far)", addr, from, n);
  }
}
#ifdef GK_M2C_TICKS
// the 3DS system tick (268,123,480 a second): svcGetSystemTick, svc 0x28
static inline u64 gk_m2c_ticks() {
  register u32 lo asm("r0");
  register u32 hi asm("r1");
  asm volatile("svc 0x28" : "=r"(lo), "=r"(hi) : : "memory");
  return ((u64)hi << 32) | lo;
}
static u64 g_perf_ticks[64];
static u32 g_perf_calls[64];
// The helpers that took the most time since the last report, per frame
// over n frames, then cleared: "MIPS2CPERF us per frame: name=us/calls ...".
extern "C" void gk_m2c_perf_report(unsigned n) {
  if (!n) n = 1;
  int order[64], k = 0;
  for (int i = 0; i < g_nfuncs && i < 64; i++)
    if (g_perf_calls[i]) order[k++] = i;
  for (int a = 0; a < k; a++)
    for (int b = a + 1; b < k; b++)
      if (g_perf_ticks[order[b]] > g_perf_ticks[order[a]]) { int t = order[a]; order[a] = order[b]; order[b] = t; }
  char line[320];
  int w = 0;
  for (int a = 0; a < k && a < 8 && w < (int)sizeof line - 48; a++) {
    const int i = order[a];
    w += snprintf(line + w, sizeof line - (size_t)w, " %s=%llu/%lu", g_funcs[i].name,
                  (unsigned long long)(g_perf_ticks[i] * 1000000ULL / 268123480ULL / n),
                  (unsigned long)(g_perf_calls[i] / n));
  }
  if (k) gk_logf("MIPS2CPERF us/calls per frame:%s", line);
  for (int i = 0; i < 64; i++) { g_perf_ticks[i] = 0; g_perf_calls[i] = 0; }
}
extern "C" void gk_m2c_perf_clear(void) {
  for (int i = 0; i < 64; i++) { g_perf_ticks[i] = 0; g_perf_calls[i] = 0; }
}
#endif
extern "C" int gk_m2c_count(void) { return g_nfuncs; }
extern "C" const char* gk_m2c_name(int i) { return i >= 0 && i < g_nfuncs ? g_funcs[i].name : nullptr; }

// OpenGOAL's translation, given the registers it expects
static u32 run_translation(u32 index, const u32* args, u32 pp, u32 st, u32 goal_sp) {
  Mips2C::ExecutionContext ctx;
  memset(&ctx, 0, sizeof ctx);
  // GOAL keeps 32-bit values sign-extended in its 64-bit registers
  static const int regs[8] = {Mips2C::a0, Mips2C::a1, Mips2C::a2, Mips2C::a3,
                              Mips2C::t0, Mips2C::t1, Mips2C::t2, Mips2C::t3};
  for (int i = 0; i < 8; i++) ctx.gprs[regs[i]].ds64[0] = (s32)args[i];
  ctx.gprs[Mips2C::s6].du64[0] = pp;
  ctx.gprs[Mips2C::s7].du64[0] = st;
  ctx.gprs[Mips2C::sp].du64[0] = goal_sp;
  gk_sky_regs_enter(g_funcs[index].exec, &ctx);
  (void)g_funcs[index].exec(&ctx);
  return ctx.gprs[Mips2C::v0].du32[0];
}

extern "C" uint32_t gk_m2c_dispatch(uint32_t index, const uint32_t* args, uint32_t pp, uint32_t st) {
  if (index >= (u32)g_nfuncs) return 0;
  static int depth;  // nested calls (a function calling GOAL calling another) share the stack
  const u32 slice = g_stack_size / 4;  // up to four levels deep
  if (depth >= 4) {
    gk_logf("MIPS2C %s nested too deep", g_funcs[index].name);
    return 0;
  }
  const u32 goal_sp = g_stack_base + g_stack_size - slice * (u32)depth - 16;
  {
    // the ARM stack these calls run on is the calling game process's own
    // 64 KiB stack: log each new low (in 2 KiB steps) under 16 KiB left
    static u32 lowest = 0xFFFFFFFFu;
    const u32 room = gk_m2c_stack_room();
    if (room < 16384u && room + 2048u <= lowest) {
      lowest = room;
      gk_logf("MIPS2C stack low: %lu bytes left on the process stack in %s depth=%d", (unsigned long)room,
              g_funcs[index].name, depth);
    }
  }
  {
    // the first call of each function, logged with its arguments, so a run
    // that faults inside one shows what it was given
    static unsigned char seen[64];
    if (index < 64u && !seen[index]) {
      seen[index] = 1;
      gk_logf("MIPS2C first call %s a0=%08lx a1=%08lx a2=%08lx a3=%08lx t0=%08lx sp=%08lx depth=%d",
              g_funcs[index].name, (unsigned long)args[0], (unsigned long)args[1], (unsigned long)args[2],
              (unsigned long)args[3], (unsigned long)args[4],
              (unsigned long)goal_sp, depth);
    }
  }
  depth++;
#ifdef GK_M2C_TICKS
  // self time per function: a nested call's time goes to the callee only
  static u64 child[5];
  child[depth] = 0;
  const u64 t0 = gk_m2c_ticks();
#endif
  u32 result = 0;
  if (!(gk_m2c_fast && g_fast[index] && g_fast[index](args, pp, st, &result)))
    result = run_translation(index, args, pp, st, goal_sp);
#ifdef GK_M2C_TICKS
  const u64 spent = gk_m2c_ticks() - t0;
  if (index < 64u) {
    g_perf_ticks[index] += spent - child[depth];
    g_perf_calls[index]++;
  }
  child[depth - 1] += spent;
#endif
  depth--;
  return result;
}
