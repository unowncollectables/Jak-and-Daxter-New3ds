// fr3_to_j3d_vis.cpp — VIS lane variant of fr3_to_j3d_v4.cpp
// (phase1/vis/, Dec 4, 2026). v4 copied verbatim; the ONLY addition
// is the --vis flag: emit_tree additionally partitions each tfrag/tie
// draw's emitted triangles by their FR3 visgroup and, at write-out,
// appends a "J3DV" trailer (sphere table + per-chunk group segments)
// after the v3 chunks. Without --vis the output is byte-identical to
// v4 (regression-gated). With --vis the v3 prefix is byte-identical
// and the trailer is pure addition — indices are already
// group-contiguous in the emitted stream (verified per draw at
// convert time; see the VIS block in emit_tree).
// fr3_to_j3d_v4.cpp — Phase 1 converter (Jak 1 New 3DS port, Lane B).
// v4 = v3 (fr3_to_j3d_v3.cpp, copied verbatim) + the SHRUB stage
// (emit_shrub_tree, called after the tie loop in main). Everything else
// — texture stage, tfrag/tie emission, J3DL v3 output format — is
// byte-for-byte the v3 code, so the tfrag+tie prefix of a v4 bundle
// reproduces the Build 5 bundle exactly (host-verified). Shrub notes:
//   * ShrubDraw is NOT a StripDraw: no vis_groups, no runs. Each draw
//     is an explicit range [first_index_index, +num_indices) into the
//     tree-wide strip index buffer (ShrubTree::indices) with
//     UINT32_MAX primitive restarts, expanded with the same strip
//     rule as emit_tree. village1: expansion reconciles EXACTLY with
//     ShrubDraw::num_triangles per draw and with the census total
//     (21 draws, 101,419 tris, 0 degenerates skipped).
//   * Deinstancing is upstream ShrubTree::unpack(): village1 bakes
//     3,489 matrices / 5,064 instance groups / 1,057 prototype verts
//     into 145,939 world verts (the census's "verts=1057" is the
//     PACKED prototype count only).
//   * UVs are PS2 fixed point (upstream shrub.vert divides by 4096):
//     out uv = (s/4096, t/4096), NOT the 0..1 PreloadedVertex scale.
//   * Colour bake: (rgba_base/255) * (time-of-day palette-4 /255) —
//     shrub's shader multiplies a per-vertex base colour by the tod
//     colour; this is the direct analogue of emit_tree's tod-only
//     bake with shrub's extra base factor multiplied in.
//   * DrawMode -> flags uses the identical decode as emit_tree
//     (bit0 blend, bit1 depth-write-off, bit2 alpha-test GEQUAL,
//     bits 8-15 aref). All 21 village1 shrub draws decode to
//     blend=on, depth-write=on, alpha-test GEQUAL aref=38.
// fr3_to_j3d_v3.cpp — Phase 1 converter (Jak 1 New 3DS port, Lane B).
// Extends the Build 2 tfrag converter (fr3_to_j3d.cpp) per spec
// task4-5 §4.5:
//   * TIE layer (rule B2): TieTree::unpack() deinstances the 3,774
//     instance matrices into world-baked per-prototype vertices at
//     convert time — upstream's own load-time model, not a new
//     transform. Wind (instanced) draws are NOT deinstanced (rule B5)
//     and are counted + reported, not emitted, in this build.
//   * TEXTURES (rules T1/T3): every FR3 Texture (already CLUT-resolved
//     RGBA8888 by the extractor — no CLUT exists on device) is converted
//     at convert time: opaque -> ETC1, alpha-bearing -> ETC1A4, with a
//     per-texture block-error metric escaping to RGB565 (opaque) or
//     RGBA5551 (binary-alpha) when ETC1 visibly destroys the image.
//     Full mip chains generated here (device never pays), dimensions
//     asserted power-of-two <= 1024, texel data Morton-tiled in the
//     PICA layout so the device uploads verbatim.
//   * Same chunking rule as v2 (<=60k verts/chunk, 16-bit indices,
//     draws never span chunks), one combined chunk stream for both
//     layers so the renderer is layer-agnostic.
// Output format "J3DL" v3:
//   char magic[4]='J3DL', u32 version=3,
//   u32 num_textures, then per texture:
//     u16 w, u16 h, u8 format (0=ETC1,1=ETC1A4,2=RGB565,3=RGBA5551),
//     u8 max_level, u32 total_bytes, total_bytes of tiled mip data
//     (levels concatenated, level L size = level0_bytes >> (2L),
//     matching citro3d C3D_TexCalcLevelSize).
//   u32 num_chunks, then per chunk (as v2):
//     u32 vcount, u32 icount, u32 dcount,
//     vcount x {f32 pos[3], f32 uv[2], f32 rgb[3]},
//     icount x u16,
//     dcount x {u32 index_start, u32 index_count, s32 tex_id, u32 flags}
//   flags: bit0 alpha-blend on, bit1 depth-write off, bit2 alpha-test GEQUAL.
// Original code written for this project; links upstream libcommon.

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

#include "common/custom_data/Tfrag3Data.h"
#include "common/util/FileUtil.h"
#include "common/util/Serializer.h"
#include "common/util/compress.h"

// ---------------------------------------------------------------- ETC1 codec
// Canonical ETC1 block layout (Khronos): 64-bit big-endian block.
// Differential mode: bytes 0-2 = [R(5)|dR(3)], [G(5)|dG(3)], [B(5)|dB(3)];
// individual mode: [R1(4)|R2(4)], [G1(4)|G2(4)], [B1(4)|B2(4)].
// Byte 3 = [cw1(3)|cw2(3)|diff(1)|flip(1)]. Pixel indices: MSB plane in
// bytes 4-5, LSB plane in bytes 6-7; texel index k = x*4 + y (column-major,
// consistent with flip semantics: flip=0 splits the block into left/right
// 2-column subblocks covering texels 0-7 / 8-15).
static const int kEtc1Mod[8][2] = {{-8, -2}, {-17, -5}, {-29, -9}, {-42, -13},
                                   {-60, -18}, {-80, -24}, {-106, -33}, {-183, -55}};

static int clampi(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }

// pixel value for modifier selection: offsets are {+large? } mapping:
// index 0 -> base + mod[cw][1](small, negated?) Standard: the four values are
// base + m, base + s, base - s, base - m where (m,s) from table with signs:
// table entries above are (a,b) negative pair; values = base+a? We use the
// common formulation: vals = {base + t[0], base + t[1], base - t[1], base - t[0]}
// with t = {-8,-2} -> {-8,-2,+2,+8} for cw 0. Index bit pattern: idx 0..3.
static void etc1_pixel_values(int base, int cw, int out[4]) {
  int a = kEtc1Mod[cw][0], b = kEtc1Mod[cw][1];
  out[0] = base + a;
  out[1] = base + b;
  out[2] = base - b;
  out[3] = base - a;
}

struct Rgb {
  int r, g, b;
};

