// The port's stand-in for OpenGOAL's OceanNear class, written for the
// port: only what OpenGOAL's own OceanNear_PS2.cpp (the near ocean VU1
// program, translated; copied from the pinned checkout into the build
// folder at build time, never into the repo) needs to compile and run. As
// with OceanMid: VU1 data memory and TOPS are the port's VU1 model's, and
// xgkick (ocean_vu1_gk.cpp) hands the program's GIF packets to the port's
// GS model. No OpenGL here.
#pragma once

#include <cstring>

#include "common/common_types.h"
#include "common/util/Assert.h"
#include "game/common/vu.h"

#ifndef GK_VU_INLINE
#define GK_VU_INLINE __attribute__((always_inline)) inline  // (the mask is a constant at every call)
#endif

class OceanNear {
 public:
  OceanNear() {}

 private:
  friend struct OceanVu1Driver;  // tools/mips2c-gk/ocean_vu1_gk.cpp
  friend struct OceanVu1Test;    // tools/mips2c-gk/ocean_vu1_test.cpp
  void run_call0_vu2c();
  void run_call0_vu2c_jak2();
  void run_call39_vu2c();
  void run_call39_vu2c_jak2();
  void run_L15_vu2c();
  void run_L15_vu2c_jak2();
  void run_L21_vu2c();
  void run_L21_vu2c_jak2();
  void run_L23_vu2c();
  void run_L25_vu2c();
  void run_L25_vu2c_jak2();
  void run_L30_vu2c();
  void run_L32_vu2c();
  void xgkick(u16 addr);

  Vf* m_vu_data = nullptr;
  u16 m_top = 0;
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
  // XTOP: the buffer the game's DMA unpacked for this call (the port's VU1
  // model keeps TOPS and its double buffering, as the VIF1 does)
  u16 xtop() { return m_top; }

  struct Vu {
    const Vf vf00;
    Accumulator acc;
    Vf vf01, vf02, vf03, vf04, vf05, vf06, vf07, vf08, vf09, vf10, vf11, vf12, vf13, vf14, vf15,
        vf16, vf17, vf18, vf19, vf20, vf21, vf22, vf23, vf24, vf25, vf26, vf27, vf28, vf29, vf30,
        vf31;
    u16 vi01 = 0, vi02 = 0, vi03 = 0, vi04 = 0, vi05 = 0, vi06 = 0, vi07 = 0, vi08 = 0, vi09 = 0,
        vi10 = 0, vi11 = 0, vi12 = 0, vi13 = 0, vi14 = 0;
    float P = 0, Q = 0;
    Vu() : vf00(0, 0, 0, 1) {}
  } vu;
};
