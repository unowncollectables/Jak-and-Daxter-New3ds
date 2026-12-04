// fr3_to_tex.cpp — Jak 1 New 3DS port, Phase 1 TEXTURE lane (Spike 2 support).
// Standalone converter: FR3 (OpenGOAL extractor output) -> J3DT texture
// bundle for the citro3d renderer. Sibling of phase0/tools/fr3_to_j3d.cpp
// (geometry); this tool does TEXTURES ONLY and does not touch geometry.
//
// Pipeline per FR3 texture (tfrag3::Texture, stored upstream as RGBA8888
// u32 words, GL_UNSIGNED_INT_8_8_8_8_REV — i.e. the PS2 CLUT/tpage bake
// already happened inside the extractor; IndexTextures, if any, are baked
// through their 256-entry colour table here, spec rule T2):
//   1. unpack to RGBA8 pixels. FR3 word layout is GL 8_8_8_8_REV:
//      R = word&0xFF, G = byte1, B = byte2, A = word>>24. Alpha arrives
//      on the PS2 GS scale (128 = fully opaque, max value observed in
//      village1 is exactly 128); it is normalised x2 (clamped) to the
//      0..255 scale here so the device TEV sees 255 = opaque.
//   2. classify alpha: opaque / binary / graded
//   3. pad to power-of-two, min 8 px per axis (PICA 8x8 tile unit)
//   4. ETC1-encode (own encoder, see below); decode and measure RMSE
//   5. policy (spec §4.5 T1): opaque -> ETC1, alpha -> ETC1A4;
//      if ETC1 RGB RMSE > kEtc1RmseThreshold -> 16-bit fallback
//      (RGB565 opaque / RGBA5551 binary-alpha / RGBA8 graded-alpha)
//   6. full mip chain generated at convert time (spec T3), box filter
//   7. every level stored PICA-ready: 8x8 Morton-tiled (same tileOffset
//      as spike2/source/main.c for uncompressed formats; ETC formats are
//      tiled at the 8x8-tile level, 2x2 blocks per tile — see
//      TEXTURE-SPEC.md for the exact byte layout)
//
// ETC1 encoder: straightforward per-4x4-block encoder written for this
// project. For each block it tries flip=0/1, and for each 8-pixel
// subblock both differential (5-5-5 + 3-bit diffs) and individual
// (4-4-4) base-colour modes, all 8 modifier tables, per-pixel best of
// the 4 modifier levels. It is NOT a cluster-fit / perceptual encoder
// (no PCA, no dithering): quality is below e.g. etc2comp/rg-etc1 on
// noisy blocks, which is exactly what the RMSE escape metric measures —
// blocks that this encoder handles badly push their texture onto the
// 16-bit fallback list instead of silently shipping mush. Acceptable at
// spike stage; swapping in a better encoder changes only this file.
//
// Usage: fr3_to_tex <file.fr3> <out.j3dt> <manifest.csv>
// Original code written for this project; links upstream libcommon (GPL-3).

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "common/custom_data/Tfrag3Data.h"
#include "common/util/FileUtil.h"
#include "common/util/Serializer.h"
#include "common/util/compress.h"

// ---------------------------------------------------------------- formats
enum TexFmt : uint32_t {
  FMT_ETC1 = 0,      // opaque ETC1, 8 B per 4x4 block (0.5 B/px)
  FMT_ETC1A4 = 1,    // ETC1 colour + 4-bit alpha, 16 B per 4x4 block (1 B/px)
  FMT_RGB565 = 2,    // 16-bit fallback, opaque
  FMT_RGBA5551 = 3,  // 16-bit fallback, 1-bit alpha
  FMT_RGBA8 = 4,     // 32-bit fallback, graded alpha only (5551 cannot hold it)
};
static const char* fmt_name(TexFmt f) {
  switch (f) {
    case FMT_ETC1: return "ETC1";
    case FMT_ETC1A4: return "ETC1A4";
    case FMT_RGB565: return "RGB565";
    case FMT_RGBA5551: return "RGBA5551";
    case FMT_RGBA8: return "RGBA8";
  }
  return "?";
}

// RMSE (per-channel, 0..255 scale) above which ETC1 is rejected for a
// texture. 10.0 ~= 28 dB PSNR: below this, ETC1 artefacts at 400x240 are
// under one display pixel for most content; above it, smooth gradients
// band visibly (the spec's predicted escape class: sky/water-adjacent
// art). The metric is computed on the DECODED ETC1 image vs the source,
// so the number in the manifest is the error actually shipped.
static constexpr double kEtc1RmseThreshold = 10.0;

struct Image {
  int w = 0, h = 0;                 // source dims
  int pw = 0, ph = 0;                 // padded (pow2, >=8) dims
  std::vector<uint8_t> rgba;          // pw*ph*4, edge-clamped padding
};

static int next_pow2_min8(int v) {
  int p = 8;
  while (p < v) p <<= 1;
  return p;
}