// Decode one ETC1 block to 16 RGB pixels (texel order k = x*4+y).
static void etc1_decode(const u8* blk, Rgb px[16]) {
  bool diff = (blk[3] >> 1) & 1;
  bool flip = blk[3] & 1;
  int cw1 = (blk[3] >> 5) & 7, cw2 = (blk[3] >> 2) & 7;
  int base[2][3];
  if (diff) {
    int r = blk[0] >> 3, g = blk[1] >> 3, b = blk[2] >> 3;
    int dr = blk[0] & 7, dg = blk[1] & 7, db = blk[2] & 7;
    if (dr >= 4) dr -= 8;
    if (dg >= 4) dg -= 8;
    if (db >= 4) db -= 8;
    base[0][0] = (r << 3) | (r >> 2);
    base[0][1] = (g << 3) | (g >> 2);
    base[0][2] = (b << 3) | (b >> 2);
    int r2 = r + dr, g2 = g + dg, b2 = b + db;
    base[1][0] = (r2 << 3) | (r2 >> 2);
    base[1][1] = (g2 << 3) | (g2 >> 2);
    base[1][2] = (b2 << 3) | (b2 >> 2);
  } else {
    int r1 = blk[0] >> 4, r2 = blk[0] & 15;
    int g1 = blk[1] >> 4, g2 = blk[1] & 15;
    int b1 = blk[2] >> 4, b2 = blk[2] & 15;
    base[0][0] = (r1 << 4) | r1;
    base[0][1] = (g1 << 4) | g1;
    base[0][2] = (b1 << 4) | b1;
    base[1][0] = (r2 << 4) | r2;
    base[1][1] = (g2 << 4) | g2;
    base[1][2] = (b2 << 4) | b2;
  }
  for (int k = 0; k < 16; k++) {
    int x = k / 4, y = k % 4;
    int sub = flip ? (y >= 2 ? 1 : 0) : (x >= 2 ? 1 : 0);
    int cw = sub ? cw2 : cw1;
    int msb = (blk[4 + (k / 8)] >> (7 - (k % 8))) & 1;
    int lsb = (blk[6 + (k / 8)] >> (7 - (k % 8))) & 1;
    int idx = (msb << 1) | lsb;
    int vals[4];
    Rgb o;
    int* bc = base[sub];
    etc1_pixel_values(bc[0], cw, vals);
    o.r = clampi(vals[idx], 0, 255);
    etc1_pixel_values(bc[1], cw, vals);
    o.g = clampi(vals[idx], 0, 255);
    etc1_pixel_values(bc[2], cw, vals);
    o.b = clampi(vals[idx], 0, 255);
    px[k] = o;
  }
}

// Encode one 4x4 block (pixels in k = x*4+y order). Tries differential and
// individual modes x both flips, keeps the lowest-SSE result. Returns SSE.
static double etc1_encode(const Rgb in[16], u8 out_blk[8]) {
  double best_sse = 1e30;
  u8 best_blk[8] = {0};
  for (int flip = 0; flip <= 1; flip++) {
    // subblock averages
    double avg[2][3] = {};
    for (int k = 0; k < 16; k++) {
      int x = k / 4, y = k % 4;
      int sub = flip ? (y >= 2 ? 1 : 0) : (x >= 2 ? 1 : 0);
      avg[sub][0] += in[k].r;
      avg[sub][1] += in[k].g;
      avg[sub][2] += in[k].b;
    }
    for (int s = 0; s < 2; s++)
      for (int c = 0; c < 3; c++) avg[s][c] /= 8.0;
    for (int diff = 0; diff <= 1; diff++) {
      int b5[2][3], ok = 1;
      if (diff) {
        for (int c = 0; c < 3; c++) b5[0][c] = clampi((int)std::lround(avg[0][c]), 0, 255) >> 3;
        for (int c = 0; c < 3; c++) {
          int d = (int)std::lround(avg[1][c] / 8.0) - b5[0][c];
          if (d < -4 || d > 3) { ok = 0; break; }
          b5[1][c] = d;
        }
        if (!ok) continue;
      } else {
        for (int s = 0; s < 2; s++)
          for (int c = 0; c < 3; c++) b5[s][c] = clampi((int)std::lround(avg[s][c]), 0, 255) >> 4;
      }
      // expand bases to 8-bit for fitting
      int base8[2][3];
      if (diff) {
        for (int c = 0; c < 3; c++) {
          base8[0][c] = (b5[0][c] << 3) | (b5[0][c] >> 2);
          int v2 = b5[0][c] + b5[1][c];
          base8[1][c] = (v2 << 3) | (v2 >> 2);
        }
      } else {
        for (int s = 0; s < 2; s++)
          for (int c = 0; c < 3; c++) base8[s][c] = (b5[s][c] << 4) | b5[s][c];
      }
      // per-subblock best modifier table + pixel indices
      int cw_best[2] = {0, 0};
      int pix_idx[16] = {0};
      double sse = 0;
      for (int s = 0; s < 2; s++) {
        double bs = 1e30;
        int bcw = 0;
        int bidx[16] = {0};
        for (int cw = 0; cw < 8; cw++) {
          double ts = 0;
          int tidx[16] = {0};
          for (int k = 0; k < 16; k++) {
            int x = k / 4, y = k % 4;
            int sub = flip ? (y >= 2 ? 1 : 0) : (x >= 2 ? 1 : 0);
            if (sub != s) continue;
            double pbest = 1e30;
            int pbi = 0;
            for (int idx = 0; idx < 4; idx++) {
              double e = 0;
              const int src[3] = {in[k].r, in[k].g, in[k].b};
              for (int c = 0; c < 3; c++) {
                int vals[4];
                etc1_pixel_values(base8[s][c], cw, vals);
                double d = src[c] - clampi(vals[idx], 0, 255);
                e += d * d;
              }
              if (e < pbest) { pbest = e; pbi = idx; }
            }
            ts += pbest;
            tidx[k] = pbi;
          }
          if (ts < bs) { bs = ts; bcw = cw; memcpy(bidx, tidx, sizeof(tidx)); }
        }
        cw_best[s] = bcw;
        sse += bs;
        for (int k = 0; k < 16; k++) {
          int x = k / 4, y = k % 4;
          int sub = flip ? (y >= 2 ? 1 : 0) : (x >= 2 ? 1 : 0);
          if (sub == s) pix_idx[k] = bidx[k];
        }
      }
      if (sse >= best_sse) continue;
      // pack block
      u8 blk[8] = {0};
      if (diff) {
        for (int c = 0; c < 3; c++) {
          int d = b5[1][c] < 0 ? b5[1][c] + 8 : b5[1][c];
          blk[c] = (u8)((b5[0][c] << 3) | d);
        }
      } else {
        for (int c = 0; c < 3; c++) blk[c] = (u8)((b5[0][c] << 4) | b5[1][c]);
      }
      blk[3] = (u8)((cw_best[0] << 5) | (cw_best[1] << 2) | (diff << 1) | flip);
      for (int k = 0; k < 16; k++) {
        int msb = (pix_idx[k] >> 1) & 1, lsb = pix_idx[k] & 1;
        if (msb) blk[4 + k / 8] |= (u8)(1 << (7 - (k % 8)));
        if (lsb) blk[6 + k / 8] |= (u8)(1 << (7 - (k % 8)));
      }
      // verify with the real decoder (guards packing mistakes)
      Rgb dec[16];
      etc1_decode(blk, dec);
      double vsse = 0;
      for (int k = 0; k < 16; k++) {
        double dr = in[k].r - dec[k].r, dg = in[k].g - dec[k].g, db = in[k].b - dec[k].b;
        vsse += dr * dr + dg * dg + db * db;
      }
      if (vsse < best_sse) {
        best_sse = vsse;
        memcpy(best_blk, blk, 8);
      }
    }
  }
  memcpy(out_blk, best_blk, 8);
  return best_sse;
}

// ------------------------------------------------------------- texture stage
enum TexFmt { FMT_ETC1 = 0, FMT_ETC1A4 = 1, FMT_RGB565 = 2, FMT_RGBA5551 = 3 };

struct ConvTex {
  u16 w = 0, h = 0;
  u8 fmt = 0, max_level = 0;
  std::vector<u8> data;  // tiled mip chain, citro3d level layout
  double mse = 0;        // colour MSE per channel of the chosen encoding
  int alpha_class = 0;   // 0 opaque, 1 binary, 2 gradated
};

// PICA 8x8-tile Morton offset (same math as the renderer's checker writer,
// hardware-proven in Builds 1-2).
static u32 tile_offset(u32 x, u32 y, u32 w) {
  u32 i = 0;
  for (u32 j = 0; j < 3; j++) {
    i |= ((x >> j) & 1) << (2 * j + 0);
    i |= ((y >> j) & 1) << (2 * j + 1);
  }
  return i + ((x >> 3) + (y >> 3) * (w >> 3)) * 64;
}

