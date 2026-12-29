// See fast_gk.h. OpenGOAL's translations keep the PS2's registers in
// memory and do every instruction as a call on them, some fifteen ARM
// instructions each; these read a structure's fields, do the same sums and
// write them back.
#include "game/mips2c/mips2c_private.h"
#include "game/kernel/jak1/kscheme.h"
#include "fast_gk.h"

namespace Mips2C::jak1 {
extern ExecutionContext ocean_regs_vfs;  // what init-ocean-far-regs left in the vector registers
}

namespace {
const u32* g_frame_time;  // cells of *sp-frame-time* and the three functions
const u32 *g_free, *g_orbiter, *g_relaunch;

inline u32 bits(float f) {
  u32 u;
  memcpy(&u, &f, 4);
  return u;
}
// the VU's max and min, as mips2c does them (std::max, std::min)
inline float vmax(float a, float b) { return a < b ? b : a; }
inline float vmin(float a, float b) { return b < a ? b : a; }

struct Launch {  // sparticle-cpuinfo, the fields the function uses
  u32 sprite, adgif, radius, omega;
  float vel_sx[4];    // 16
  float rot_sy[4];    // 32
  float fade[4];      // 48
  float acc[4];       // 64
  float rotvel[4];    // 80
  float friction;     // 96
  s32 timer;          // 100
  u32 flags;          // 104
  u32 user;           // 108
  u32 func;           // 112
  s32 next_time;      // 116
  u32 next_launcher;  // 120
  u32 cache_alpha;    // 124
  u32 valid;          // 128
  u32 key, binding, data;
};
static_assert(sizeof(Launch) == 144);
struct Sprite {  // sprite-vec-data-2d
  float x_sx[4];
  float flag_rot_sy[4];
  float rgba[4];
};
static_assert(sizeof(Sprite) == 48);

inline void call4(u32 fn, u32 a, u32 b, u32 c, u32 d, u32 pp, u32 st) {
  const unsigned long long args[8] = {a, b, c, d, 0, 0, 0, 0};
  ASSERT(fn);
  gk_m2c_call_goal8(fn, args, pp, st);
}
}  // namespace

void gk_fast_link(void) {
  g_frame_time = (const u32*)::jak1::intern_from_c("*sp-frame-time*").c();
  g_free = (const u32*)::jak1::intern_from_c("sp-free-particle").c();
  g_orbiter = (const u32*)::jak1::intern_from_c("sp-orbiter").c();
  g_relaunch = (const u32*)::jak1::intern_from_c("sp-relaunch-particle-2d").c();
}

