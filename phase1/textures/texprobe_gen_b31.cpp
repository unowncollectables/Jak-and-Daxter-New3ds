// texprobe_gen.cpp — Jak 1 New 3DS port, Phase 1 TEXPROBE generator
// (Build 25). Host tool: builds sdmc:/jak3ds/probe.j3dt, a J3DT v1
// bundle of synthetic KNOWN-ANSWER textures for the harness's
// Build 31 variant (texprobe_gen_b31.cpp): same panels, same
// codec, but each record now carries a 3-level mip chain
// (64x32 -> 32x16 -> 16x8, box-downsampled source per level)
// so the probe can run the texmip= discriminator itself --
// B30's single-level panels have no chain to clamp, which
// would have made the probe's dual-arm presentation a no-op.
// A 4th output (levels dump) records the per-level decodes at
// the harness's five sample points per level. The original
// texprobe_gen.cpp is untouched (B30's bundle md5 stands).
//
// TEXPROBE stage, plus the software-decoded reference sheet the
// hardware photo is compared against.
//
// Why: Nate's B23/B24 eyes verdict — scene textures render
// "rainbowy or dark or not right" on hardware while every bundle
// verifies perfectly against the converter and Azahar never
// reproduces it. The probe pushes images whose correct decode is
// known exactly through the SAME converter codec (the ETC1
// encoder/tiler below is a VERBATIM extract of fr3_to_tex.cpp
// lines 54-561 — formats, codec, tiling, pad, encode_level,
// etc_rmse; do not edit the extracted region here, edit the
// converter and re-extract) as ETC1 and as ETC1A4, and decodes
// the resulting payloads back with the converter's own decoder
// (decode_etc1_block + the B19-fixed A4 alpha convention) into
// texprobe-reference.ppm/.png. Hardware photo vs this sheet
// separates encoder-model vs PICA decoder vs format flag vs
// colour space in one run.
//
// Patterns (64x32 each, all varying along X only or symmetric, so
// the reading is invariant to texture V orientation):
//   red/green/blue/magenta solids, hue ramp, grey ramp, 8px
//   checker, colour bars with an alpha ramp (A4 composites over
//   the harness's magenta backdrop; the sheet composites the
//   same way).
//
// Usage: texprobe_gen <out.j3dt> <out-sheet.ppm> <out-map.txt>
// Original code written for this project (GPL-3, as the port).

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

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

// ------------------------------------------------------------- probe
// (Everything above this line after the includes is the verbatim
// converter extract; everything below is probe-specific.)

// Exact inverse of tile_etc: tiled payload -> raster-order blocks.
static std::vector<uint8_t> detile_etc(const std::vector<uint8_t>& tiled,
                                       int w, int h, int block_bytes) {
  int bw = w / 4, bh = h / 4;
  std::vector<uint8_t> out(tiled.size());
  for (int by = 0; by < bh; by++)
    for (int bx = 0; bx < bw; bx++) {
      int tx = bx / 2, ty = by / 2;
      int in_tile = (bx & 1) + 2 * (by & 1);
      size_t tile_idx = (size_t)(ty * (bw / 2) + tx);
      size_t src = (tile_idx * 4 + in_tile) * block_bytes;
      size_t dst = ((size_t)by * bw + bx) * block_bytes;
      memcpy(&out[dst], &tiled[src], block_bytes);
    }
  return out;
}

