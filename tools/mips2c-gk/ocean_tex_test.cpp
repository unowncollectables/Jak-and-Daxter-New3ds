// Host test for the port's ocean texture driver (ocean_tex_gk.cpp) with
// OpenGOAL's own OceanTexture_PC.cpp: the game's DMA sequence for one
// frame (START, ten RESTs, DONE) on a VU1 memory laid out as
// draw-ocean-texture lays it out, with each input vertex's colour naming
// its row and column. Every strip that comes back must pair row s with row
// s + 1, column by column (column 32 repeating column 0, row 32 row 0), at
// the grid positions, with the giftag the constants hold.
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string_view>

#include "common/common_types.h"
#include "game/common/vu.h"

extern "C" {
int gk_ocean_tex_mscal(void* vu_mem, uint32_t prog, uint32_t top);
uint32_t gk_ocean_tex_strip_gif(uint32_t strip, uint32_t (*out)[4]);
int gk_ocean_tex_grid_ok(void);
}
[[noreturn]] void private_assert_failed(const char*, const char*, int, const char*, const char*) { __builtin_trap(); }
[[noreturn]] void private_assert_failed(const char*, const char*, int, const char*, const std::string_view&) {
  __builtin_trap();
}

static Vf vu[1024];
static void putf(int qw, float a, float b, float c, float d) {
  float w[4] = {a, b, c, d};
  memcpy(&vu[qw], w, 16);
}

// one upload: rows r0, r0+1, r0+2 (192 quadwords) at top
static void upload_rows(u32 top, int r0, int nrows, int qw_from = 0) {
  for (int rr = 0; rr < nrows; rr++) {
    const int row = (r0 + rr) % 32;
    for (int c = 0; c < 32; c++) {
      const int g = c / 4, k = c % 4;
      const int base = (int)top + qw_from + rr * 64 + g * 8;
      putf(base + 2 * k, (float)row, (float)c, 9.f, 1.f);
      // normals: x, y, z rows for the 4 vertices of the group
      float* n0 = vu[base + 1].data;
      float* n1 = vu[base + 3].data;
      float* n2 = vu[base + 5].data;
      n0[k] = 0.1f * k;
      n1[k] = 0.05f;
      n2[k] = 0.9f;
    }
  }
}

int main() {
  int fails = 0;
  // constants at 985, as ocean-texture-setup-constants sets them
  u32 tag[4] = {0x42u | (1u << 15), (1u << 14) | ((4u | (1u << 3) | (1u << 4)) << 15) | (3u << 28), 0x512u, 0};
  memcpy(&vu[985], tag, 16);
  u32 bufs[4] = {384, 583, 384, 583};
  memcpy(&vu[986], bufs, 16);
  u32 dests[4] = {782, 881, 782, 881};
  memcpy(&vu[987], dests, 16);
  putf(988, 0.f, 0.f, 1048575.94f, 0.f);
  putf(989, 4.f, 8.f, 12.f, 16.f);
  putf(990, 0.5f, 0.5f, 0.f, 0.f);
  putf(991, 0.f, -1.f, 0.f, 0.f);
  // BASE 0 / OFFSET 0xc0: uploads alternate between 0 and 192
  u32 top = 0;
  int row = 0;
  upload_rows(top, row, 3);
  row += 3;
  if (gk_ocean_tex_mscal(vu, 0, top) != 0) { printf("FAIL start\n"); fails++; }
  top ^= 192;
  for (int i = 0; i < 9; i++) {
    upload_rows(top, row, 3);
    row += 3;
    if (gk_ocean_tex_mscal(vu, 2, top) != 0) { printf("FAIL rest %d\n", i); fails++; }
    top ^= 192;
  }
  // the last upload: 128 quadwords of rows 30, 31, then 64 of row 0 again
  upload_rows(top, row, 2);
  upload_rows(top, 0, 1, 128);
  if (gk_ocean_tex_mscal(vu, 2, top) != 0) { printf("FAIL last rest\n"); fails++; }
  top ^= 192;
  if (gk_ocean_tex_mscal(vu, 4, top) != 1) { printf("FAIL done\n"); fails++; }
  if (!gk_ocean_tex_grid_ok()) { printf("FAIL grid\n"); fails++; }
  static u32 pkt[199][4];
  int bad = 0;
  for (u32 s = 0; s < 32; s++) {
    const u32 n = gk_ocean_tex_strip_gif(s, pkt);
    if (n != 199 || memcmp(pkt[0], tag, 16)) { bad++; continue; }
    for (u32 i = 0; i < 66; i++) {
      const u32* st = pkt[1 + 3 * i];
      const u32* col = pkt[2 + 3 * i];
      const u32* xyz = pkt[3 + 3 * i];
      const u32 want_row = (s + (i & 1)) % 32, want_col = (i / 2) % 32;
      const u32 want_x = (i / 2) * 64, want_y = (s + (i & 1)) * 64;
      float q;
      memcpy(&q, &st[2], 4);
      if (col[0] != want_row || col[1] != want_col || col[2] != 9 || col[3] != 0x80 || xyz[0] != want_x ||
          xyz[1] != want_y || xyz[2] != 0xFFFFFFu || q != 1.f) {
        if (bad < 6)
          printf("strip %u vertex %u: rgba %u %u %u %u xyz %u %u %x (want row %u col %u at %u %u)\n", s, i, col[0],
                 col[1], col[2], col[3], xyz[0], xyz[1], xyz[2], want_row, want_col, want_x, want_y);
        bad++;
      }
      float sf, tf;
      memcpy(&sf, &st[0], 4);
      memcpy(&tf, &st[1], 4);
      if (!std::isfinite(sf) || !std::isfinite(tf)) bad++;
    }
  }
  if (bad) { printf("FAIL %d strip vertices\n", bad); fails++; }
  // out of sequence: a REST with no START is refused
  if (gk_ocean_tex_mscal(vu, 2, 0) != -1) { printf("FAIL sequence\n"); fails++; }
  printf("ocean texture: %s\n", fails ? "FAIL" : "ALL PASS (32 strips of 66, rows paired, grid and giftag)");
  return fails ? 1 : 0;
}