// (sp-process-block-2d system first-cpuinfo first-sprite index count paused)
int gk_fast_sp_process_block_2d(const u32* args, u32 pp, u32 st, u32* result) {
  const u32 gp = args[0];
  Launch* p = (Launch*)(g_ee_main_mem + args[1]);
  Sprite* v = (Sprite*)(g_ee_main_mem + args[2]);
  u32 index = args[3];
  u32 count = args[4];
  const bool paused = args[5] != st;
  if (!count) return 0;
  float ft[4];
  memcpy(ft, g_ee_main_mem + *g_frame_time, 16);
  const s32 ticks = (s32)(bits(ft[0]) & 255u);
  const float f_y = ft[1], f_z = ft[2], f_w = ft[3];
  const auto off = [](const void* q) { return (u32)((const u8*)q - g_ee_main_mem); };
  for (;; p++, v++, index++) {
    if (p->valid != st) {
      bool gone = false;
      const s32 timer = p->timer;
      if (paused && !(p->flags & 8192u)) {
        if (timer == 0)
          gone = true;
        else {
          const u32 fl = p->flags;
          p->flags = fl & ~64u;
          if (fl & 64u) memcpy(&v->rgba[3], &p->cache_alpha, 4);
        }
      } else if (timer == 0) {
        gone = true;
      } else {
        if (timer != -1) p->timer = std::max<s32>((s32)((u32)timer - (u32)ticks), 0);
        const u32 fl = p->flags;
        p->flags = fl & ~64u;
        if (fl & 64u) memcpy(&v->rgba[3], &p->cache_alpha, 4);
        if (p->func) call4(p->func, gp, off(p), off(v), 0, pp, st);
        const u32 next = p->next_launcher;
        if (next) {
          const s64 left = (s64)p->next_time - ticks;
          p->next_time = (s32)left;
          if (left < 1) call4(*g_relaunch, gp, next, off(p), off(v), pp, st);
        }
        const float dx = p->acc[0] * f_z, dy = p->acc[1] * f_z, dz = p->acc[2] * f_z;
        float vx = p->vel_sx[0] + dx, vy = p->vel_sx[1] + dy, vz = p->vel_sx[2] + dz;
        const float friction = p->friction;
        if (bits(friction)) {
          const float keep = 1.f - (1.f - friction) * f_w;
          vx = vx * keep;
          vy = vy * keep;
          vz = vz * keep;
        }
        const float vs = p->vel_sx[3];
        p->vel_sx[0] = vx;
        p->vel_sx[1] = vy;
        p->vel_sx[2] = vz;
        v->x_sx[0] = v->x_sx[0] + vx * f_y;
        v->x_sx[1] = v->x_sx[1] + vy * f_y;
        v->x_sx[2] = v->x_sx[2] + vz * f_y;
        const float sx = v->x_sx[3] + vs * f_y;
        v->x_sx[3] = sx;
        const float rot = v->flag_rot_sy[2] + p->rot_sy[2] * f_y;
        const float sy = v->flag_rot_sy[3] + p->rot_sy[3] * f_y;
        v->flag_rot_sy[3] = sy;
        // the turn is kept to 16 bits
        v->flag_rot_sy[2] = (float)(s32)(s16)(s32)rot;
        v->rgba[0] = vmax(v->rgba[0] + p->fade[0] * f_y, 0.f);
        v->rgba[1] = vmax(v->rgba[1] + p->fade[1] * f_y, 0.f);
        v->rgba[2] = vmax(v->rgba[2] + p->fade[2] * f_y, 0.f);
        v->rgba[3] = vmax(v->rgba[3] + p->fade[3] * f_y, 0.f);
        if (p->flags & 128u) call4(*g_orbiter, gp, off(p), off(v), 0, pp, st);
        const u32 now = p->flags;
        if ((now & 2u) && !(bits(v->rgba[0]) | bits(v->rgba[1]) | bits(v->rgba[2])))
          gone = true;
        else if ((now & 4u) && (s32)bits(v->rgba[3]) <= 0)
          gone = true;
        else if ((now & 1u) && ((s32)bits(sx) < 0 || (s32)bits(sy) < 0))
          gone = true;
      }
      if (gone) call4(*g_free, gp, index, off(p), off(v), pp, st);
    }
    if (!--count) break;
  }
  *result = index + 1u;
  return 1;
}

// One of the picture's four sides (0 and 1: +x, +y; 2 and 3: -x, -y):
// the polygon in[0..n) with its first corner again at in[n], what is left
// of it into out the same way. The point where an edge crosses starts from
// the corner outside, as clip-polygon-against-positive-hyperplane and its
// negative twin have it.
namespace {
struct Corner {
  float f[12];
};
int clip_side(const Corner* in, int n, Corner* out, int side) {
  const int axis = side & 1;
  const auto over = [&](const Corner& c, float* w) {
    *w = side < 2 ? c.f[3] : -c.f[3];
    return side < 2 ? *w < c.f[axis] : c.f[axis] < *w;
  };
  const auto cross = [](Corner& o, const Corner& outer, const Corner& inner, float dw_outer, float dw_inner) {
    const float t = dw_outer / (dw_outer - dw_inner);
    for (int i = 0; i < 12; i++) o.f[i] = outer.f[i] + (inner.f[i] - outer.f[i]) * t;
  };
  int m = 0;
  float w0, w1;
  bool out0 = over(in[0], &w0);
  float d0 = w0 - in[0].f[axis];
  for (int k = 1; k <= n; k++) {
    const bool out1 = over(in[k], &w1);
    const float d1 = w1 - in[k].f[axis];
    if (!out0) out[m++] = in[k - 1];
    if (out0 != out1) {
      if (out0)
        cross(out[m++], in[k - 1], in[k], d0, d1);
      else
        cross(out[m++], in[k], in[k - 1], d1, d0);
    }
    out0 = out1;
    d0 = d1;
  }
  out[m] = out[0];
  return m;
}
}  // namespace