// Software-decode one tiled level back to RGBA pixels, using the
// converter's own block decoder. ETC1A4 alpha follows the fixed
// hardware convention (etc1a4-alpha-audit.md): pixel (x,y) in a
// block takes nibble n = x*4 + y of the little-endian alpha u64,
// alpha = nibble * 17.
static std::vector<uint8_t> decode_level_rgba(const std::vector<uint8_t>& tiled,
                                              int w, int h, TexFmt fmt) {
  int block_bytes = (fmt == FMT_ETC1) ? 8 : 16;
  std::vector<uint8_t> blocks = detile_etc(tiled, w, h, block_bytes);
  std::vector<uint8_t> out((size_t)w * h * 4);
  int bw = w / 4;
  for (int by = 0; by < h / 4; by++)
    for (int bx = 0; bx < bw; bx++) {
      const uint8_t* blk = &blocks[((size_t)by * bw + bx) * block_bytes];
      const uint8_t* cblk = (fmt == FMT_ETC1A4) ? blk + 8 : blk;
      uint8_t px[16][3];
      decode_etc1_block(cblk, px);
      uint64_t a64 = 0;
      if (fmt == FMT_ETC1A4) memcpy(&a64, blk, 8);
      for (int y = 0; y < 4; y++)
        for (int x = 0; x < 4; x++) {
          uint8_t* dst = &out[((size_t)(by * 4 + y) * w + (bx * 4 + x)) * 4];
          memcpy(dst, px[y * 4 + x], 3);
          if (fmt == FMT_ETC1A4) {
            int n = x * 4 + y;
            dst[3] = (uint8_t)(((a64 >> (4 * n)) & 0xF) * 17);
          } else {
            dst[3] = 255;
          }
        }
    }
  return out;
}

static void hsv2rgb(float h, float s, float v, uint8_t& r, uint8_t& g, uint8_t& b) {
  float c = v * s;
  float x = c * (1.0f - fabsf(fmodf(h / 60.0f, 2.0f) - 1.0f));
  float m = v - c;
  float fr = 0, fg = 0, fb = 0;
  if (h < 60) { fr = c; fg = x; }
  else if (h < 120) { fr = x; fg = c; }
  else if (h < 180) { fg = c; fb = x; }
  else if (h < 240) { fg = x; fb = c; }
  else if (h < 300) { fr = x; fb = c; }
  else { fr = c; fb = x; }
  r = (uint8_t)((fr + m) * 255.0f + 0.5f);
  g = (uint8_t)((fg + m) * 255.0f + 0.5f);
  b = (uint8_t)((fb + m) * 255.0f + 0.5f);
}

struct ProbeImage {
  const char* name;
  std::vector<uint8_t> rgba; // 64x32x4
};

static std::vector<uint8_t> make_image(int kind) {
  const int W = 64, H = 32;
  std::vector<uint8_t> img((size_t)W * H * 4);
  static const uint8_t bars[8][3] = {
      {255, 0, 0}, {0, 255, 0}, {0, 0, 255}, {0, 255, 255},
      {255, 0, 255}, {255, 255, 0}, {255, 255, 255}, {0, 0, 0}};
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++) {
      uint8_t* p = &img[((size_t)y * W + x) * 4];
      p[3] = 255;
      switch (kind) {
        case 0: p[0] = 255; p[1] = 0; p[2] = 0; break;       // red
        case 1: p[0] = 0; p[1] = 255; p[2] = 0; break;       // green
        case 2: p[0] = 0; p[1] = 0; p[2] = 255; break;       // blue
        case 3: p[0] = 255; p[1] = 0; p[2] = 255; break;     // magenta
        case 4: hsv2rgb(360.0f * x / (W - 1), 1.0f, 1.0f, p[0], p[1], p[2]); break;
        case 5: { uint8_t g = (uint8_t)(255 * x / (W - 1)); p[0] = p[1] = p[2] = g; } break;
        case 6: { uint8_t g = (((x / 8) + (y / 8)) & 1) ? 255 : 0; p[0] = p[1] = p[2] = g; } break;
        case 7: {
          const uint8_t* c = bars[x / 8];
          p[0] = c[0]; p[1] = c[1]; p[2] = c[2];
          p[3] = (uint8_t)(255 - 255 * x / (W - 1)); // alpha ramp
        } break;
      }
    }
  return img;
}


// Build 31: 2x2 box downsample of an RGBA image (alpha too).
static std::vector<uint8_t> downsample2x(const std::vector<uint8_t>& img,
                                         int w, int h) {
  int nw = w / 2, nh = h / 2;
  std::vector<uint8_t> out((size_t)nw * nh * 4);
  for (int y = 0; y < nh; y++)
    for (int x = 0; x < nw; x++) {
      for (int c = 0; c < 4; c++) {
        int s = 0;
        s += img[((size_t)(2 * y) * w + 2 * x) * 4 + c];
        s += img[((size_t)(2 * y) * w + 2 * x + 1) * 4 + c];
        s += img[((size_t)(2 * y + 1) * w + 2 * x) * 4 + c];
        s += img[((size_t)(2 * y + 1) * w + 2 * x + 1) * 4 + c];
        out[((size_t)y * nw + x) * 4 + c] = (uint8_t)(s / 4);
      }
    }
  return out;
}

