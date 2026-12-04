// fr3_to_j3dm.cpp — Phase 1 animation lane converter (Jak 1 New 3DS port).
// Converts the MERC layer of an FR3 level into the device bundle format
// "J3DM" v1, preserving the full skinning data (per-vertex matrix
// indices + weights) that the static-layer converters (fr3_to_j3d*)
// drop. Draw accounting follows upstream Merc2's rule exactly:
//   effect.has_mod_draw -> draws are mod.fix_draw + mod.mod_draw, with
//                          vertices from effect.mod.vertices;
//   otherwise           -> draws are effect.all_draws, with vertices
//                          from the model-group vertex array.
// Positions are emitted in METRES (FR3 game units / 4096), matching the
// static bundles. Per-model vertex buffers are built by remapping the
// shared group indices to model-local ones (mod-effect vertices are
// appended per effect). Indices out are u16 (every village1 model is
// far below 64k verts; asserted).
//
// Output format "J3DM" v1:
//   char magic[4]='J3DM', u32 version=1, u32 num_models
//   per model:
//     u16 name_len, name bytes (no NUL)
//     u32 max_bones, u32 vcount, u32 icount, u32 dcount
//     vcount x { f32 pos[3], f32 normal[3], f32 uv[2],
//                u8 rgba[4], u8 mats[3], u8 pad, f32 weights[3] }  (52 B)
//     icount x u16 (model-local triangle-list indices)
//     dcount x { u32 index_start, u32 index_count, s32 tex_id,
//                u32 flags, s32 eye_id }                          (20 B)
//   flags: same mapping as the J3DL v3 draws (bit0 blend, bit1
//   depth-write-off, bit2 alpha-test GEQUAL, bits 8-15 alpha ref).
//   eye_id: -1 when the upstream eye_id is 0xff (not an eye draw).
//
// Original code written for this project; links upstream libcommon.

#include <algorithm>
#include <cmath>
#include <functional>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

#include "common/custom_data/Tfrag3Data.h"
#include "common/util/FileUtil.h"
#include "common/util/Serializer.h"
#include "common/util/compress.h"

namespace {

struct OutVert {
  float pos[3];
  float normal[3];
  float uv[2];
  u8 rgba[4];
  u8 mats[3];
  u8 pad = 0;
  float weights[3];
};
static_assert(sizeof(OutVert) == 52);

struct OutDraw {
  u32 index_start;
  u32 index_count;
  s32 tex_id;
  u32 flags;
  s32 eye_id;
};
static_assert(sizeof(OutDraw) == 20);

u32 draw_flags(const tfrag3::MercDraw& d) {
  u32 f = 0;
  if (d.mode.get_alpha_blend() != DrawMode::AlphaBlend::DISABLED) f |= 1;
  if (!d.mode.get_depth_write_enable()) f |= 2;
  if (d.mode.get_alpha_test() == DrawMode::AlphaTest::GEQUAL) {
    f |= 4;
    f |= ((u32)d.mode.get_aref()) << 8;
  }
  return f;
}

OutVert convert_vert(const tfrag3::MercVertex& v) {
  OutVert o;
  for (int a = 0; a < 3; a++) {
    o.pos[a] = v.pos[a] / 4096.0f;
    o.normal[a] = v.normal[a];
  }
  o.uv[0] = v.st[0];
  o.uv[1] = v.st[1];
  memcpy(o.rgba, v.rgba, 4);
  memcpy(o.mats, v.mats, 3);
  for (int k = 0; k < 3; k++) o.weights[k] = v.weights[k];
  return o;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 3) {
    fprintf(stderr, "usage: fr3_to_j3dm <file.fr3> <out.j3dm> [--tex-offset N]\n");
    return 2;
  }
  // --tex-offset N (default 0): added to every emitted draw's tex_id, so a
  // level's draws can be rebased into a merged multi-level texture bundle.
  // With N=0 the output is byte-identical to the pre-option converter.
  s32 tex_offset = 0;
  for (int i = 3; i < argc; i++) {
    if (strcmp(argv[i], "--tex-offset") == 0 && i + 1 < argc) {
      tex_offset = (s32)atoi(argv[++i]);
    } else {
      fprintf(stderr, "unknown argument: %s\n", argv[i]);
      return 2;
    }
  }
  if (tex_offset != 0) printf("tex_offset=%d applied to all draw tex_ids\n", tex_offset);
  auto data = file_util::read_binary_file(std::string(argv[1]));
  auto decomp = compression::decompress_zstd(data.data(), data.size());
  tfrag3::Level lev;
  Serializer ser(decomp.data(), decomp.size());
  lev.serialize(ser);
  const auto& mg = lev.merc_data;

