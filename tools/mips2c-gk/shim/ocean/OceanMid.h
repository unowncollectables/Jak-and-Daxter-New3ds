// The port's stand-in for OpenGOAL's OceanMid class, written for the port:
// only what OpenGOAL's own OceanMid_PS2.cpp (the mid ocean VU1 program,
// translated; copied from the pinned checkout into the build folder at
// build time, never into the repo) needs to compile and run. VU1 data
// memory is the port's own VU1 model in gs_ps2.c, so the program reads
// what the game's DMA unpacked and writes where the VU1 would; XTOP is the
// buffer that model's TOPS gave the call. xgkick is the port's
// (ocean_vu1_gk.cpp): the GIF packets the program kicks go to the port's
// GS model. No OpenGL here.
#pragma once

#include <cstring>

#include "common/common_types.h"
#include "common/util/Assert.h"
#include "game/common/vu.h"

#ifndef GK_VU_INLINE
#define GK_VU_INLINE __attribute__((always_inline)) inline  // (the mask is a constant at every call)
#endif

class OceanMid {
 public:
  OceanMid() { vu.vf25 = Vf(1, 1, 1, 1); }  // as OpenGOAL's constructor

 private:
  friend struct OceanVu1Driver;  // tools/mips2c-gk/ocean_vu1_gk.cpp
  friend struct OceanVu1Test;    // tools/mips2c-gk/ocean_vu1_test.cpp
  void run_call0_vu2c();
  void run_call41_vu2c();
  void run_call43_vu2c();
  void run_call46_vu2c();
  void run_call73_vu2c();
  void run_call73_vu2c_jak2();
  void run_call107_vu2c();
  void run_call107_vu2c_jak2();
  void run_call275_vu2c();
  void run_call275_vu2c_jak2();
  void xgkick(u16 addr);
  void run_L26_vu2c();
  void run_L32_vu2c();
  void run_L32_vu2c_jak2();
  void run_L38_vu2c();
  void run_L38_vu2c_jak2();
  void run_L43_vu2c();
  void run_L45_vu2c();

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
        vi10 = 0, vi11 = 0, vi12 = 0, vi13 = 0, vi14 = 0, vi15 = 0;
    float Q = 0, P = 0;
    Vu() : vf00(0, 0, 0, 1) {}
  } vu;
};
