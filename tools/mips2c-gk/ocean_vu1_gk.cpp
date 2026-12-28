// The port's side of the mid and near ocean VU1 programs (written for the
// port). OpenGOAL's own translations, OceanMid_PS2.cpp and
// OceanNear_PS2.cpp, are compiled from the pinned checkout against the
// port's OceanMid and OceanNear stand-ins (shim/ocean/). This file runs
// them for each MSCAL gs_ps2.c reports in the ocean buckets, on the port's
// VU1 memory, and hands every GIF packet they kick (XGKICK) to the port's
// GS model, which keeps the triangles they draw on screen.
//
// Which call is which comes from OpenGOAL's own renderers' dispatch
// (OceanMid.cpp, OceanNear.cpp): the mid program is called at 0, 41, 43,
// 46, 73, 107 and 275; the near program at 0 and 39.

#include <cstring>

#include "ocean/OceanMid.h"
#include "ocean/OceanNear.h"

extern "C" {
void gs_gif_kick(const uint32_t (*qw)[4], uint32_t n);
uint32_t gk_ocean_vu1_kicks, gk_ocean_vu1_bad_kicks, gk_ocean_vu1_unknown_calls;
}

namespace {
// One GIF packet from VU1 memory at addr: its quadwords up to the end of
// its EOP tag's data, read as the VU1's XGKICK does (addresses wrap at the
// end of its 1024 quadwords). Handed over where it lies in VU1 memory; only
// one that wraps is copied first.
void kick_from_vu(const Vf* vu, u16 addr) {
  static uint32_t pkt[1024][4];
  const uint32_t first = addr & 1023u;
  uint32_t n = 0;
  for (;;) {
    if (n >= 1024u) {
      gk_ocean_vu1_bad_kicks++;
      return;
    }
    uint32_t tag[2];
    memcpy(tag, &vu[(first + n) & 1023u], 8);
    n++;
    const uint32_t nloop = tag[0] & 0x7FFFu, eop = (tag[0] >> 15) & 1u;
    const uint32_t flg = (tag[1] >> 26) & 3u;
    uint32_t nreg = (tag[1] >> 28) & 0xFu;
    if (!nreg) nreg = 16;
    const uint32_t data = flg == 0u ? nloop * nreg : flg == 1u ? (nloop * nreg + 1u) / 2u : nloop;
    if (n + data > 1024u) {
      gk_ocean_vu1_bad_kicks++;
      return;
    }
    n += data;
    if (eop) break;
  }
  if (first + n <= 1024u) {
    gs_gif_kick((const uint32_t(*)[4])(const void*)&vu[first], n);
  } else {
    for (uint32_t i = 0; i < n; i++) memcpy(pkt[i], &vu[(first + i) & 1023u], 16);
    gs_gif_kick((const uint32_t(*)[4])pkt, n);
  }
  gk_ocean_vu1_kicks++;
}
}  // namespace

void OceanMid::xgkick(u16 addr) { kick_from_vu(m_vu_data, addr); }
void OceanNear::xgkick(u16 addr) { kick_from_vu(m_vu_data, addr); }

struct OceanVu1Driver {
  OceanMid mid;
  OceanNear near;

  int mid_call(Vf* vu, u32 prog, u32 top) {
    mid.m_vu_data = vu;
    mid.m_top = (u16)top;
    switch (prog) {
      case 0: mid.run_call0_vu2c(); return 1;
      case 41: mid.run_call41_vu2c(); return 1;
      case 43: mid.run_call43_vu2c(); return 1;
      case 46: mid.run_call46_vu2c(); return 1;
      case 73: mid.run_call73_vu2c(); return 1;
      case 107: mid.run_call107_vu2c(); return 1;
      case 275: mid.run_call275_vu2c(); return 1;
      default: gk_ocean_vu1_unknown_calls++; return 0;
    }
  }
  int near_call(Vf* vu, u32 prog, u32 top) {
    near.m_vu_data = vu;
    near.m_top = (u16)top;
    switch (prog) {
      case 0: near.run_call0_vu2c(); return 1;
      case 39: near.run_call39_vu2c(); return 1;
      default: gk_ocean_vu1_unknown_calls++; return 0;
    }
  }
};

static OceanVu1Driver* gk_ocean_vu1;

extern "C" {
// An MSCAL of the mid ocean program (bucket 4, VIF1 OFFSET 0x76) or the
// near one (bucket 63, OFFSET 0x10), with TOPS as the MSCAL found it.
// 1 when the call is one the program has.
int gk_ocean_mid_mscal(void* vu_mem, uint32_t prog, uint32_t top) {
  if (!gk_ocean_vu1) gk_ocean_vu1 = new OceanVu1Driver();
  return gk_ocean_vu1->mid_call((Vf*)vu_mem, prog, top & 1023u);
}
int gk_ocean_near_mscal(void* vu_mem, uint32_t prog, uint32_t top) {
  if (!gk_ocean_vu1) gk_ocean_vu1 = new OceanVu1Driver();
  return gk_ocean_vu1->near_call((Vf*)vu_mem, prog, top & 1023u);
}
}