// (render-ocean-quad vertices dma-buffer): four corners through the camera's
// matrix, cut to the picture's four sides, into the DMA buffer; #f when
// nothing is left. One wholly inside skips the cutting, whose sums it is
// not drawn from.
int gk_fast_render_ocean_quad(const u32* args, u32, u32 st, u32* result) {
  const auto& r = Mips2C::jak1::ocean_regs_vfs.vfs;
  const Corner* in = (const Corner*)(g_ee_main_mem + args[0]);
  float at[4][4];
  Corner poly[2][12];  // four corners, one more for each side, and the first again
  for (int k = 0; k < 4; k++) {
    const float x = in[k].f[0], y = in[k].f[1], z = in[k].f[2], w = in[k].f[3];
#pragma GCC unroll 4
    for (int i = 0; i < 4; i++) {
      float acc = r[31].f[i] * x;
      acc = acc + r[30].f[i] * y;
      acc = acc + r[29].f[i] * z;
      at[k][i] = acc + r[28].f[i] * w;
      poly[0][k].f[i] = at[k][i] * r[14].f[i];
    }
  }
  int count = 4, side = 0;
  for (; side < 4; side++) {
    int out = 0;
    for (int k = 0; k < 4; k++) {
      const float c = poly[0][k].f[side & 1], w = poly[0][k].f[3];
      out += side < 2 ? w < c : c < -w;
    }
    if (out == 4) {
      *result = st;
      return 1;
    }
    if (out) break;
  }
  const Corner* p = nullptr;
  if (side < 4) {
    for (int k = 0; k < 4; k++) memcpy(&poly[0][k].f[4], &in[k].f[4], 32);
    poly[0][4] = poly[0][0];
    int b = 0;
    for (; side < 4 && count; side++, b ^= 1) count = clip_side(poly[b], count, poly[b ^ 1], side);
    if (!count) {
      *result = st;
      return 1;
    }
    p = poly[b];
  }
  u32* const base = (u32*)(g_ee_main_mem + args[1] + 4u);
  u32* q = (u32*)(g_ee_main_mem + *base);
  memcpy(q, &r[27], 16);
  q[0] = (u32)count;
  q += 4;
  const float near = r[13].f[0], fog_lo = r[13].f[1], fog_hi = r[13].f[2];
  for (int k = 0; k < count; k++, q += 12) {
    float x, y, z, w, iw;
    float* const f = (float*)q;
    s32* const n = (s32*)q;
    const float* from;
    if (p) {  // cut: back from the sides' scale
      from = p[k].f;
      iw = 1.f / from[3];
      x = from[0] * r[26].f[0];
      y = from[1] * r[26].f[1];
      z = from[2] * r[26].f[2];
      w = from[3] * r[26].f[3];
#pragma GCC unroll 4
      for (int i = 0; i < 4; i++) f[i] = (from[4 + i] + r[24].f[i]) * iw;
    } else {
      from = in[k].f;
      iw = near / at[k][3];
      x = at[k][0];
      y = at[k][1];
      z = at[k][2];
      w = at[k][3];
#pragma GCC unroll 4
      for (int i = 0; i < 4; i++) f[i] = from[4 + i] * iw;
    }
#pragma GCC unroll 4
    for (int i = 0; i < 4; i++) n[4 + i] = (s32)from[8 + i];
    n[8] = (s32)((x * iw + r[25].f[0]) * 16.f);
    n[9] = (s32)((y * iw + r[25].f[1]) * 16.f);
    n[10] = (s32)(vmax(z * iw + r[25].f[2], 0.f) * 16.f);
    n[11] = (s32)(vmax(vmin(w + r[25].f[3], fog_hi), fog_lo) * 16.f);
  }
  *base = (u32)((u8*)q - g_ee_main_mem);
  *result = st + 8u;
  return 1;
}