  printf("FR3 merc: models=%zu group_verts=%zu group_indices=%zu\n", mg.models.size(),
         mg.vertices.size(), mg.indices.size());

  FILE* out = fopen(argv[2], "wb");
  if (!out) {
    fprintf(stderr, "cannot open %s\n", argv[2]);
    return 1;
  }
  fwrite("J3DM", 1, 4, out);
  u32 version = 1, nmodels = (u32)mg.models.size();
  fwrite(&version, 4, 1, out);
  fwrite(&nmodels, 4, 1, out);

  u64 tot_idx = 0, tot_tris = 0, tot_draws = 0, tot_verts = 0;
  u64 wsum_bad = 0, wsum_checked = 0;
  double wsum_max_err = 0.0;
  s32 neg_tex_draws = 0, eye_draws = 0, envmap_effects = 0;

  for (const auto& m : mg.models) {
    std::vector<OutVert> verts;
    std::vector<u16> indices;
    std::vector<OutDraw> draws;
    std::unordered_map<u32, u32> group_remap;  // group vert idx -> local

    auto local_group_vert = [&](u32 gv) -> u32 {
      auto it = group_remap.find(gv);
      if (it != group_remap.end()) return it->second;
      u32 local = (u32)verts.size();
      group_remap[gv] = local;
      verts.push_back(convert_vert(mg.vertices[gv]));
      return local;
    };

    // Strip expansion, mirroring upstream fr3_to_gltf.cpp's
    // unstrip_merc_draws exactly: window (a,b,c) = idx[i],idx[i-1],
    // idx[i-2], alternating (a,c,b)/(a,b,c) per triangle, toggle reset
    // at each UINT32_MAX restart; each strip run is then winding-tested
    // (geometric normal vs vertex normals) and flipped wholesale if it
    // disagrees (merc_should_swap_tris). `resolve` maps a source index
    // to a model-local vertex (appending verts as needed); `src` is
    // the vertex array the draw's indices address (group or mod).
    u64 strip_mismatch = 0;
    auto emit_draw = [&](const tfrag3::MercDraw& d, const std::vector<tfrag3::MercVertex>& src,
                         const std::function<u32(u32)>& resolve) {
      OutDraw od;
      od.index_start = (u32)indices.size();
      od.tex_id = d.tree_tex_id + tex_offset;
      od.flags = draw_flags(d);
      od.eye_id = (d.eye_id == 0xff) ? -1 : (s32)d.eye_id;
      if (d.tree_tex_id < 0) neg_tex_draws++;
      if (d.eye_id != 0xff) eye_draws++;

      std::vector<u32> run;  // unstripped tris of the current strip run (source indices)
      auto flush_run = [&]() {
        if (run.empty()) return;
        // winding test (upstream merc_should_swap_tris)
        double sum = 0.0;
        for (size_t i = 0; i + 2 < run.size(); i += 3) {
          const auto& A = src[run[i]];
          const auto& B = src[run[i + 1]];
          const auto& C = src[run[i + 2]];
          double gx = (B.pos[1] - A.pos[1]) * (C.pos[2] - A.pos[2]) -
                      (B.pos[2] - A.pos[2]) * (C.pos[1] - A.pos[1]);
          double gy = (B.pos[2] - A.pos[2]) * (C.pos[0] - A.pos[0]) -
                      (B.pos[0] - A.pos[0]) * (C.pos[2] - A.pos[2]);
          double gz = (B.pos[0] - A.pos[0]) * (C.pos[1] - A.pos[1]) -
                      (B.pos[1] - A.pos[1]) * (C.pos[0] - A.pos[0]);
          double fx = (double)A.normal[0] + B.normal[0] + C.normal[0];
          double fy = (double)A.normal[1] + B.normal[1] + C.normal[1];
          double fz = (double)A.normal[2] + B.normal[2] + C.normal[2];
          double scale = sqrt(gx * gx + gy * gy + gz * gz) * sqrt(fx * fx + fy * fy + fz * fz);
          if (scale > 0) sum += (gx * fx + gy * fy + gz * fz) / scale;
        }
        if (sum < 0) {
          for (size_t i = 0; i + 2 < run.size(); i += 3) std::swap(run[i], run[i + 1]);
        }
        for (u32 si : run) {
          u32 local = resolve(si);
          if (local > 0xFFFF) {
            fprintf(stderr, "FATAL: model %s exceeds u16 vertex range\n", m.name.c_str());
            exit(1);
          }
          indices.push_back((u16)local);
        }
        run.clear();
      };

      bool toggle = false;
      u32 expanded_tris = 0;
      for (u32 i = 2; i < d.index_count; i++) {
        u32 a = mg.indices[d.first_index + i];
        u32 b = mg.indices[d.first_index + i - 1];
        u32 c = mg.indices[d.first_index + i - 2];
        if (a == UINT32_MAX || b == UINT32_MAX || c == UINT32_MAX) {
          flush_run();
          toggle = false;
          continue;
        }
        run.push_back(a);
        run.push_back(toggle ? b : c);
        run.push_back(toggle ? c : b);
        toggle = !toggle;
        expanded_tris++;
      }
      flush_run();
      if (expanded_tris != d.num_triangles) strip_mismatch++;
      od.index_count = (u32)indices.size() - od.index_start;
      draws.push_back(od);
      tot_idx += od.index_count;
      tot_tris += expanded_tris;
    };

    for (const auto& e : m.effects) {
      if (e.has_envmap) envmap_effects++;
      if (e.has_mod_draw) {
        // mod vertices are appended once per effect. FIX draws address
        // the GROUP vertex array; MOD draws address the mod array
        // (extractor's construction -- see merc-conversion.md).
        u32 mod_base = (u32)verts.size();
        for (const auto& v : e.mod.vertices) verts.push_back(convert_vert(v));
        for (const auto& d : e.mod.fix_draw)
          emit_draw(d, mg.vertices, [&](u32 gi) { return local_group_vert(gi); });
        for (const auto& d : e.mod.mod_draw)
          emit_draw(d, e.mod.vertices, [&](u32 gi) { return mod_base + gi; });
      } else {
        for (const auto& d : e.all_draws)
          emit_draw(d, mg.vertices, [&](u32 gi) { return local_group_vert(gi); });
      }
    }
    if (strip_mismatch)
      printf("  note: %s has %llu draws whose strip expansion != num_triangles\n", m.name.c_str(),
             (unsigned long long)strip_mismatch);

    // weight sanity over the emitted verts
    for (const auto& v : verts) {
      float s = v.weights[0] + v.weights[1] + v.weights[2];
      if (s > 0.001f) {
        wsum_checked++;
        double err = fabs((double)s - 1.0);
        if (err > wsum_max_err) wsum_max_err = err;
        if (err > 0.01) wsum_bad++;
      }
    }

    u16 name_len = (u16)m.name.size();
    fwrite(&name_len, 2, 1, out);
    fwrite(m.name.data(), 1, name_len, out);
    u32 hdr[4] = {m.max_bones, (u32)verts.size(), (u32)indices.size(), (u32)draws.size()};
    fwrite(hdr, 4, 4, out);
    fwrite(verts.data(), sizeof(OutVert), verts.size(), out);
    fwrite(indices.data(), 2, indices.size(), out);
    fwrite(draws.data(), sizeof(OutDraw), draws.size(), out);

    tot_draws += draws.size();
    tot_verts += verts.size();
    printf("model %-28s bones=%3u verts=%6zu idx=%6zu draws=%3zu\n", m.name.c_str(), m.max_bones,
           verts.size(), indices.size(), draws.size());
  }
  fclose(out);

  printf("TOTAL: models=%zu verts_out=%llu (group had %zu; mod-effect verts are emitted per "
         "effect, so out >= referenced)\n",
         mg.models.size(), (unsigned long long)tot_verts, mg.vertices.size());
  printf("TOTAL: draws=%llu indices=%llu tris=%llu\n", (unsigned long long)tot_draws,
         (unsigned long long)tot_idx, (unsigned long long)tot_tris);
  printf("census (phase0): models=50 verts=50764 indices=102047 tris=34015 effects_draws=333\n");
  printf("weights: checked=%llu bad(sum err>0.01)=%llu max_err=%.4f\n",
         (unsigned long long)wsum_checked, (unsigned long long)wsum_bad, wsum_max_err);
  printf("draws with negative tex_id=%d, eye draws=%d, envmap effects=%d (envmap not rendered "
         "in Build 9; base draws only)\n",
         neg_tex_draws, eye_draws, envmap_effects);
  return 0;
}
