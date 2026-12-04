// merc_effect_probe.cpp — Lane A per-effect probe for GAME.fr3's two
// character models (eichar-lod0, sidekick-lod0). For each effect:
// chosen-rule draw accounting (all vs fix+mod), strip windows /
// degenerate windows, raw tex_ids, eye draws, and vertex bounding
// boxes computed in the CORRECT index space per draw kind (fix and
// all draws address the model-group vertex array; mod draws address
// the effect's own mod.vertices). merc_inspect does NOT make this
// distinction (it reads mod indices as group indices), so its
// per-model bbox/touched counts for mod-effect models are suspect;
// this probe is the corrected accounting. Links upstream libcommon.
#include <cstdio>
#include <cstring>
#include <set>
#include <string>
#include <vector>

#include "common/custom_data/Tfrag3Data.h"
#include "common/util/FileUtil.h"
#include "common/util/Serializer.h"
#include "common/util/compress.h"

namespace {
struct BBox {
  float mn[3] = {1e30f, 1e30f, 1e30f}, mx[3] = {-1e30f, -1e30f, -1e30f};
  void add(const float p[3]) {
    for (int a = 0; a < 3; a++) {
      if (p[a] < mn[a]) mn[a] = p[a];
      if (p[a] > mx[a]) mx[a] = p[a];
    }
  }
  void print(const char* tag) const {
    printf("    %s bbox FR3=[%.2f..%.2f, %.2f..%.2f, %.2f..%.2f] m=[%.3f..%.3f, %.3f..%.3f, "
           "%.3f..%.3f] span_m=(%.3f, %.3f, %.3f)\n",
           tag, mn[0], mx[0], mn[1], mx[1], mn[2], mx[2], mn[0] / 4096, mx[0] / 4096,
           mn[1] / 4096, mx[1] / 4096, mn[2] / 4096, mx[2] / 4096, (mx[0] - mn[0]) / 4096,
           (mx[1] - mn[1]) / 4096, (mx[2] - mn[2]) / 4096);
  }
};
}  // namespace