// Composite one decoded RGBA texel over the magenta backdrop,
// exactly as the reference sheet does.
static void comp_over_magenta(const uint8_t* s, uint8_t* rgb) {
  int a = s[3];
  rgb[0] = (uint8_t)((s[0] * a + 255 * (255 - a)) / 255);
  rgb[1] = (uint8_t)((s[1] * a + 0 * (255 - a)) / 255);
  rgb[2] = (uint8_t)((s[2] * a + 255 * (255 - a)) / 255);
}

#pragma pack(push, 1)
struct ProbeBundleHeader {
  char magic[4];
  uint32_t version;
  uint32_t tex_count;
  uint32_t index_tex_count;
  uint32_t total_bytes;
  uint32_t reserved;
};
struct ProbeTexRecord {
  uint32_t src_w, src_h;
  uint32_t pad_w, pad_h;
  uint32_t format;
  uint32_t flags;
  uint32_t mip_levels;
  uint32_t data_offset;
  uint32_t data_bytes;
  float rmse;
  uint32_t combo_id;
  char name[32];
};
#pragma pack(pop)
static_assert(sizeof(ProbeBundleHeader) == 24, "J3DT header is 24 B");
static_assert(sizeof(ProbeTexRecord) == 76, "J3DT record is 76 B");

int main(int argc, char** argv) {
  if (argc < 5) {
    fprintf(stderr, "usage: texprobe_gen_b31 <out.j3dt> <out-sheet.ppm> <out-map.txt> <out-levels.txt> [out-rgba8.j3dt]\n");
    return 2;
  }
  static const char* kNames[8] = {"red",   "green", "blue", "magenta",
                                  "hueramp", "greyramp", "checker", "barsalpha"};
  const int W = 64, H = 32;

  struct Built {
    ProbeTexRecord rec;
    std::vector<uint8_t> payload; // tiled, all mip levels concatenated
    std::vector<uint8_t> decoded; // RGBA, software decode of level 0
    std::vector<uint8_t> decoded_l[3]; // per-level decodes (B31)
  };
  std::vector<Built> built;
  for (int k = 0; k < 8; k++) {
    std::vector<uint8_t> rgba = make_image(k);
    Image img;
    img.w = W; img.h = H; img.pw = W; img.ph = H; img.rgba = rgba;
    for (int f = 0; f < 2; f++) {
      TexFmt fmt = f == 0 ? FMT_ETC1 : FMT_ETC1A4;
      Built b;
      memset(&b.rec, 0, sizeof(b.rec));
      b.rec.src_w = W; b.rec.src_h = H;
      b.rec.pad_w = W; b.rec.pad_h = H;
      b.rec.format = (uint32_t)fmt;
      b.rec.flags = (fmt == FMT_ETC1A4) ? 2u : 0u; // bit1: has_alpha
      // Build 31: 3-level chain (64x32, 32x16, 16x8) -- the
      // deepest citro3d will allocate for a 64x32 texture
      // (C3D_TexCalcMaxLevel(64,32) == 2).
      std::vector<uint8_t> lvl_img = rgba;
      int lw = W, lh = H;
      for (int L = 0; L < 3; L++) {
        EncodedLevel enc = encode_level(lvl_img, lw, lh, fmt);
        b.payload.insert(b.payload.end(), enc.bytes.begin(),
                         enc.bytes.end());
        b.decoded_l[L] = decode_level_rgba(enc.bytes, lw, lh, fmt);
        if (L == 0)
          b.decoded = b.decoded_l[0];
        lvl_img = downsample2x(lvl_img, lw, lh);
        lw /= 2; lh /= 2;
      }
      b.rec.mip_levels = 3;
      b.rec.data_bytes = (uint32_t)b.payload.size();
      b.rec.rmse = (float)etc_rmse(img, fmt == FMT_ETC1A4);
      b.rec.combo_id = 0;
      snprintf(b.rec.name, sizeof(b.rec.name), "probe:%s:%s", kNames[k],
               fmt == FMT_ETC1 ? "etc1" : "etc1a4");
      built.push_back(std::move(b));
    }
  }

  // Offsets: header + records, then payloads; all sizes are
  // 8-aligned by construction (asserted, like the converter).
  uint32_t off = 24 + (uint32_t)built.size() * 76;
  for (auto& b : built) {
    if (off & 7) { fprintf(stderr, "offset %u not 8-aligned\n", off); return 1; }
    b.rec.data_offset = off;
    off += b.rec.data_bytes;
  }

  FILE* f = fopen(argv[1], "wb");
  if (!f) { perror("fopen j3dt"); return 1; }
  ProbeBundleHeader hdr;
  memcpy(hdr.magic, "J3DT", 4);
  hdr.version = 1;
  hdr.tex_count = (uint32_t)built.size();
  hdr.index_tex_count = 0;
  hdr.total_bytes = off;
  hdr.reserved = 0;
  fwrite(&hdr, sizeof(hdr), 1, f);
  for (auto& b : built) fwrite(&b.rec, sizeof(b.rec), 1, f);
  for (auto& b : built) fwrite(b.payload.data(), 1, b.payload.size(), f);
  fclose(f);

  // Reference sheet: decoded textures composited over magenta
  // (255,0,255) -- the harness backdrop -- in record order,
  // 4 columns, 4 px gaps on dark grey.
  const int cols = 4, gap = 4;
  int rows = (int)((built.size() + cols - 1) / cols);
  int sw = cols * W + (cols + 1) * gap;
  int sh = rows * H + (rows + 1) * gap;
  std::vector<uint8_t> sheet((size_t)sw * sh * 3);
  for (size_t i = 0; i < sheet.size(); i += 3) {
    sheet[i] = 32; sheet[i + 1] = 32; sheet[i + 2] = 32;
  }
  for (size_t i = 0; i < built.size(); i++) {
    int cx = (int)(i % cols) * (W + gap) + gap;
    int cy = (int)(i / cols) * (H + gap) + gap;
    for (int y = 0; y < H; y++)
      for (int x = 0; x < W; x++) {
        const uint8_t* s = &built[i].decoded[((size_t)y * W + x) * 4];
        uint8_t* d = &sheet[((size_t)(cy + y) * sw + (cx + x)) * 3];
        int a = s[3];
        d[0] = (uint8_t)((s[0] * a + 255 * (255 - a)) / 255);
        d[1] = (uint8_t)((s[1] * a + 0 * (255 - a)) / 255);
        d[2] = (uint8_t)((s[2] * a + 255 * (255 - a)) / 255);
      }
  }
  FILE* pf = fopen(argv[2], "wb");
  if (!pf) { perror("fopen ppm"); return 1; }
  fprintf(pf, "P6\n%d %d\n255\n", sw, sh);
  fwrite(sheet.data(), 1, sheet.size(), pf);
  fclose(pf);

  FILE* mf = fopen(argv[3], "w");
  if (!mf) { perror("fopen map"); return 1; }
  fprintf(mf, "TEXPROBE reference sheet map (record order = harness grid order,\n");
  fprintf(mf, "4 columns, left-to-right, top-to-bottom; sheet %dx%d):\n\n", sw, sh);
  for (size_t i = 0; i < built.size(); i++)
    fprintf(mf, "[%2zu] col %zu row %zu  %-24s fmt=%s rmse=%.2f payload=%u B\n",
            i, i % cols, i / cols, built[i].rec.name,
            fmt_name((TexFmt)built[i].rec.format),
            (double)built[i].rec.rmse, built[i].rec.data_bytes);
  fclose(mf);

  // Build 31: per-level sample-point dump. Points per level
  // (level dims Wl x Hl): c=(Wl/2,Hl/2), p1=(Wl/4,Hl/4),
  // p2=(3Wl/4,Hl/4), p3=(Wl/4,3Hl/4), p4=(3Wl/4,3Hl/4) --
  // level 0's are B30's five points; level 1's are grid B's
  // cell points; level 2's are grid C's. Values are the
  // level's software decode composited over magenta.
  // Build 42 (class 42 A/B): the twin bundle — every panel as the
  // HOST-DECODED image (the software decode of the ETC1/ETC1A4
  // payload) uploaded as GPU_RGBA8, level 0 only. The harness draws
  // the ETC1 set and this set side by side; the photo splits PICA
  // base-level ETC1 decode from TEV/combine with no framebuffer
  // read: ETC1 garbles + RGBA8 clean = decode fault; both garble =
  // TEV; both clean = sampler fine.
  if (argc > 5) {
    std::vector<Built> twin;
    for (auto& b : built) {
      Built r;
      r.rec = b.rec;
      r.rec.format = (uint32_t)FMT_RGBA8;
      r.rec.mip_levels = 1;
      r.rec.data_bytes = (uint32_t)b.decoded.size();
      std::string nm = b.rec.name;
      auto pos = nm.rfind(':');
      if (pos != std::string::npos) nm = nm.substr(0, pos + 1) + "rgba8";
      memset(r.rec.name, 0, sizeof(r.rec.name));
      snprintf(r.rec.name, sizeof(r.rec.name), "%s", nm.c_str());
      r.payload = b.decoded;
      r.decoded = b.decoded;
      twin.push_back(std::move(r));
    }
    uint32_t off2 = 24 + (uint32_t)twin.size() * 76;
    for (auto& b : twin) {
      if (off2 & 7) { fprintf(stderr, "twin offset %u not 8-aligned\n", off2); return 1; }
      b.rec.data_offset = off2;
      off2 += b.rec.data_bytes;
    }
    FILE* f2 = fopen(argv[5], "wb");
    if (!f2) { perror("fopen rgba8 j3dt"); return 1; }
    ProbeBundleHeader hdr2;
    memcpy(hdr2.magic, "J3DT", 4);
    hdr2.version = 1;
    hdr2.tex_count = (uint32_t)twin.size();
    hdr2.index_tex_count = 0;
    hdr2.total_bytes = off2;
    hdr2.reserved = 0;
    fwrite(&hdr2, sizeof(hdr2), 1, f2);
    for (auto& b : twin) fwrite(&b.rec, sizeof(b.rec), 1, f2);
    for (auto& b : twin) fwrite(b.payload.data(), 1, b.payload.size(), f2);
    fclose(f2);
    printf("probe-rgba8.j3dt: %zu textures, %u B total\n", twin.size(), off2);
  }

  {
    FILE* lf = fopen(argv[4], "w");
    if (!lf) { perror("fopen levels"); return 1; }
    fprintf(lf, "TEXPROBE-B31 levels dump: per panel, per mip level,\n"
                "the software decode (over magenta) at the five\n"
                "sample points c,p1,p2,p3,p4 of that level.\n\n");
    for (size_t i = 0; i < built.size(); i++) {
      int lw = W, lh = H;
      for (int L = 0; L < 3; L++) {
        const int pts[5][2] = {
            {lw / 2, lh / 2}, {lw / 4, lh / 4}, {3 * lw / 4, lh / 4},
            {lw / 4, 3 * lh / 4}, {3 * lw / 4, 3 * lh / 4}};
        fprintf(lf, "i=%zu name=%s level=%d", i, built[i].rec.name, L);
        for (int p = 0; p < 5; p++) {
          const uint8_t* s =
              &built[i].decoded_l[L][((size_t)pts[p][1] * lw + pts[p][0]) * 4];
          uint8_t rgb[3];
          comp_over_magenta(s, rgb);
          fprintf(lf, " %c=%02X%02X%02X", "c1234"[p], rgb[0], rgb[1], rgb[2]);
        }
        fprintf(lf, "\n");
        lw /= 2; lh /= 2;
      }
    }
    fclose(lf);
  }

  printf("probe.j3dt: %zu textures, %u B total\n", built.size(), off);
  for (auto& b : built)
    printf("  %-24s fmt=%-6s rmse=%6.2f payload=%u B\n", b.rec.name,
           fmt_name((TexFmt)b.rec.format), (double)b.rec.rmse,
           b.rec.data_bytes);
  return 0;
}
