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
// the three linear equations that gives. p is in the game's camera space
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

bool unproject(const Vf* vu, float sx, float sy, float sz, float out[3]) {
  // rows of M p for x, y, z, w: vf06..vf09 hold p.x, p.y, p.z, 1 columns
  double m[4][4];
  for (int r = 0; r < 4; r++)
    for (int c = 0; c < 4; c++) m[r][c] = vu[c].data[r];
  const double k = vu[885].data[0];
  const double s[3] = {sx - vu[884].data[0], sy - vu[884].data[1], sz - vu[884].data[2]};
  // (k M_r - s_r M_w) . (p, 1) = 0
  double a[3][4];
  for (int r = 0; r < 3; r++)
    for (int c = 0; c < 4; c++) a[r][c] = k * m[r][c] - s[r] * m[3][c];
  const double det = a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1]) -
                     a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0]) +
                     a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]);
  if (!(det > 1e-30 || det < -1e-30)) return false;
  const double b[3] = {-a[0][3], -a[1][3], -a[2][3]};
  for (int i = 0; i < 3; i++) {
    double t[3][3];
    for (int r = 0; r < 3; r++)
      for (int c = 0; c < 3; c++) t[r][c] = c == i ? b[r] : a[r][c];
    const double d = t[0][0] * (t[1][1] * t[2][2] - t[1][2] * t[2][1]) -
                     t[0][1] * (t[1][0] * t[2][2] - t[1][2] * t[2][0]) +
                     t[0][2] * (t[1][0] * t[2][1] - t[1][1] * t[2][0]);
    out[i] = (float)(d / det);
    if (!(out[i] == out[i]) || out[i] > 1e12f || out[i] < -1e12f) return false;
  }
  return true;
}
}  // namespace

// The GIF packets the program kicks from VU1 memory: PACKED tags of
// triangle fans (PRE, TRI_FAN), registers A+D (RGBAQ, TEXFLUSH), ST, RGBAQ
// and XYZF2.
void ShadowRenderer::xgkick(u16 imm) {
  gk_shadow_kicks++;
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
          const float sx = (float)(w[0] & 0xFFFF) / 16.f, sy = (float)(w[1] & 0xFFFF) / 16.f;
          const float sz = (float)((w[2] >> 4) & 0xFFFFFF);
          float p[3];
          if (!unproject(m_vu_data, sx, sy, sz, p)) {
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
  } else
    g_shadow->run_mscal_vu2c((u16)imm);
}
