// The port's stand-in for OpenGOAL's ShadowRenderer class, written for the
// port: only what OpenGOAL's own Shadow_PS2.cpp (the shadow VU1 program,
// translated, compiled from the pinned checkout at build time) needs to
// compile and run. VU1 data memory is the port's own VU1 model in gs_ps2.c,
// so the program reads what the game's DMA unpacked and writes where the
// VU1 would. xgkick is the port's (shadow_vu1_gk.cpp): it takes the GIF
// packets the program kicks and turns their vertices back into the
// points (in the game's camera space) they came from. No OpenGL here.
#pragma once

#include "common/common_types.h"
#include "common/util/Assert.h"
#include "game/common/vu.h"

#ifndef GK_VU_INLINE
#define GK_VU_INLINE __attribute__((always_inline)) inline  // (the mask is a constant at every call)
#endif

class ShadowRenderer {
 public:
  explicit ShadowRenderer(Vf* vu_data) : m_vu_data(vu_data) {}
  void run_mscal_vu2c(u16 imm);
  void run_mscal10_vu2c();

 private:
  friend struct ShadowRendererTest;  // tools/mips2c-gk/shadow_test.cpp
  void xgkick(u16 imm);
  void handle_jalr_to_end_block(u16 val, u32& first_flag, u32& second_flag);
  void handle_bal52();

  Vf* m_vu_data;

  static bool in_range(u16 addr) { return addr < 1024; }
  GK_VU_INLINE void lq_buffer(Mask mask, Vf& dest, u16 addr) {
    ASSERT(in_range(addr));
#pragma GCC unroll 4
    for (int i = 0; i < 4; i++)
      if ((u32)mask & (1u << i)) dest[i] = m_vu_data[addr].data[i];
  }
  GK_VU_INLINE void sq_buffer(Mask mask, const Vf& val, u16 addr) {
    ASSERT(in_range(addr));
#pragma GCC unroll 4
    for (int i = 0; i < 4; i++)
      if ((u32)mask & (1u << i)) m_vu_data[addr].data[i] = val[i];
  }
  // ilw / isw: the low 16 bits of one field
  GK_VU_INLINE void ilw_buffer(Mask mask, u16& dest, u16 addr) {
    ASSERT(in_range(addr));
    int f = mask == Mask::x ? 0 : mask == Mask::y ? 1 : mask == Mask::z ? 2 : mask == Mask::w ? 3 : -1;
    ASSERT(f >= 0);
    u32 word;
    memcpy(&word, &m_vu_data[addr].data[f], 4);
    dest = (u16)word;
  }
  GK_VU_INLINE void isw_buffer(Mask mask, u16 src, u16 addr) {
    ASSERT(in_range(addr));
    int f = mask == Mask::x ? 0 : mask == Mask::y ? 1 : mask == Mask::z ? 2 : mask == Mask::w ? 3 : -1;
    ASSERT(f >= 0);
    const u32 word = src;
    memcpy(&m_vu_data[addr].data[f], &word, 4);
  }

  struct Vu {
    const Vf vf00;
    Vu() : vf00(0, 0, 0, 1) {}
    u16 vi01 = 0, vi02 = 0, vi03 = 0, vi04 = 0, vi05 = 0, vi06 = 0, vi07 = 0, vi08 = 0, vi09 = 0, vi10 = 0,
        vi12 = 0, vi15 = 0;
    Vf vf01, vf02, vf03, vf04, vf05, vf06, vf07, vf08, vf09, vf10, vf11, vf12, vf13, vf14, vf15, vf16, vf17,
        vf18, vf19, vf20, vf21, vf22, vf23, vf24, vf25, vf26, vf27, vf28, vf29, vf30, vf31;
    Accumulator acc;
    float Q = 0;
    const u16 vi00 = 0;
  } vu;
};