// ------------------------------------------------------------ ETC1 codec
// Modifier tables (ETC1 spec): table[codeword][index 0..3] signed offsets.
static const int kEtc1Table[8][4] = {
    {-8, -2, 2, 8},     {-17, -5, 5, 17},   {-29, -9, 9, 29},   {-42, -13, 13, 42},
    {-60, -18, 18, 60}, {-80, -24, 24, 80}, {-106, -33, 33, 106}, {-183, -55, 55, 183},
};
static int clamp255(int v) { return v < 0 ? 0 : (v > 255 ? 255 : v); }
static int extend5(int v) { return (v << 3) | (v >> 2); }
static int extend4(int v) { return (v << 4) | v; }

struct SubblockResult {
  uint8_t base[3];      // decoded base colour (extended to 8-bit)
  int table = 0;
  uint8_t sel[8];       // modifier index 0..3 per pixel
  double err = 1e30;
  // encoding payload
  int base_q[3];        // quantised base (5-bit if diff, 4-bit if indiv)
  int diff_q[3];        // 3-bit signed diffs (diff mode only)
  bool diff_mode = true;
};

// Try to encode 8 pixels (one ETC1 subblock) with a given base colour
// quantisation; fills sel/table/err by exhaustive table search.
static void eval_subblock(const uint8_t px[8][3], const int base_dec[3], int table_hint,
                          SubblockResult& out, bool diff_mode, const int base_q[3],
                          const int diff_q[3]) {
  (void)table_hint;
  out.err = 1e30;
  for (int t = 0; t < 8; t++) {
    double e = 0;
    uint8_t sel[8];
    for (int i = 0; i < 8; i++) {
      int best = 0;
      double be = 1e30;
      for (int m = 0; m < 4; m++) {
        double de = 0;
        for (int c = 0; c < 3; c++) {
          int d = clamp255(base_dec[c] + kEtc1Table[t][m]) - px[i][c];
          de += (double)d * d;
        }
        if (de < be) { be = de; best = m; }
      }
      sel[i] = (uint8_t)best;
      e += be;
    }
    if (e < out.err) {
      out.err = e;
      out.table = t;
      memcpy(out.sel, sel, 8);
    }
  }
  out.diff_mode = diff_mode;
  memcpy(out.base_q, base_q, sizeof(out.base_q));
  if (diff_q) memcpy(out.diff_q, diff_q, sizeof(out.diff_q));
  else memset(out.diff_q, 0, sizeof(out.diff_q));
  for (int c = 0; c < 3; c++) out.base[c] = (uint8_t)base_dec[c];
}

static SubblockResult encode_subblock(const uint8_t px[8][3], const uint8_t other_avg[3],
                                      bool allow_diff_to_other) {
  // average colour of this subblock
  double avg[3] = {0, 0, 0};
  for (int i = 0; i < 8; i++)
    for (int c = 0; c < 3; c++) avg[c] += px[i][c];
  for (int c = 0; c < 3; c++) avg[c] /= 8.0;

  SubblockResult best;
  // Individual mode: 4-bit base from own average.
  {
    int q[3], dec[3];
    for (int c = 0; c < 3; c++) {
      q[c] = std::min(15, std::max(0, (int)lround(avg[c] / 17.0)));
      dec[c] = extend4(q[c]);
    }
    SubblockResult r;
    eval_subblock(px, dec, 0, r, false, q, nullptr);
    if (r.err < best.err) best = r;
  }
  // Differential mode: 5-bit base from own average (standalone candidate —
  // the second subblock may instead be expressed as base1+diff; handled by
  // the block encoder passing allow_diff_to_other with other's base).
  {
    int q[3], dec[3];
    for (int c = 0; c < 3; c++) {
      q[c] = std::min(31, std::max(0, (int)lround(avg[c] * 31.0 / 255.0)));
      dec[c] = extend5(q[c]);
    }
    SubblockResult r;
    eval_subblock(px, dec, 0, r, true, q, nullptr);
    if (r.err < best.err) best = r;
  }
  if (allow_diff_to_other) {
    // base = other subblock's 5-bit base + 3-bit signed diff (-4..3, with
    // the ETC1 wraparound encoding handled by the caller when packing).
    int oq[3];
    for (int c = 0; c < 3; c++) oq[c] = std::min(31, std::max(0, (int)lround(other_avg[c] * 31.0 / 255.0)));
    int dq[3];
    bool ok = true;
    int dec[3];
    for (int c = 0; c < 3; c++) {
      int mine = std::min(31, std::max(0, (int)lround(avg[c] * 31.0 / 255.0)));
      int d = mine - oq[c];
      if (d < -4 || d > 3) { ok = false; break; }
      dq[c] = d;
      dec[c] = extend5(mine);
    }
    if (ok) {
      SubblockResult r;
      eval_subblock(px, dec, 0, r, true, oq, dq);
      // mark: base_q holds the FIRST subblock's base; diff holds offset.
      // The block packer detects this case via diff_mode && base_is_other.
      r.base_q[0] = oq[0]; r.base_q[1] = oq[1]; r.base_q[2] = oq[2];
      if (r.err < best.err) { best = r; best.diff_q[0] = dq[0]; best.diff_q[1] = dq[1]; best.diff_q[2] = dq[2]; }
    }
  }
  return best;
}