static int citro_max_level(u32 w, u32 h) {
  u32 m = w < h ? w : h;
  int l = 31 - __builtin_clz(m);
  int ml = l - 3;
  return ml < 0 ? 0 : ml;
}

// Convert one RGBA level (row-major, 4 B/texel) to tiled data in `fmt`.
static void convert_level(const u8* rgba, u32 w, u32 h, int fmt, u8* out,
                          double* sse_out) {
  double sse = 0;
  if (fmt == FMT_ETC1 || fmt == FMT_ETC1A4) {
    u32 bw = w / 4, bh = h / 4;
    u32 block_bytes = (fmt == FMT_ETC1) ? 8 : 16;
    // tiles are 8x8 texels = 2x2 blocks; tiles in raster order (matching
    // the RGBA tile_offset convention), blocks within a tile raster order.
    for (u32 ty = 0; ty < h / 8; ty++)
      for (u32 tx = 0; tx < w / 8; tx++)
        for (u32 by = 0; by < 2; by++)
          for (u32 bx = 0; bx < 2; bx++) {
            u32 tile_idx = tx + ty * (w / 8);
            u32 blk_idx = tile_idx * 4 + bx + by * 2;
            u8* dst = out + blk_idx * block_bytes;
            Rgb px[16];
            u8 arm[16];  // alpha, row-major within the 4x4 block
            for (int k = 0; k < 16; k++) {
              int lx = k / 4, ly = k % 4;
              int x = (int)(tx * 8 + bx * 4) + lx;
              int y = (int)(ty * 8 + by * 4) + ly;
              const u8* p = rgba + ((u32)y * w + (u32)x) * 4;
              px[k] = {p[0], p[1], p[2]};
              arm[ly * 4 + lx] = p[3];
            }
            u8 blk[8];
            sse += etc1_encode(px, blk);
            if (fmt == FMT_ETC1A4) {
              // 8 bytes of 4-bit alpha first, texels row-major within the
              // 4x4 block, low nibble = even texel.
              for (int i = 0; i < 8; i++)
                dst[i] = (u8)((arm[2 * i] >> 4) | ((arm[2 * i + 1] >> 4) << 4));
              memcpy(dst + 8, blk, 8);
            } else {
              memcpy(dst, blk, 8);
            }
          }
    (void)bw;
    (void)bh;
  } else if (fmt == FMT_RGB565 || fmt == FMT_RGBA5551) {
    for (u32 y = 0; y < h; y++)
      for (u32 x = 0; x < w; x++) {
        const u8* p = rgba + (y * w + x) * 4;
        u16 v;
        if (fmt == FMT_RGB565) {
          v = (u16)(((p[0] >> 3) << 11) | ((p[1] >> 2) << 5) | (p[2] >> 3));
          int dr = p[0] - ((v >> 11) << 3), dg = p[1] - (((v >> 5) & 63) << 2),
              db = p[2] - ((v & 31) << 3);
          sse += dr * dr + dg * dg + db * db;
        } else {
          v = (u16)(((p[0] >> 3) << 11) | ((p[1] >> 3) << 6) | ((p[2] >> 3) << 1) |
                    (p[3] >= 128 ? 1 : 0));
          int dr = p[0] - ((v >> 11) << 3), dg = p[1] - (((v >> 6) & 31) << 3),
              db = p[2] - (((v >> 1) & 31) << 3);
          sse += dr * dr + dg * dg + db * db;
        }
        u32 off = tile_offset(x, y, w);
        out[off * 2 + 0] = (u8)(v & 0xff);
        out[off * 2 + 1] = (u8)(v >> 8);
      }
  }
  if (sse_out) *sse_out = sse;
}

static u32 level_bytes(u32 w, u32 h, int fmt) {
  if (fmt == FMT_ETC1) return w * h / 2;
  if (fmt == FMT_ETC1A4) return w * h;
  return w * h * 2;
}

// ------------------------------------------------------------------ geometry
struct OutVert {
  float pos[3];
  float uv[2];
  float rgb[3];
};
struct OutDraw {
  u32 index_start;
  u32 index_count;
  s32 tex_id;
  u32 flags;
};
// VIS lane: one visgroup segment of one emitted draw — a contiguous
// run of the draw's indices (chunk index-buffer units) whose
// triangles all belong to one FR3 visgroup. Segments are stored per
// chunk in emission order and partition each tfrag/tie draw's index
// range exactly; shrub draws carry no segments (shrub has no
// visgroups). sphere indexes g_vis_spheres (compacted at write-out).
struct VisSeg {
  u32 draw;         // chunk-local draw index
  u32 index_start;  // into the chunk's index buffer
  u32 index_count;
  u32 sphere;
};
struct VisSphere {
  float c[3];
  float r;
};
static std::vector<VisSphere> g_vis_spheres;
static bool g_vis = false;
static u64 g_vis_fallback_draws = 0;  // draws degraded to one whole-draw group
static u64 g_vis_groups_emitted = 0;  // FR3 visgroups owning >= 1 emitted tri
// B31 LOD lane (--trees <path>): per-emitted-tree table, recorded in
// emission order. Category 0=tfrag, 1=tie, 2=shrub. Pure sidecar:
// recording never alters g_chunks or any output byte.
struct TreeRec {
  u8 category;
  u32 first_chunk;
  u32 chunk_count;
  u32 tris;
};
static std::vector<TreeRec> g_tree_recs;
static std::string g_trees_path;
struct Chunk {
  std::vector<OutVert> verts;
  std::vector<u16> indices;
  std::vector<OutDraw> draws;
  std::vector<VisSeg> vis;
  std::unordered_map<u32, u32> remap;
};
static constexpr u32 kChunkVertCap = 60000;
// --split-big-draws (Dec 4, 2026, lavatube lane): a single draw whose
// fresh verts exceed kChunkVertCap otherwise stays whole in one chunk
// (the shipped rule), which silently wraps its u16 indices when the
// chunk passes 65,536 verts — measured in the SHIPPED bundles:
// village1 chunk 8 (97,586 verts), village2 chunks 4/6/13, lavatube
// chunks 4/10/11/14 all have exactly 65,536 distinct index values with
// the rest unreachable/wrapped. With this flag, such a draw is split
// at tri granularity across chunks (extra OutDraw records, same
// tex/flags; tris unchanged, boundary verts duplicated per chunk).
// DEFAULT ON since Build 16 (Dec 4, 2026): the port owner approved
// the re-issue ("do what you must to make it right"), the shipped
// village1 + village2 bundles were re-issued with the split
// (phase1/reissue/), and this flag became the default so future
// levels cannot silently wrap. --no-split-big-draws restores the
// pre-Build-16 behaviour; regression gates for the flip (all run
// Dec 4, 2026, recorded in phase1/reissue/README.md): village1
// default == re-issued bundle, village1 --no-split == the original
// shipped bundle, same pair for village2, and lavatube default ==
// its shipped (split) bundle. Chunks/draws under the cap are
// untouched by the split path by construction (it only engages on
// an over-cap draw), so levels with no over-cap draw convert
// byte-identically under either setting.
static bool g_split_big_draws = true;
static std::vector<Chunk> g_chunks;
static Chunk* g_cur = nullptr;
static void new_chunk() {
  g_chunks.emplace_back();
  g_cur = &g_chunks.back();
}

