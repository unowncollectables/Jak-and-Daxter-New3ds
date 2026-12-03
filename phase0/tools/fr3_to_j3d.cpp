// fr3_to_j3d.cpp — Phase 0 converter proof (Jak 1 New 3DS port).
// Carries extracted village1 tfrag geometry through the converter spec's
// core rules into the Spike 2 skeleton's buffers:
//   * positions from upstream unpack() (cluster-quantised packed verts),
//     converted from game units (4096 = 1 m) to metres;
//   * per-vertex colour = time-of-day palette bake, single midday slice
//     (palette 4) — the spec's two-slice lerp is deferred, documented;
//   * triangle strips expanded to a triangle list on the host, so the
//     3DS side needs no primitive-restart support;
//   * one draw-table entry per upstream StripDraw (batching preserved,
//     spec rule B1/B6) with its tree texture id recorded (textures
//     themselves are the next stage — the skeleton binds a stand-in);
//   * CHUNKING: citro3d exposes only 8/16-bit index buffers, so draws are
//     packed into chunks of at most ~60k vertices with chunk-local u16
//     indices (a draw never spans chunks; shared vertices duplicate at
//     chunk boundaries). This amends the spec's single-buffer picture.
// Tie/shrub/merc are NOT converted here; that is the recorded wall for
// this pass. Output format "J3DL" v2:
//   char magic[4]='J3DL', u32 version, u32 num_chunks, then per chunk:
//   u32 vcount, u32 icount, u32 dcount,
//   vcount x {f32 pos[3], f32 uv[2], f32 rgb[3]},
//   icount x u16, dcount x {u32 index_start, u32 index_count, s32 tex_id}.
// Original code written for this project; links upstream libcommon.

#include <cstdio>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

#include "common/custom_data/Tfrag3Data.h"
#include "common/util/FileUtil.h"
#include "common/util/Serializer.h"
#include "common/util/compress.h"

struct OutVert {
  float pos[3];
  float uv[2];
  float rgb[3];
};
struct OutDraw {
  u32 index_start;
  u32 index_count;
  s32 tex_id;
};
struct Chunk {
  std::vector<OutVert> verts;
  std::vector<u16> indices;
  std::vector<OutDraw> draws;
  std::unordered_map<u32, u32> remap;  // tree-global vert idx -> chunk-local
};

static constexpr u32 kChunkVertCap = 60000;

int main(int argc, char** argv) {
  if (argc < 4) {
    fprintf(stderr, "usage: fr3_to_j3d <file.fr3> <geo> <out.bin>\n");
    return 2;
  }
  int geo = atoi(argv[2]);
  auto data = file_util::read_binary_file(std::string(argv[1]));
  auto decomp = compression::decompress_zstd(data.data(), data.size());
  tfrag3::Level lev;
  Serializer ser(decomp.data(), decomp.size());
  lev.serialize(ser);

  std::vector<Chunk> chunks;
  const int kPalette = 4;  // midday slice of the 8 time-of-day palettes
  u64 total_tris = 0;

  for (auto& tree : lev.tfrag_trees[geo]) {
    tree.unpack();
    Chunk* cur = nullptr;
    auto new_chunk = [&]() {
      chunks.emplace_back();
      cur = &chunks.back();
    };
    new_chunk();

    for (auto& draw : tree.draws) {
      // collect this draw's triangle list in tree-global indices first
      std::vector<u32> tris;
      u32 stream_len = 0;
      for (auto& vg : draw.vis_groups) stream_len += vg.num_inds;
      u32 start = draw.unpacked.idx_of_first_idx_in_full_buffer;
      std::vector<u32> strip;
      auto flush = [&]() {
        for (size_t k = 0; k + 2 < strip.size(); k++) {
          u32 a = strip[k], b = strip[k + 1], c = strip[k + 2];
          if (a == b || b == c || a == c) continue;
          if (k % 2 == 0) {
            tris.push_back(a); tris.push_back(b); tris.push_back(c);
          } else {
            tris.push_back(b); tris.push_back(a); tris.push_back(c);
          }
        }
        strip.clear();
      };
      for (u32 i = 0; i < stream_len; i++) {
        u32 idx = tree.unpacked.indices[start + i];
        if (idx == UINT32_MAX) flush();
        else strip.push_back(idx);
      }
      flush();
      if (tris.empty()) continue;

      // how many NEW vertices would this draw add to the current chunk?
      u32 fresh = 0;
      {
        std::unordered_map<u32, char> seen;
        for (u32 gi : tris) {
          if (!cur->remap.count(gi) && !seen.count(gi)) { fresh++; seen[gi] = 1; }
        }
      }
      if (!cur->draws.empty() && cur->verts.size() + fresh > kChunkVertCap) new_chunk();

      OutDraw od{};
      od.index_start = (u32)cur->indices.size();
      od.tex_id = draw.tree_tex_id;
      for (u32 gi : tris) {
        auto it = cur->remap.find(gi);
        u32 local;
        if (it == cur->remap.end()) {
          const auto& v = tree.unpacked.vertices[gi];
          OutVert o{};
          o.pos[0] = v.x / 4096.f;
          o.pos[1] = v.y / 4096.f;
          o.pos[2] = v.z / 4096.f;
          o.uv[0] = v.s;
          o.uv[1] = v.t;
          for (int ch = 0; ch < 3; ch++)
            o.rgb[ch] = tree.colors.read(v.color_index, kPalette, ch) / 255.f;
          local = (u32)cur->verts.size();
          cur->verts.push_back(o);
          cur->remap[gi] = local;
        } else {
          local = it->second;
        }
        cur->indices.push_back((u16)local);
      }
      od.index_count = (u32)cur->indices.size() - od.index_start;
      cur->draws.push_back(od);
      total_tris += od.index_count / 3;
    }
  }

  FILE* f = fopen(argv[3], "wb");
  if (!f) {
    fprintf(stderr, "cannot open %s\n", argv[3]);
    return 1;
  }
  fwrite("J3DL", 1, 4, f);
  u32 version = 2;
  u32 nch = chunks.size();
  fwrite(&version, 4, 1, f);
  fwrite(&nch, 4, 1, f);
  u64 total_verts = 0, total_draws = 0;
  size_t bytes = 12;
  for (auto& c : chunks) {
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
  fclose(f);
  printf("wrote %s: chunks=%u verts=%llu tris=%llu draws=%llu bytes=%zu\n", argv[3], nch,
         (unsigned long long)total_verts, (unsigned long long)total_tris,
         (unsigned long long)total_draws, bytes);
  return 0;
}
