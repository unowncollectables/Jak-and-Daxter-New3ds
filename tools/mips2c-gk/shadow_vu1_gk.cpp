// The port's side of the game's shadow VU1 program (JAK_SHADOW).
//
// OpenGOAL's Shadow_PS2.cpp is the shadow microcode translated to C++; it
// is compiled from the pinned checkout (check.sh) against the port's
// ShadowRenderer stand-in (shim/), with VU1 data memory being gs_ps2.c's
// VU1 model. gs_ps2.c calls gk_shadow_vu1_mscal for each MSCAL in the
// shadow bucket, after the game's own DMA has unpacked into that memory.
//
// xgkick here is the port's: the program kicks GIF packets of triangle
// fans whose vertices are in PS2 screen space. The program put each one
// at screen = k * (M p).xyz / (M p).w + off, with M the matrix at VU1 0..3
// (vf06..vf09), k the x of VU1 885 (vf12) and off VU1 884 (vf05), so each
// vertex is turned back into the point p it came from, exactly, from
// the linear equations that gives. p is in the game's camera space
// (M is *math-camera* perspective alone), as merc's vertices are;
// native-shadow.inc draws the volumes from there through merc_clip_matrix,
// against the port's own depth buffer.
#include <cstring>
#include <new>

#include "common/log/log.h"
#include "game/graphics/opengl_renderer/ShadowRenderer.h"

extern "C" {
void gk_logf(const char* fmt, ...);

typedef struct {
  float p[3][3];  // points in the game's camera space, game units
  uint32_t back;  // 1: the fan the program marked as back (its colour's red > 0)
} gk_shadow_tri;
#define GK_SHADOW_MAX_TRIS 4096
gk_shadow_tri gk_shadow_tris[GK_SHADOW_MAX_TRIS];
uint32_t gk_shadow_tri_count, gk_shadow_tri_dropped, gk_shadow_bad_vertex, gk_shadow_kicks, gk_shadow_runs;

void gk_shadow_vu1_mscal(void* vu_mem, uint32_t imm);
}

namespace lg::internal {
void log_message(level, LogTime&, const char* message) { gk_logf("SHADOW %s", message); }
void log_print(const char* message) { gk_logf("SHADOW %s", message); }
}  // namespace lg::internal

namespace {
ShadowRenderer* g_shadow;
alignas(ShadowRenderer) unsigned char g_shadow_store[sizeof(ShadowRenderer)];

// With (x, y, z, w) = M (p, 1): screen = k * (x, y, z) / w + off, so
// (x, y, z, w) = w * d, d = ((screen - off) / k, 1), and (p, 1) = w * M^-1 d:
// p is the first three of M^-1 d over its last. d is linear in the screen
// position, so one 4x4 matrix worked out once for M, k and off does every
// vertex: (p, 1) ~ m_un (screen, 1).
struct Unproject {
  float of[6][4];  // the six VU1 quadwords it was made from
  double m[4][4];
  bool ok, made;
};
Unproject g_un;
bool g_in_mscal;  // looked at already: the program does not write what it is made from

void unproject_make(const Vf* vu) {
  Unproject& u = g_un;
  u32 other = !u.made;
#pragma GCC unroll 4
  for (int i = 0; i < 24; i++) {
    u32 a, b;
    memcpy(&a, &u.of[i / 4][i % 4], 4);
    memcpy(&b, &vu[i < 16 ? i / 4 : 880 + i / 4].data[i % 4], 4);
    other |= a ^ b;
  }
  if (!other) return;
  memcpy(u.of, vu, 64);
  memcpy(u.of[4], &vu[884], 32);
  u.made = true;
  u.ok = false;
  // rows of M p for x, y, z, w: vf06..vf09 hold p.x, p.y, p.z, 1 columns
  double a[4][8];
  for (int r = 0; r < 4; r++)
    for (int c = 0; c < 4; c++) {
      a[r][c] = vu[c].data[r];
      a[r][4 + c] = r == c ? 1. : 0.;
    }
  for (int k = 0; k < 4; k++) {
    int p = k;
    for (int r = k + 1; r < 4; r++)
      if ((a[r][k] < 0 ? -a[r][k] : a[r][k]) > (a[p][k] < 0 ? -a[p][k] : a[p][k])) p = r;
    if (!(a[p][k] > 1e-30 || a[p][k] < -1e-30)) return;
    for (int c = 0; c < 8; c++) {
      const double t = a[k][c];
      a[k][c] = a[p][c];
      a[p][c] = t;
    }
    const double ip = 1. / a[k][k];
    for (int c = 0; c < 8; c++) a[k][c] *= ip;
    for (int r = 0; r < 4; r++) {
      const double f = a[r][k];
      if (r == k) continue;
      for (int c = 0; c < 8; c++) a[r][c] -= f * a[k][c];
    }
  }
  const double k = vu[885].data[0];
  if (!(k > 1e-30 || k < -1e-30)) return;
  // the screen position comes as the GS has it: x and y in 1/16 pixel
  static const double step[3] = {1. / 16., 1. / 16., 1.};
  for (int r = 0; r < 4; r++) {
    u.m[r][3] = a[r][7];
    for (int c = 0; c < 3; c++) {
      const double f = a[r][4 + c] / k;
      u.m[r][c] = f * step[c];
      u.m[r][3] -= f * vu[884].data[c];
    }
  }
  u.ok = true;
}

inline bool unproject(u32 sx, u32 sy, u32 sz, float out[3]) {
  const Unproject& u = g_un;
  if (!u.ok) return false;
  const double x = (double)(s32)sx, y = (double)(s32)sy, z = (double)(s32)sz;
  const double w = u.m[3][0] * x + u.m[3][1] * y + u.m[3][2] * z + u.m[3][3];
  if (!(w > 1e-30 || w < -1e-30)) return false;
  const double iw = 1. / w;
  bool ok = true;
#pragma GCC unroll 3
  for (int i = 0; i < 3; i++) {
    out[i] = (float)((u.m[i][0] * x + u.m[i][1] * y + u.m[i][2] * z + u.m[i][3]) * iw);
    if (!(out[i] <= 1e12f && out[i] >= -1e12f)) ok = false;
  }
  return ok;
}
}  // namespace