// Emit one tree's draws (shared by tfrag and tie: both unpack to
// PreloadedVertex + StripDraw lists with restart-marked index streams).
static u64 emit_tree(const std::vector<tfrag3::StripDraw>& draws,
                     const std::vector<tfrag3::PreloadedVertex>& verts,
                     const std::vector<u32>& indices,
                     const tfrag3::PackedTimeOfDay& colors, const char* tag) {
  const int kPalette = 4;  // midday bake, as Build 2
  u64 tris = 0;
  new_chunk();  // remap is per-tree: never share vertices across trees
  for (auto& draw : draws) {
    std::vector<u32> tris_idx;
    u32 stream_len = 0;
    for (auto& vg : draw.vis_groups) stream_len += vg.num_inds;
    u32 start = draw.unpacked.idx_of_first_idx_in_full_buffer;
    std::vector<u32> strip;
    auto flush = [&]() {
      for (size_t k = 0; k + 2 < strip.size(); k++) {
        u32 a = strip[k], b = strip[k + 1], c = strip[k + 2];
        if (a == b || b == c || a == c) continue;
        if (k % 2 == 0) {
          tris_idx.push_back(a); tris_idx.push_back(b); tris_idx.push_back(c);
        } else {
          tris_idx.push_back(b); tris_idx.push_back(a); tris_idx.push_back(c);
        }
      }
      strip.clear();
    };
    for (u32 i = 0; i < stream_len && start + i < indices.size(); i++) {
      u32 idx = indices[start + i];
      if (idx == UINT32_MAX) flush();
      else strip.push_back(idx);
    }
    flush();
    // VIS lane: partition tris_idx by visgroup. Per-group expansion
    // (fresh strip per group — the fr3_vissim bench method) equals
    // the whole-stream expansion above iff strips restart at group
    // boundaries; verify the concatenated triangle sequence exactly.
    // On ANY mismatch the draw falls back to a single whole-draw
    // group: VIS degrades to draw granularity for that draw, never
    // to a wrong partition. Spheres are bench-exact: centre =
    // multiplicity-weighted mean of the verts the group's raw index
    // range references, radius = max distance to a referenced vert.
    struct DrawGroup {
      u32 tri_start, tri_count, sphere;
    };
    std::vector<DrawGroup> dgroups;
    if (g_vis && !tris_idx.empty()) {
      auto range_sphere = [&](u32 r0, u32 r1) -> u32 {
        double cx = 0, cy = 0, cz = 0;
        u64 cnt = 0;
        for (u32 i = r0; i < r1; i++) {
          u32 idx = indices[i];
          if (idx == UINT32_MAX || idx >= verts.size()) continue;
          cx += verts[idx].x;
          cy += verts[idx].y;
          cz += verts[idx].z;
          cnt++;
        }
        VisSphere sp{};
        if (cnt) {
          sp.c[0] = (float)(cx / (double)cnt / 4096.0);
          sp.c[1] = (float)(cy / (double)cnt / 4096.0);
          sp.c[2] = (float)(cz / (double)cnt / 4096.0);
          float r = 0;
          for (u32 i = r0; i < r1; i++) {
            u32 idx = indices[i];
            if (idx == UINT32_MAX || idx >= verts.size()) continue;
            float dx = verts[idx].x / 4096.f - sp.c[0];
            float dy = verts[idx].y / 4096.f - sp.c[1];
            float dz = verts[idx].z / 4096.f - sp.c[2];
            float d = std::sqrt(dx * dx + dy * dy + dz * dz);
            if (d > r) r = d;
          }
          sp.r = r;
        }
        g_vis_spheres.push_back(sp);
        return (u32)g_vis_spheres.size() - 1;
      };
      std::vector<u32> cat;
      cat.reserve(tris_idx.size());
      u64 groups_before = g_vis_groups_emitted;
      u32 off = 0, tri_cursor = 0;
      for (auto& vg : draw.vis_groups) {
        u32 g0 = start + off;
        u32 g1 = std::min<u32>((u32)indices.size(), g0 + vg.num_inds);
        std::vector<u32> gtris;
        std::vector<u32> gstrip;
        auto gflush = [&]() {
          for (size_t k = 0; k + 2 < gstrip.size(); k++) {
            u32 a = gstrip[k], b = gstrip[k + 1], c = gstrip[k + 2];
            if (a == b || b == c || a == c) continue;
            if (k % 2 == 0) {
              gtris.push_back(a);
              gtris.push_back(b);
              gtris.push_back(c);
            } else {
              gtris.push_back(b);
              gtris.push_back(a);
              gtris.push_back(c);
            }
          }
          gstrip.clear();
        };
        for (u32 i = g0; i < g1; i++) {
          u32 idx = indices[i];
          if (idx == UINT32_MAX) gflush();
          else gstrip.push_back(idx);
        }
        gflush();
        if (!gtris.empty()) {
          DrawGroup dg{tri_cursor, (u32)(gtris.size() / 3), range_sphere(g0, g1)};
          dgroups.push_back(dg);
          tri_cursor += dg.tri_count;
          g_vis_groups_emitted++;
        }
        cat.insert(cat.end(), gtris.begin(), gtris.end());
        off += vg.num_inds;
      }
      if (cat != tris_idx) {
        fprintf(stderr,
                "VIS [%s] draw tex=%d: per-group expansion != whole-stream "
                "(%zu vs %zu tris) — whole-draw fallback group\n",
                tag, (int)draw.tree_tex_id, cat.size() / 3, tris_idx.size() / 3);
        dgroups.clear();
        DrawGroup dg{0, (u32)(tris_idx.size() / 3),
                     range_sphere(start, std::min<u32>((u32)indices.size(),
                                                        start + stream_len))};
        dgroups.push_back(dg);
        g_vis_groups_emitted = groups_before + 1;
        g_vis_fallback_draws++;
      }
    }
    if (tris_idx.empty()) continue;
    u32 fresh = 0;
    {
      std::unordered_map<u32, char> seen;
      for (u32 gi : tris_idx)
        if (!g_cur->remap.count(gi) && !seen.count(gi)) { fresh++; seen[gi] = 1; }
    }
    if (!g_cur->draws.empty() && g_cur->verts.size() + fresh > kChunkVertCap) new_chunk();
    u32 draw_flags = 0;
    if (draw.mode.get_alpha_blend() != DrawMode::AlphaBlend::DISABLED) draw_flags |= 1;
    if (!draw.mode.get_depth_write_enable()) draw_flags |= 2;
    if (draw.mode.get_alpha_test() == DrawMode::AlphaTest::GEQUAL) {
      draw_flags |= 4;
      draw_flags |= ((u32)draw.mode.get_aref()) << 8;  // alpha ref in bits 8-15
    }
    // VIS lane: append one closed OutDraw's visgroup segments to its
    // chunk. The OutDraw covers draw triangles [tri_lo, tri_hi) and
    // its indices begin at chunk offset index_start. No-op unless
    // --vis (dgroups is empty then).
    auto record_segments = [&](Chunk* ch, u32 draw_local, u32 index_start,
                               u32 tri_lo, u32 tri_hi) {
      for (auto& dg : dgroups) {
        u32 s = std::max(tri_lo, dg.tri_start);
        u32 e = std::min(tri_hi, dg.tri_start + dg.tri_count);
        if (e <= s) continue;
        VisSeg vs;
        vs.draw = draw_local;
        vs.index_start = index_start + (s - tri_lo) * 3;
        vs.index_count = (e - s) * 3;
        vs.sphere = dg.sphere;
        ch->vis.push_back(vs);
      }
    };
    auto emit_one = [&](u32 gi) {
      auto it = g_cur->remap.find(gi);
      u32 local;
      if (it == g_cur->remap.end()) {
        const auto& v = verts[gi];
        OutVert o{};
        o.pos[0] = v.x / 4096.f;
        o.pos[1] = v.y / 4096.f;
        o.pos[2] = v.z / 4096.f;
        o.uv[0] = v.s;
        o.uv[1] = v.t;
        for (int ch = 0; ch < 3; ch++)
          o.rgb[ch] = colors.read(v.color_index, kPalette, ch) / 255.f;
        local = (u32)g_cur->verts.size();
        g_cur->verts.push_back(o);
        g_cur->remap[gi] = local;
      } else {
        local = it->second;
      }
      g_cur->indices.push_back((u16)local);
    };
    if (!g_split_big_draws) {
      OutDraw od{};
      od.index_start = (u32)g_cur->indices.size();
      od.tex_id = draw.tree_tex_id;
      od.flags = draw_flags;
      for (u32 gi : tris_idx) emit_one(gi);
      od.index_count = (u32)g_cur->indices.size() - od.index_start;
      u32 draw_local = (u32)g_cur->draws.size();
      g_cur->draws.push_back(od);
      record_segments(g_cur, draw_local, od.index_start, 0,
                      (u32)(tris_idx.size() / 3));
      tris += od.index_count / 3;
    } else {
      // Split path: close the current OutDraw and roll to a fresh
      // chunk whenever the next tri would push the chunk past the
      // vert cap (see g_split_big_draws note above).
      OutDraw od{};
      od.tex_id = draw.tree_tex_id;
      od.flags = draw_flags;
      od.index_start = (u32)g_cur->indices.size();
      u32 od_tri_lo = 0, emitted_tris = 0;
      auto close_od = [&]() {
        od.index_count = (u32)g_cur->indices.size() - od.index_start;
        if (od.index_count) {
          u32 draw_local = (u32)g_cur->draws.size();
          g_cur->draws.push_back(od);
          tris += od.index_count / 3;
          record_segments(g_cur, draw_local, od.index_start, od_tri_lo,
                          emitted_tris);
          od_tri_lo = emitted_tris;
        }
      };
      for (size_t t3 = 0; t3 + 2 < tris_idx.size(); t3 += 3) {
        u32 fresh_tri = 0;
        {
          std::unordered_map<u32, char> seen;
          for (int k = 0; k < 3; k++) {
            u32 gi = tris_idx[t3 + k];
            if (!g_cur->remap.count(gi) && !seen.count(gi)) { fresh_tri++; seen[gi] = 1; }
          }
        }
        if (g_cur->indices.size() > od.index_start &&
            g_cur->verts.size() + fresh_tri > kChunkVertCap) {
          close_od();
          new_chunk();
          od.index_start = 0;  // indices.size() of the fresh chunk
        }
        for (int k = 0; k < 3; k++) emit_one(tris_idx[t3 + k]);
        emitted_tris++;
      }
      close_od();
    }
  }
  printf("  [%s] draws_so_far=%zu tris_total=%llu\n", tag, g_cur->draws.size(),
         (unsigned long long)tris);
  return tris;
}

