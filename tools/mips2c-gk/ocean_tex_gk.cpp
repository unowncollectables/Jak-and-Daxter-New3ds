// The port's driver for the ocean texture VU1 program (written for the
// port). OpenGOAL's own translation of that program, OceanTexture_PC.cpp,
// is compiled from the pinned checkout against the port's OceanTexture
// stand-in (shim/ocean/OceanTexture.h); this file feeds it what the game's
// draw-ocean-texture DMA put in the port's VU1 model and hands back the GIF
// packets the program kicks, so gs_ps2.c can draw them into its VRAM model
// as the GS would.
//
// The DMA (ocean-texture.gc, draw-ocean-texture) is: BASE 0 / OFFSET 0xc0,
// the constants at 985..991, the envmap adgif by DIRECT, 192 quadwords of
// vertices at TOPS, MSCALF 0 (START), nine times 192 quadwords and MSCALF 2
// (REST), the last 192 quadwords and MSCALF 2, then MSCALF 4 (DONE).
//
// The translation keeps each kick's colours and texture coordinates
// (xgkick_PC) and leaves out its XYZ2, the fixed grid init_pc lays out:
// 32 strips of 66 vertices over the 128x128 page, at x = 4 * pair and
// y = 4 * row pixels. The program's own XYZ2 is ftoi4 of start + offsets
// stepped across the rows, which is that same grid for the constants
// ocean-texture-setup-constants always sets (start 0 0, offsets 4 8 12 16);
// the driver checks those constants before it uses the grid, and its z is
// ftoi4 of start.z, as the program's is.

#include <cstring>

#include "ocean/OceanTexture.h"

struct OceanTextureDriver {
  OceanTexture t;
  enum { IDLE, RUNNING, READY } state = IDLE;
  u32 rests = 0;
  bool grid_ok = false;

  bool constants_match() const {
    const auto& c = t.m_texture_constants;
    return c.start.x() == 0.f && c.start.y() == 0.f && c.offsets.x() == 4.f && c.offsets.y() == 8.f &&
           c.offsets.z() == 12.f && c.offsets.w() == 16.f;
  }

  void load_verts(const Vf* vu, u32 top) {
    memcpy(t.m_texture_vertices_loading, vu + top, sizeof(t.m_texture_vertices_a));
  }

  // 0: running, 1: the texture's vertices are ready, -1: out of sequence
  int mscal(Vf* vu, u32 prog, u32 top) {
    if (top + 192u > 1024u) return -1;
    switch (prog) {
      case OceanTexture::START:
        memcpy(&t.m_texture_constants, vu + OceanTexture::CONSTANTS, sizeof(t.m_texture_constants));
        grid_ok = constants_match();
        t.setup_renderer();
        t.m_texture_vertices_loading = t.m_texture_vertices_a;
        t.m_texture_vertices_drawing = t.m_texture_vertices_b;
        load_verts(vu, top);
        t.run_L1_PC();
        state = RUNNING;
        rests = 0;
        return 0;
      case OceanTexture::REST:
        if (state != RUNNING || rests >= 10u) {
          state = IDLE;
          return -1;
        }
        load_verts(vu, top);
        t.run_L2_PC();
        rests++;
        return 0;
      case OceanTexture::DONE:
        if (state != RUNNING || rests != 10u || t.m_pc.vtx_idx != OceanTexture::NUM_VERTS) {
          state = IDLE;
          return -1;
        }
        state = READY;
        return 1;
      default:
        state = IDLE;
        return -1;
    }
  }

  // The GIF packet of one strip, as the program kicks it: its giftag (from
  // the constants: 66 loops of ST, RGBAQ, XYZ2, tri-strip, EOP), then each
  // vertex's three quadwords.
  u32 strip_gif(u32 strip, u32 (*out)[4]) const {
    if (state != READY || !grid_ok || strip >= OceanTexture::NUM_STRIPS) return 0;
    memcpy(out[0], t.m_texture_constants.giftag, 16);
    float zf = t.m_texture_constants.start.z() * 16.f;  // ftoi4
    const u32 z = !(zf > 0.f) ? 0u : zf >= 4294967040.f ? 0xFFFFFFFFu : (u32)zf;
    const float q = 1.f;  // the program's cout.z: 1 - vf00.z
    u32 n = 1;
    for (u32 i = 0; i < OceanTexture::NUM_VERTS_PER_STRIP; i++) {
      const u32 k = strip * OceanTexture::NUM_VERTS_PER_STRIP + i;
      const auto& v = t.m_pc.vertex_dynamic[k];
      const auto& p = t.m_pc.vertex_positions[k];
      memcpy(&out[n][0], &v.s, 4);
      memcpy(&out[n][1], &v.t, 4);
      memcpy(&out[n][2], &q, 4);
      out[n][3] = 0;
      n++;
      for (int c = 0; c < 4; c++) out[n][c] = v.rgba[c];
      n++;
      out[n][0] = (u32)p.x();
      out[n][1] = (u32)p.y();
      out[n][2] = z;
      out[n][3] = 0;
      n++;
    }
    return n;
  }
};

static OceanTextureDriver* gk_ocean_tex;

extern "C" {
// An MSCAL of the ocean texture program (OFFSET 0xc0) on the port's VU1
// memory, with TOPS as it was when the MSCAL came.
int gk_ocean_tex_mscal(void* vu_mem, uint32_t prog, uint32_t top) {
  if (!gk_ocean_tex) gk_ocean_tex = new OceanTextureDriver();
  return gk_ocean_tex->mscal((Vf*)vu_mem, prog, top);
}
// Whether the program's grid is the one the constants give (see above).
int gk_ocean_tex_grid_ok(void) { return gk_ocean_tex && gk_ocean_tex->grid_ok; }
// One strip's GIF packet (199 quadwords) once DONE has come; 0 otherwise.
uint32_t gk_ocean_tex_strip_gif(uint32_t strip, uint32_t (*out)[4]) {
  return gk_ocean_tex ? gk_ocean_tex->strip_gif(strip, out) : 0u;
}
}