// Encode one 4x4 block (16 RGB pixels, row-major) to an 8-byte ETC1 block.
// Returns squared error sum over the block.
static double encode_etc1_block(const uint8_t px[16][3], uint8_t out[8]) {
  double best_err = 1e30;
  uint8_t best_bytes[8] = {0};
  for (int flip = 0; flip < 2; flip++) {
    // subblock pixel sets: flip=0 -> two 2-wide x 4-tall columns;
    // flip=1 -> two 4-wide x 2-tall rows. Pixel order within a subblock
    // follows the ETC1 spec scan order (column-major for flip=0).
    uint8_t sub[2][8][3];
    int sub_idx[2][8];
    if (flip == 0) {
      for (int s = 0; s < 2; s++) {
        int n = 0;
        for (int x = s * 2; x < s * 2 + 2; x++)
          for (int y = 0; y < 4; y++) { int i = y * 4 + x; memcpy(sub[s][n], px[i], 3); sub_idx[s][n] = i; n++; }
      }
    } else {
      for (int s = 0; s < 2; s++) {
        int n = 0;
        for (int y = s * 2; y < s * 2 + 2; y++)
          for (int x = 0; x < 4; x++) { int i = y * 4 + x; memcpy(sub[s][n], px[i], 3); sub_idx[s][n] = i; n++; }
      }
    }
    uint8_t avg[2][3];
    for (int s = 0; s < 2; s++) {
      double a[3] = {0, 0, 0};
      for (int i = 0; i < 8; i++) for (int c = 0; c < 3; c++) a[c] += sub[s][i][c];
      for (int c = 0; c < 3; c++) avg[s][c] = (uint8_t)lround(a[c] / 8.0);
    }
    SubblockResult r0 = encode_subblock(sub[0], avg[1], false);
    SubblockResult r1 = encode_subblock(sub[1], avg[0], true);
    double err = r0.err + r1.err;
    if (err >= best_err) continue;

    // Pack. Differential only if BOTH subblocks can share the diff form:
    // r0 must be a 5-bit base and r1 expressible as r0base+diff. If either
    // chose individual mode, pack individual (4-4-4 / 4-4-4).
    uint8_t b[8] = {0};
    bool can_diff = r0.diff_mode && r1.diff_mode;
    // r1 in diff-to-other form stores base_q = r0-candidate base; verify
    // r1's implied base (base_q+diff) decoded == its evaluated base.
    if (can_diff) {
      // Force a consistent pair: use r0's own 5-bit base; recompute r1 as
      // diff from it if in range, else fall back to individual packing.
      int dq[3];
      bool ok = true;
      for (int c = 0; c < 3; c++) {
        int mine = std::min(31, std::max(0, (int)lround(avg[1][c] * 31.0 / 255.0)));
        int d = mine - r0.base_q[c];
        if (d < -4 || d > 3) { ok = false; break; }
        dq[c] = d;
      }
      if (ok) {
        // re-evaluate r1 with the forced base so sel/table match exactly
        int dec[3];
        for (int c = 0; c < 3; c++) dec[c] = extend5(std::min(31, std::max(0, (int)lround(avg[1][c] * 31.0 / 255.0))));
        SubblockResult rr;
        eval_subblock(sub[1], dec, 0, rr, true, r0.base_q, dq);
        err = r0.err + rr.err;
        if (err < best_err) {
          b[0] = (uint8_t)((r0.base_q[0] << 3) | ((dq[0] + 8) & 7)); // placeholder, fixed below
          // ETC1 bit layout (big-endian bit order within the 64-bit block):
          // byte0: R1(5) | dR(3); byte1: G1(5) | dG(3); byte2: B1(5) | dB(3)
          // byte3: table1(3) table2(3) diff(1) flip(1)
          b[0] = (uint8_t)((r0.base_q[0] << 3) | (dq[0] & 7));
          b[1] = (uint8_t)((r0.base_q[1] << 3) | (dq[1] & 7));
          b[2] = (uint8_t)((r0.base_q[2] << 3) | (dq[2] & 7));
          b[3] = (uint8_t)((r0.table << 5) | (rr.table << 2) | 0x2 | flip);
          // pixel selectors: byte4..7, pixel i (scan order) gets 2 bits:
          // MSB plane in bytes 4-5? ETC1 stores the high bit of all 16
          // selectors first (bytes 4,5), then the low bit (bytes 6,7),
          // pixels in column-major scan order.
          uint8_t sel_all[16];
          for (int i = 0; i < 8; i++) sel_all[sub_idx[0][i]] = r0.sel[i];
          for (int i = 0; i < 8; i++) sel_all[sub_idx[1][i]] = rr.sel[i];
          // scan order index: pixel (x,y) -> index x*4+y
          uint8_t scan[16];
          for (int y = 0; y < 4; y++) for (int x = 0; x < 4; x++) scan[x * 4 + y] = sel_all[y * 4 + x];
          b[4] = b[5] = b[6] = b[7] = 0;
          for (int i = 0; i < 16; i++) {
            int hi = (scan[i] >> 1) & 1, lo = scan[i] & 1;
            if (i < 8) { b[4] |= (uint8_t)(hi << (7 - i)); b[6] |= (uint8_t)(lo << (7 - i)); }
            else { b[5] |= (uint8_t)(hi << (15 - i)); b[7] |= (uint8_t)(lo << (15 - i)); }
          }
          memcpy(best_bytes, b, 8);
          best_err = err;
        }
        continue;
      }
    }
    // Individual packing (4-4-4 bases for both subblocks). Re-evaluate both
    // subblocks in individual mode so selectors match the packed bases.
    {
      SubblockResult i0, i1;
      int q0[3], d0[3], q1[3], d1[3];
      for (int c = 0; c < 3; c++) {
        q0[c] = std::min(15, std::max(0, (int)lround(avg[0][c] / 17.0))); d0[c] = extend4(q0[c]);
        q1[c] = std::min(15, std::max(0, (int)lround(avg[1][c] / 17.0))); d1[c] = extend4(q1[c]);
      }
      eval_subblock(sub[0], d0, 0, i0, false, q0, nullptr);
      eval_subblock(sub[1], d1, 0, i1, false, q1, nullptr);
      err = i0.err + i1.err;
      if (err < best_err) {
        b[0] = (uint8_t)((q0[0] << 4) | q1[0]);
        b[1] = (uint8_t)((q0[1] << 4) | q1[1]);
        b[2] = (uint8_t)((q0[2] << 4) | q1[2]);
        b[3] = (uint8_t)((i0.table << 5) | (i1.table << 2) | 0x0 | flip);
        uint8_t sel_all[16];
        for (int i = 0; i < 8; i++) sel_all[sub_idx[0][i]] = i0.sel[i];
        for (int i = 0; i < 8; i++) sel_all[sub_idx[1][i]] = i1.sel[i];
        uint8_t scan[16];
        for (int y = 0; y < 4; y++) for (int x = 0; x < 4; x++) scan[x * 4 + y] = sel_all[y * 4 + x];
        b[4] = b[5] = b[6] = b[7] = 0;
        for (int i = 0; i < 16; i++) {
          int hi = (scan[i] >> 1) & 1, lo = scan[i] & 1;
          if (i < 8) { b[4] |= (uint8_t)(hi << (7 - i)); b[6] |= (uint8_t)(lo << (7 - i)); }
          else { b[5] |= (uint8_t)(hi << (15 - i)); b[7] |= (uint8_t)(lo << (15 - i)); }
        }
        memcpy(best_bytes, b, 8);
        best_err = err;
      }
    }
  }
  memcpy(out, best_bytes, 8);
  return best_err;
}