// Emit one shrub tree (v4 stage — see file header for the format notes).
// ShrubTree::unpack() must already have run (deinstanced world verts in
// tree.unpacked.vertices; indices stay in tree.indices, strip format).
static u64 emit_shrub_tree(tfrag3::ShrubTree& tree, const char* tag) {
  const int kPalette = 4;  // midday bake, as tfrag/tie
  u64 tris = 0;
  new_chunk();  // remap is per-tree: never share vertices across trees
  for (auto& draw : tree.static_draws) {
    // Expand this draw's strip range to a triangle list (same rule as
    // emit_tree: segments split on UINT32_MAX, odd triangles swap the
    // first two indices to preserve winding).
    std::vector<u32> tris_idx;
    std::vector<u32> strip;
    auto flush = [&]() {
      for (size_t k = 0; k + 2 < strip.size(); k++) {
        u32 a = strip[k], b = strip[k + 1], c = strip[k + 2];
        if (a == b || b == c || a == c) continue;
        if (k % 2 == 0) {
          tris_idx.push_back(a); tris_idx.push_back(b); tris_idx.push_back(c);
        } else {
          tris_idx.push_back(b); tris_idx.push_back(a); tris_idx.push_back(c);
        }
      }
      strip.clear();
    };
    for (u32 i = 0; i < draw.num_indices; i++) {
      u32 idx = tree.indices[draw.first_index_index + i];
      if (idx == UINT32_MAX) flush();
      else strip.push_back(idx);
    }
    flush();
    if (tris_idx.empty()) continue;
    // Per-draw validation against the FR3's own count (hard check:
    // village1 reconciles exactly, 21/21 draws).
    if (tris_idx.size() / 3 != draw.num_triangles)
      fprintf(stderr, "SHRUB [%s] draw tex=%u TRIS MISMATCH: expanded=%zu fr3=%u\n", tag,
              draw.tree_tex_id, tris_idx.size() / 3, draw.num_triangles);
    u32 fresh = 0;
    {
      std::unordered_map<u32, char> seen;
      for (u32 gi : tris_idx)
        if (!g_cur->remap.count(gi) && !seen.count(gi)) { fresh++; seen[gi] = 1; }
    }
    if (!g_cur->draws.empty() && g_cur->verts.size() + fresh > kChunkVertCap) new_chunk();
    u32 draw_flags = 0;
    if (draw.mode.get_alpha_blend() != DrawMode::AlphaBlend::DISABLED) draw_flags |= 1;
    if (!draw.mode.get_depth_write_enable()) draw_flags |= 2;
    if (draw.mode.get_alpha_test() == DrawMode::AlphaTest::GEQUAL) {
      draw_flags |= 4;
      draw_flags |= ((u32)draw.mode.get_aref()) << 8;  // alpha ref in bits 8-15
    }
    auto emit_one = [&](u32 gi) {
      auto it = g_cur->remap.find(gi);
      u32 local;
      if (it == g_cur->remap.end()) {
        const auto& v = tree.unpacked.vertices[gi];
        OutVert o{};
        o.pos[0] = v.x / 4096.f;
        o.pos[1] = v.y / 4096.f;
        o.pos[2] = v.z / 4096.f;
        o.uv[0] = v.s / 4096.f;  // shrub UVs are PS2 fixed point (see header)
        o.uv[1] = v.t / 4096.f;
        for (int ch = 0; ch < 3; ch++)
          o.rgb[ch] = (v.rgba_base[ch] / 255.f) *
                      (tree.time_of_day_colors.read(v.color_index, kPalette, ch) / 255.f);
        local = (u32)g_cur->verts.size();
        g_cur->verts.push_back(o);
        g_cur->remap[gi] = local;
      } else {
        local = it->second;
      }
      g_cur->indices.push_back((u16)local);
    };
    if (!g_split_big_draws) {
      OutDraw od{};
      od.index_start = (u32)g_cur->indices.size();
      od.tex_id = (s32)draw.tree_tex_id;
      od.flags = draw_flags;
      for (u32 gi : tris_idx) emit_one(gi);
      od.index_count = (u32)g_cur->indices.size() - od.index_start;
      g_cur->draws.push_back(od);
      tris += od.index_count / 3;
    } else {
      OutDraw od{};
      od.tex_id = (s32)draw.tree_tex_id;
      od.flags = draw_flags;
      od.index_start = (u32)g_cur->indices.size();
      auto close_od = [&]() {
        od.index_count = (u32)g_cur->indices.size() - od.index_start;
        if (od.index_count) {
          g_cur->draws.push_back(od);
          tris += od.index_count / 3;
        }
      };
      for (size_t t3 = 0; t3 + 2 < tris_idx.size(); t3 += 3) {
        u32 fresh_tri = 0;
        {
          std::unordered_map<u32, char> seen;
          for (int k = 0; k < 3; k++) {
            u32 gi = tris_idx[t3 + k];
            if (!g_cur->remap.count(gi) && !seen.count(gi)) { fresh_tri++; seen[gi] = 1; }
          }
        }
        if (g_cur->indices.size() > od.index_start &&
            g_cur->verts.size() + fresh_tri > kChunkVertCap) {
          close_od();
          new_chunk();
          od.index_start = 0;
        }
        for (int k = 0; k < 3; k++) emit_one(tris_idx[t3 + k]);
      }
      close_od();
    }
  }
  printf("  [%s] draws_so_far=%zu tris_total=%llu\n", tag, g_cur->draws.size(),
         (unsigned long long)tris);
  return tris;
}