// The GIF packets the program kicks from VU1 memory: PACKED tags of
// triangle fans (PRE, TRI_FAN), registers A+D (RGBAQ, TEXFLUSH), ST, RGBAQ
// and XYZF2.
void ShadowRenderer::xgkick(u16 imm) {
  gk_shadow_kicks++;
  if (!g_in_mscal) unproject_make(m_vu_data);
  u32 at = imm;
  u8 red = 0;
  for (int tags = 0; tags < 64 && at < 1024; tags++) {
    u32 tag[4];
    memcpy(tag, &m_vu_data[at++], 16);
    const u32 nloop = tag[0] & 0x7FFF, eop = (tag[0] >> 15) & 1, flg = (tag[1] >> 26) & 3;
    u32 nreg = (tag[1] >> 28) & 0xF;
    if (!nreg) nreg = 16;
    const u64 regs = (u64)tag[2] | ((u64)tag[3] << 32);
    if (flg != 0) {
      gk_logf("SHADOW kick with a non-PACKED tag (flg %u)", (unsigned)flg);
      return;
    }
    // one fan per tag
    float first[3] = {0, 0, 0}, prev[3] = {0, 0, 0};
    int n = 0;
    bool bad = false;
    for (u32 l = 0; l < nloop && at < 1024; l++) {
      for (u32 r = 0; r < nreg && at < 1024; r++) {
        u32 w[4];
        memcpy(w, &m_vu_data[at++], 16);
        const u32 desc = (u32)((regs >> (4 * r)) & 0xF);
        if (desc == 0xE) {  // A+D
          if ((w[2] & 0xFF) == 0x01) red = (u8)w[0];
        } else if (desc == 0x1) {  // RGBAQ
          red = (u8)w[0];
        } else if (desc == 0x4) {  // XYZF2
          float p[3];
          if (!unproject(w[0] & 0xFFFF, w[1] & 0xFFFF, (w[2] >> 4) & 0xFFFFFF, p)) {
            bad = true;
            gk_shadow_bad_vertex++;
          }
          if (n == 0)
            memcpy(first, p, sizeof p);
          else if (n >= 2 && !bad) {
            if (gk_shadow_tri_count < GK_SHADOW_MAX_TRIS) {
              gk_shadow_tri* t = &gk_shadow_tris[gk_shadow_tri_count++];
              memcpy(t->p[0], first, sizeof first);
              memcpy(t->p[1], prev, sizeof prev);
              memcpy(t->p[2], p, sizeof p);
              t->back = red > 0;
            } else
              gk_shadow_tri_dropped++;
          }
          memcpy(prev, p, sizeof p);
          n++;
        }
        // ST and the rest carry nothing the volumes need
      }
    }
    if (eop) return;
  }
}

extern "C" void gk_shadow_vu1_mscal(void* vu_mem, uint32_t imm) {
  if (!g_shadow) g_shadow = new (g_shadow_store) ShadowRenderer((Vf*)vu_mem);
  gk_shadow_runs++;
  if (imm == 10) {
    // the program's init, once per frame at the start of the shadow bucket
    gk_shadow_tri_count = gk_shadow_tri_dropped = gk_shadow_bad_vertex = gk_shadow_kicks = 0;
    g_shadow->run_mscal10_vu2c();
  } else {
    unproject_make((const Vf*)vu_mem);
    g_in_mscal = true;
    g_shadow->run_mscal_vu2c((u16)imm);
    g_in_mscal = false;
  }
}