static void decode_etc1_block(const uint8_t b[8], uint8_t px[16][3]) {
  bool diff = (b[3] >> 1) & 1;
  int flip = b[3] & 1;
  int t0 = (b[3] >> 5) & 7, t1 = (b[3] >> 2) & 7;
  int base[2][3];
  if (diff) {
    for (int c = 0; c < 3; c++) {
      int v = b[c] >> 3;
      int d = b[c] & 7; if (d >= 4) d -= 8;
      base[0][c] = extend5(v);
      base[1][c] = extend5(std::min(31, std::max(0, v + d)));
    }
  } else {
    for (int c = 0; c < 3; c++) {
      base[0][c] = extend4(b[c] >> 4);
      base[1][c] = extend4(b[c] & 15);
    }
  }
  for (int i = 0; i < 16; i++) {
    int byte_hi = (i < 8) ? b[4] : b[5];
    int byte_lo = (i < 8) ? b[6] : b[7];
    int bit = (i < 8) ? (7 - i) : (15 - i);
    int sel = (((byte_hi >> bit) & 1) << 1) | ((byte_lo >> bit) & 1);
    // scan index i is column-major: x = i/4, y = i%4
    int x = i / 4, y = i % 4;
    int s = flip ? (y >= 2 ? 1 : 0) : (x >= 2 ? 1 : 0);
    int t = s ? t1 : t0;
    for (int c = 0; c < 3; c++) px[y * 4 + x][c] = (uint8_t)clamp255(base[s][c] + kEtc1Table[t][sel]);
  }
}

// ------------------------------------------------------------- tiling
// Same Morton-within-8x8-tile function as spike2/source/main.c tileOffset.
static uint32_t tile_offset(uint32_t x, uint32_t y, uint32_t w) {
  uint32_t i = 0;
  for (uint32_t j = 0; j < 3; j++) {
    i |= ((x >> j) & 1) << (2 * j + 0);
    i |= ((y >> j) & 1) << (2 * j + 1);
  }
  return i + ((x >> 3) + (y >> 3) * (w >> 3)) * 64;
}

// Tile an uncompressed level: elem_size bytes per pixel.
static std::vector<uint8_t> tile_uncompressed(const std::vector<uint8_t>& px, int w, int h,
                                              int elem) {
  std::vector<uint8_t> out((size_t)w * h * elem);
  for (int y = 0; y < h; y++)
    for (int x = 0; x < w; x++) {
      size_t dst = (size_t)tile_offset(x, y, w) * elem;
      size_t src = ((size_t)y * w + x) * elem;
      memcpy(&out[dst], &px[src], elem);
    }
  return out;
}

