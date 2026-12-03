// fr3_inspect.cpp — Phase 0 census tool (Jak 1 New 3DS port research).
// Parses an OpenGOAL .fr3 file with upstream's own tfrag3 code and prints
// exact counts the extractor log's kB table cannot separate:
// StripDraws, VisGroups, VertexRuns, triangles, vertices, textures.
// Original code written for this project; links upstream libcommon (GPL-3,
// same licence family as the jak-project it inspects).

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "common/custom_data/Tfrag3Data.h"
#include "common/util/FileUtil.h"
#include "common/util/Serializer.h"
#include "common/util/compress.h"

namespace {

struct CatTotals {
  u64 draws = 0;
  u64 vis_groups = 0;
  u64 runs = 0;
  u64 tris = 0;
  u64 tris_vis = 0;  // cross-check: sum of VisGroup::num_tris
  u64 plain_indices = 0;
};

void accum_stripdraws(const std::vector<tfrag3::StripDraw>& draws, CatTotals& t) {
  for (const auto& d : draws) {
    t.draws++;
    t.vis_groups += d.vis_groups.size();
    t.runs += d.runs.size();
    t.tris += d.num_triangles;
    t.plain_indices += d.plain_indices.size();
    for (const auto& vg : d.vis_groups) {
      t.tris_vis += vg.num_tris;
    }
  }
}

void print_cat(const char* name, const CatTotals& t) {
  printf("  %-22s draws=%-6llu visgroups=%-7llu runs=%-7llu tris=%-8llu tris_vis=%-8llu "
         "plain_idx=%llu\n",
         name, (unsigned long long)t.draws, (unsigned long long)t.vis_groups,
         (unsigned long long)t.runs, (unsigned long long)t.tris,
         (unsigned long long)t.tris_vis, (unsigned long long)t.plain_indices);
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 2) {
    fprintf(stderr, "usage: fr3_inspect <file.fr3> [--textures]\n");
    return 2;
  }
  bool want_textures = argc > 2 && std::string(argv[2]) == "--textures";

  auto data = file_util::read_binary_file(std::string(argv[1]));
  auto decomp = compression::decompress_zstd(data.data(), data.size());
  tfrag3::Level lev;
  Serializer ser(decomp.data(), decomp.size());
  lev.serialize(ser);

  printf("level=%s uncompressed=%zu compressed=%zu\n", lev.level_name.c_str(), decomp.size(),
         data.size());

  // Textures
  u64 tex_bytes = 0;
  u32 max_dim = 0;
  for (const auto& t : lev.textures) {
    tex_bytes += t.data.size() * 4;
    max_dim = std::max<u32>(max_dim, std::max(t.w, t.h));
  }
  u64 itex_bytes = 0;
  for (const auto& t : lev.index_textures) {
    itex_bytes += t.index_data.size() + 256 * 4;
  }
  printf("  textures=%zu bytes=%llu max_dim=%u index_textures=%zu index_bytes=%llu\n",
         lev.textures.size(), (unsigned long long)tex_bytes, max_dim, lev.index_textures.size(),
         (unsigned long long)itex_bytes);
  if (want_textures) {
    for (const auto& t : lev.textures) {
      printf("    tex %-28s %4ux%-4u words=%zu pool=%d\n", t.debug_tpage_name.c_str(), t.w, t.h,
             t.data.size(), (int)t.load_to_pool);
    }
    for (const auto& t : lev.index_textures) {
      printf("    itex %-27s %4ux%-4u idx_bytes=%zu\n", t.tpage_name.c_str(), t.w, t.h,
             t.index_data.size());
    }
  }

  CatTotals grand;
  u64 total_verts = 0;

