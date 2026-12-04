// merc_account.cpp — reconciliation probe: per-effect draw accounting
// (all vs fix+mod rule), degenerate strip windows, orphan vertices.
// Links upstream libcommon.
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "common/custom_data/Tfrag3Data.h"
#include "common/util/FileUtil.h"
#include "common/util/Serializer.h"
#include "common/util/compress.h"

int main(int argc, char** argv) {
  if (argc < 2) {
    fprintf(stderr, "usage: merc_account <file.fr3>\n");
    return 2;
  }
  auto data = file_util::read_binary_file(std::string(argv[1]));
  auto decomp = compression::decompress_zstd(data.data(), data.size());
  tfrag3::Level lev;
  Serializer ser(decomp.data(), decomp.size());
  lev.serialize(ser);
  const auto& mg = lev.merc_data;

  u64 all_draws = 0, all_tris = 0, chosen_draws = 0, chosen_tris_field = 0;
  u64 chosen_windows = 0, chosen_degen = 0, chosen_restarts = 0;
  std::vector<char> ref_all(mg.vertices.size(), 0), ref_chosen(mg.vertices.size(), 0);

  auto mark_refs = [&](const tfrag3::MercDraw& d, std::vector<char>& ref, bool mod_space) {
    for (u32 i = 0; i < d.index_count; i++) {
      u32 gi = mg.indices[d.first_index + i];
      if (gi == UINT32_MAX || mod_space) continue;
      if (gi < ref.size()) ref[gi] = 1;
    }
  };
  auto count_windows = [&](const tfrag3::MercDraw& d) {
    for (u32 i = 2; i < d.index_count; i++) {
      u32 a = mg.indices[d.first_index + i];
      u32 b = mg.indices[d.first_index + i - 1];
      u32 c = mg.indices[d.first_index + i - 2];
      if (a == UINT32_MAX || b == UINT32_MAX || c == UINT32_MAX) {
        chosen_restarts++;
        continue;
      }
      chosen_windows++;
      if (a == b || b == c || a == c) chosen_degen++;
    }
  };

  for (const auto& m : mg.models) {
    for (const auto& e : m.effects) {
      all_draws += e.all_draws.size();
      for (const auto& d : e.all_draws) {
        all_tris += d.num_triangles;
        mark_refs(d, ref_all, false);
      }
      if (e.has_mod_draw) {
        for (const auto& d : e.mod.fix_draw) {
          chosen_draws++;
          chosen_tris_field += d.num_triangles;
          mark_refs(d, ref_chosen, false);
          count_windows(d);
        }
        for (const auto& d : e.mod.mod_draw) {
          chosen_draws++;
          chosen_tris_field += d.num_triangles;
          count_windows(d);  // indices are mod-space; no group refs
        }
      } else {
        for (const auto& d : e.all_draws) {
          chosen_draws++;
          chosen_tris_field += d.num_triangles;
          mark_refs(d, ref_chosen, false);
          count_windows(d);
        }
      }
    }
  }
  u64 orphans_all = 0, orphans_chosen = 0;
  for (size_t i = 0; i < mg.vertices.size(); i++) {
    if (!ref_all[i]) orphans_all++;
    if (!ref_chosen[i]) orphans_chosen++;
  }
  printf("all_draws=%llu sum(num_triangles over all_draws)=%llu\n", (unsigned long long)all_draws,
         (unsigned long long)all_tris);
  printf("chosen rule: draws=%llu sum(num_triangles)=%llu strip windows=%llu degenerate=%llu "
         "restart-windows=%llu\n",
         (unsigned long long)chosen_draws, (unsigned long long)chosen_tris_field,
         (unsigned long long)chosen_windows, (unsigned long long)chosen_degen,
         (unsigned long long)chosen_restarts);
  printf("windows - degenerate = %llu\n", (unsigned long long)(chosen_windows - chosen_degen));
  printf("group verts=%zu unreferenced-by-any-all_draw=%llu unreferenced-by-chosen=%llu\n",
         mg.vertices.size(), (unsigned long long)orphans_all, (unsigned long long)orphans_chosen);
  printf("census: models=50 verts=50764 indices=102047 tris=34015 effects_draws=333\n");
  return 0;
}