// Tile an ETC1/ETC1A4 level: blocks are grouped into 8x8 tiles (2x2
// blocks); tiles in raster order, blocks within a tile in Morton order
// (bx + 2*by — identical to row-major for a 2x2 grid). block_bytes is 8
// (ETC1) or 16 (ETC1A4: 8 B alpha then 8 B colour, per block).
static std::vector<uint8_t> tile_etc(const std::vector<uint8_t>& blocks, int w, int h,
                                     int block_bytes) {
  int bw = w / 4, bh = h / 4;
  std::vector<uint8_t> out(blocks.size());
  for (int by = 0; by < bh; by++)
    for (int bx = 0; bx < bw; bx++) {
      int tx = bx / 2, ty = by / 2;
      int in_tile = (bx & 1) + 2 * (by & 1);
      size_t tile_idx = (size_t)(ty * (bw / 2) + tx);
      size_t dst = (tile_idx * 4 + in_tile) * block_bytes;
      size_t src = ((size_t)by * bw + bx) * block_bytes;
      memcpy(&out[dst], &blocks[src], block_bytes);
    }
  return out;
}

// ------------------------------------------------------------- mips
static std::vector<uint8_t> downsample_rgba(const std::vector<uint8_t>& src, int w, int h,
                                            int& ow, int& oh) {
  ow = std::max(1, w / 2);
  oh = std::max(1, h / 2);
  std::vector<uint8_t> out((size_t)ow * oh * 4);
  for (int y = 0; y < oh; y++)
    for (int x = 0; x < ow; x++) {
      int acc[4] = {0, 0, 0, 0};
      int n = 0;
      for (int dy = 0; dy < 2; dy++)
        for (int dx = 0; dx < 2; dx++) {
          int sx = std::min(w - 1, x * 2 + dx), sy = std::min(h - 1, y * 2 + dy);
          for (int c = 0; c < 4; c++) acc[c] += src[((size_t)sy * w + sx) * 4 + c];
          n++;
        }
      for (int c = 0; c < 4; c++) out[((size_t)y * ow + x) * 4 + c] = (uint8_t)(acc[c] / n);
    }
  return out;
}

// ------------------------------------------------------------- per-level encode
struct EncodedLevel {
  TexFmt fmt;
  std::vector<uint8_t> bytes;  // already tiled
};

// Encode one RGBA level (w,h both multiples of 8 except possibly the last
// mip levels; caller guarantees level0 dims are padded) in a given format.
// For levels smaller than 8 in an axis (deep mips), the data is first
// padded up to 8x8 with edge clamping so the tile unit is well-defined;
// the record stores the true w/h and the padded storage dims.
static void pad_to_8(const std::vector<uint8_t>& src, int w, int h, std::vector<uint8_t>& dst,
                     int& pw, int& ph) {
  pw = std::max(8, w);
  ph = std::max(8, h);
  // round up to multiple of 8 for ETC block tiling too
  pw = (pw + 7) & ~7;
  ph = (ph + 7) & ~7;
  dst.assign((size_t)pw * ph * 4, 0);
  for (int y = 0; y < ph; y++)
    for (int x = 0; x < pw; x++) {
      int sx = std::min(w - 1, x), sy = std::min(h - 1, y);
      memcpy(&dst[((size_t)y * pw + x) * 4], &src[((size_t)sy * w + sx) * 4], 4);
    }
}