int main(int argc, char** argv) {
  if (argc < 5) {
    fprintf(stderr, "usage: fr3_to_j3d_v4 <file.fr3> <tfrag_geo> <tie_geo> <out.bin> [--no-textures]\n");
    return 2;
  }
  int tfrag_geo = atoi(argv[2]);
  int tie_geo = atoi(argv[3]);
  // --no-textures (argv[5]): emit the geometry sections only
  // (num_textures=0). Build 4 ships geometry-only: the texture bundle is
  // a sibling lane's deliverable (phase1/textures/TEXTURE-SPEC.md) and
  // the renderer consumes it from there when it lands. The texture stage
  // above was built before that scope split and is retained in-source
  // for reference/reuse by that lane; it is not Build 4's texture path.
  bool no_textures = argc > 5 && std::string(argv[5]) == "--no-textures";
  for (int ai = 5; ai < argc; ai++) {
    if (std::string(argv[ai]) == "--split-big-draws") g_split_big_draws = true;
    if (std::string(argv[ai]) == "--no-split-big-draws") g_split_big_draws = false;
    if (std::string(argv[ai]) == "--vis") g_vis = true;
    if (std::string(argv[ai]) == "--trees" && ai + 1 < argc) g_trees_path = argv[ai + 1];
  }
  auto data = file_util::read_binary_file(std::string(argv[1]));
  auto decomp = compression::decompress_zstd(data.data(), data.size());
  tfrag3::Level lev;
  Serializer ser(decomp.data(), decomp.size());
  lev.serialize(ser);

  // ------------------------------------------------------------ textures
  // Alpha probe: PS2-era textures often cap alpha at 0x80. Decide the
  // scale from the data itself and print it.
  int global_amax = 0;
  for (auto& t : lev.textures)
    for (u32 px : t.data) {
      int a = (int)((px >> 24) & 0xff);
      if (a > global_amax) global_amax = a;
    }
  bool ps2_alpha = global_amax > 0 && global_amax <= 130;
  printf("textures=%zu global_alpha_max=%d ps2_alpha_scale=%s\n", lev.textures.size(),
         global_amax, ps2_alpha ? "yes(x2)" : "no");
  printf("NOTE: FR3 Texture u32 layout assumed A<<24|B<<16|G<<8|R (GL RGBA byte order)\n");

  // Error threshold: mean squared error per texel per channel above this
  // counts as "ETC1 visibly destroys" and escapes to the 16-bit format.
  const double kMseEscape = 200.0;
  std::vector<ConvTex> ctex;
  int fmt_count[4] = {0, 0, 0, 0};
  int flagged_gradated_high_err = 0;
  u64 tex_bytes_total = 0;
  // v4 speed fix only: with --no-textures the converted textures are
  // discarded at write-out anyway (ntex=0), so skip the encode entirely.
  // Geometry output is unaffected (verified byte-exact vs the v3 run).
  for (size_t ti = 0; ti < (no_textures ? (size_t)0 : lev.textures.size()); ti++) {
    auto& t = lev.textures[ti];
    ConvTex ct;
    ct.w = t.w;
    ct.h = t.h;
    if (t.w == 0 || t.h == 0 || (t.w & (t.w - 1)) || (t.h & (t.h - 1)) || t.w > 1024 ||
        t.h > 1024) {
      fprintf(stderr, "TEXTURE %zu BAD DIMS %ux%u — replaced with 8x8 magenta ETC1\n", ti,
              t.w, t.h);
      ct.w = ct.h = 8;
      ct.fmt = FMT_ETC1;
      ct.max_level = 0;
      Rgb mag[16];
      for (auto& p : mag) p = {255, 0, 255};
      ct.data.resize(32);
      u8 blk[8];
      etc1_encode(mag, blk);
      for (int i = 0; i < 4; i++) memcpy(ct.data.data() + i * 8, blk, 8);
      ctex.push_back(std::move(ct));
      fmt_count[FMT_ETC1]++;
      continue;
    }
    // unpack RGBA bytes (memory order R,G,B,A per GL convention)
    std::vector<u8> rgba((size_t)t.w * t.h * 4);
    int amin = 255;
    bool binary = true;
    for (size_t i = 0; i < (size_t)t.w * t.h; i++) {
      u32 px = t.data[i];
      rgba[i * 4 + 0] = (u8)(px & 0xff);
      rgba[i * 4 + 1] = (u8)((px >> 8) & 0xff);
      rgba[i * 4 + 2] = (u8)((px >> 16) & 0xff);
      int a = (int)((px >> 24) & 0xff);
      if (ps2_alpha) a = std::min(255, a * 2);
      rgba[i * 4 + 3] = (u8)a;
      if (a < amin) amin = a;
      if (a > 8 && a < 247) binary = false;
    }
    ct.alpha_class = (amin >= 247) ? 0 : (binary ? 1 : 2);
    int want = (ct.alpha_class == 0) ? FMT_ETC1 : FMT_ETC1A4;
    // encode level 0 tentatively to measure error
    std::vector<u8> lvl0(level_bytes(t.w, t.h, want));
    double sse = 0;
    // build a k-ordered RGB view per block inside convert_level via rgba
    convert_level(rgba.data(), t.w, t.h, want, lvl0.data(), &sse);
    double mse = sse / ((double)t.w * t.h * 3.0);
    ct.mse = mse;
    int fmt = want;
    if (mse > kMseEscape) {
      if (ct.alpha_class == 0) fmt = FMT_RGB565;
      else if (ct.alpha_class == 1) fmt = FMT_RGBA5551;
      else flagged_gradated_high_err++;  // gradated + high error: ETC1A4 stays
    }
    ct.fmt = (u8)fmt;
    ct.max_level = (u8)citro_max_level(t.w, t.h);
    // build the full mip chain in the chosen format
    std::vector<u8> cur = rgba;
    u32 cw = t.w, chh = t.h;
    for (int L = 0; L <= ct.max_level; L++) {
      u32 lb = level_bytes(cw, chh, fmt);
      size_t off = ct.data.size();
      ct.data.resize(off + lb);
      if (L == 0 && fmt == want) {
        memcpy(ct.data.data() + off, lvl0.data(), lb);
      } else {
        convert_level(cur.data(), cw, chh, fmt, ct.data.data() + off, nullptr);
      }
      if (L == ct.max_level) break;
      std::vector<u8> nxt((size_t)(cw / 2) * (chh / 2) * 4);
      for (u32 y = 0; y < chh / 2; y++)
        for (u32 x = 0; x < cw / 2; x++) {
          for (int c = 0; c < 4; c++) {
            int s = 0;
            s += cur[((2 * y) * cw + 2 * x) * 4 + c];
            s += cur[((2 * y) * cw + 2 * x + 1) * 4 + c];
            s += cur[((2 * y + 1) * cw + 2 * x) * 4 + c];
            s += cur[((2 * y + 1) * cw + 2 * x + 1) * 4 + c];
            nxt[(y * (cw / 2) + x) * 4 + c] = (u8)(s / 4);
          }
        }
      cur = std::move(nxt);
      cw /= 2;
      chh /= 2;
    }
    fmt_count[fmt]++;
    tex_bytes_total += ct.data.size();
    ctex.push_back(std::move(ct));
  }
  printf("texture formats: ETC1=%d ETC1A4=%d RGB565=%d RGBA5551=%d "
         "gradated-high-err-kept-ETC1A4=%d total_bytes=%llu\n",
         fmt_count[0], fmt_count[1], fmt_count[2], fmt_count[3],
         flagged_gradated_high_err, (unsigned long long)tex_bytes_total);
  int aclass[3] = {0, 0, 0};
  for (auto& c : ctex) aclass[c.alpha_class]++;
  printf("alpha classes: opaque=%d binary=%d gradated=%d\n", aclass[0], aclass[1],
         aclass[2]);

  // ------------------------------------------------------------ geometry
  u64 total_tris = 0;
  // Level centre (xz, metres) from the tfrag trees' own bounds. The tie
  // sky-tree skip below is measured from HERE, not from a fixed point:
  // the original v3/v4 code measured from (36.6, 20.8) — a village1
  // flight spot — which silently skipped EVERY tie tree of any level
  // whose world-frame position is far from Sandover (village2's centre
  // is ~(334,-1631), ~1.7 km away in the shared Jak world frame, so
  // both of its real tie trees were dropped: 136 draws / 338,344 tris).
  // Fix (Dec 4, 2026, village2 lane): relative-to-level heuristic;
  // --all-tie disables the skip entirely. Village1 output verified
  // byte-identical after the change (see phase1/village2/conversion.md).
  // Fix 2 (Dec 4, 2026, citadel lane): the skip is DISTANCE-ONLY. The
  // original rule also skipped any tree with radius > 300 m, which is
  // not a sky property: citadel's three main tie trees are centred
  // 85 / 284 / 223 m from the level centre (i.e. ON the level) but
  // sprawl to radii 335 / 503 / 442 m, so the radius rule silently
  // dropped 617,486 of citadel's 620,766 tie tris. The one genuine
  // sky tree on record (village1 tree 2) is caught by distance alone:
  // centre 3,535 m away (its 8,210 m radius is a backdrop shell whose
  // bounds contain the whole map, so a radius test can never be the
  // discriminator for it). Village1 AND village2 output verified
  // byte-identical after this change (see phase1/citadel/conversion.md).
  // Anchor = bounds centre of the LARGEST tfrag tree (by tris). A plain
  // all-tfrag bounds midpoint is NOT usable: the tfrag set itself
  // contains far-flung sky/backdrop trees whose bounds drag the
  // midpoint kilometres away (village1: midpoint (-1689,-2453) vs the
  // real village at ~(11,21)). The main terrain tree dominates the tri
  // count in every level checked (village1 62,284 of 64,404 tris;
  // village2 37,100 of 37,864), so its centre is the level centre.
  float lev_cx = 36.6f, lev_cz = 20.8f;  // fallback: original v3 point
  u64 best_tfrag_tris = 0;
  for (auto& tree : lev.tfrag_trees[tfrag_geo]) {
    tree.unpack();
    float tmn[2] = {1e30f, 1e30f}, tmx[2] = {-1e30f, -1e30f};
    for (auto& v : tree.unpacked.vertices) {
      tmn[0] = std::min(tmn[0], v.x); tmx[0] = std::max(tmx[0], v.x);
      tmn[1] = std::min(tmn[1], v.z); tmx[1] = std::max(tmx[1], v.z);
    }
    size_t tree_chunk_mark = g_chunks.size();
    u64 t = emit_tree(tree.draws, tree.unpacked.vertices, tree.unpacked.indices,
                      tree.colors, "tfrag");
    g_tree_recs.push_back(TreeRec{0, (u32)tree_chunk_mark,
                                  (u32)(g_chunks.size() - tree_chunk_mark), (u32)t});
    total_tris += t;
    if (t > best_tfrag_tris) {
      best_tfrag_tris = t;
      lev_cx = (tmn[0] + tmx[0]) / 2 / 4096.f;
      lev_cz = (tmn[1] + tmx[1]) / 2 / 4096.f;
    }
  }
  bool all_tie = false;
  for (int ai = 5; ai < argc; ai++)
    if (std::string(argv[ai]) == "--all-tie") all_tie = true;
  printf("level tfrag centre=(%.1f,%.1f) all_tie=%d\n", lev_cx, lev_cz, (int)all_tie);
  for (size_t ti2 = 0; ti2 < lev.tie_trees[tie_geo].size(); ti2++) {
    auto& tree = lev.tie_trees[tie_geo][ti2];
    tree.unpack();
    // bounds check: skip far-flung sky trees (centred far from the level)
    float mn[3] = {1e30f, 1e30f, 1e30f}, mx[3] = {-1e30f, -1e30f, -1e30f};
    for (auto& v : tree.unpacked.vertices) {
      mn[0] = std::min(mn[0], v.x); mx[0] = std::max(mx[0], v.x);
      mn[1] = std::min(mn[1], v.y); mx[1] = std::max(mx[1], v.y);
      mn[2] = std::min(mn[2], v.z); mx[2] = std::max(mx[2], v.z);
    }
    float cx = (mn[0] + mx[0]) / 2 / 4096.f, cz = (mn[2] + mx[2]) / 2 / 4096.f;
    float rad = 0.5f * std::sqrt((mx[0] - mn[0]) * (mx[0] - mn[0]) +
                                 (mx[2] - mn[2]) * (mx[2] - mn[2])) / 4096.f;
    float dist = std::sqrt((cx - lev_cx) * (cx - lev_cx) + (cz - lev_cz) * (cz - lev_cz));
    printf("tie tree %zu: verts=%zu centre=(%.1f,%.1f) radius=%.1fm dist=%.1fm\n", ti2,
           tree.unpacked.vertices.size(), cx, cz, rad, dist);
    // Emit-then-decide sky/far-tree skip. Reworked Dec 4, 2026
    // (lavatube lane). The previous rule — skip if the tree's bounds
    // CENTRE is > 300 m from the level centre — assumed a compact
    // level, and lavatube (a ~1.5 km linear tube) trips it with BOTH
    // of its real tie trees: tree 0 centre dist 1785.8 m (bounds
    // inflated by unreferenced wind-instance verts), tree 1 dist
    // 462.3 m and centred on the playable field. Skipping them
    // deleted 1,016,528 of the level's 1,087,696 geo0 tris.
    // Cheaper rules were tried and rejected with evidence, all
    // measured on village1's tree 2 (the one genuine background tree
    // in the shipped levels): nearest unpacked vert 13.6 m from the
    // centre (stray vert); 87% of its UNPACKED verts within 300 m
    // (its static draws never reference most of them); 88% of its
    // emitted-tri CENTROIDS within 800 m (sky-dome tris are huge —
    // areas to 75,730 m2 — so their centroids sit mid-sky). What
    // actually separates it: it is a MIXED tree — local detail draws
    // plus a background shell (draws at tex 293-298, verts to
    // 8,674 m out) — while a pure level tree has essentially ALL of
    // its emitted geometry in the level's neighbourhood. Rule: emit
    // the tree, then roll its chunks back iff the bounds centre was
    // far (dist > 300 m) AND < 99% of emitted tris have all three
    // verts within 1200 m (xz) of the level centre. Measured:
    // village1 tree 2 frac1200 ~= 0.92 -> skipped (as shipped);
    // lavatube trees 0/1 frac1200 = 1.0000 -> emitted. Village1 +
    // village2 output verified byte-identical after the change
    // (phase1/lavatube/conversion.md). --all-tie disables the skip.
    char tag[32];
    snprintf(tag, sizeof(tag), "tie%zu", ti2);
    size_t chunk_mark = g_chunks.size();
    u64 tree_tris = emit_tree(tree.static_draws, tree.unpacked.vertices,
                              tree.unpacked.indices, tree.colors, tag);
    if (!all_tie && dist > 300.f && tree_tris > 0) {
      u64 near_tris = 0;
      for (size_t ci = chunk_mark; ci < g_chunks.size(); ci++) {
        auto& ch = g_chunks[ci];
        for (auto& dr : ch.draws) {
          for (u32 ii = dr.index_start; ii + 2 < dr.index_start + dr.index_count; ii += 3) {
            bool all_near = true;
            for (int k = 0; k < 3 && all_near; k++) {
              const auto& v = ch.verts[ch.indices[ii + k]];
              float dx = v.pos[0] - lev_cx, dz = v.pos[2] - lev_cz;
              if (dx * dx + dz * dz > 1200.f * 1200.f) all_near = false;
            }
            if (all_near) near_tris++;
          }
        }
      }
      float frac_near = (float)near_tris / (float)tree_tris;
      printf("  tie tree %zu: emitted tris=%llu near1200=%llu frac=%.4f\n", ti2,
             (unsigned long long)tree_tris, (unsigned long long)near_tris, frac_near);
      if (frac_near < 0.99f) {
        printf("  SKIPPED (sky/far tree, out of flight volume) — chunks rolled back\n");
        g_chunks.resize(chunk_mark);
        g_cur = g_chunks.empty() ? nullptr : &g_chunks.back();
        tree_tris = 0;
      }
    }
    g_tree_recs.push_back(TreeRec{1, (u32)chunk_mark,
                                  (u32)(g_chunks.size() - chunk_mark), (u32)tree_tris});
    total_tris += tree_tris;
    u32 wind_tris = 0;
    for (auto& wd : tree.instanced_wind_draws) wind_tris += wd.num_triangles;
    if (wind_tris)
      printf("  wind draws NOT emitted (rule B5, deferred): %u tris\n", wind_tris);
  }
  for (size_t si = 0; si < lev.shrub_trees.size(); si++) {
    auto& tree = lev.shrub_trees[si];
    tree.unpack();
    printf("shrub tree %zu: proto_verts=%zu matrices=%zu inst_groups=%zu "
           "unpacked_verts=%zu indices=%zu draws=%zu\n",
           si, tree.packed_vertices.vertices.size(), tree.packed_vertices.matrices.size(),
           tree.packed_vertices.instance_groups.size(), tree.unpacked.vertices.size(),
           tree.indices.size(), tree.static_draws.size());
    char tag[32];
    snprintf(tag, sizeof(tag), "shrub%zu", si);
    size_t shrub_chunk_mark = g_chunks.size();
    u64 shrub_tris = emit_shrub_tree(tree, tag);
    g_tree_recs.push_back(TreeRec{2, (u32)shrub_chunk_mark,
                                  (u32)(g_chunks.size() - shrub_chunk_mark),
                                  (u32)shrub_tris});
    total_tris += shrub_tris;
  }

  // B31 LOD lane: --trees sidecar (J3TT), written after all emission
  // (post tie-rollback). Does not touch the .bin output in any way.
  if (!g_trees_path.empty()) {
    FILE* tf = fopen(g_trees_path.c_str(), "wb");
    if (!tf) {
      fprintf(stderr, "cannot open trees file %s\n", g_trees_path.c_str());
      return 1;
    }
    fwrite("J3TT", 1, 4, tf);
    u32 tver = 1;
    fwrite(&tver, 4, 1, tf);
    u32 ntree = (u32)g_tree_recs.size();
    fwrite(&ntree, 4, 1, tf);
    for (auto& rec : g_tree_recs) {
      u8 reserved[3] = {0, 0, 0};
      fwrite(&rec.category, 1, 1, tf);
      fwrite(reserved, 1, 3, tf);
      fwrite(&rec.first_chunk, 4, 1, tf);
      fwrite(&rec.chunk_count, 4, 1, tf);
      fwrite(&rec.tris, 4, 1, tf);
    }
    fclose(tf);
    printf("wrote trees %s: trees=%u\n", g_trees_path.c_str(), ntree);
  }

  // ------------------------------------------------------------ write out
  FILE* f = fopen(argv[4], "wb");
  if (!f) {
    fprintf(stderr, "cannot open %s\n", argv[4]);
    return 1;
  }
  fwrite("J3DL", 1, 4, f);
  u32 version = 3;
  fwrite(&version, 4, 1, f);
  u32 ntex = no_textures ? 0 : (u32)ctex.size();
  fwrite(&ntex, 4, 1, f);
  for (u32 ti3 = 0; ti3 < ntex; ti3++) {
    auto& c = ctex[ti3];
    fwrite(&c.w, 2, 1, f);
    fwrite(&c.h, 2, 1, f);
    fwrite(&c.fmt, 1, 1, f);
    fwrite(&c.max_level, 1, 1, f);
    u32 tb = c.data.size();
    fwrite(&tb, 4, 1, f);
    fwrite(c.data.data(), 1, tb, f);
  }
  u32 nch = g_chunks.size();
  fwrite(&nch, 4, 1, f);
  u64 total_verts = 0, total_draws = 0;
  size_t bytes = 12;
  for (auto& c : g_chunks) {
    u32 nv = c.verts.size(), ni = c.indices.size(), nd = c.draws.size();
    fwrite(&nv, 4, 1, f);
    fwrite(&ni, 4, 1, f);
    fwrite(&nd, 4, 1, f);
    fwrite(c.verts.data(), sizeof(OutVert), c.verts.size(), f);
    fwrite(c.indices.data(), 2, c.indices.size(), f);
    fwrite(c.draws.data(), sizeof(OutDraw), c.draws.size(), f);
    total_verts += nv;
    total_draws += nd;
    bytes += 12 + c.verts.size() * sizeof(OutVert) + c.indices.size() * 2 +
             c.draws.size() * sizeof(OutDraw);
  }
  // VIS trailer (only with --vis): pure addition after the v3 chunks.
  //   char[4] 'J3DV', u32 version=1,
  //   u32 num_spheres, num_spheres x {f32 cx, cy, cz, r},
  //   u32 num_chunks (== chunk count above), then per chunk:
  //     u32 num_segments, num_segments x {u32 draw, u32 index_start,
  //     u32 index_count, u32 sphere}.
  // Segments within a chunk are in emission order and partition each
  // covered (tfrag/tie) draw's index range exactly.
  if (g_vis) {
    // Compact the sphere table to referenced ids (first-use order):
    // sky-tree rollbacks and zero-tri groups leave unreferenced ids.
    std::vector<u32> remap(g_vis_spheres.size(), UINT32_MAX);
    std::vector<VisSphere> spheres;
    u64 nseg = 0;
    for (auto& c : g_chunks)
      for (auto& s : c.vis) {
        if (remap[s.sphere] == UINT32_MAX) {
          remap[s.sphere] = (u32)spheres.size();
          spheres.push_back(g_vis_spheres[s.sphere]);
        }
        s.sphere = remap[s.sphere];
        nseg++;
      }
    fwrite("J3DV", 1, 4, f);
    u32 vver = 1;
    fwrite(&vver, 4, 1, f);
    u32 ns = (u32)spheres.size();
    fwrite(&ns, 4, 1, f);
    for (auto& sp : spheres) {
      fwrite(sp.c, 4, 3, f);
      fwrite(&sp.r, 4, 1, f);
    }
    u32 ncv = (u32)g_chunks.size();
    fwrite(&ncv, 4, 1, f);
    for (auto& c : g_chunks) {
      u32 nsg = (u32)c.vis.size();
      fwrite(&nsg, 4, 1, f);
      for (auto& s : c.vis) {
        fwrite(&s.draw, 4, 1, f);
        fwrite(&s.index_start, 4, 1, f);
        fwrite(&s.index_count, 4, 1, f);
        fwrite(&s.sphere, 4, 1, f);
      }
    }
    u64 trailer = 8 + 4 + (u64)ns * 16 + 4 + (u64)ncv * 4 + nseg * 16;
    printf("VIS trailer: spheres=%u segments=%llu groups=%llu fallback_draws=%llu "
           "bytes=%llu\n",
           ns, (unsigned long long)nseg, (unsigned long long)g_vis_groups_emitted,
           (unsigned long long)g_vis_fallback_draws, (unsigned long long)trailer);
  }
  fclose(f);
  printf("wrote %s: textures=%u chunks=%u verts=%llu tris=%llu draws=%llu "
         "geo_bytes=%zu tex_bytes=%llu\n",
         argv[4], ntex, nch, (unsigned long long)total_verts,
         (unsigned long long)total_tris, (unsigned long long)total_draws, bytes,
         (unsigned long long)tex_bytes_total);
  return 0;
}