int main(int argc, char** argv) {
  if (argc < 2) {
    fprintf(stderr, "usage: merc_effect_probe <file.fr3> [model-name ...]\n");
    return 2;
  }
  auto data = file_util::read_binary_file(std::string(argv[1]));
  auto decomp = compression::decompress_zstd(data.data(), data.size());
  tfrag3::Level lev;
  Serializer ser(decomp.data(), decomp.size());
  lev.serialize(ser);
  const auto& mg = lev.merc_data;

  std::set<std::string> want;
  for (int i = 2; i < argc; i++) want.insert(argv[i]);

  for (const auto& m : mg.models) {
    if (!want.empty() && !want.count(m.name)) continue;
    printf("MODEL %s max_bones(field)=%u effects=%zu\n", m.name.c_str(), m.max_bones,
           m.effects.size());
    std::set<u32> model_group_refs;  // group verts referenced by chosen draws
    u64 m_chosen_draws = 0, m_windows = 0, m_degen = 0;

    for (size_t ei = 0; ei < m.effects.size(); ei++) {
      const auto& e = m.effects[ei];
      printf("  effect %zu: has_mod_draw=%d has_envmap=%d envmap_texture=%u all_draws=%zu "
             "fix_draws=%zu mod_draws=%zu mod_verts=%zu blerc_float=%zu blerc_int=%zu\n",
             ei, (int)e.has_mod_draw, (int)e.has_envmap, e.envmap_texture, e.all_draws.size(),
             e.mod.fix_draw.size(), e.mod.mod_draw.size(), e.mod.vertices.size(),
             e.mod.blerc.float_data.size(), e.mod.blerc.int_data.size());

      auto windows = [&](const tfrag3::MercDraw& d, u64& w, u64& dg) {
        w = dg = 0;
        for (u32 i = 2; i < d.index_count; i++) {
          u32 a = mg.indices[d.first_index + i];
          u32 b = mg.indices[d.first_index + i - 1];
          u32 c = mg.indices[d.first_index + i - 2];
          if (a == UINT32_MAX || b == UINT32_MAX || c == UINT32_MAX) continue;
          w++;
          if (a == b || b == c || a == c) dg++;
        }
      };
      auto report_set = [&](const char* kind, const std::vector<tfrag3::MercDraw>& ds,
                            const std::vector<tfrag3::MercVertex>& src, bool mod_space) {
        if (ds.empty()) return;
        BBox bb;
        std::set<u32> refs;
        std::set<s32> texs;
        u64 w = 0, dg = 0, tris_field = 0;
        int eyes = 0;
        for (const auto& d : ds) {
          u64 dw, dd;
          windows(d, dw, dd);
          w += dw;
          dg += dd;
          tris_field += d.num_triangles;
          texs.insert(d.tree_tex_id);
          if (d.eye_id != 0xff) eyes++;
          for (u32 i = 0; i < d.index_count; i++) {
            u32 gi = mg.indices[d.first_index + i];
            if (gi == UINT32_MAX || gi >= src.size() || refs.count(gi)) continue;
            refs.insert(gi);
            bb.add(src[gi].pos);
          }
        }
        printf("    %s: draws=%zu windows=%llu degenerate=%llu num_triangles_field_sum=%llu "
               "distinct_verts=%zu eye_draws=%d tex_ids=",
               kind, ds.size(), (unsigned long long)w, (unsigned long long)dg,
               (unsigned long long)tris_field, refs.size(), eyes);
        bool first = true;
        for (s32 t : texs) {
          printf("%s%d", first ? "" : ",", t);
          first = false;
        }
        printf("\n");
        bb.print(kind);
        if (!mod_space)
          for (u32 r : refs) model_group_refs.insert(r);
        m_chosen_draws += ds.size();
        m_windows += w;
        m_degen += dg;
      };

      // The unsplit all_draws of a mod effect (group space) — what the
      // Merc2 rule REPLACES. Reported for accounting only.
      if (e.has_mod_draw) {
        BBox bb;
        std::set<u32> refs;
        u64 w = 0, dg = 0;
        for (const auto& d : e.all_draws) {
          u64 dw, dd;
          windows(d, dw, dd);
          w += dw;
          dg += dd;
          for (u32 i = 0; i < d.index_count; i++) {
            u32 gi = mg.indices[d.first_index + i];
            if (gi == UINT32_MAX || gi >= mg.vertices.size() || refs.count(gi)) continue;
            refs.insert(gi);
            bb.add(mg.vertices[gi].pos);
          }
        }
        printf("    all_draws(UNUSED by chosen rule): draws=%zu windows=%llu degenerate=%llu "
               "distinct_group_verts=%zu\n",
               e.all_draws.size(), (unsigned long long)w, (unsigned long long)dg, refs.size());
        bb.print("all_draws(UNUSED)");
        report_set("fix", e.mod.fix_draw, mg.vertices, false);
        report_set("mod", e.mod.mod_draw, e.mod.vertices, true);
      } else {
        report_set("all", e.all_draws, mg.vertices, false);
      }
    }
    printf("  MODEL TOTAL chosen: draws=%llu windows=%llu degenerate=%llu "
           "distinct_group_verts_referenced=%zu\n",
           (unsigned long long)m_chosen_draws, (unsigned long long)m_windows,
           (unsigned long long)m_degen, model_group_refs.size());

    // Reproduce merc_inspect's touched-vertex count exactly: it scans
    // all_draws + fix_draw + mod_draw and reads EVERY index as a group
    // index (mod indices included). Decompose its union into the parts
    // that are real (all/fix group refs) vs spurious (mod-space indices
    // landing on other models' group verts).
    std::set<u32> inspect_touched, mod_as_group;
    auto scan_as_group = [&](const tfrag3::MercDraw& d, bool is_mod) {
      for (u32 i = 0; i < d.index_count; i++) {
        u32 gi = mg.indices[d.first_index + i];
        if (gi >= mg.vertices.size()) continue;
        inspect_touched.insert(gi);
        if (is_mod) mod_as_group.insert(gi);
      }
    };
    std::set<u32> all_refs;
    for (const auto& e : m.effects) {
      for (const auto& d : e.all_draws) {
        scan_as_group(d, false);
        for (u32 i = 0; i < d.index_count; i++) {
          u32 gi = mg.indices[d.first_index + i];
          if (gi < mg.vertices.size()) all_refs.insert(gi);
        }
      }
      for (const auto& d : e.mod.fix_draw) scan_as_group(d, false);
      for (const auto& d : e.mod.mod_draw) scan_as_group(d, true);
    }
    size_t spurious_only = 0;
    for (u32 gi : mod_as_group)
      if (!all_refs.count(gi) && !model_group_refs.count(gi)) spurious_only++;
    printf("  INSPECT-RECON: inspect_touched=%zu all_draws_group_refs=%zu "
           "mod_indices_read_as_group=%zu spurious_only=%zu\n",
           inspect_touched.size(), all_refs.size(), mod_as_group.size(), spurious_only);
  }
  return 0;
}
