// merc_cluster.cpp — per-primary-matrix vertex cluster stats for one
// merc model: decides whether FR3 merc positions live in one model
// space (clusters at body-part locations) or in per-bone local space
// (clusters centred near origin). Links upstream libcommon.
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>

#include "common/custom_data/Tfrag3Data.h"
#include "common/util/FileUtil.h"
#include "common/util/Serializer.h"
#include "common/util/compress.h"

int main(int argc, char** argv) {
  if (argc < 3) {
    fprintf(stderr, "usage: merc_cluster <file.fr3> <model-name-substr>\n");
    return 2;
  }
  auto data = file_util::read_binary_file(std::string(argv[1]));
  auto decomp = compression::decompress_zstd(data.data(), data.size());
  tfrag3::Level lev;
  Serializer ser(decomp.data(), decomp.size());
  lev.serialize(ser);
  const auto& mg = lev.merc_data;

  for (const auto& m : mg.models) {
    if (m.name.find(argv[2]) == std::string::npos) continue;
    struct Cl {
      float mn[3] = {1e30f, 1e30f, 1e30f}, mx[3] = {-1e30f, -1e30f, -1e30f};
      double sum[3] = {0, 0, 0};
      int n = 0;
    };
    std::map<int, Cl> cl;
    std::vector<char> touched(mg.vertices.size(), 0);
    auto scan = [&](const tfrag3::MercDraw& d) {
      for (u32 i = 0; i < d.index_count; i++) {
        u32 vi = mg.indices[d.first_index + i];
        if (vi >= mg.vertices.size() || touched[vi]) continue;
        touched[vi] = 1;
        const auto& v = mg.vertices[vi];
        int best = 0;
        float bw = -1;
        for (int k = 0; k < 3; k++)
          if (v.weights[k] > bw) { bw = v.weights[k]; best = v.mats[k]; }
        auto& c = cl[best];
        c.n++;
        for (int a = 0; a < 3; a++) {
          if (v.pos[a] < c.mn[a]) c.mn[a] = v.pos[a];
          if (v.pos[a] > c.mx[a]) c.mx[a] = v.pos[a];
          c.sum[a] += v.pos[a];
        }
      }
    };
    for (const auto& e : m.effects) {
      if (e.has_mod_draw) {
        for (const auto& d : e.mod.fix_draw) scan(d);
        for (const auto& d : e.mod.mod_draw) scan(d);
      } else {
        for (const auto& d : e.all_draws) scan(d);
      }
    }
    printf("model %s bones=%u\n", m.name.c_str(), m.max_bones);
    for (auto& [mat, c] : cl) {
      printf("  mat %2d n=%5d centre=(%8.0f,%8.0f,%8.0f) size=(%6.0f,%6.0f,%6.0f)\n", mat,
             c.n, c.sum[0] / c.n, c.sum[1] / c.n, c.sum[2] / c.n, c.mx[0] - c.mn[0],
             c.mx[1] - c.mn[1], c.mx[2] - c.mn[2]);
    }
  }
  return 0;
}