static EncodedLevel encode_level(const std::vector<uint8_t>& rgba, int w, int h, TexFmt fmt) {
  std::vector<uint8_t> px;
  int pw, ph;
  pad_to_8(rgba, w, h, px, pw, ph);
  EncodedLevel out;
  out.fmt = fmt;
  if (fmt == FMT_ETC1 || fmt == FMT_ETC1A4) {
    int block_bytes = (fmt == FMT_ETC1) ? 8 : 16;
    std::vector<uint8_t> blocks((size_t)(pw / 4) * (ph / 4) * block_bytes);
    for (int by = 0; by < ph / 4; by++)
      for (int bx = 0; bx < pw / 4; bx++) {
        uint8_t blk[16][3];
        uint8_t ablk[16];
        for (int y = 0; y < 4; y++)
          for (int x = 0; x < 4; x++) {
            const uint8_t* p = &px[((size_t)(by * 4 + y) * pw + (bx * 4 + x)) * 4];
            memcpy(blk[y * 4 + x], p, 3);
            ablk[y * 4 + x] = p[3];
          }
        uint8_t* dst = &blocks[((size_t)by * (pw / 4) + bx) * block_bytes];
        if (fmt == FMT_ETC1A4) {
          // alpha first: 16 nibbles in the PICA hardware sequence —
          // pixel (x,y) -> sequence index n = x*4 + y (column-major),
          // byte n/2, LOW nibble if n is even, high if odd (Azahar/
          // PICA200 ETC1A4 decode: nibble n = bits 4n..4n+3 of the
          // little-endian alpha u64). Fixed per etc1a4-alpha-audit.md
          // (Lane F): the previous row-major, high-nibble-first packing
          // permuted alpha inside every block on hardware.
          for (int n = 0; n < 16; n++) {
            int x = n / 4, y = n % 4;  // column-major sequence
            uint8_t nib = (uint8_t)(ablk[y * 4 + x] >> 4);
            if (n & 1)
              dst[n / 2] |= (uint8_t)(nib << 4);
            else
              dst[n / 2] = nib;  // low nibble first
          }
          encode_etc1_block(blk, dst + 8);
        } else {
          encode_etc1_block(blk, dst);
        }
      }
    out.bytes = tile_etc(blocks, pw, ph, block_bytes);
  } else if (fmt == FMT_RGB565 || fmt == FMT_RGBA5551) {
    std::vector<uint8_t> px16((size_t)pw * ph * 2);
    for (size_t i = 0; i < (size_t)pw * ph; i++) {
      uint8_t r = px[i * 4], g = px[i * 4 + 1], b = px[i * 4 + 2], a = px[i * 4 + 3];
      uint16_t v;
      if (fmt == FMT_RGB565)
        v = (uint16_t)(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3));
      else
        v = (uint16_t)(((r >> 3) << 11) | ((g >> 3) << 6) | ((b >> 3) << 1) | (a >= 128 ? 1 : 0));
      px16[i * 2] = (uint8_t)(v & 0xFF);
      px16[i * 2 + 1] = (uint8_t)(v >> 8);
    }
    out.bytes = tile_uncompressed(px16, pw, ph, 2);
  } else {  // RGBA8: PICA stores A,B,G,R byte order per pixel (as in main.c)
    std::vector<uint8_t> px32((size_t)pw * ph * 4);
    for (size_t i = 0; i < (size_t)pw * ph; i++) {
      px32[i * 4 + 0] = px[i * 4 + 3];
      px32[i * 4 + 1] = px[i * 4 + 2];
      px32[i * 4 + 2] = px[i * 4 + 1];
      px32[i * 4 + 3] = px[i * 4 + 0];
    }
    out.bytes = tile_uncompressed(px32, pw, ph, 4);
  }
  return out;
}

// RMSE of ETC1 (or ETC1A4, RGB+alpha) decode vs source at level 0.
static double etc_rmse(const Image& img, bool with_alpha) {
  double sum = 0;
  uint64_t n = 0;
  for (int by = 0; by < img.ph / 4; by++)
    for (int bx = 0; bx < img.pw / 4; bx++) {
      uint8_t blk[16][3];
      uint8_t ablk[16];
      for (int y = 0; y < 4; y++)
        for (int x = 0; x < 4; x++) {
          const uint8_t* p = &img.rgba[((size_t)(by * 4 + y) * img.pw + (bx * 4 + x)) * 4];
          memcpy(blk[y * 4 + x], p, 3);
          ablk[y * 4 + x] = p[3];
        }
      uint8_t enc[8];
      encode_etc1_block(blk, enc);
      uint8_t dec[16][3];
      decode_etc1_block(enc, dec);
      for (int i = 0; i < 16; i++) {
        for (int c = 0; c < 3; c++) {
          double d = (double)dec[i][c] - blk[i][c];
          sum += d * d;
          n++;
        }
        if (with_alpha) {
          int da = (int)(ablk[i] >> 4) * 17 - ablk[i];
          sum += (double)da * da;
          n++;
        }
      }
    }
  return n ? sqrt(sum / (double)n) : 0.0;
}

// ------------------------------------------------------------- bundle I/O
#pragma pack(push, 1)
struct BundleHeader {
  char magic[4];        // "J3DT"
  uint32_t version;     // 1
  uint32_t tex_count;
  uint32_t index_tex_count;
  uint32_t total_bytes; // whole file size
  uint32_t reserved;
};
struct TexRecord {
  uint32_t src_w, src_h;      // original FR3 dims
  uint32_t pad_w, pad_h;      // level-0 storage dims (pow2, >=8, mult of 8)
  uint32_t format;            // TexFmt
  uint32_t flags;             // bit0: load_to_pool; bit1: has_alpha; bit2: fallback
  uint32_t mip_levels;        // including level 0
  uint32_t data_offset;       // from file start, 8-byte aligned
  uint32_t data_bytes;        // all mip levels concatenated
  float rmse;                 // ETC RMSE that decided the format (0 for non-ETC)
  uint32_t combo_id;
  char name[32];              // debug_tpage_name, truncated, NUL-padded
};
#pragma pack(pop)

static void align8(FILE* f) {
  long p = ftell(f);
  long a = (8 - (p & 7)) & 7;
  for (long i = 0; i < a; i++) fputc(0, f);
}

