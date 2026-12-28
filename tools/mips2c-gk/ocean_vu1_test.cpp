// Host test for the port's XGKICK in ocean_vu1_gk.cpp, which hands the GIF
// packets OpenGOAL's own mid and near ocean programs kick to the port's GS
// model: a packet is read from VU1 memory tag by tag up to the end of its
// EOP tag's data (PACKED: NLOOP * NREG quadwords, REGLIST: half that,
// rounded up, IMAGE: NLOOP), wrapping at the end of the 1024 quadwords.
#include <cstdio>
#include <cstring>
#include <string_view>

#include "ocean/OceanMid.h"
#include "ocean/OceanNear.h"

[[noreturn]] void private_assert_failed(const char*, const char*, int, const char*, const char*) { __builtin_trap(); }
[[noreturn]] void private_assert_failed(const char*, const char*, int, const char*, const std::string_view&) {
  __builtin_trap();
}
static uint32_t got[64][4];
static uint32_t got_n, kicks;
extern "C" void gs_gif_kick(const uint32_t (*qw)[4], uint32_t n) {
  kicks++;
  got_n = n;
  memcpy(got, qw, 16u * (n < 64u ? n : 64u));
}
struct OceanVu1Test {
  static void kick(OceanMid& m, Vf* vu, u16 a) { m.m_vu_data = vu; m.xgkick(a); }
  static void kick(OceanNear& m, Vf* vu, u16 a) { m.m_vu_data = vu; m.xgkick(a); }
};
static Vf vu[1024];
static void put(int qw, u32 a, u32 b, u32 c, u32 d) {
  u32 w[4] = {a, b, c, d};
  memcpy(&vu[qw & 1023], w, 16);
}
int main() {
  int fails = 0;
  OceanMid mid;
  OceanNear near;
  // a PACKED tag of 1 loop x 2 regs (no EOP) at 1021, then a REGLIST tag of
  // 3 loops x 1 reg (two quadwords) with EOP; wraps past 1023
  put(1021, 1u, (2u << 28), 0x41, 0);
  put(1022, 0xA0, 0, 0, 0);
  put(1023, 0xA1, 0, 0, 0);
  put(0, 3u | (1u << 15), (1u << 26) | (1u << 28), 0x1, 0);
  put(1, 0xB0, 0, 0xB1, 0);
  put(2, 0xB2, 0, 0, 0);
  put(3, 0xDEAD, 0, 0, 0);  // past the packet
  OceanVu1Test::kick(mid, vu, 1021);
  const u32 want[6] = {1u, 0xA0, 0xA1, 3u | (1u << 15), 0xB0, 0xB2};
  if (kicks != 1 || got_n != 6) { printf("FAIL mid kick: %u kicks, %u quadwords\n", kicks, got_n); fails++; }
  for (u32 i = 0; i < 6 && i < got_n; i++)
    if (got[i][0] != want[i]) { printf("FAIL quadword %u: %x\n", i, got[i][0]); fails++; }
  // IMAGE: NLOOP quadwords
  put(100, 2u | (1u << 15), (2u << 26), 0, 0);
  put(101, 0xC0, 0, 0, 0);
  put(102, 0xC1, 0, 0, 0);
  OceanVu1Test::kick(near, vu, 100);
  if (kicks != 2 || got_n != 3 || got[2][0] != 0xC1) { printf("FAIL near image kick\n"); fails++; }
  printf("ocean vu1 kicks: %s\n", fails ? "FAIL" : "ALL PASS (packed, reglist, image, wrap)");
  return fails ? 1 : 0;
}