  // Tfrag trees (3 geoms)
  for (size_t g = 0; g < lev.tfrag_trees.size(); g++) {
    CatTotals t;
    u64 verts = 0, bvh_nodes = 0;
    for (const auto& tree : lev.tfrag_trees[g]) {
      accum_stripdraws(tree.draws, t);
      verts += tree.packed_vertices.vertices.size();
      bvh_nodes += tree.bvh.vis_nodes.size();
    }
    char name[64];
    snprintf(name, sizeof(name), "tfrag[geo%zu]", g);
    print_cat(name, t);
    printf("    verts=%llu bvh_nodes=%llu trees=%zu\n", (unsigned long long)verts,
           (unsigned long long)bvh_nodes, lev.tfrag_trees[g].size());
    grand.draws += t.draws; grand.vis_groups += t.vis_groups; grand.runs += t.runs;
    grand.tris += t.tris; grand.tris_vis += t.tris_vis; grand.plain_indices += t.plain_indices;
    total_verts += verts;
  }

  // Tie trees (4 geoms)
  for (size_t g = 0; g < lev.tie_trees.size(); g++) {
    CatTotals t;
    u64 verts = 0, matrices = 0, mgroups = 0, wind_draws = 0, wind_groups = 0, wind_tris = 0;
    for (const auto& tree : lev.tie_trees[g]) {
      accum_stripdraws(tree.static_draws, t);
      verts += tree.packed_vertices.vertices.size();
      matrices += tree.packed_vertices.matrices.size();
      mgroups += tree.packed_vertices.matrix_groups.size();
      for (const auto& wd : tree.instanced_wind_draws) {
        wind_draws++;
        wind_groups += wd.instance_groups.size();
        wind_tris += wd.num_triangles;
      }
    }
    char name[64];
    snprintf(name, sizeof(name), "tie[geo%zu]", g);
    print_cat(name, t);
    printf("    verts=%llu matrices=%llu matrix_groups=%llu wind_draws=%llu wind_inst_groups=%llu "
           "wind_tris=%llu trees=%zu\n",
           (unsigned long long)verts, (unsigned long long)matrices, (unsigned long long)mgroups,
           (unsigned long long)wind_draws, (unsigned long long)wind_groups,
           (unsigned long long)wind_tris, lev.tie_trees[g].size());
    grand.draws += t.draws; grand.vis_groups += t.vis_groups; grand.runs += t.runs;
    grand.tris += t.tris; grand.tris_vis += t.tris_vis; grand.plain_indices += t.plain_indices;
    total_verts += verts;
  }

  // Shrub
  {
    CatTotals t;
    u64 verts = 0, idx = 0, tris = 0;
    for (const auto& tree : lev.shrub_trees) {
      t.draws += tree.static_draws.size();
      verts += tree.packed_vertices.vertices.size();
      idx += tree.indices.size();
      for (const auto& d : tree.static_draws) {
        tris += d.num_triangles;
      }
    }
    t.tris = tris;
    print_cat("shrub", t);
    printf("    verts=%llu indices=%llu trees=%zu\n", (unsigned long long)verts,
           (unsigned long long)idx, lev.shrub_trees.size());
    grand.draws += t.draws; grand.tris += t.tris;
    total_verts += verts;
  }

  // Hfrag
  printf("  hfrag                  verts=%zu indices=%zu corners=%zu buckets=%zu\n",
         lev.hfrag.vertices.size(), lev.hfrag.indices.size(), lev.hfrag.corners.size(),
         lev.hfrag.buckets.size());

  // Merc
  {
    u64 mdraws = 0;
    for (const auto& m : lev.merc_data.models) {
      for (const auto& e : m.effects) {
        mdraws += e.all_draws.size();
      }
    }
    printf("  merc                   models=%zu effects_draws=%llu verts=%zu indices=%zu "
           "tris=%zu\n",
           lev.merc_data.models.size(), (unsigned long long)mdraws, lev.merc_data.vertices.size(),
           lev.merc_data.indices.size(), lev.merc_data.indices.size() / 3);
  }

  // Collision
  printf("  collision              verts=%zu\n", lev.collision.vertices.size());

  printf("  TOTAL                  draws=%llu visgroups=%llu runs=%llu tris=%llu tris_vis=%llu "
         "bg_verts=%llu\n",
         (unsigned long long)grand.draws, (unsigned long long)grand.vis_groups,
         (unsigned long long)grand.runs, (unsigned long long)grand.tris,
         (unsigned long long)grand.tris_vis, (unsigned long long)total_verts);
  return 0;
}
