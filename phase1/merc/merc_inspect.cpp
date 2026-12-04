// merc_inspect.cpp — Phase 1 animation lane: census + bind-pose probe
// for the merc layer of an FR3 level. Prints per-model: name, effects,
// draws, verts, tris, max_bones, raw-position bounding box (the bind
// pose test: if identity bone matrices reproduce a coherent model,
// raw positions ARE the bind pose), and the matrix-index histogram.
// Original code written for this project; links upstream libcommon.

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
  if (argc < 2) {
    fprintf(stderr, "usage: merc_inspect <file.fr3>\n");
    return 2;
  }
  auto data = file_util::read_binary_file(std::string(argv[1]));
  auto decomp = compression::decompress_zstd(data.data(), data.size());
  tfrag3::Level lev;
  Serializer ser(decomp.data(), decomp.size());
  lev.serialize(ser);

  const auto& mg = lev.merc_data;
  printf("level=%s merc: verts=%zu indices=%zu models=%zu\n", lev.level_name.c_str(),
         mg.vertices.size(), mg.indices.size(), mg.models.size());

  // Global vertex ranges per model are implicit: draws reference the
  // shared index buffer; a model's verts are those its draws touch.
  u64 tot_tris = 0;
  for (size_t mi = 0; mi < mg.models.size(); mi++) {
    const auto& m = mg.models[mi];
    u32 draws = 0, idx = 0, tris = 0;
    std::map<int, int> mat_hist;
    float mn[3] = {1e30f, 1e30f, 1e30f}, mx[3] = {-1e30f, -1e30f, -1e30f};
    std::vector<char> touched(mg.vertices.size(), 0);
    auto scan_draw = [&](const tfrag3::MercDraw& d) {
      draws++;
      idx += d.index_count;
      tris += d.num_triangles;
      for (u32 i = 0; i < d.index_count; i++) {
        u32 vi = mg.indices[d.first_index + i];
        if (vi >= mg.vertices.size() || touched[vi]) continue;
        touched[vi] = 1;
        const auto& v = mg.vertices[vi];
        for (int a = 0; a < 3; a++) {
          if (v.pos[a] < mn[a]) mn[a] = v.pos[a];
          if (v.pos[a] > mx[a]) mx[a] = v.pos[a];
        }
        // primary matrix = the one with the largest weight
        int best = 0;
        float bw = -1;
        float w[4] = {v.weights[0], v.weights[1], v.weights[2],
                      1.0f - v.weights[0] - v.weights[1] - v.weights[2]};
        for (int k = 0; k < 3; k++)
          if (w[k] > bw) { bw = w[k]; best = v.mats[k]; }
        if (bw < 0.99f) mat_hist[-1]++;  // blended vertex
        mat_hist[best]++;
      }
    };
    for (const auto& e : m.effects) {
      for (const auto& d : e.all_draws) scan_draw(d);
      for (const auto& d : e.mod.fix_draw) scan_draw(d);
      for (const auto& d : e.mod.mod_draw) scan_draw(d);
    }
    u32 nverts = 0;
    for (char t : touched) nverts += t;
    tot_tris += tris;
    printf("model %2zu name=%-28s bones=%3u effects=%zu draws=%3u verts=%6u tris=%6u "
           "bbox=[%.2f..%.2f, %.2f..%.2f, %.2f..%.2f] size=(%.2f, %.2f, %.2f) mats_used=%zu blended=%d\n",
           mi, m.name.c_str(), m.max_bones, m.effects.size(), draws, nverts, tris,
           mn[0], mx[0], mn[1], mx[1], mn[2], mx[2], mx[0] - mn[0], mx[1] - mn[1],
           mx[2] - mn[2], mat_hist.size(), mat_hist.count(-1) ? mat_hist.at(-1) : 0);
  }
  printf("total tris (draw-counted) = %llu\n", (unsigned long long)tot_tris);
  return 0;
}