int main(int argc, char** argv) {
  if (argc < 4) {
    fprintf(stderr, "usage: fr3_to_tex <file.fr3> <out.j3dt> <manifest.csv>\n");
    return 2;
  }
  auto data = file_util::read_binary_file(std::string(argv[1]));
  auto decomp = compression::decompress_zstd(data.data(), data.size());
  tfrag3::Level lev;
  Serializer ser(decomp.data(), decomp.size());
  lev.serialize(ser);
  printf("level=%s textures=%zu index_textures=%zu\n", lev.level_name.c_str(),
         lev.textures.size(), lev.index_textures.size());

  struct Job {
    Image img;
    bool pool = false;
    uint32_t combo = 0;
    std::string name;
    int alpha_class = 0;  // 0 opaque, 1 binary, 2 graded
  };
  std::vector<Job> jobs;

  auto build_image = [](const std::vector<uint8_t>& rgba_src, int w, int h) {
    Image im;
    im.w = w; im.h = h;
    im.pw = next_pow2_min8(w);
    im.ph = next_pow2_min8(h);
    im.rgba.assign((size_t)im.pw * im.ph * 4, 0);
    for (int y = 0; y < im.ph; y++)
      for (int x = 0; x < im.pw; x++) {
        int sx = std::min(w - 1, x), sy = std::min(h - 1, y);
        memcpy(&im.rgba[((size_t)y * im.pw + x) * 4], &rgba_src[((size_t)sy * w + sx) * 4], 4);
      }
    return im;
  };
  // Classify on the RAW PS2-scale alpha (128 = opaque): 0 = all 128,
  // 1 = only {0,128}, 2 = anything else (real gradation).
  auto classify_raw = [](const std::vector<uint8_t>& raw_alpha) {
    bool any_transparent = false, any_partial = false;
    for (uint8_t a : raw_alpha) {
      if (a < 128) any_transparent = true;
      if (a > 0 && a < 128) any_partial = true;
    }
    return any_partial ? 2 : (any_transparent ? 1 : 0);
  };

  for (const auto& t : lev.textures) {
    std::vector<uint8_t> rgba((size_t)t.w * t.h * 4);
    std::vector<uint8_t> raw_alpha((size_t)t.w * t.h);
    for (size_t i = 0; i < (size_t)t.w * t.h; i++) {
      uint32_t word = t.data[i];  // GL_UNSIGNED_INT_8_8_8_8_REV layout
      rgba[i * 4 + 0] = (uint8_t)(word & 0xFF);
      rgba[i * 4 + 1] = (uint8_t)(word >> 8);
      rgba[i * 4 + 2] = (uint8_t)(word >> 16);
      uint8_t a = (uint8_t)(word >> 24);
      raw_alpha[i] = a;
      rgba[i * 4 + 3] = (uint8_t)std::min(255, (int)a * 2);  // PS2 128 -> 255
    }
    Job j;
    j.img = build_image(rgba, t.w, t.h);
    j.pool = t.load_to_pool;
    j.combo = t.combo_id;
    j.name = t.debug_tpage_name;
    j.alpha_class = classify_raw(raw_alpha);
    jobs.push_back(std::move(j));
  }
  for (const auto& t : lev.index_textures) {
    // IndexTexture colour tables are stored on the PC scale (they are
    // built by the extractor's own conversion, not raw GS data); classify
    // with the 0..255 rule: opaque = all 255, binary = {0,255} only.
    std::vector<uint8_t> rgba((size_t)t.w * t.h * 4);
    bool any_t = false, any_p = false;
    for (size_t i = 0; i < (size_t)t.w * t.h; i++) {
      auto col = t.color_table[t.index_data[i]];
      rgba[i * 4 + 0] = col.x();
      rgba[i * 4 + 1] = col.y();
      rgba[i * 4 + 2] = col.z();
      rgba[i * 4 + 3] = col.w();
      if (col.w() < 255) any_t = true;
      if (col.w() > 0 && col.w() < 255) any_p = true;
    }
    Job j;
    j.img = build_image(rgba, t.w, t.h);
    j.pool = false;
    j.combo = t.combo_id;
    j.name = t.tpage_name;
    j.alpha_class = any_p ? 2 : (any_t ? 1 : 0);
    jobs.push_back(std::move(j));
  }

  // Decide formats + encode.
  struct Done {
    TexRecord rec;
    std::vector<uint8_t> payload;
    double rmse = 0;
    bool fallback = false;
  };
  std::vector<Done> done;
  uint64_t src_bytes = 0;
  int cnt[5] = {0, 0, 0, 0, 0};
  uint64_t fmt_bytes[5] = {0, 0, 0, 0, 0};

  for (size_t ji = 0; ji < jobs.size(); ji++) {
    Job& j = jobs[ji];
    src_bytes += (uint64_t)j.img.w * j.img.h * 4;
    bool has_alpha = j.alpha_class > 0;
    double rmse = etc_rmse(j.img, has_alpha);
    TexFmt want = has_alpha ? FMT_ETC1A4 : FMT_ETC1;
    TexFmt use = want;
    bool fb = false;
    if (rmse > kEtc1RmseThreshold) {
      fb = true;
      use = (j.alpha_class == 0) ? FMT_RGB565 : (j.alpha_class == 1 ? FMT_RGBA5551 : FMT_RGBA8);
    }
    // Build mip chain in RGBA space, encode each level in `use`.
    std::vector<uint8_t> payload;
    std::vector<uint8_t> level_rgba = j.img.rgba;
    int lw = j.img.pw, lh = j.img.ph;
    int mips = 0;
    while (true) {
      EncodedLevel el = encode_level(level_rgba, lw, lh, use);
      payload.insert(payload.end(), el.bytes.begin(), el.bytes.end());
      mips++;
      if (lw <= 8 && lh <= 8) break;
      int nw, nh;
      level_rgba = downsample_rgba(level_rgba, lw, lh, nw, nh);
      lw = nw; lh = nh;
    }
    Done d;
    memset(&d.rec, 0, sizeof(d.rec));
    d.rec.src_w = j.img.w; d.rec.src_h = j.img.h;
    d.rec.pad_w = j.img.pw; d.rec.pad_h = j.img.ph;
    d.rec.format = use;
    d.rec.flags = (j.pool ? 1u : 0u) | (has_alpha ? 2u : 0u) | (fb ? 4u : 0u);
    d.rec.mip_levels = mips;
    d.rec.data_bytes = (uint32_t)payload.size();
    d.rec.rmse = (float)rmse;
    d.rec.combo_id = j.combo;
    strncpy(d.rec.name, j.name.c_str(), 31);
    d.payload = std::move(payload);
    d.rmse = rmse;
    d.fallback = fb;
    cnt[use]++;
    fmt_bytes[use] += d.rec.data_bytes;
    done.push_back(std::move(d));
    if ((ji + 1) % 100 == 0) printf("  ... %zu/%zu\n", ji + 1, jobs.size());
  }

  // Write bundle: header, records, then payloads (offsets patched in).
  FILE* f = fopen(argv[2], "wb");
  if (!f) { fprintf(stderr, "cannot open %s\n", argv[2]); return 1; }
  BundleHeader hdr{};
  memcpy(hdr.magic, "J3DT", 4);
  hdr.version = 1;
  hdr.tex_count = (uint32_t)done.size();
  hdr.index_tex_count = (uint32_t)lev.index_textures.size();
  fwrite(&hdr, sizeof(hdr), 1, f);
  long rec_pos = ftell(f);
  for (auto& d : done) fwrite(&d.rec, sizeof(TexRecord), 1, f);
  std::vector<uint32_t> offsets;
  for (auto& d : done) {
    align8(f);
    offsets.push_back((uint32_t)ftell(f));
    fwrite(d.payload.data(), 1, d.payload.size(), f);
  }
  long total = ftell(f);
  // patch offsets + total
  fseek(f, rec_pos, SEEK_SET);
  for (size_t i = 0; i < done.size(); i++) {
    done[i].rec.data_offset = offsets[i];
    fwrite(&done[i].rec, sizeof(TexRecord), 1, f);
  }
  hdr.total_bytes = (uint32_t)total;
  fseek(f, 0, SEEK_SET);
  fwrite(&hdr, sizeof(hdr), 1, f);
  fclose(f);

  // Manifest CSV
  FILE* m = fopen(argv[3], "w");
  if (!m) { fprintf(stderr, "cannot open %s\n", argv[3]); return 1; }
  fprintf(m, "index,name,src_w,src_h,pad_w,pad_h,format,alpha_class,rmse,fallback,mip_levels,"
             "out_bytes,data_offset,load_to_pool,combo_id\n");
  uint64_t out_total = 0;
  for (size_t i = 0; i < done.size(); i++) {
    auto& d = done[i];
    fprintf(m, "%zu,%s,%u,%u,%u,%u,%s,%d,%.3f,%d,%u,%u,%u,%d,%u\n", i, d.rec.name, d.rec.src_w,
            d.rec.src_h, d.rec.pad_w, d.rec.pad_h, fmt_name((TexFmt)d.rec.format),
            (d.rec.flags & 2) ? (jobs[i].alpha_class) : 0, d.rmse, d.fallback ? 1 : 0,
            d.rec.mip_levels, d.rec.data_bytes, d.rec.data_offset, (d.rec.flags & 1) ? 1 : 0,
            d.rec.combo_id);
    out_total += d.rec.data_bytes;
  }
  fclose(m);

  printf("wrote %s: textures=%zu src_rgba_bytes=%llu payload_bytes=%llu file_bytes=%ld\n", argv[2],
         done.size(), (unsigned long long)src_bytes, (unsigned long long)out_total, total);
  printf("formats: ETC1=%d (%llu B) ETC1A4=%d (%llu B) RGB565=%d (%llu B) RGBA5551=%d (%llu B) "
         "RGBA8=%d (%llu B) fallbacks=%d\n",
         cnt[0], (unsigned long long)fmt_bytes[0], cnt[1], (unsigned long long)fmt_bytes[1],
         cnt[2], (unsigned long long)fmt_bytes[2], cnt[3], (unsigned long long)fmt_bytes[3],
         cnt[4], (unsigned long long)fmt_bytes[4], cnt[2] + cnt[3] + cnt[4]);
  return 0;
}
