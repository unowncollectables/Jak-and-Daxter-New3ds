// Self-test for fr3_to_bg3 and the BG3 runtime core.
//
// Builds synthetic levels with OpenGOAL's own tfrag3 types, writes them with
// OpenGOAL's own serializer and zstd wrapper exactly as its extractor does,
// converts them, then checks the result against independent references:
//  - triangles: OpenGOAL's TfragTree::unpack() index stream read with
//    OpenGL triangle-strip rules, compared by vertex attributes per
//    visibility group, mode and texture;
//  - textures: level 0 decoded back from PICA tiles, and level 1 against a
//    separately written box filter;
//  - time of day: a verbatim copy of OpenGOAL's interp_time_of_day_slow;
//  - culling: OpenGOAL's sphere_in_view_ref arithmetic;
//  - detail level: a lane-by-lane model of draw-inline-array-tfrag's
//    compare-and-branch code (game/mips2c/jak1_functions/tfrag.cpp).

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <sys/mman.h>
#include <random>
#include <string>
#include <tuple>
#include <vector>

#include "common/custom_data/Tfrag3Data.h"
#include "common/util/Serializer.h"
#include "common/util/compress.h"

extern "C" {
#include "bg3_runtime.h"
}
#include "tie_lod.h"

extern uint64_t g_texture_bytes;
extern uint32_t g_chunk_bytes;
std::vector<uint8_t> convert_level(const tfrag3::Level& lev, const std::string& name, bool report,
                                   int tie_geos);
tfrag3::Level load_fr3(const std::string& path);

namespace {

int g_fail = 0;
#define CHECK(c)                                                    \
  do {                                                              \
    if (!(c)) {                                                     \
      printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c);            \
      g_fail++;                                                     \
    }                                                               \
  } while (0)

std::mt19937 rng(1234);
uint32_t rnd(uint32_t n) {
  return rng() % n;
}

tfrag3::Texture make_texture(int w, int h, bool cutout) {
  tfrag3::Texture t;
  t.w = w;
  t.h = h;
  t.combo_id = rng();
  t.debug_name = "tex" + std::to_string(w) + "x" + std::to_string(h);
  for (int i = 0; i < w * h; i++) {
    uint32_t a = cutout ? (rnd(3) ? 0x80 : 0) : 0x80;
    t.data.push_back(rnd(256) | (rnd(256) << 8) | (rnd(256) << 16) | (a << 24));
  }
  return t;
}

tfrag3::TfragTree make_tree(int nverts, int ndraws, int ntex, int nnodes, int colors,
                            tfrag3::TFragmentTreeKind kind, bool sweep = false) {
  uint32_t next = 0;  // with sweep, runs walk the whole vertex range in order
  tfrag3::TfragTree t;
  t.kind = kind;
  t.use_strips = true;
  t.packed_vertices.cluster_origins.push_back({300, 300, 300});
  t.packed_vertices.cluster_origins.push_back({301, 300, 299});
  for (int i = 0; i < nverts; i++) {
    tfrag3::PackedTfragVertices::Vertex v;
    v.xoff = rnd(65536);
    v.yoff = rnd(65536);
    v.zoff = rnd(65536);
    v.cluster_idx = rnd(2);
    v.s = (int16_t)(rnd(65536) - 32768);
    v.t = (int16_t)(rnd(65536) - 32768);
    v.color_index = rnd(colors);
    t.packed_vertices.vertices.push_back(v);
  }
  for (int d = 0; d < ndraws; d++) {
    tfrag3::StripDraw sd;
    sd.mode.as_int() = rng() & 0x07ffffff;
    sd.tree_tex_id = d == 0 && ntex ? -1 : (int)rnd(ntex);  // first draw: animated slot
    int ngroups = 1 + rnd(6);
    for (int g = 0; g < ngroups; g++) {
      tfrag3::StripDraw::VisGroup vg;
      vg.vis_idx_in_pc_bvh = rnd(5) == 0 ? 0xffff : rnd(nnodes);
      int nruns = 1 + rnd(4);
      uint32_t inds = 0;
      for (int r = 0; r < nruns; r++) {
        tfrag3::StripDraw::VertexRun run;
        run.length = sweep ? 200 + rnd(56) : 3 + rnd(12);
        if (sweep) {
          if (next + run.length > (uint32_t)nverts) next = 0;
          run.vertex0 = next;
          next += run.length - 2;
        } else {
          run.vertex0 = rnd(nverts - run.length);
        }
        sd.runs.push_back(run);
        inds += run.length + 1;  // + restart
        vg.num_tris += run.length - 2;
      }
      vg.num_inds = inds;
      sd.vis_groups.push_back(vg);
    }
    // plain indices: a strip stream with restarts, owned by a final group
    tfrag3::StripDraw::VisGroup pg;
    pg.vis_idx_in_pc_bvh = rnd(nnodes);
    int plain_strips = rnd(3);
    for (int s = 0; s < plain_strips; s++) {
      int len = 3 + rnd(6);
      for (int k = 0; k < len; k++) {
        // include a degenerate repeat now and then
        uint32_t v = rnd(nverts);
        sd.plain_indices.push_back(v);
        if (rnd(7) == 0) sd.plain_indices.push_back(v);
      }
      sd.plain_indices.push_back(UINT32_MAX);
    }
    pg.num_inds = sd.plain_indices.size();
    if (pg.num_inds) sd.vis_groups.push_back(pg);
    t.draws.push_back(sd);
  }
  for (int n = 0; n < nnodes; n++) {
    tfrag3::VisNode vn;
    vn.bsphere = math::Vector4f((float)rnd(200000), (float)rnd(20000), (float)rnd(200000),
                                1000.f + rnd(40000));
    vn.my_id = n;
    vn.child_id = n + 1;
    vn.num_kids = 1;
    vn.flags = 0;
    t.bvh.vis_nodes.push_back(vn);
  }
  t.bvh.first_root = 0;
  t.bvh.num_roots = 1;
  t.colors.color_count = colors;
  t.colors.data.resize(((colors + 3) / 4) * 128);
  for (auto& b : t.colors.data) b = rnd(256);
  return t;
}

// A tie tree: prototype vertices placed by instance matrices (matrix
// groups), static draws split into categories, as OpenGOAL's extractor
// writes them.
tfrag3::TieTree make_tie_tree(int nnodes, int colors, int ntex) {
  tfrag3::TieTree t;
  t.use_strips = true;
  int nproto = 400;
  for (int i = 0; i < nproto; i++) {
    tfrag3::PackedTieVertices::Vertex v{};
    v.x = (float)((int)rnd(20000) - 10000);
    v.y = (float)((int)rnd(20000) - 10000);
    v.z = (float)((int)rnd(20000) - 10000);
    v.s = (float)((int)rnd(4000) - 2000) / 300.f;  // not on a 1/1024 grid
    v.t = (float)((int)rnd(4000) - 2000) / 300.f;
    {  // unit normals in s8, as the game stores them
      float a = (float)((int)rnd(2001) - 1000), b = (float)((int)rnd(2001) - 1000),
            c = (float)((int)rnd(2001) - 1000) + 0.5f;
      float l = std::sqrt(a * a + b * b + c * c);
      v.nx = (int8_t)std::lround(a / l * 125.f);
      v.ny = (int8_t)std::lround(b / l * 125.f);
      v.nz = (int8_t)std::lround(c / l * 125.f);
    }
    v.r = (uint8_t)rnd(256);
    v.g = (uint8_t)rnd(256);
    v.b = (uint8_t)rnd(256);
    v.a = (uint8_t)rnd(256);
    t.packed_vertices.vertices.push_back(v);
  }
  for (int m = 0; m < 6; m++) {
    std::array<math::Vector4f, 4> mat;
    for (int r = 0; r < 3; r++)
      mat[r] = math::Vector4f((float)((int)rnd(200) - 100) / 100.f, (float)((int)rnd(200) - 100) / 100.f,
                              (float)((int)rnd(200) - 100) / 100.f, 0.f);
    mat[3] = math::Vector4f((float)rnd(400000), (float)rnd(40000), (float)rnd(400000), 1.f);
    t.packed_vertices.matrices.push_back(mat);
  }
  // groups: one untransformed, the rest placed by matrices
  uint32_t total = 0;
  for (int g = 0; g < 8; g++) {
    tfrag3::PackedTieVertices::MatrixGroup mg;
    mg.matrix_idx = g == 0 ? -1 : (int)rnd(6);
    mg.start_vert = rnd(nproto - 60);
    mg.end_vert = mg.start_vert + 20 + rnd(40);
    mg.has_normals = g % 3 == 1;
    t.packed_vertices.matrix_groups.push_back(mg);
    total += mg.end_vert - mg.start_vert;
  }
  for (uint32_t i = 0; i < total; i++) t.packed_vertices.color_indices.push_back(rnd(colors));
  // static draws, categories 0 (normal), 1 (trans), 3 (normal envmap), 6..8 (envmap 2nd)
  int per_cat[tfrag3::kNumTieCategories] = {6, 3, 0, 2, 0, 0, 2, 1, 1};
  t.category_draw_indices[0] = 0;
  for (int c = 0; c < tfrag3::kNumTieCategories; c++) {
    for (int k = 0; k < per_cat[c]; k++) {
      tfrag3::StripDraw sd;
      sd.mode.as_int() = rng() & 0x07ffffff;
      sd.tree_tex_id = (int)rnd(ntex);
      int ngroups = 1 + rnd(4);
      for (int gi = 0; gi < ngroups; gi++) {
        tfrag3::StripDraw::VisGroup vg;
        vg.vis_idx_in_pc_bvh = rnd(nnodes);
        vg.tie_proto_idx = rnd(50);
        uint32_t inds = 0;
        int nruns = 1 + rnd(3);
        for (int r = 0; r < nruns; r++) {
          tfrag3::StripDraw::VertexRun run;
          run.length = 3 + rnd(10);
          run.vertex0 = rnd(total - run.length);
          sd.runs.push_back(run);
          inds += run.length + 1;
        }
        vg.num_inds = inds;
        sd.vis_groups.push_back(vg);
      }
      t.static_draws.push_back(sd);
    }
    t.category_draw_indices[c + 1] = t.static_draws.size();
  }
  for (int n = 0; n < nnodes; n++) {
    tfrag3::VisNode vn;
    vn.bsphere = math::Vector4f((float)rnd(400000), (float)rnd(40000), (float)rnd(400000), 2000.f);
    vn.my_id = n;
    t.bvh.vis_nodes.push_back(vn);
  }
  // wind: instances over the untransformed group's vertices (the first
  // group, matrix -1, unpacks first), strips with restarts per group
  {
    const uint32_t g0 = t.packed_vertices.matrix_groups[0].end_vert -
                        t.packed_vertices.matrix_groups[0].start_vert;
    for (int i = 0; i < 5; i++) {
      tfrag3::TieWindInstance wi;
      for (int c = 0; c < 3; c++)
        wi.matrix[c] = math::Vector4f((float)((int)rnd(200) - 100) / 100.f, (float)((int)rnd(200) - 100) / 100.f,
                                      (float)((int)rnd(200) - 100) / 100.f, 0.f);
      wi.matrix[3] = math::Vector4f((float)rnd(400000), (float)rnd(40000), (float)rnd(400000), 1.f);
      wi.wind_idx = (uint16_t)rnd(20);
      wi.stiffness = (float)rnd(1000) / 1000.f;
      t.wind_instance_info.push_back(wi);
    }
    for (int d = 0; d < 2; d++) {
      tfrag3::InstancedStripDraw wd;
      wd.mode.as_int() = rng() & 0x07ffffff;
      wd.tree_tex_id = (int)rnd(ntex);
      for (int gi = 0; gi < 4; gi++) {
        tfrag3::InstancedStripDraw::InstanceGroup ig;
        ig.instance_idx = rnd(5);
        ig.vis_idx = gi == 3 ? 0xffffffffu : rnd(nnodes);
        size_t before = wd.vertex_index_stream.size();
        int n = 4 + rnd(12);
        for (int k = 0; k < n; k++) {
          if (k && rnd(7) == 0) wd.vertex_index_stream.push_back(UINT32_MAX);
          wd.vertex_index_stream.push_back(rnd(g0));
        }
        wd.vertex_index_stream.push_back(UINT32_MAX);
        ig.num = (uint32_t)(wd.vertex_index_stream.size() - before);
        wd.instance_groups.push_back(ig);
      }
      t.instanced_wind_draws.push_back(wd);
    }
  }
  t.colors.color_count = colors;
  t.colors.data.resize(((colors + 3) / 4) * 128);
  for (auto& b : t.colors.data) b = rnd(256);
  return t;
}

tfrag3::ShrubTree make_shrub_tree(int colors, int ntex) {
  tfrag3::ShrubTree t;
  int nproto = 300;
  for (int i = 0; i < nproto; i++) {
    tfrag3::PackedShrubVertices::Vertex v{};
    v.x = (float)((int)rnd(8000) - 4000);
    v.y = (float)rnd(8000);
    v.z = (float)((int)rnd(8000) - 4000);
    v.s = (float)((int)rnd(16000) - 4000);  // 12-bit fraction, as in the game's files
    v.t = (float)((int)rnd(16000) - 4000);
    v.rgba[0] = rnd(256); v.rgba[1] = rnd(256); v.rgba[2] = rnd(256);
    t.packed_vertices.vertices.push_back(v);
  }
  for (int m = 0; m < 4; m++) {
    std::array<math::Vector4f, 4> mat;
    for (int r = 0; r < 3; r++)
      mat[r] = math::Vector4f(r == 0, r == 1, r == 2, 0.f);
    mat[3] = math::Vector4f((float)rnd(200000), (float)rnd(20000), (float)rnd(200000), 1.f);
    t.packed_vertices.matrices.push_back(mat);
  }
  uint32_t total = 0;
  for (int g = 0; g < 10; g++) {
    tfrag3::PackedShrubVertices::InstanceGroup ig{};
    ig.matrix_idx = rnd(4);
    ig.start_vert = rnd(nproto - 40);
    ig.end_vert = ig.start_vert + 10 + rnd(30);
    ig.color_index = rnd(colors);
    t.packed_vertices.instance_groups.push_back(ig);
    total += ig.end_vert - ig.start_vert;
  }
  t.packed_vertices.total_vertex_count = total;
  for (int d = 0; d < 7; d++) {
    tfrag3::ShrubDraw sd;
    sd.mode.as_int() = rng() & 0x07ffffff;
    sd.tree_tex_id = rnd(ntex);
    sd.first_index_index = t.indices.size();
    int strips = 1 + rnd(4);
    for (int k = 0; k < strips; k++) {
      int len = 3 + rnd(8);
      for (int q = 0; q < len; q++) t.indices.push_back(rnd(total));
      t.indices.push_back(UINT32_MAX);
    }
    sd.num_indices = t.indices.size() - sd.first_index_index;
    t.static_draws.push_back(sd);
  }
  t.time_of_day_colors.color_count = colors;
  t.time_of_day_colors.data.resize(((colors + 3) / 4) * 128);
  for (auto& b : t.time_of_day_colors.data) b = rnd(256);
  return t;
}

// Attribute key of one vertex: position (meters), st (packed) and colour index.
using VKey = std::tuple<float, float, float, int, int, int>;
using TriKey = std::tuple<int, uint32_t, int, VKey, VKey, VKey>;  // vis, mode, tex, v0..2

VKey ref_vkey(const tfrag3::TfragTree& t, uint32_t i) {
  const auto& u = t.unpacked.vertices[i];
  const auto& p = t.packed_vertices.vertices[i];
  return {u.x / 4096.f, u.y / 4096.f, u.z / 4096.f, p.s, p.t, u.color_index};
}

// Reference: OpenGOAL's own unpacked stream, OpenGL strip rules.
// Triangles in one form to compare: the smallest corner first with the winding
// kept, those with two equal corners (no area) left out, sorted.
std::vector<TriKey> tidy(std::vector<TriKey> v) {
  std::vector<TriKey> out;
  for (auto& [vis, mode, tex, a, b, c] : v) {
    if (a == b || b == c || a == c) continue;
    if (b < a && b < c) out.emplace_back(vis, mode, tex, b, c, a);
    else if (c < a && c < b) out.emplace_back(vis, mode, tex, c, a, b);
    else out.emplace_back(vis, mode, tex, a, b, c);
  }
  std::sort(out.begin(), out.end());
  return out;
}

std::vector<TriKey> reference_tris(const tfrag3::TfragTree& in) {
  tfrag3::TfragTree t = in;
  t.unpack();
  std::vector<TriKey> out;
  for (const auto& d : t.draws) {
    size_t i = d.unpacked.idx_of_first_idx_in_full_buffer;
    for (const auto& g : d.vis_groups) {
      size_t end = i + g.num_inds;
      size_t strip_start = i;
      for (size_t k = i; k <= end; k++) {
        if (k == end || t.unpacked.indices[k] == UINT32_MAX) {
          for (size_t a = strip_start; a + 2 < k; a++) {
            uint32_t v0 = t.unpacked.indices[a], v1 = t.unpacked.indices[a + 1],
                     v2 = t.unpacked.indices[a + 2];
            if (v0 == v1 || v1 == v2 || v0 == v2) continue;  // zero-area
            if ((a - strip_start) % 2) std::swap(v0, v1);     // GL odd-triangle order
            out.emplace_back(g.vis_idx_in_pc_bvh, d.mode.as_int(), d.tree_tex_id,
                             ref_vkey(t, v0), ref_vkey(t, v1), ref_vkey(t, v2));
          }
          strip_start = k + 1;
        }
      }
      i = end;
    }
  }
  return tidy(std::move(out));
}

// Reference for tie: OpenGOAL's TieTree::unpack, strip rules, texture
// coordinates quantized with the tree's scale.
std::vector<TriKey> reference_tie_tris(const tfrag3::TieTree& in, size_t d0, size_t d1, int shift) {
  tfrag3::TieTree t = in;
  t.unpack();
  // unpacked indices follow static draws in order; recompute each draw's start
  std::vector<size_t> first(t.static_draws.size());
  {
    size_t at = 0;
    for (size_t k = 0; k < t.static_draws.size(); k++) {
      first[k] = at;
      for (auto& run : t.static_draws[k].runs) at += run.length + (t.use_strips ? 1 : 0);
      at += t.static_draws[k].plain_indices.size();
    }
    if (at != t.unpacked.indices.size()) printf("tie index count differs from unpack\n");
  }
  const float k = (float)(1 << shift);
  auto key = [&](uint32_t i) -> VKey {
    const auto& u = t.unpacked.vertices[i];
    return {u.x / 4096.f, u.y / 4096.f, u.z / 4096.f, (int)std::lrint(u.s * k),
            (int)std::lrint(u.t * k), u.color_index};
  };
  std::vector<TriKey> out;
  for (size_t dk = d0; dk < d1; dk++) {
    const auto& d = t.static_draws[dk];
    size_t i = first[dk];
    for (const auto& g : d.vis_groups) {
      size_t end = i + g.num_inds, strip_start = i;
      for (size_t q = i; q <= end; q++) {
        if (q == end || t.unpacked.indices[q] == UINT32_MAX) {
          for (size_t a = strip_start; a + 2 < q; a++) {
            uint32_t v0 = t.unpacked.indices[a], v1 = t.unpacked.indices[a + 1],
                     v2 = t.unpacked.indices[a + 2];
            if (v0 == v1 || v1 == v2 || v0 == v2) continue;
            if ((a - strip_start) % 2) std::swap(v0, v1);
            out.emplace_back(g.vis_idx_in_pc_bvh, d.mode.as_int(), d.tree_tex_id, key(v0), key(v1), key(v2));
          }
          strip_start = q + 1;
        }
      }
      i = end;
    }
  }
  return tidy(std::move(out));
}

// Reference for shrub: ShrubTree::unpack, each draw's slice as a strip stream.
std::vector<TriKey> reference_shrub_tris(const tfrag3::ShrubTree& in, int shift) {
  tfrag3::ShrubTree t = in;
  t.unpack();
  const float k = (float)(1 << shift);
  auto key = [&](uint32_t i) -> VKey {
    const auto& u = t.unpacked.vertices[i];
    // shrub.vert: tex_coord.xy /= 4096
    return {u.x / 4096.f, u.y / 4096.f, u.z / 4096.f, (int)std::lrint(u.s / 4096.f * k),
            (int)std::lrint(u.t / 4096.f * k), u.color_index};
  };
  std::vector<TriKey> out;
  for (const auto& d : t.static_draws) {
    size_t a0 = d.first_index_index, end = a0 + d.num_indices, ss = a0;
    for (size_t q = a0; q <= end; q++) {
      if (q == end || t.indices[q] == UINT32_MAX) {
        for (size_t a = ss; a + 2 < q; a++) {
          uint32_t v0 = t.indices[a], v1 = t.indices[a + 1], v2 = t.indices[a + 2];
          if (v0 == v1 || v1 == v2 || v0 == v2) continue;
          if ((a - ss) % 2) std::swap(v0, v1);
          out.emplace_back(0xffff, d.mode.as_int(), (int)d.tree_tex_id, key(v0), key(v1), key(v2));
        }
        ss = q + 1;
      }
    }
  }
  return tidy(std::move(out));
}

// whole: each draw's indices in one run, as the game draws it with every
// group in view, instead of group by group (vis is then left out).
std::vector<TriKey> bg3_tris(const uint8_t* f, const Bg3Tree* t, bool whole = false) {
  std::vector<TriKey> out;
  const Bg3Segment* sg = BG3_AT(f, Bg3Segment, t->segments);
  const Bg3Draw* d = BG3_AT(f, Bg3Draw, t->draws);
  const Bg3Group* g = BG3_AT(f, Bg3Group, t->groups);
  for (uint32_t k = 0; k < t->num_draws; k++) {
    const Bg3Segment& s = sg[d[k].segment];
    const Bg3Vertex* V = BG3_AT(f, Bg3Vertex, s.verts);
    const uint16_t* C = BG3_AT(f, uint16_t, s.color_index);
    const uint16_t* I = BG3_AT(f, uint16_t, s.indices);
    uint32_t at = d[k].first_index;
    for (uint32_t j = 0; j < (whole ? 1 : d[k].num_groups); j++) {
      const Bg3Group& gg = g[d[k].first_group + j];
      const uint32_t n = whole ? d[k].num_indices : gg.num_inds;
      for (uint32_t q = 0; q + 2 < n; q += t->strips ? 1 : 3) {
        VKey key[3];
        for (int e = 0; e < 3; e++) {
          uint16_t vi = I[at + q + e];
          key[e] = {V[vi].x, V[vi].y, V[vi].z, V[vi].s, V[vi].t, C[vi]};
        }
        if (t->strips && q % 2) std::swap(key[0], key[1]);
        out.emplace_back(whole ? 0 : gg.vis_idx, d[k].mode, d[k].tex, key[0], key[1], key[2]);
      }
      at += n;
    }
  }
  return tidy(std::move(out));
}

// A tree's triangles tagged with each group's instance (Bg3Group.inst).
std::vector<TriKey> bg3_tris_by_instance(const uint8_t* f, const Bg3Tree* t) {
  std::vector<TriKey> out;
  const Bg3Segment* sg = BG3_AT(f, Bg3Segment, t->segments);
  const Bg3Draw* d = BG3_AT(f, Bg3Draw, t->draws);
  const Bg3Group* g = BG3_AT(f, Bg3Group, t->groups);
  for (uint32_t k = 0; k < t->num_draws; k++) {
    const Bg3Segment& s = sg[d[k].segment];
    const Bg3Vertex* V = BG3_AT(f, Bg3Vertex, s.verts);
    const uint16_t* C = BG3_AT(f, uint16_t, s.color_index);
    const uint16_t* I = BG3_AT(f, uint16_t, s.indices);
    uint32_t at = d[k].first_index;
    for (uint32_t j = 0; j < d[k].num_groups; j++) {
      const Bg3Group& gg = g[d[k].first_group + j];
      for (uint32_t q = 0; q + 2 < gg.num_inds; q += t->strips ? 1 : 3) {
        VKey key[3];
        for (int e = 0; e < 3; e++) {
          uint16_t vi = I[at + q + e];
          key[e] = {V[vi].x, V[vi].y, V[vi].z, V[vi].s, V[vi].t, C[vi]};
        }
        if (t->strips && q % 2) std::swap(key[0], key[1]);
        out.emplace_back(gg.inst, d[k].mode, d[k].tex, key[0], key[1], key[2]);
      }
      at += gg.num_inds;
    }
  }
  return tidy(std::move(out));
}

// The same triangles whether the groups are drawn one by one or in one run.
void check_runs(const uint8_t* f, const Bg3Tree* t) {
  auto one = bg3_tris(f, t);
  for (auto& k : one) std::get<0>(k) = 0;
  std::sort(one.begin(), one.end());
  CHECK(one == bg3_tris(f, t, true));
}


// ---- references copied from OpenGOAL ---------------------------------------

// game/graphics/opengl_renderer/background/background_common.cpp,
// interp_time_of_day_slow, with math::Vector replaced by plain arrays.
void ref_interp_tod(const int32_t itimes[4][4], const tfrag3::PackedTimeOfDay& in, uint8_t* out) {
  uint16_t weights[8][4];
  for (int component = 0; component < 8; component++) {
    int quad_idx = component / 2;
    int word_off = (component % 2 * 2);
    for (int channel = 0; channel < 4; channel++) {
      int word = word_off + (channel / 2);
      int hw_off = channel % 2;
      uint32_t word_val = itimes[quad_idx][word];
      uint32_t hw_val = hw_off ? (word_val >> 16) : word_val;
      hw_val = hw_val & 0xff;
      weights[component][channel] = hw_val;
    }
  }
  uint16_t temp[4][4];
  for (uint32_t color_quad = 0; color_quad < (in.color_count + 3) / 4; color_quad++) {
    memset(temp, 0, sizeof temp);
    const uint8_t* input_ptr = in.data.data() + color_quad * 128;
    for (uint32_t component = 0; component < 8; component++)
      for (uint32_t color = 0; color < 4; color++)
        for (uint32_t channel = 0; channel < 4; channel++) {
          temp[color][channel] += weights[component][channel] * (*input_ptr);
          input_ptr++;
        }
    for (uint32_t color = 0; color < 4; color++) {
      uint8_t* o = out + (color_quad * 4 + color) * 4;
      for (uint32_t channel = 0; channel < 3; channel++)
        o[channel] = std::min(255, temp[color][channel] >> 6);
      o[3] = std::min(128, temp[color][3] >> 6);
    }
  }
}

// background_common.cpp sphere_in_view_ref, planes as math::Vector4f[4].
bool ref_sphere_in_view(const float s[4], const float p[4][4]) {
  float acc[4];
  for (int i = 0; i < 4; i++) acc[i] = p[0][i] * s[0] + p[1][i] * s[1] + p[2][i] * s[2] - p[3][i];
  return acc[0] > -s[3] && acc[1] > -s[3] && acc[2] > -s[3] && acc[3] > -s[3];
}

// draw-inline-array-tfrag's choice for one fragment (mips2c tfrag.cpp block_23
// onward): lanes of (z+r+dists) and (z-r+dists) compared with 0 (pcgtw),
// interleaved near/far per lane (pinteh + ppacb), then the branch ladder.
// Returns 2 base, 1 level0, 0 level1, -1 left to tfrag-near.
int ref_tfrag_choice(float z, float r, const float dists[4], int l0_colors, int l1_colors) {
  uint64_t bytes = 0;
  for (int lane = 0; lane < 4; lane++) {
    bool near_closer = (z - r + dists[lane]) < 0.f;  // s3 lane
    bool far_closer = (z + r + dists[lane]) < 0.f;   // s2 lane
    bytes |= (uint64_t)(near_closer ? 0xff : 0) << (16 * lane);
    bytes |= (uint64_t)(far_closer ? 0xff : 0) << (16 * lane + 8);
  }
  uint64_t s3 = bytes, s4 = bytes >> 40;
  if (s3 == 0 || l0_colors == 0) return s4 ? -1 : 2;  // block_36
  if (l1_colors == 0 || (s3 >> 16) == 0) return s4 ? -1 : 1;  // block_33
  if (s3 >> 56) return -1;  // bne s5 -> L64
  return 0;
}

}  // namespace


// ---- merc fixtures and reference -------------------------------------------
tfrag3::MercModel make_merc_model(tfrag3::MercModelGroup& g, const char* name, int nverts,
                                  int nbones, int ndraws, bool envmap) {
  tfrag3::MercModel m;
  m.name = name;
  m.max_bones = nbones - 1;
  m.max_draws = ndraws;
  m.st_vif_add = 0;
  m.xyz_scale = 1;
  m.st_magic = 0;
  uint32_t base = (uint32_t)g.vertices.size();
  for (int i = 0; i < nverts; i++) {
    tfrag3::MercVertex v{};
    for (int k = 0; k < 3; k++) v.pos[k] = (float)((int)rnd(40001) - 20000) / 3.f;
    float nx = (float)((int)rnd(2001) - 1000), ny = (float)((int)rnd(2001) - 1000),
          nz = (float)((int)rnd(2001) - 1000) + 0.5f;
    float len = std::sqrt(nx * nx + ny * ny + nz * nz);
    v.normal[0] = nx / len;
    v.normal[1] = ny / len;
    v.normal[2] = nz / len;
    int kind = (int)rnd(4);  // 1, 2 or 3 bones; some with a garbage zero-weight slot
    float w0 = 1, w1 = 0, w2 = 0;
    if (kind == 1) {
      w0 = (float)(rnd(900) + 50) / 1000.f;
      w1 = 1 - w0;
    } else if (kind >= 2) {
      w0 = (float)(rnd(600) + 50) / 1000.f;
      w1 = (float)(rnd(300) + 25) / 1000.f;
      w2 = 1 - w0 - w1;
    }
    v.weights[0] = w0;
    v.weights[1] = w1;
    v.weights[2] = w2;
    v.mats[0] = (uint8_t)rnd(nbones);
    v.mats[1] = (uint8_t)(kind >= 1 ? rnd(nbones) : 127);  // 127: garbage when weight is 0
    v.mats[2] = (uint8_t)(kind >= 2 ? rnd(nbones) : 126);
    v.st[0] = (float)((int)rnd(4001) - 2000) / 1000.f;
    v.st[1] = (float)rnd(1000) / 997.f;
    for (int k = 0; k < 4; k++) v.rgba[k] = (uint8_t)rnd(256);
    g.vertices.push_back(v);
  }
  tfrag3::MercEffect e;
  e.has_envmap = envmap;
  e.envmap_texture = 1;
  for (int d = 0; d < ndraws; d++) {
    tfrag3::MercDraw md;
    md.tree_tex_id = d % 3;
    md.eye_id = d == 1 ? 2 : 0xff;
    md.no_strip = (d % 3) == 2;
    md.first_index = (uint32_t)g.indices.size();
    int n = 30 + (int)rnd(400);
    if (md.no_strip) {
      for (int i = 0; i < n * 3; i++) g.indices.push_back(base + (uint32_t)rnd(nverts));
    } else {
      for (int i = 0; i < n; i++) {
        if (i && rnd(17) == 0) g.indices.push_back(UINT32_MAX);
        uint32_t v = base + (uint32_t)rnd(nverts);
        if (rnd(23) == 0 && g.indices.back() != UINT32_MAX) v = g.indices.back();  // degenerate
        g.indices.push_back(v);
      }
      g.indices.push_back(UINT32_MAX);
    }
    md.index_count = (uint32_t)g.indices.size() - md.first_index;
    e.all_draws.push_back(md);
  }
  m.effects.push_back(e);
  return m;
}

// An effect with OpenGOAL's modifiable path, laid out as its extractor
// lays it out (extract_merc.cpp create_modifiable_vertex_data): fixed draws
// over the group's vertices, mod draws whose indices (appended to the
// group's index list) name the effect's own mod vertices, and blerc streams
// [target..., terminator, dest] / [base, target...] per blerc vertex.
// The game's own merc fragments for the update-verts check: per fragment
// its control counts and its lump bytes, laid out in fake game memory.
struct FakeFrag {
  uint8_t u4c, l4c, mat_xfer, mask;
  std::vector<uint8_t> lump;  // l4 bytes
  float off[3];
};
std::vector<FakeFrag> g_fake_frags;

uint32_t fake_frag_verts(const FakeFrag& fr) {
  uint32_t u4 = ((fr.u4c + 3u) / 4u) * 16u, l4 = u4 + ((fr.l4c + 3u) / 4u) * 16u, n = 0;
  for (uint32_t w = u4 / 4; w < (l4 / 4) - 2; w += 3) n++;
  return n;
}

void add_mod_effect(tfrag3::MercModelGroup& g, tfrag3::MercModel& m, int nmod, int nfix,
                    int nmoddraw) {
  m.xyz_scale = 3.25f;
  m.st_vif_add = 0x47800000u;  // 65536.0, a step of 1/128
  m.st_magic = -65536.f;
  tfrag3::MercEffect e;
  e.has_mod_draw = true;
  const auto& first = m.effects[0].all_draws[0];
  uint32_t lo = UINT32_MAX, hi = 0;  // the model's global vertex range
  for (uint32_t i = 0; i < first.index_count; i++) {
    uint32_t v = g.indices[first.first_index + i];
    if (v == UINT32_MAX) continue;
    lo = std::min(lo, v);
    hi = std::max(hi, v);
  }
  for (int i = 0; i < nmod; i++) e.mod.vertices.push_back(g.vertices[lo + rnd(hi - lo + 1)]);
  auto strip = [&](uint32_t base, uint32_t count, bool no_strip) {
    tfrag3::MercDraw md;
    md.tree_tex_id = (int)rnd(3);
    md.no_strip = no_strip;
    md.first_index = (uint32_t)g.indices.size();
    int n = 20 + (int)rnd(200);
    if (no_strip) {
      for (int i = 0; i < n * 3; i++) g.indices.push_back(base + (uint32_t)rnd(count));
    } else {
      for (int i = 0; i < n; i++) {
        if (i && rnd(13) == 0) g.indices.push_back(UINT32_MAX);
        g.indices.push_back(base + (uint32_t)rnd(count));
      }
      g.indices.push_back(UINT32_MAX);
    }
    md.index_count = (uint32_t)g.indices.size() - md.first_index;
    return md;
  };
  for (int d = 0; d < nfix; d++) {
    auto md = strip(lo, hi - lo + 1, d & 1);
    e.mod.fix_draw.push_back(md);
    e.all_draws.push_back(md);
  }
  for (int d = 0; d < nmoddraw; d++) {
    e.mod.mod_draw.push_back(strip(0, (uint32_t)nmod, (d % 3) == 2));
    // all_draws: the same triangles over the group's vertices (the base pose)
    e.all_draws.push_back(strip(lo, hi - lo + 1, false));
  }
  // blerc on every other mod vertex, in a shuffled order
  std::vector<uint32_t> dests;
  for (int i = 0; i < nmod; i += 2) dests.push_back((uint32_t)i);
  for (size_t i = dests.size(); i > 1; i--) std::swap(dests[i - 1], dests[rnd((uint32_t)i)]);
  auto rf = [&]() { return (float)((int)rnd(20001) - 10000) / 7.f; };
  for (uint32_t d : dests) {
    tfrag3::BlercFloatData base{};
    for (int k = 0; k < 3; k++) {
      base.v[k] = e.mod.vertices[d].pos[k] + rf() / 100.f;
      base.v[4 + k] = e.mod.vertices[d].normal[k];
    }
    e.mod.blerc.float_data.push_back(base);
    int nt = (int)rnd(5);
    for (int t = 0; t < nt; t++) {
      e.mod.blerc.int_data.push_back(rnd(40));
      tfrag3::BlercFloatData tf{};
      for (int k = 0; k < 3; k++) {
        tf.v[k] = rf() / 8192.f;
        tf.v[4 + k] = rf() / 8192.f / 4000.f;
      }
      e.mod.blerc.float_data.push_back(tf);
    }
    e.mod.blerc.int_data.push_back(tfrag3::Blerc::kTargetIdxTerminator);
    e.mod.blerc.int_data.push_back(d);
  }
  // fragments: some masked off, as the extractor marks those without mod
  // vertices
  g_fake_frags.clear();
  uint32_t vidx = 0;
  for (int fi = 0; fi < 6; fi++) {
    FakeFrag fr;
    fr.u4c = (uint8_t)rnd(10);
    fr.l4c = (uint8_t)(12 + rnd(200));
    fr.mat_xfer = (uint8_t)rnd(5);
    fr.mask = fi != 2 && fi != 4;
    uint32_t u4 = ((fr.u4c + 3u) / 4u) * 16u, l4 = u4 + ((fr.l4c + 3u) / 4u) * 16u;
    fr.lump.resize(l4);
    for (auto& b : fr.lump) b = (uint8_t)rnd(256);
    for (float& o : fr.off) o = (float)((int)rnd(2001) - 1000) / 8.f;
    if (fr.mask) vidx += fake_frag_verts(fr);
    e.mod.fragment_mask.push_back(fr.mask);
    g_fake_frags.push_back(fr);
  }
  e.mod.expect_vidx_end = vidx;
  for (int i = 0; i < nmod; i++) e.mod.vertex_lump4_addr.push_back((uint16_t)rnd(vidx + 20));
  m.effects.push_back(e);
}

// Fake game memory holding a merc-effect and its fragments, as Merc2 reads
// them: frag-geo pointer at 0, frag-ctrl at 4, frag-count at 18; control
// entries of 4 + 2 * mat-xfer bytes; each fragment's lump data, then its
// float offsets at qw [10], fragment size in qw at [11].
std::vector<uint8_t> fake_merc_ee(uint32_t* effect_addr) {
  std::vector<uint8_t> ee(1 << 16, 0);
  *effect_addr = 0x100;
  uint32_t ctrl = 0x400, frag = 0x1000;
  memcpy(&ee[0x100], &frag, 4);
  memcpy(&ee[0x104], &ctrl, 4);
  uint16_t cnt = (uint16_t)g_fake_frags.size();
  memcpy(&ee[0x112], &cnt, 2);
  for (const auto& fr : g_fake_frags) {
    ee[ctrl] = fr.u4c;
    ee[ctrl + 1] = fr.l4c;
    ee[ctrl + 3] = fr.mat_xfer;
    ctrl += 4 + 2 * fr.mat_xfer;
    uint32_t mm_off = (uint32_t)(fr.lump.size() + 15) / 16 + 1;
    memcpy(&ee[frag], fr.lump.data(), fr.lump.size());
    ee[frag + 10] = (uint8_t)mm_off;  // overlaps the lump header bytes, as in the game
    ee[frag + 11] = (uint8_t)(mm_off + 1);
    memcpy(&ee[frag + mm_off * 16], fr.off, 12);
    frag += (mm_off + 1) * 16;
  }
  return ee;
}

// OpenGL triangle strip with primitive restart, as Merc2 draws it, written
// independently of the converter: split at restarts, then triangle n of each
// run uses (n, n+1, n+2), swapping the first two when n is odd. Degenerate
// triangles rasterize nothing and are dropped.
std::vector<std::array<uint32_t, 3>> ref_merc_tris(const tfrag3::MercModelGroup& g,
                                                   const tfrag3::MercDraw& d) {
  std::vector<std::array<uint32_t, 3>> out;
  std::vector<uint32_t> run;
  auto flush = [&]() {
    for (size_t n = 0; n + 2 < run.size(); n++) {
      std::array<uint32_t, 3> t = {run[n], run[n + 1], run[n + 2]};
      if (n & 1) std::swap(t[0], t[1]);
      if (t[0] != t[1] && t[1] != t[2] && t[0] != t[2]) out.push_back(t);
    }
    run.clear();
  };
  for (uint32_t i = 0; i < d.index_count; i++) {
    uint32_t v = g.indices[d.first_index + i];
    if (d.no_strip) {
      run.push_back(v);
      if (run.size() == 3) {
        out.push_back({run[0], run[1], run[2]});
        run.clear();
      }
      continue;
    }
    if (v == UINT32_MAX) flush();
    else run.push_back(v);
  }
  if (!d.no_strip) flush();
  return out;
}

struct RefMat {
  double X[4][4];  // columns, as the game stores them (vector k = column k)
  double R[3][3];
};

// merc2.vert: pos = -sum(w_k * X_k * p) over slots with weight > 0 (slot 0
// always), normal = normalize(sum(w_k * R_k * n)).
void ref_merc_skin(const tfrag3::MercVertex& v, const RefMat* bones, double pos[3], double nrm[3],
                   double nrm_raw[3]) {
  for (int i = 0; i < 3; i++) pos[i] = nrm[i] = 0;
  for (int k = 0; k < 3; k++) {
    if (k > 0 && !(v.weights[k] > 0)) continue;
    const RefMat& b = bones[v.mats[k]];
    for (int i = 0; i < 3; i++) {
      double acc = b.X[3][i];
      for (int c = 0; c < 3; c++) acc += b.X[c][i] * v.pos[c];
      pos[i] += -acc * v.weights[k];
      double an = 0;
      for (int c = 0; c < 3; c++) an += b.R[c][i] * v.normal[c];
      nrm[i] += an * v.weights[k];
    }
  }
  for (int i = 0; i < 3; i++) nrm_raw[i] = nrm[i];
  double len = std::sqrt(nrm[0] * nrm[0] + nrm[1] * nrm[1] + nrm[2] * nrm[2]);
  for (int i = 0; i < 3; i++) nrm[i] /= len;
}

int merc_checks(const tfrag3::Level& lev, const std::vector<uint8_t>& bg) {
  const Bg3Header* h = bg3_header(bg.data());
  CHECK(h->num_merc_models == lev.merc_data.models.size());
  const Bg3MercModel* mm = bg3_merc_models(bg.data());
  const auto& g = lev.merc_data;
  // random bone matrices, one set for all models (128 slots)
  std::vector<RefMat> bones(128);
  for (auto& b : bones) {
    for (auto& c : b.X)
      for (auto& v : c) v = (double)((int)rnd(2001) - 1000) / 700.0;
    b.X[0][3] = b.X[1][3] = b.X[2][3] = 0;
    b.X[3][3] = 1;
    // normal matrices: a rotation times a scale, like the game's n-mtx for a
    // rigid joint (random non-orthogonal ones would only measure their own
    // ill-conditioning, not the converter)
    double q[4], ql = 0;
    for (auto& v : q) {
      v = (double)((int)rnd(2001) - 1000);
      ql += v * v;
    }
    ql = std::sqrt(ql) + 1e-9;
    for (auto& v : q) v /= ql;
    const double sc = 0.5 + rnd(1000) / 1000.0;
    const double w = q[0], x = q[1], y = q[2], z = q[3];
    const double rot[3][3] = {{1 - 2 * (y * y + z * z), 2 * (x * y - w * z), 2 * (x * z + w * y)},
                              {2 * (x * y + w * z), 1 - 2 * (x * x + z * z), 2 * (y * z - w * x)},
                              {2 * (x * z - w * y), 2 * (y * z + w * x), 1 - 2 * (x * x + y * y)}};
    for (int c = 0; c < 3; c++)
      for (int r = 0; r < 3; r++) b.R[c][r] = rot[r][c] * sc;
  }
  double worst_pos = 0, worst_nrm = 0, worst_st = 0, worst_blerc_n = 0;
  uint32_t tris_checked = 0, max_bones_seen = 0, mod_effects = 0, blerc_checked = 0;
  for (size_t mi = 0; mi < g.models.size(); mi++) {
    const auto& m = g.models[mi];
    const Bg3MercModel& bm = mm[mi];
    CHECK(!strcmp(bm.name, m.name.c_str()));
    CHECK(bg3_merc_find(bg.data(), m.name.c_str()) == (int)mi);
    const auto* E = BG3_AT(bg.data(), Bg3MercEffect, bm.effects);
    const auto* D = BG3_AT(bg.data(), Bg3MercDraw, bm.draws);
    const auto* B = BG3_AT(bg.data(), Bg3MercBatch, bm.batches);
    const auto* V = BG3_AT(bg.data(), Bg3MercVertex, bm.verts);
    const auto* I = BG3_AT(bg.data(), uint16_t, bm.indices);
    CHECK(bm.num_effects == m.effects.size());
    uint32_t want_max = 0;
    auto check_draw = [&](const tfrag3::MercDraw& d, const Bg3MercDraw& bd,
                          const std::vector<tfrag3::MercVertex>& srcv, uint32_t vbase) {
        CHECK(bd.tex == d.tree_tex_id && bd.eye_id == d.eye_id && bd.mode == d.mode.as_int());
        auto want = ref_merc_tris(g, d);
        size_t t = 0;
        for (uint32_t bi = 0; bi < bd.num_batches; bi++) {
          const Bg3MercBatch& b = B[bd.first_batch + bi];
          CHECK(b.num_bones >= 1 && b.num_bones <= BG3_MERC_MAX_BONES);
          max_bones_seen = std::max<uint32_t>(max_bones_seen, b.num_bones);
          for (uint32_t k = 0; k < b.num_indices; k += 3, t++) {
            if (t >= want.size()) {
              CHECK(false);
              break;
            }
            for (int c = 0; c < 3; c++) {
              const auto& src = srcv[want[t][c]];
              const Bg3MercVertex& q = V[vbase + I[b.first_index + k + c]];
              // the converted vertex, skinned the way the port's shader does
              double pos[3] = {0, 0, 0}, nrm[3] = {0, 0, 0};
              for (int s2 = 0; s2 < 3; s2++) {
                const RefMat& bm2 = bones[b.bone[q.bone[s2]]];
                double w = q.w[s2] / 255.0;
                for (int i = 0; i < 3; i++) {
                  double acc = bm2.X[3][i];
                  acc += bm2.X[0][i] * q.x + bm2.X[1][i] * q.y + bm2.X[2][i] * q.z;
                  pos[i] += -acc * w;
                  nrm[i] += (bm2.R[0][i] * q.n[0] + bm2.R[1][i] * q.n[1] + bm2.R[2][i] * q.n[2]) / 127.0 * w;
                }
              }
              double ln = std::sqrt(nrm[0] * nrm[0] + nrm[1] * nrm[1] + nrm[2] * nrm[2]);
              double rp[3], rn[3], rn_raw[3];
              ref_merc_skin(src, bones.data(), rp, rn, rn_raw);
              (void)ln;
              (void)rn;
              double scale = 1;
              for (int i = 0; i < 3; i++) scale = std::max(scale, (double)std::fabs(src.pos[i]));
              for (int i = 0; i < 3; i++) {
                worst_pos = std::max(worst_pos, std::fabs(pos[i] - rp[i]) / (scale * 3));
                // compare before normalizing: blends of unrelated random
                // rotations can nearly cancel, and normalizing would then
                // magnify a byte step into any size
                worst_nrm = std::max(worst_nrm, std::fabs(nrm[i] - rn_raw[i]));
              }
              double ss = std::ldexp(1.0, -(int)bm.st_shift);
              worst_st = std::max({worst_st, std::fabs(q.s * ss - src.st[0]), std::fabs(q.t * ss - src.st[1])});
              CHECK(!memcmp(q.rgba, src.rgba, 4));
              for (int k2 = 0; k2 < 3; k2++)
                if (k2 == 0 || src.weights[k2] > 0) want_max = std::max<uint32_t>(want_max, src.mats[k2]);
            }
            tris_checked++;
          }
        }
        CHECK(t == want.size());
    };
    for (size_t ei = 0; ei < m.effects.size(); ei++) {
      const auto& e = m.effects[ei];
      const Bg3MercEffect& be = E[ei];
      CHECK(be.num_draws == e.all_draws.size());
      CHECK(be.has_envmap == e.has_envmap);
      CHECK(be.has_mod_draw == e.has_mod_draw);
      for (size_t di = 0; di < e.all_draws.size(); di++)
        check_draw(e.all_draws[di], D[be.first_draw + di], g.vertices, 0);
      if (!e.has_mod_draw) continue;
      mod_effects++;
      CHECK(be.num_fix_draws == e.mod.fix_draw.size() && be.num_mod_draws == e.mod.mod_draw.size());
      CHECK(be.num_mod_vertices == e.mod.vertices.size());
      for (size_t di = 0; di < e.mod.fix_draw.size(); di++)
        check_draw(e.mod.fix_draw[di], D[be.first_draw + be.num_draws + di], g.vertices, 0);
      for (size_t di = 0; di < e.mod.mod_draw.size(); di++)
        check_draw(e.mod.mod_draw[di], D[be.first_draw + be.num_draws + be.num_fix_draws + di],
                   e.mod.vertices, be.mod_first_vert);
      // copies: each region vertex is listed under the mod vertex it copies
      const auto* cf = BG3_AT(bg.data(), uint32_t, be.mod_copy_first);
      const auto* cl = BG3_AT(bg.data(), uint16_t, be.mod_copy_list);
      std::vector<int> owner(be.mod_num_verts, -1);
      for (uint32_t mv = 0; mv < be.num_mod_vertices; mv++)
        for (uint32_t c = cf[mv]; c < cf[mv + 1]; c++) {
          CHECK(owner[cl[c]] == -1);
          owner[cl[c]] = (int)mv;
          const Bg3MercVertex& q = V[be.mod_first_vert + cl[c]];
          CHECK(q.x == e.mod.vertices[mv].pos[0] && q.y == e.mod.vertices[mv].pos[1] &&
                q.z == e.mod.vertices[mv].pos[2]);
        }
      for (int o2 : owner) CHECK(o2 >= 0);
      // blerc: the port's result against OpenGOAL's formula, computed here
      // independently in the same float order as blerc_avx
      for (int round = 0; round < 3; round++) {
        float w[40];
        for (float& x : w) x = round == 0 ? 0.f : (float)((int)rnd(8193) - 4096);
        std::vector<Bg3MercVertex> region(V + be.mod_first_vert, V + be.mod_first_vert + be.mod_num_verts);
        bg3_merc_blerc(bg.data(), &be, w, region.data());
        std::vector<int> done(be.num_mod_vertices, 0);
        const auto& bi = e.mod.blerc.int_data;
        const auto& bf = e.mod.blerc.float_data;
        size_t fi = 0;
        for (size_t i = 0; i < bi.size();) {
          float p[3], n[3];
          for (int k = 0; k < 3; k++) { p[k] = bf[fi].v[k]; n[k] = bf[fi].v[4 + k]; }
          fi++;
          while (bi[i] != tfrag3::Blerc::kTargetIdxTerminator) {
            float m4 = w[bi[i]];
            for (int k = 0; k < 3; k++) {
              float pm = bf[fi].v[k] * m4, nm = bf[fi].v[4 + k] * m4;
              p[k] = p[k] + pm;
              n[k] = n[k] + nm;
            }
            fi++;
            i++;
          }
          uint32_t dest = bi[i + 1];
          i += 2;
          done[dest] = 1;
          double ln = std::sqrt((double)n[0] * n[0] + (double)n[1] * n[1] + (double)n[2] * n[2]);
          for (uint32_t c = cf[dest]; c < cf[dest + 1]; c++) {
            const Bg3MercVertex& q = region[cl[c]];
            CHECK(q.x == p[0] && q.y == p[1] && q.z == p[2]);
            for (int k = 0; k < 3; k++)
              worst_blerc_n = std::max(worst_blerc_n, std::fabs(q.n[k] / 127.0 - n[k] / ln));
            blerc_checked++;
          }
        }
        // vertices without blerc keep their base
        for (uint32_t r = 0; r < be.mod_num_verts; r++)
          if (!done[owner[r]]) CHECK(!memcmp(&region[r], &V[be.mod_first_vert + r], sizeof region[r]));
      }
      // update-verts: the port's unpack against Merc2 model_mod_draws,
      // transcribed here over the same fake game memory
      {
        uint32_t ea;
        auto ee = fake_merc_ee(&ea);
        std::vector<Bg3MercVertex> region(V + be.mod_first_vert, V + be.mod_first_vert + be.mod_num_verts);
        const char* why2 = bg3_merc_update_verts(bg.data(), &bm, &be, ee.data(), (uint32_t)ee.size(), ea,
                                                 region.data());
        CHECK(why2 == nullptr);
        if (why2) printf("update-verts: %s\n", why2);
        struct U { float pos[3], nrm[3], uv[2]; };
        std::vector<U> un;
        uint32_t frag_goal, ctrl_goal;
        memcpy(&frag_goal, &ee[ea], 4);
        memcpy(&ctrl_goal, &ee[ea + 4], 4);
        const uint8_t* frag = ee.data() + frag_goal;
        const uint8_t* frag_ctrl = ee.data() + ctrl_goal;
        for (size_t fi = 0; fi < e.mod.fragment_mask.size(); fi++) {
          uint8_t mat_xfer_count = frag_ctrl[3];
          if (e.mod.fragment_mask[fi]) {
            uint32_t mm_qwc_off = frag[10];
            float fo[3];
            memcpy(fo, &frag[mm_qwc_off * 16], 12);
            uint32_t u4 = ((frag_ctrl[0] + 3) / 4) * 16;
            uint32_t l4 = u4 + ((frag_ctrl[1] + 3) / 4) * 16;
            for (uint32_t w = u4 / 4; w < (l4 / 4) - 2; w += 3) {
              U x;
              for (int k = 0; k < 3; k++) {
                uint32_t pw = 0x4b010000 + frag[w * 4 + k * 4 + 3], nz = 0x47800000 + frag[w * 4 + k * 4 + 2];
                memcpy(&x.pos[k], &pw, 4);
                memcpy(&x.nrm[k], &nz, 4);
                x.pos[k] += fo[k];
                x.pos[k] *= m.xyz_scale;
                x.nrm[k] += -65537;
              }
              for (int k = 0; k < 2; k++) {
                uint32_t uw = m.st_vif_add + frag[w * 4 + 8 + k];
                memcpy(&x.uv[k], &uw, 4);
                x.uv[k] += m.st_magic;
              }
              un.push_back(x);
            }
          }
          frag_ctrl += 4 + 2 * mat_xfer_count;
          frag += frag[11] * 16;
        }
        CHECK(un.size() == e.mod.expect_vidx_end);
        uint32_t written = 0, kept = 0;
        for (uint32_t vi = 0; vi < be.num_mod_vertices; vi++) {
          uint32_t a = e.mod.vertex_lump4_addr[vi];
          for (uint32_t c = cf[vi]; c < cf[vi + 1]; c++) {
            const Bg3MercVertex& q = region[cl[c]];
            if (a >= un.size()) {
              CHECK(!memcmp(&q, &V[be.mod_first_vert + cl[c]], sizeof q));
              kept++;
              continue;
            }
            const U& x = un[a];
            CHECK(q.x == x.pos[0] && q.y == x.pos[1] && q.z == x.pos[2]);
            for (int k = 0; k < 3; k++) CHECK(q.n[k] == (int8_t)std::lround(x.nrm[k] * 127.f));
            double ss = std::ldexp(1.0, (int)bm.st_shift);
            CHECK(q.s == (int16_t)std::lround(x.uv[0] * ss) && q.t == (int16_t)std::lround(x.uv[1] * ss));
            written++;
          }
        }
        CHECK(written > 0 && kept > 0);
        // a merc-effect pointer past game memory is refused
        CHECK(bg3_merc_update_verts(bg.data(), &bm, &be, ee.data(), (uint32_t)ee.size(),
                                    (uint32_t)ee.size() - 8, region.data()) != nullptr);
        printf("merc update-verts: %u vertex copies match Merc2's unpack, %u keep the model's\n",
               written, kept);
      }
    }
    CHECK(bm.max_bones == want_max + 1);
    CHECK(bm.num_tris * 3 == bm.num_indices);
  }
  printf("merc: %u triangles match OpenGL strip order; batches use up to %u bones\n", tris_checked,
         max_bones_seen);
  printf("merc skinning: worst position error %.5f of size, normal %.4f (before normalizing), st %.6f\n", worst_pos,
         worst_nrm, worst_st);
  // weights are bytes: each is off by at most half a step (1/510)
  CHECK(worst_pos < 3 * 1.5 / 255);
  CHECK(worst_nrm < 0.02);  // int8 normals and byte weights, before normalizing
  CHECK(worst_st <= std::ldexp(1.0, -12) + 1e-9);
  CHECK(max_bones_seen == BG3_MERC_MAX_BONES);
  CHECK(mod_effects == 1 && blerc_checked > 0);
  CHECK(worst_blerc_n <= 0.5 / 127 + 1e-6);
  printf("merc mod draws: fixed and mod draws match; blerc positions exact over %u vertex copies, "
         "normal direction within %.4f\n", blerc_checked, worst_blerc_n);
  return 0;
}

// A request laid out exactly as pc-merc-draw-request writes it (bones.gc).
void merc_request_checks() {
  std::vector<uint8_t> ee(1 << 16, 0);
  const uint32_t mats = 0x4000, pkt = 0x8000;
  uint8_t* p = ee.data() + pkt;
  auto put32 = [&](uint8_t* at, uint32_t v) { memcpy(at, &v, 4); };
  // dma tag (cnt) and vif tags: vif1 = pc-port
  put32(p + 12, BG3_PC_PORT_VIFCMD << 24);
  uint8_t* d = p + 16;
  strcpy((char*)d, "sidekick-lod0");
  d += 128;
  for (int i = 0; i < 28; i++) {
    float f = (float)i * 0.25f;
    memcpy(d + 4 * i, &f, 4);
  }
  d += 112;
  put32(d, 1);  // uses water
  d += 16;
  const uint8_t slots[5] = {4, 0, 9, 3, 127};
  for (int i = 0; i < 128; i++) d[i] = i < 5 ? slots[i] : 0xff;
  d += 128;
  for (int i = 0; i < 5; i++, d += 16) put32(d, mats + 128u * slots[i]);
  uint64_t en = 0x5, ia = 0x4;
  memcpy(d, &en, 8);
  memcpy(d + 8, &ia, 8);
  d[16] = 3;     // effects
  d[17] = 4 | 1; // pc-blerc + update-verts
  d += 32;
  for (int i = 0; i < 40; i++) {
    float f = (float)i / 40.f;
    memcpy(d + 4 * i, &f, 4);
  }
  d += 160;
  for (int i = 0; i < 3; i++) put32(d + 4 * i, 0x80808080u + i);
  d += 16;
  for (int i = 0; i < 3; i++) put32(d + 4 * i, 0x1230u + 16u * i);
  d += 16;
  uint32_t qwc = (uint32_t)((d - (p + 16)) / 16);
  put32(p, qwc | (1u << 28));
  Bg3MercRequest r;
  const char* why = bg3_merc_parse(ee.data(), (uint32_t)ee.size(), pkt + 16, qwc, &r);
  CHECK(why == nullptr);
  if (why) printf("merc request: %s\n", why);
  CHECK(!strcmp(r.name, "sidekick-lod0"));
  CHECK(r.lights[6][3] == 27 * 0.25f && r.lights[0][1] == 0.25f);
  CHECK(r.uses_water == 1);
  CHECK(r.num_mats == 5);
  for (int i = 0; i < 5; i++) CHECK(r.slot[i] == slots[i] && r.mat_addr[i] == mats + 128u * slots[i]);
  CHECK(r.enable_mask == 5 && r.ignore_alpha_mask == 4 && r.effect_count == 3 && r.bit_flags == 5);
  CHECK(r.blerc[39] == 39 / 40.f);
  CHECK(r.fade[2] == 0x80808082u);
  CHECK(r.effect_addr[0] == 0x1230u && r.effect_addr[2] == 0x1250u);
  // one quadword short, or long, is refused
  CHECK(bg3_merc_parse(ee.data(), (uint32_t)ee.size(), pkt + 16, qwc - 1, &r) != nullptr);
  CHECK(bg3_merc_parse(ee.data(), (uint32_t)ee.size(), pkt + 16, qwc + 1, &r) != nullptr);
  // without blerc the weights are absent
  ee[pkt + 16 + (128 + 112 + 16 + 128 + 80) + 17] = 0;
  CHECK(bg3_merc_parse(ee.data(), (uint32_t)ee.size(), pkt + 16, qwc - 10, &r) == nullptr);
  // disable-fog (2) and update-verts (1) carry no weights either
  ee[pkt + 16 + (128 + 112 + 16 + 128 + 80) + 17] = 3;
  CHECK(bg3_merc_parse(ee.data(), (uint32_t)ee.size(), pkt + 16, qwc - 10, &r) == nullptr);
  CHECK(r.bit_flags == 3);
  CHECK(bg3_merc_parse(ee.data(), (uint32_t)ee.size(), pkt + 16, qwc, &r) != nullptr);
  printf("merc request: parsed as bones.gc lays it out (%u quadwords)\n", qwc);
}

// Wind trees: triangles per group against GL strip order over the
// unpacked vertices; instances and colours carried over.
void wind_checks(const tfrag3::Level& lev, const std::vector<uint8_t>& bg) {
  const Bg3Header* h = bg3_header(bg.data());
  CHECK(h->wind_table != 0);
  if (!h->wind_table) return;
  const Bg3WindSet* ws = BG3_AT(bg.data(), Bg3WindSet, h->wind_table);
  CHECK(ws->num_trees == 1);  // geo 1's tree is not written with tie_geos=1
  const Bg3WindTree* wt = BG3_AT(bg.data(), Bg3WindTree, ws->trees);
  tfrag3::TieTree tree = lev.tie_trees[0][0];
  tree.unpack();
  const auto* V = BG3_AT(bg.data(), Bg3Vertex, wt->verts);
  const auto* C = BG3_AT(bg.data(), uint16_t, wt->color_index);
  const auto* I = BG3_AT(bg.data(), uint16_t, wt->indices);
  const auto* D = BG3_AT(bg.data(), Bg3WindDraw, wt->draws);
  const auto* G = BG3_AT(bg.data(), Bg3WindGroup, wt->groups);
  const auto* W = BG3_AT(bg.data(), Bg3WindInstance, wt->instances);
  CHECK(wt->num_draws == tree.instanced_wind_draws.size());
  uint32_t tris = 0;
  for (uint32_t di = 0; di < wt->num_draws; di++) {
    const auto& d = tree.instanced_wind_draws[di];
    CHECK(D[di].tex == d.tree_tex_id && D[di].mode == d.mode.as_int());
    size_t at = 0;
    uint32_t gk = 0;
    for (const auto& g : d.instance_groups) {
      tfrag3::MercDraw md;  // reuse the GL strip reference
      md.first_index = 0;
      md.index_count = g.num;
      md.no_strip = false;
      tfrag3::MercModelGroup tmp;
      tmp.indices.assign(d.vertex_index_stream.begin() + at, d.vertex_index_stream.begin() + at + g.num);
      auto want = ref_merc_tris(tmp, md);
      at += g.num;
      if (want.empty()) continue;
      const Bg3WindGroup& bgp = G[D[di].first_group + gk++];
      CHECK(bgp.instance == g.instance_idx);
      CHECK(bgp.vis_idx == (g.vis_idx == 0xffffffffu ? 0xffff : g.vis_idx));
      CHECK(bgp.num_indices == want.size() * 3);
      for (size_t t = 0; t < want.size(); t++)
        for (int c = 0; c < 3; c++) {
          const auto& pv = tree.unpacked.vertices[want[t][c]];
          const Bg3Vertex& q = V[I[bgp.first_index + 3 * t + c]];
          CHECK(q.x == pv.x / 4096.f && q.y == pv.y / 4096.f && q.z == pv.z / 4096.f);
          CHECK(C[I[bgp.first_index + 3 * t + c]] == pv.color_index);
        }
      tris += (uint32_t)want.size();
    }
    CHECK(gk == D[di].num_groups);
  }
  CHECK(tris == wt->num_tris);
  CHECK(wt->num_instances == tree.wind_instance_info.size());
  for (uint32_t i = 0; i < wt->num_instances; i++) {
    const auto& wi = tree.wind_instance_info[i];
    CHECK(W[i].wind_idx == wi.wind_idx && W[i].stiffness == wi.stiffness);
    CHECK(W[i].m[3][0] == wi.matrix[3][0] / 4096.f && W[i].m[1][2] == wi.matrix[1][2]);
  }
  printf("wind: %u triangles over %u instances match OpenGL strip order\n", tris, wt->num_instances);
}

void upstream_do_wind_math(uint16_t i, float* v, const void* w, float s, float m[4][4]);

// bg3_wind_math against OpenGOAL's Tie3 do_wind_math over many frames,
// state carried between frames, paused and unpaused.
void wind_math_checks() {
  static_assert(sizeof(Bg3WindWork) == 16 + 64 * 16 + 32 + 256 + 16, "wind work layout");
  Bg3WindWork w{};
  std::vector<float> ours(4 * 32, 0.f), theirs(4 * 32, 0.f);
  double worst = 0;
  for (int frame = 0; frame < 2000; frame++) {
    for (auto& v : w.wind_array)
      for (auto& c : v) c = (float)((int)rnd(2001) - 1000) / 400.f;
    w.wind_time = rng();
    w.paused = frame % 97 == 5;
    for (uint16_t wi = 0; wi < 32; wi++) {
      float m1[4][4], m2[4][4];
      for (int c = 0; c < 4; c++)
        for (int r = 0; r < 4; r++) m1[c][r] = m2[c][r] = (float)((int)rnd(2001) - 1000) / 500.f;
      const float st = (float)rnd(1000) / 1000.f;
      bg3_wind_math(wi, ours.data(), &w, st, m1);
      upstream_do_wind_math(wi, theirs.data(), &w, st, m2);
      for (int c = 0; c < 4; c++)
        for (int r = 0; r < 4; r++) worst = std::max(worst, (double)std::fabs(m1[c][r] - m2[c][r]));
    }
  }
  for (size_t k = 0; k < ours.size(); k++) worst = std::max(worst, (double)std::fabs(ours[k] - theirs[k]));
  printf("wind math: worst difference from OpenGOAL's do_wind_math %.3g over 2000 frames\n", worst);
  CHECK(worst < 1e-5);
}

// Scattered triangles, which strips would only make larger: they stay a list.
void list_checks() {
  tfrag3::Level lev;
  lev.level_name = "lists";
  for (int i = 0; i < 3; i++) lev.textures.push_back(make_texture(16, 8, false));
  tfrag3::TfragTree t = make_tree(3000, 1, 3, 30, 300, tfrag3::TFragmentTreeKind::NORMAL);
  auto& sd = t.draws[0];
  sd.runs.clear();
  sd.vis_groups.clear();
  sd.plain_indices.clear();
  for (uint32_t k = 0; k < 20; k++) {
    tfrag3::StripDraw::VisGroup vg;
    vg.vis_idx_in_pc_bvh = (uint16_t)(k % 30);
    vg.num_tris = 50;
    vg.num_inds = 50 * 4;
    for (uint32_t i = 0; i < 50; i++) {
      tfrag3::StripDraw::VertexRun run;
      run.length = 3;
      run.vertex0 = (k * 50 + i) * 3;
      sd.runs.push_back(run);
    }
    sd.vis_groups.push_back(vg);
  }
  lev.tfrag_trees[0].push_back(t);
  auto bg = convert_level(lev, lev.level_name, false, 1);
  CHECK(bg3_validate(bg.data(), bg.size()) == nullptr);
  const Bg3Tree* tr = bg3_trees(bg.data());
  CHECK(tr->strips == 0);
  CHECK(bg3_tris(bg.data(), tr) == reference_tris(t));
  check_runs(bg.data(), tr);
}

// Trees past 16-bit indices in a single visibility group, and swaying
// scenery past 65535 vertices, as Lost Precursor City, the final boss and
// Fire Canyon have: both must split across segments / wind trees with the
// same triangles.
// ---- tie levels of detail (a .tlod beside the .fr3) -------------------------
// A tie tree as OpenGOAL's extractor writes one with tie-lod.patch: instances
// under leaf nodes, each draw's strips grouped by instance and, in the .fr3,
// moved to the instance's parent node and merged; the .tlod keeps the
// instances apart.
constexpr uint16_t kLodFirstId = 104;
constexpr int kLodInstances = 41;  // the last one hangs from no node
constexpr int kLodProtos = 8;
void make_lod_tree(tfrag3::TieTree* t, TieLodTree* side, const std::vector<TieLodInstance>& inst,
                   const std::vector<TieLodProto>& protos) {
  // nodes 0..3 inner, 4..11 each the parent of five instances
  t->bvh.vis_nodes.clear();
  for (int n = 0; n < 12; n++) {
    tfrag3::VisNode vn;
    vn.bsphere = math::Vector4f((float)rnd(400000), (float)rnd(40000), (float)rnd(400000), 400000.f);
    vn.my_id = n;
    if (n < 4) {
      vn.flags = 1;
      vn.child_id = 4 + 2 * n;
      vn.num_kids = 2;
    } else {
      vn.flags = 0;
      vn.child_id = kLodFirstId + 5 * (n - 4);
      vn.num_kids = 5;
    }
    t->bvh.vis_nodes.push_back(vn);
  }
  auto parent = [](uint16_t id) -> uint16_t {
    const int i = id - kLodFirstId;
    return i < 40 ? (uint16_t)(4 + i / 5) : (uint16_t)0xffff;
  };
  side->protos = protos;
  side->instances = inst;
  side->draws.clear();
  int cur = (int)rnd(kLodInstances);
  for (auto& d : t->static_draws) {
    std::vector<TieLodGroup> sg;
    for (size_t r = 0; r < d.runs.size();) {
      const size_t n = std::min(d.runs.size() - r, (size_t)(1 + rnd(2)));
      if (rnd(3)) cur = (cur + 1 + (int)rnd(3)) % kLodInstances;
      TieLodGroup g;
      g.id = (uint16_t)(kLodFirstId + cur);
      g.proto = inst[cur].proto;
      for (size_t k = r; k < r + n; k++) {
        g.num_inds += d.runs[k].length + 1;
        g.num_tris += d.runs[k].length - 2;
      }
      sg.push_back(g);
      r += n;
    }
    // the .fr3's groups: by parent node, merged as OpenGOAL merges them
    d.vis_groups.clear();
    for (const auto& g : sg) {
      tfrag3::StripDraw::VisGroup vg;
      vg.vis_idx_in_pc_bvh = parent(g.id);
      vg.tie_proto_idx = g.proto;
      vg.num_tris = g.num_tris;
      vg.num_inds = g.num_inds;
      if (!d.vis_groups.empty() && d.vis_groups.back().vis_idx_in_pc_bvh == vg.vis_idx_in_pc_bvh &&
          d.vis_groups.back().tie_proto_idx == vg.tie_proto_idx) {
        d.vis_groups.back().num_tris += vg.num_tris;
        d.vis_groups.back().num_inds += vg.num_inds;
      } else {
        d.vis_groups.push_back(vg);
      }
    }
    side->draws.push_back(sg);
  }
}

void tie_lod_checks() {
  tfrag3::Level lev;
  lev.level_name = "village1";
  lev.textures.push_back(make_texture(16, 8, false));
  lev.textures.push_back(make_texture(4, 4, true));
  lev.textures.push_back(make_texture(64, 32, true));
  std::vector<TieLodProto> protos(kLodProtos);
  for (auto& p : protos) {
    p.flags = rnd(3) ? 0u : 2u;
    p.dists[0] = (float)rnd(100000);
    p.dists[1] = p.dists[0] + (float)rnd(100000);
    p.dists[2] = p.dists[1] + (float)rnd(300000);
    p.dists[3] = p.dists[2] + (float)rnd(600000);
    p.envmap_rfade = 0.0001f;
    p.envmap_fade_far = 300000.f;
  }
  std::vector<TieLodInstance> inst(kLodInstances);
  for (int i = 0; i < kLodInstances; i++) {
    inst[i].id = (uint16_t)(kLodFirstId + i);
    inst[i].proto = (uint16_t)rnd(kLodProtos);
    inst[i].sphere[0] = (float)rnd(2000000);
    inst[i].sphere[1] = (float)rnd(40000);
    inst[i].sphere[2] = (float)rnd(2000000);
    inst[i].sphere[3] = 4096.f + (float)rnd(40000);
  }
  TieLodSide side;
  for (int geo = 0; geo < tfrag3::TIE_GEOS; geo++) {
    tfrag3::TieTree t = make_tie_tree(12, 64, 3);  // a different model for each geom
    TieLodTree st;
    make_lod_tree(&t, &st, inst, protos);
    lev.tie_trees[geo].push_back(t);
    side[{geo, 0}] = st;
  }
  // through OpenGOAL's serializer, and the .tlod through its own reader
  Serializer ser;
  lev.serialize(ser);
  auto saved = ser.get_save_result();
  std::vector<uint8_t> raw(saved.first, saved.first + saved.second);
  Serializer back_ser(raw.data(), raw.size());
  tfrag3::Level back;
  back.serialize(back_ser);
  g_tie_lod = parse_tie_lod(write_tie_lod(side));
  CHECK(g_tie_lod.size() == 4);
  auto bg = convert_level(back, back.level_name, true, tfrag3::TIE_GEOS);
  const char* why = bg3_validate(bg.data(), bg.size());
  CHECK(why == nullptr);
  if (why) printf("validate: %s\n", why);
  const Bg3Header* h = bg3_header(bg.data());
  const Bg3Tree* tr = bg3_trees(bg.data());
  uint32_t lod_at = 0, by_geo[4] = {0, 0, 0, 0};
  int ti = 0;
  for (int geo = 0; geo < 4; geo++) {
    const auto& tree = lev.tie_trees[geo][0];
    // with the .fr3's groups replaced by the .tlod's, tagged with the
    // instance (or none, for the one that hangs from no node)
    tfrag3::TieTree tagged = tree;
    for (size_t k = 0; k < tagged.static_draws.size(); k++) {
      auto& vg = tagged.static_draws[k].vis_groups;
      vg.clear();
      for (const auto& g : side[{geo, 0}].draws[k]) {
        tfrag3::StripDraw::VisGroup x;
        const int i = g.id - kLodFirstId;
        x.vis_idx_in_pc_bvh = i < 40 ? (uint16_t)i : (uint16_t)0xffff;
        x.num_inds = g.num_inds;
        x.num_tris = g.num_tris;
        vg.push_back(x);
      }
    }
    for (int c = 0; c < tfrag3::kNumTieCategories; c++) {
      const size_t d0 = tree.category_draw_indices[c], d1 = tree.category_draw_indices[c + 1];
      if (d0 == d1) continue;
      if (ti >= (int)h->num_trees) break;
      const Bg3Tree& t = tr[ti];
      CHECK(t.geo == geo);
      CHECK(t.tie_lod != 0);
      if (!lod_at) lod_at = t.tie_lod;
      CHECK(t.tie_lod == lod_at);  // one table for every model and category
      CHECK(bg3_tris_by_instance(bg.data(), &t) == reference_tie_tris(tagged, d0, d1, (int)t.st_shift));
      by_geo[geo] += t.num_tris;
      ti++;
    }
  }
  if (lod_at) {
    const Bg3TieLod* lod = BG3_AT(bg.data(), Bg3TieLod, lod_at);
    CHECK(lod->num_instances == (uint32_t)kLodInstances);
    CHECK(lod->num_protos == (uint32_t)kLodProtos);
    const Bg3TieInstance* bi = BG3_AT(bg.data(), Bg3TieInstance, lod->instances);
    const Bg3TieProto* bp = BG3_AT(bg.data(), Bg3TieProto, lod->protos);
    for (int i = 0; i < kLodInstances; i++) {
      CHECK(bi[i].vis_id == inst[i].id && bi[i].proto == inst[i].proto);
      CHECK(bi[i].parent == (i < 40 ? 4 + i / 5 : 0xffff));
      CHECK(!memcmp(bi[i].sphere, inst[i].sphere, 16));
    }
    for (int i = 0; i < kLodProtos; i++)
      CHECK(bp[i].flags == protos[i].flags && !memcmp(bp[i].dists, protos[i].dists, 16) &&
            bp[i].envmap_rfade == protos[i].envmap_rfade && bp[i].envmap_fade_far == protos[i].envmap_fade_far);

    // A frame: every instance drawn by exactly one tree, the one of its model
    // (bg3_group_on, which the game tree's drawing uses), none twice, the
    // hidden ones by none, and the one without a node by model 0 alone.
    std::vector<uint8_t> node(12, 0), choice(kLodInstances);
    for (int i = 0; i < kLodInstances; i++) choice[i] = (uint8_t)(rnd(5) == 4 ? 0xff : rnd(4));
    std::vector<uint32_t> drawn(kLodInstances + 1, 0), want(kLodInstances + 1, 0);
    for (int geo = 0; geo < 4; geo++)
      for (size_t k = 0; k < side[{geo, 0}].draws.size(); k++)
        for (const auto& g : side[{geo, 0}].draws[k]) {
          const int i = g.id - kLodFirstId;
          if (i < 40 ? choice[i] == geo : geo == 0) want[i] += g.num_tris;
        }
    for (uint32_t q = 0; q < h->num_trees; q++) {
      const Bg3Tree& t = tr[q];
      if (!t.tie_lod) continue;
      const Bg3Group* g = BG3_AT(bg.data(), Bg3Group, t.groups);
      std::vector<TriKey> tris = bg3_tris_by_instance(bg.data(), &t);
      for (const auto& x : tris) {
        const int inst_tag = std::get<0>(x);
        Bg3Group probe{};
        probe.inst = (uint16_t)inst_tag;
        probe.vis_idx = inst_tag == 0xffff ? (uint16_t)0xffff : (uint16_t)(4 + inst_tag / 5);
        if (bg3_group_on(&t, &probe, node.data(), choice.data()))
          drawn[inst_tag == 0xffff ? kLodInstances - 1 : inst_tag]++;
      }
      (void)g;
    }
    // triangles counted per instance and geom must match the source's
    int differ = 0;
    for (int i = 0; i < kLodInstances; i++) differ += drawn[i] != want[i];
    CHECK(differ == 0);
    printf("tie lod: %d instances, models 0..3 %u %u %u %u triangles, each instance drawn once in its model\n",
           kLodInstances, by_geo[0], by_geo[1], by_geo[2], by_geo[3]);
  }

  // A .tlod that is not the .fr3's is refused, never guessed at.
  auto refused = [&](TieLodSide bad, const char* what) {
    g_tie_lod = bad;
    bool threw = false;
    try {
      convert_level(back, back.level_name, false, tfrag3::TIE_GEOS);
    } catch (const std::exception&) {
      threw = true;
    }
    CHECK(threw);
    if (!threw) printf("not refused: %s\n", what);
  };
  {
    TieLodSide bad = side;
    bad[{2, 0}].draws[1][0].num_inds += 2;
    refused(bad, "a group's indices");
  }
  {
    TieLodSide bad = side;
    bad.erase({3, 0});
    refused(bad, "a missing model");
  }
  {
    TieLodSide bad = side;
    bad[{1, 0}].instances[3].sphere[0] += 1.f;
    refused(bad, "other instances in one model");
  }
  {
    TieLodSide bad = side;
    // a group put on an instance under another node
    auto& g = bad[{0, 0}].draws[0][0];
    int i = g.id - kLodFirstId;
    i = i < 40 ? (i + 5) % 40 : 0;
    g.id = (uint16_t)(kLodFirstId + i);
    g.proto = inst[i].proto;
    refused(bad, "a group of another node's instance");
  }
  bool threw = false;
  try {
    std::vector<uint8_t> junk = write_tie_lod(side);
    junk.resize(junk.size() - 3);
    parse_tie_lod(junk);
  } catch (const std::exception&) {
    threw = true;
  }
  CHECK(threw);
  g_tie_lod.clear();
  printf("tie lod: a .tlod that is not the .fr3's is refused\n");
}

void split_checks() {
  tfrag3::Level lev;
  lev.level_name = "sunken";
  lev.textures.push_back(make_texture(16, 8, false));
  lev.textures.push_back(make_texture(4, 4, true));
  lev.textures.push_back(make_texture(64, 32, true));
  {
    tfrag3::TfragTree t = make_tree(150000, 1, 3, 30, 300, tfrag3::TFragmentTreeKind::NORMAL);
    auto& sd = t.draws[0];
    sd.runs.clear();
    sd.vis_groups.clear();
    sd.plain_indices.clear();
    tfrag3::StripDraw::VisGroup vg;
    vg.vis_idx_in_pc_bvh = 3;
    uint32_t inds = 0;
    for (uint32_t v0 = 0; v0 + 256 <= 150000; v0 += 254) {
      tfrag3::StripDraw::VertexRun run;
      run.length = 256;
      run.vertex0 = v0;
      sd.runs.push_back(run);
      inds += run.length + 1;
      vg.num_tris += run.length - 2;
    }
    vg.num_inds = inds;
    sd.vis_groups.push_back(vg);
    lev.tfrag_trees[0].push_back(t);
  }
  {
    tfrag3::TieTree t = make_tie_tree(12, 64, 3);
    const uint32_t nv = 90000;
    t.packed_vertices.vertices.resize(nv);
    for (uint32_t i = 0; i < nv; i++) {
      auto& v = t.packed_vertices.vertices[i];
      v = {};
      v.x = (float)((int)rnd(20000) - 10000);
      v.y = (float)((int)rnd(20000) - 10000);
      v.z = (float)((int)rnd(20000) - 10000);
      v.s = (float)((int)rnd(4000) - 2000) / 300.f;
      v.t = (float)((int)rnd(4000) - 2000) / 300.f;
    }
    t.packed_vertices.matrix_groups.clear();
    tfrag3::PackedTieVertices::MatrixGroup mg;
    mg.matrix_idx = -1;
    mg.start_vert = 0;
    mg.end_vert = nv;
    mg.has_normals = false;
    t.packed_vertices.matrix_groups.push_back(mg);
    t.packed_vertices.color_indices.assign(nv, 0);
    for (auto& c : t.packed_vertices.color_indices) c = rnd(64);
    t.static_draws.clear();
    for (auto& c : t.category_draw_indices) c = 0;
    t.instanced_wind_draws.clear();
    uint32_t next = 0;
    for (int d = 0; d < 3; d++) {
      tfrag3::InstancedStripDraw wd;
      wd.mode.as_int() = rng() & 0x07ffffff;
      wd.tree_tex_id = (int)rnd(3);
      for (int gi = 0; gi < 120; gi++) {
        tfrag3::InstancedStripDraw::InstanceGroup ig;
        ig.instance_idx = rnd(5);
        ig.vis_idx = rnd(12);
        size_t before = wd.vertex_index_stream.size();
        for (int k = 0; k < 250; k++) wd.vertex_index_stream.push_back(next++ % nv);
        wd.vertex_index_stream.push_back(UINT32_MAX);
        ig.num = (uint32_t)(wd.vertex_index_stream.size() - before);
        wd.instance_groups.push_back(ig);
      }
      t.instanced_wind_draws.push_back(wd);
    }
    lev.tie_trees[0].push_back(t);
  }
  auto bg = convert_level(lev, lev.level_name, false, 1);
  const char* why = bg3_validate(bg.data(), bg.size());
  CHECK(why == nullptr);
  if (why) printf("validate: %s\n", why);
  const Bg3Header* h = bg3_header(bg.data());
  const Bg3Tree* tr = bg3_trees(bg.data());
  {
    auto want = reference_tris(lev.tfrag_trees[0][0]);
    auto got = bg3_tris(bg.data(), tr);
    CHECK(want == got);
    CHECK(tr[0].num_segments >= 3);
    const Bg3Segment* sg = BG3_AT(bg.data(), Bg3Segment, tr[0].segments);
    for (uint32_t k = 0; k < tr[0].num_segments; k++) CHECK(sg[k].num_verts <= 65535u && sg[k].num_verts);
    printf("one visibility group past 16-bit indices: %zu triangles match over %u segments\n", want.size(),
           tr[0].num_segments);
  }
  {
    CHECK(h->wind_table != 0);
    if (!h->wind_table) return;
    tfrag3::TieTree tree = lev.tie_trees[0][0];
    tree.unpack();
    const Bg3WindSet* ws = BG3_AT(bg.data(), Bg3WindSet, h->wind_table);
    const Bg3WindTree* wt = BG3_AT(bg.data(), Bg3WindTree, ws->trees);
    CHECK(ws->num_trees >= 2);
    // the parts' groups, in order, are the source's groups in order
    size_t di = 0, gi = 0, at = 0;
    uint32_t tris = 0;
    bool same = true;
    for (uint32_t p = 0; p < ws->num_trees; p++) {
      const Bg3WindTree& w = wt[p];
      CHECK(w.num_verts <= 65535u);
      CHECK(w.num_instances == tree.wind_instance_info.size());
      const auto* V = BG3_AT(bg.data(), Bg3Vertex, w.verts);
      const auto* I = BG3_AT(bg.data(), uint16_t, w.indices);
      const auto* D = BG3_AT(bg.data(), Bg3WindDraw, w.draws);
      const auto* G = BG3_AT(bg.data(), Bg3WindGroup, w.groups);
      for (uint32_t k = 0; k < w.num_draws; k++)
        for (uint32_t j = 0; j < D[k].num_groups; j++) {
          while (gi >= tree.instanced_wind_draws[di].instance_groups.size()) { di++; gi = 0; at = 0; }
          const auto& d = tree.instanced_wind_draws[di];
          const auto& g = d.instance_groups[gi];
          same &= D[k].tex == d.tree_tex_id && D[k].mode == d.mode.as_int();
          tfrag3::MercDraw md;
          md.first_index = 0;
          md.index_count = g.num;
          md.no_strip = false;
          tfrag3::MercModelGroup tmp;
          tmp.indices.assign(d.vertex_index_stream.begin() + at, d.vertex_index_stream.begin() + at + g.num);
          auto want = ref_merc_tris(tmp, md);
          const Bg3WindGroup& bgp = G[D[k].first_group + j];
          same &= bgp.instance == g.instance_idx && bgp.num_indices == want.size() * 3;
          for (size_t t = 0; t < want.size() && same; t++)
            for (int c = 0; c < 3; c++) {
              const auto& pv = tree.unpacked.vertices[want[t][c]];
              const Bg3Vertex& q = V[I[bgp.first_index + 3 * t + c]];
              same &= q.x == pv.x / 4096.f && q.y == pv.y / 4096.f && q.z == pv.z / 4096.f;
            }
          tris += (uint32_t)want.size();
          at += g.num;
          gi++;
        }
    }
    CHECK(same);
    CHECK(di == tree.instanced_wind_draws.size() - 1 && gi == tree.instanced_wind_draws.back().instance_groups.size());
    printf("swaying scenery past 65535 vertices: %u triangles match over %u parts\n", tris, ws->num_trees);
  }
}

// ---- compressed textures ----------------------------------------------------
// One texel as the PICA samples it, from Azahar's texture_decode.cpp (tile and
// subtile order, the ETC1 block's fields, 4-bit alpha), written apart from
// the encoder. x, y are memory coordinates.
void pica_sample(const uint8_t* level, uint32_t w, uint8_t fmt, uint32_t x, uint32_t y, int out[4]) {
  const uint32_t tile = (y / 8) * (w / 8) + x / 8, tx = x % 8, ty = y % 8;
  if (fmt == BG3_TEX_ETC1 || fmt == BG3_TEX_ETC1A4) {
    static const int mod[8][2] = {{2, 8}, {5, 17}, {9, 29}, {13, 42}, {18, 60}, {24, 80}, {33, 106}, {47, 183}};
    const uint32_t each = fmt == BG3_TEX_ETC1 ? 8 : 16;
    const uint8_t* p = level + tile * 4 * each + (tx / 4 + 2 * (ty / 4)) * each;
    uint32_t sx = tx % 4, sy = ty % 4;
    out[3] = 255;
    if (fmt == BG3_TEX_ETC1A4) {
      uint64_t a;
      memcpy(&a, p, 8);
      out[3] = (int)((a >> (4 * (sx * 4 + sy))) & 15) * 17;
      p += 8;
    }
    uint64_t v;
    memcpy(&v, p, 8);
    const uint32_t texel = 4 * sx + sy;
    if ((v >> 32) & 1) std::swap(sx, sy);
    const bool second = sx >= 2;
    const int table = (int)(second ? (v >> 34) & 7 : (v >> 37) & 7);
    int m = mod[table][(v >> texel) & 1];
    if ((v >> (16 + texel)) & 1) m = -m;
    for (int c = 0; c < 3; c++) {
      const int byte = (int)((v >> (56 - 8 * c)) & 255);
      int base;
      if ((v >> 33) & 1) {
        int five = byte >> 3, d = byte & 7;
        if (second) five += d >= 4 ? d - 8 : d;
        CHECK(five >= 0 && five < 32);
        base = five << 3 | five >> 2;
      } else {
        const int four = second ? byte & 15 : byte >> 4;
        base = four * 17;
      }
      out[c] = std::min(255, std::max(0, base + m));
    }
    return;
  }
  uint32_t morton = 0;
  for (int j = 0; j < 3; j++) morton |= (((tx >> j) & 1) | (((ty >> j) & 1) << 1)) << (2 * j);
  if (fmt == BG3_TEX_RGB8) {
    const uint8_t* p = level + (tile * 64 + morton) * 3;
    out[0] = p[2];
    out[1] = p[1];
    out[2] = p[0];
    out[3] = 255;
    return;
  }
  if (fmt == BG3_TEX_RGB565) {
    uint16_t v;
    memcpy(&v, level + (tile * 64 + morton) * 2, 2);
    const int r = v >> 11, g = (v >> 5) & 63, b = v & 31;
    out[0] = r << 3 | r >> 2;
    out[1] = g << 2 | g >> 4;
    out[2] = b << 3 | b >> 2;
    out[3] = 255;
    return;
  }
  const uint8_t* q = level + (tile * 64 + morton) * 4;
  out[0] = q[3];
  out[1] = q[2];
  out[2] = q[1];
  out[3] = q[0];
}

void texture_checks() {
  tfrag3::Level lev;
  lev.level_name = "beach";
  // smooth colours with some grain, as painted textures are
  auto painted = [&](int w, int h, auto&& alpha, int grain) {
    tfrag3::Texture t = make_texture(w, h, false);
    for (int y = 0; y < h; y++)
      for (int x = 0; x < w; x++) {
        const int g = grain ? (int)rnd(grain) : 0;
        const int r = 60 + 100 * x / w + g, gg = 80 + 90 * y / h + g, b = 40 + 60 * (x + y) / (w + h) + g;
        t.data[y * w + x] = (uint32_t)r | (uint32_t)gg << 8 | (uint32_t)b << 16 | (uint32_t)alpha(x, y) << 24;
      }
    return t;
  };
  auto solid = [](int, int) { return 0x80; };
  auto half = [](int, int) { return 0x40; };
  auto cut = [](int x, int y) { return (x / 5 + y / 3) % 2 ? 0x80 : 0; };
  auto fade = [](int x, int) { return x * 2; };
  struct Want {
    uint8_t fmt, alpha_max;
    const char* what;
  };
  std::vector<Want> want;
  auto tex = [&](tfrag3::Texture t, Want w) {
    lev.textures.push_back(std::move(t));
    want.push_back(w);
    return (int)lev.textures.size() - 1;
  };
  tfrag3::TfragTree t = make_tree(3000, 8, 8, 30, 300, tfrag3::TFragmentTreeKind::NORMAL);
  auto use = [&](size_t d, int tx, bool blend) {
    t.draws[d].tree_tex_id = tx;
    u32& m = t.draws[d].mode.as_int();
    m = (m & ~(1u << 20)) | (blend ? 1u << 20 : 0);
  };
  use(0, tex(painted(64, 32, solid, 12), {BG3_TEX_ETC1, 0x80, "opaque"}), false);
  use(1, tex(painted(128, 128, cut, 12), {BG3_TEX_ETC1A4, 0x80, "cutout"}), true);
  use(2, tex(painted(16, 64, half, 12), {BG3_TEX_ETC1, 0x40, "even half alpha"}), true);
  use(3, tex(painted(64, 64, fade, 12), {BG3_TEX_RGBA8, 255, "blended fade"}), true);
  use(4, tex(make_texture(32, 32, false), {BG3_TEX_RGB565, 0x80, "noise"}), false);
  use(5, tex(make_texture(32, 32, true), {BG3_TEX_RGBA8, 255, "noisy cutout"}), false);
  use(6, tex(painted(8, 8, solid, 0), {BG3_TEX_ETC1, 0x80, "smallest"}), false);
  use(7, tex(painted(64, 64, fade, 12), {BG3_TEX_ETC1A4, 126, "unblended fade"}), false);
  lev.tfrag_trees[0].push_back(t);
  auto model = [&](const char* name, int tx, bool envmap, bool blend) {
    auto m = make_merc_model(lev.merc_data, name, 200, 4, 3, envmap);
    for (auto& e : m.effects) {
      e.envmap_texture = (u32)tx;
      for (auto& d : e.all_draws) {
        d.tree_tex_id = tx;
        d.mode.as_int() = (d.mode.as_int() & ~(1u << 20)) | (blend ? 1u << 20 : 0);
      }
    }
    lev.merc_data.models.push_back(m);
  };
  model("plain-lod0", tex(painted(64, 64, cut, 12), {BG3_TEX_ETC1A4, 255, "character"}), false, false);
  model("shiny-lod0", tex(painted(64, 64, solid, 12), {BG3_TEX_RGBA8, 255, "shiny character"}), true, false);
  model("glass-lod0", tex(painted(64, 64, half, 12), {BG3_TEX_RGBA8, 255, "blended character"}), false, true);
  tex(painted(64, 64, solid, 12), {BG3_TEX_RGBA8, 255, "used by nothing here"});

  // With no limit every texel comes back exactly; with one, the textures
  // take no more than it, and a larger one never leaves the worst texture
  // further from the original.
  uint64_t own = 0;
  double before = 100.0;
  for (int pass = 0; pass < 12; pass++) {
    g_texture_bytes = pass ? own * (12 - pass) / 12 : UINT64_MAX;
    auto bg = convert_level(lev, lev.level_name, false, 1);
    CHECK(bg3_validate(bg.data(), bg.size()) == nullptr);
    uint64_t sum = 0;
    double low = 100.0;
    for (size_t i = 0; i < want.size(); i++) {
      const Bg3Texture& t = bg3_textures(bg.data())[i];
      const auto& src = lev.textures[i];
      sum += (t.size + 127) & ~127u;
      double err = 0, n = 0;
      bool same = t.w == src.w && t.h == src.h;
      for (uint32_t y = 0; y < t.h; y++)
        for (uint32_t x = 0; x < t.w; x++) {
          int s[4];
          pica_sample(bg.data() + t.data, t.w, t.fmt, x, t.h - 1 - y, s);
          const uint32_t c = src.data[y * t.w + x];
          const int a = (s[3] * t.alpha_max + 127) / 255;
          if (s[0] != (int)(c & 255) || s[1] != (int)(c >> 8 & 255) || s[2] != (int)(c >> 16 & 255) || a != (int)(c >> 24))
            same = false;
          if (!(c >> 24)) continue;
          for (int q = 0; q < 3; q++) err += (s[q] - (int)(c >> (8 * q) & 255)) * (s[q] - (int)(c >> (8 * q) & 255));
          n += 3;
        }
      const bool kept = t.fmt == BG3_TEX_RGBA8 || t.fmt == BG3_TEX_RGB8;
      CHECK(!kept || same);
      CHECK(pass || kept);
      if (err > 0) low = std::min(low, 10 * std::log10(255.0 * 255.0 * n / err));
    }
    if (!pass) own = sum;
    CHECK(sum <= g_texture_bytes || low < 100.0);
    if (sum <= g_texture_bytes) CHECK(low <= before + 0.7);  // (level 0 only; the choice counts every level)
    before = std::min(before, low);
    printf("textures limit %2d/12: %llu of %llu bytes, worst %.1f dB\n", 12 - pass, (unsigned long long)sum,
           (unsigned long long)own, low);
  }

  g_texture_bytes = 0;  // the smallest form of each
  auto bg = convert_level(lev, lev.level_name, true, 1);
  g_texture_bytes = UINT64_MAX;
  const char* why = bg3_validate(bg.data(), bg.size());
  CHECK(why == nullptr);
  if (why) {
    printf("validate: %s\n", why);
    return;
  }
  const Bg3Texture* tx = bg3_textures(bg.data());
  double worst_psnr = 100, worst_alpha = 0;
  for (size_t i = 0; i < want.size(); i++) {
    CHECK(tx[i].fmt == want[i].fmt && tx[i].alpha_max == want[i].alpha_max);
    if (tx[i].fmt != want[i].fmt || tx[i].alpha_max != want[i].alpha_max)
      printf("%s: format %u alpha_max %u\n", want[i].what, tx[i].fmt, tx[i].alpha_max);
    // every level against a box-filtered copy of the source
    std::vector<std::array<double, 4>> img(lev.textures[i].data.size());
    for (size_t k = 0; k < img.size(); k++)
      for (int c = 0; c < 4; c++) img[k][c] = (lev.textures[i].data[k] >> (8 * c)) & 255;
    uint32_t w = tx[i].w, h = tx[i].h, at = tx[i].data;
    for (uint32_t l = 0; l <= tx[i].levels; l++) {
      double err = 0, n = 0;
      for (uint32_t y = 0; y < h; y++)
        for (uint32_t x = 0; x < w; x++) {
          int s[4];
          pica_sample(bg.data() + at, w, tx[i].fmt, x, h - 1 - y, s);
          const auto& c = img[y * w + x];
          const double a = s[3] * (double)tx[i].alpha_max / 255.0;
          worst_alpha = std::max(worst_alpha, std::fabs(a - c[3]));
          if (c[3] < 1.0) continue;
          for (int q = 0; q < 3; q++) err += (s[q] - c[q]) * (s[q] - c[q]);
          n += 3;
        }
      const double db = err > 0 ? 10 * std::log10(255.0 * 255.0 * n / err) : 100;
      worst_psnr = std::min(worst_psnr, db);
      CHECK(db > 30);
      if (db <= 30) printf("%s level %u: %.1f dB\n", want[i].what, l, db);
      std::vector<std::array<double, 4>> next(w / 2 * (h / 2));
      for (uint32_t y = 0; y < h / 2; y++)
        for (uint32_t x = 0; x < w / 2; x++) {
          double as = 0, cs[3] = {0, 0, 0}, ps[3] = {0, 0, 0};
          for (int k = 0; k < 4; k++) {
            const auto& c = img[(2 * y + k / 2) * w + 2 * x + k % 2];
            as += c[3];
            for (int q = 0; q < 3; q++) cs[q] += c[q] * c[3], ps[q] += c[q];
          }
          for (int q = 0; q < 3; q++) next[y * (w / 2) + x][q] = as > 0 ? cs[q] / as : ps[q] / 4;
          next[y * (w / 2) + x][3] = as / 4;
        }
      at += w * h * bg3_tex_bits(tx[i].fmt) / 8;
      img.swap(next);
      w /= 2;
      h /= 2;
    }
    CHECK(at == tx[i].data + tx[i].size);
  }
  CHECK(worst_alpha < 9.5);
  printf("textures: %zu in the expected formats; every level at least %.1f dB from the source, alpha within %.1f of 128\n",
         want.size(), worst_psnr, worst_alpha);
}

int self_test() {
  // --- level with textures and three detail levels, one tree past 65535 verts
  tfrag3::Level lev;
  lev.level_name = "training";
  lev.textures.push_back(make_texture(16, 8, false));
  lev.textures.push_back(make_texture(4, 4, true));
  lev.textures.push_back(make_texture(64, 32, true));
  lev.tfrag_trees[0].push_back(make_tree(150000, 160, 3, 30, 300, tfrag3::TFragmentTreeKind::NORMAL, true));
  lev.tfrag_trees[0].push_back(make_tree(500, 5, 3, 4, 20, tfrag3::TFragmentTreeKind::TRANS));
  lev.tfrag_trees[1].push_back(make_tree(3000, 10, 3, 30, 300, tfrag3::TFragmentTreeKind::NORMAL));
  lev.tfrag_trees[2].push_back(make_tree(1000, 8, 3, 30, 300, tfrag3::TFragmentTreeKind::NORMAL));
  lev.tie_trees[0].push_back(make_tie_tree(12, 64, 3));
  lev.tie_trees[1].push_back(make_tie_tree(12, 64, 3));  // geo 1: not written with tie_geos=1
  lev.shrub_trees.push_back(make_shrub_tree(40, 3));
  lev.merc_data.models.push_back(make_merc_model(lev.merc_data, "eichar-lod0", 3000, 60, 6, true));
  lev.merc_data.models.push_back(make_merc_model(lev.merc_data, "orb-cache-top-lod0", 200, 4, 3, false));
  lev.merc_data.models.push_back(make_merc_model(lev.merc_data, "sage-lod0", 1500, 40, 2, false));
  add_mod_effect(lev.merc_data, lev.merc_data.models.back(), 700, 2, 3);

  // Write and read back through OpenGOAL's serializer and zstd, as the
  // extractor and its loader do.
  Serializer ser;
  lev.serialize(ser);
  auto saved = ser.get_save_result();
  auto packed = compression::compress_zstd(saved.first, saved.second);
  const char* path = "/tmp/bg3-self-test.fr3";
  FILE* fp = fopen(path, "wb");
  fwrite(packed.data(), 1, packed.size(), fp);
  fclose(fp);
  tfrag3::Level back = load_fr3(path);
  auto bg = convert_level(back, back.level_name, true, 1);

  const char* why = bg3_validate(bg.data(), bg.size());
  CHECK(why == nullptr);
  if (why) printf("validate: %s\n", why);
  const Bg3Header* h = bg3_header(bg.data());
  CHECK(!strcmp(h->level, "training"));
  CHECK(h->num_textures == 3);
  CHECK(h->num_trees == 4 + 6 + 1);  // 4 tfrag, 6 tie categories, 1 shrub

  // triangles, tree by tree, in the order geo 0, 1, 2
  const Bg3Tree* tr = bg3_trees(bg.data());
  int ti = 0;
  bool split_seen = false;
  for (int geo = 0; geo < 3; geo++)
    for (const auto& tree : lev.tfrag_trees[geo]) {
      auto want = reference_tris(tree);
      auto got = bg3_tris(bg.data(), tr + ti);
      CHECK(tr[ti].geo == geo);
      CHECK(tr[ti].kind == (uint8_t)tree.kind);
      CHECK(want.size() == got.size());
      CHECK(want == got);
      CHECK(tr[ti].num_tris == want.size());
      if (tr[ti].num_segments > 1) split_seen = true;
      printf("tree %d: %zu triangles match, %u segments\n", ti, want.size(), tr[ti].num_segments);
      ti++;
    }
  CHECK(split_seen);
  // tie categories: 0+3 -> normal (two BG3 trees), 1 -> trans, 6..8 -> envmap second
  {
    const auto& tie = lev.tie_trees[0][0];
    const int cats[] = {0, 1, 3, 6, 7, 8};
    const uint8_t kinds[] = {BG3_KIND_TIE_NORMAL, BG3_KIND_TIE_TRANS, BG3_KIND_TIE_NORMAL,
                             BG3_KIND_TIE_ENVMAP_SECOND, BG3_KIND_TIE_ENVMAP_SECOND_TRANS,
                             BG3_KIND_TIE_ENVMAP_SECOND_WATER};
    int found = 0;
    for (int c = 0; c < 6; c++) {
      size_t d0 = tie.category_draw_indices[cats[c]], d1 = tie.category_draw_indices[cats[c] + 1];
      // find the BG3 tree with this kind and the same triangles
      bool ok = false;
      for (uint32_t k = 4; k < h->num_trees; k++) {
        if (tr[k].kind != kinds[c]) continue;
        auto want = reference_tie_tris(tie, d0, d1, (int)tr[k].st_shift);
        auto got = bg3_tris(bg.data(), tr + k);
        if (want == got && !want.empty()) {
          ok = true;
          printf("tie category %d: %zu triangles match (st_shift %u)\n", cats[c], want.size(), tr[k].st_shift);
          CHECK(tr[k].st_shift == 12);
        }
      }
      CHECK(ok);
      found += ok;
    }
    (void)found;
    // envmap second draws: every vertex's normal and tint against the
    // unpacked vertex it came from (GL_INT_2_10_10_10_REV, normalized)
    tfrag3::TieTree u = tie;
    u.unpack();
    uint32_t env_checked = 0, env_with_normal = 0;
    for (uint32_t k = 0; k < h->num_trees; k++) {
      const bool env = tr[k].kind == BG3_KIND_TIE_ENVMAP_SECOND ||
                       tr[k].kind == BG3_KIND_TIE_ENVMAP_SECOND_TRANS ||
                       tr[k].kind == BG3_KIND_TIE_ENVMAP_SECOND_WATER;
      const Bg3Segment* sg = BG3_AT(bg.data(), Bg3Segment, tr[k].segments);
      for (uint32_t s2 = 0; s2 < tr[k].num_segments; s2++) {
        CHECK(env == (sg[s2].envmap != 0));
        if (!env) continue;
        const Bg3Vertex* V = BG3_AT(bg.data(), Bg3Vertex, sg[s2].verts);
        const Bg3EnvVertex* EV = BG3_AT(bg.data(), Bg3EnvVertex, sg[s2].envmap);
        for (uint32_t v = 0; v < sg[s2].num_verts; v++) {
          bool hit = false;
          for (const auto& pv : u.unpacked.vertices) {
            if (pv.x / 4096.f != V[v].x || pv.y / 4096.f != V[v].y || pv.z / 4096.f != V[v].z) continue;
            if (pv.r != EV[v].tint[0] || pv.g != EV[v].tint[1] || pv.b != EV[v].tint[2] ||
                pv.a != EV[v].tint[3])
              continue;
            bool same = true;
            for (int q = 0; q < 3; q++) {
              int32_t c = (int32_t)(pv.nor << (22 - 10 * q)) >> 22;  // sign-extend field q
              double gl = std::max(c / 511.0, -1.0);
              same &= gl == EV[v].n[q] / 511.0;
            }
            if (!same) continue;
            hit = true;
            env_with_normal += pv.nor != 0;
            break;
          }
          CHECK(hit);
          env_checked++;
        }
      }
    }
    CHECK(env_checked > 0 && env_with_normal > 0);
    printf("tie envmap: %u vertices carry their normal and tint (%u with normals)\n", env_checked,
           env_with_normal);
  }

  // shrub triangles, base colours and the colour formula
  {
    const Bg3Tree* st = nullptr;
    for (uint32_t k = 0; k < h->num_trees; k++)
      if (tr[k].kind == BG3_KIND_SHRUB) st = tr + k;
    CHECK(st != nullptr);
    if (st) {
      const auto& shrub = lev.shrub_trees[0];
      auto want = reference_shrub_tris(shrub, (int)st->st_shift);
      auto got = bg3_tris(bg.data(), st);
      CHECK(!want.empty() && want == got);
      printf("shrub: %zu triangles match\n", want.size());
      // colours: blend a palette, expand, compare with OpenGOAL's shrub.vert
      // (base/255 * tod/255 * 4) after the 3DS combiner's x2 / x4
      int32_t itimes[4][4];
      for (auto& q : itimes)
        for (auto& w : q) w = (int32_t)rng();
      std::vector<uint8_t> pal(st->tod_colors * 4 + 16);
      bg3_tod_blend(bg.data() + st->tod, st->tod_colors, itimes, pal.data());
      tfrag3::ShrubTree u = shrub;
      u.unpack();
      const Bg3Segment* sg = BG3_AT(bg.data(), Bg3Segment, st->segments);
      double worst = 0;
      for (uint32_t s2 = 0; s2 < st->num_segments; s2++) {
        std::vector<uint8_t> out(sg[s2].num_verts * 4);
        bg3_expand_colors(bg.data(), sg + s2, pal.data(), out.data());
        const Bg3Vertex* V = BG3_AT(bg.data(), Bg3Vertex, sg[s2].verts);
        const uint16_t* C = BG3_AT(bg.data(), uint16_t, sg[s2].color_index);
        const uint8_t* B = bg.data() + sg[s2].base_rgb;
        for (uint32_t v = 0; v < sg[s2].num_verts; v++) {
          // find the source vertex by position to get its base colour
          bool found = false;
          for (const auto& uv : u.unpacked.vertices) {
            if (uv.x / 4096.f != V[v].x || uv.y / 4096.f != V[v].y || uv.z / 4096.f != V[v].z ||
                uv.color_index != C[v] || uv.rgba_base[0] != B[4 * v] || uv.rgba_base[1] != B[4 * v + 1] ||
                uv.rgba_base[2] != B[4 * v + 2])
              continue;
            found = true;
            for (int ch = 0; ch < 3; ch++) {
              double theirs = uv.rgba_base[ch] / 255.0 * pal[4 * C[v] + ch] / 255.0 * 4;
              double ours = out[4 * v + ch] / 255.0 * 2;
              if (theirs <= 2.0) worst = std::max(worst, std::fabs(theirs - ours));
            }
            double theirs_a = pal[4 * C[v] + 3] / 255.0 * 4, ours_a = out[4 * v + 3] / 255.0 * 4;
            worst = std::max(worst, std::fabs(theirs_a - ours_a));
            break;
          }
          CHECK(found);
        }
      }
      printf("shrub colour: worst difference %.5f (one byte step is %.5f)\n", worst, 2.0 / 255);
      CHECK(worst <= 1.0 / 255 + 1e-9);
    }
  }

  // textures: level 0 round trip (with small-texture repeat) and level 1
  const Bg3Texture* tx = bg3_textures(bg.data());
  for (uint32_t i = 0; i < h->num_textures; i++) {
    const auto& src = lev.textures[i];
    const uint8_t* d = bg.data() + tx[i].data;
    uint32_t W = tx[i].w, H = tx[i].h;
    CHECK(W == std::max<uint32_t>(src.w, 8) && H == std::max<uint32_t>(src.h, 8));
    bool ok = true;
    for (uint32_t y = 0; y < H; y++)
      for (uint32_t x = 0; x < W; x++) {
        uint32_t k = ((y / 8) * (W / 8) + x / 8) * 64;  // independent Morton walk
        uint32_t bit = 0;
        for (uint32_t j = 0; j < 3; j++) {
          bit |= ((x >> j) & 1) << (2 * j);
          bit |= ((y >> j) & 1) << (2 * j + 1);
        }
        const uint8_t* q = d + 4 * (k + bit);
        // memory row y is sampled at t of image row H-1-y (PICA rows run
        // bottom-up); the image repeats to fill small textures
        uint32_t iy = H - 1 - y;
        uint32_t p = src.data[(iy % src.h) * src.w + x % src.w];
        if (q[3] != (uint8_t)p || q[2] != (uint8_t)(p >> 8) || q[1] != (uint8_t)(p >> 16) ||
            q[0] != (uint8_t)(p >> 24))
          ok = false;
      }
    CHECK(ok);
    if (tx[i].levels >= 1) {
      // level 1 texel (0,0) from the four level-0 texels
      uint32_t a = 0, ws[3] = {0, 0, 0};
      for (int dy = 0; dy < 2; dy++)
        for (int dx = 0; dx < 2; dx++) {
          uint32_t p = src.data[(dy % src.h) * src.w + dx % src.w];
          uint32_t pa = p >> 24;
          a += pa;
          for (int c = 0; c < 3; c++) ws[c] += pa * ((p >> (8 * c)) & 255);
        }
      // image texel (0,0) of level 1 sits in the last memory row of level 1
      const uint32_t W1 = W / 2, H1 = H / 2, y1 = H1 - 1;
      uint32_t k1 = (y1 / 8) * (W1 / 8) * 64, bit1 = 0;
      for (uint32_t j = 0; j < 3; j++) bit1 |= ((y1 >> j) & 1) << (2 * j + 1);
      const uint8_t* l1 = d + W * H * 4 + 4 * (k1 + bit1);
      CHECK(l1[0] == (a + 2) / 4);
      if (a) CHECK(l1[3] == (ws[0] + a / 2) / a);
    }
  }

  // time of day against OpenGOAL's own interpolation
  for (int trial = 0; trial < 20; trial++) {
    int32_t itimes[4][4];
    for (auto& q : itimes)
      for (auto& w : q) w = (int32_t)rng();
    const auto& tree = lev.tfrag_trees[0][0];
    std::vector<uint8_t> want(((tree.colors.color_count + 3) / 4) * 16), got(tree.colors.color_count * 4);
    ref_interp_tod(itimes, tree.colors, want.data());
    bg3_tod_blend(bg.data() + tr[0].tod, tr[0].tod_colors, itimes, got.data());
    CHECK(!memcmp(want.data(), got.data(), got.size()));
  }

  // culling
  for (int trial = 0; trial < 20000; trial++) {
    float p[4][4], s[4];
    for (auto& r : p)
      for (auto& v : r) v = (float)((int)rnd(2001) - 1000) / 37.f;
    for (auto& v : s) v = (float)((int)rnd(2001) - 1000) / 13.f;
    s[3] = std::fabs(s[3]);
    CHECK(bg3_sphere_in_view(s, p) == (int)ref_sphere_in_view(s, p));
  }

  // detail level against the game's branch ladder, with the game's default
  // settings (far 70 m, close 30 m: meters = 70, 50, 38.57, 32.86, 30)
  const float m = 4096.f;
  const float dists[4] = {-70 * m, -50 * m, -(30 + 1.5f * 40.f / 7) * m, -30 * m};
  int compared = 0;
  for (int trial = 0; trial < 200000; trial++) {
    float z = (float)rnd(120 * 4096), r = (float)rnd(30 * 4096);
    int game = ref_tfrag_choice(z, r, dists, 1, 1);
    int ours = bg3_pick_geo(z, r, dists);
    if (game < 0) {
      CHECK(ours == 0);  // tfrag-near draws these at full detail
    } else {
      CHECK(ours == game);
      compared++;
    }
  }
  printf("detail rule matched the game on %d fragments\n", compared);

  // planes from the port's own clip matrix: points (radius 0) must be inside
  // exactly when the clip-space test -w <= x,y <= w passes.
  int inside = 0;
  for (int trial = 0; trial < 50; trial++) {
    float clip[4][4];
    for (auto& r : clip)
      for (auto& v : r) v = (float)((int)rnd(2001) - 1000) / 250.f;
    float planes[4][4];
    bg3_planes_from_clip(clip, planes);
    for (int k = 0; k < 2000; k++) {
      float pm[3] = {(float)((int)rnd(2001) - 1000) / 10.f, (float)((int)rnd(2001) - 1000) / 10.f,
                     (float)((int)rnd(2001) - 1000) / 10.f};
      float c[4];
      for (int i = 0; i < 4; i++)
        c[i] = clip[i][0] * pm[0] + clip[i][1] * pm[1] + clip[i][2] * pm[2] + clip[i][3];
      bool want = -c[3] <= c[0] && c[0] <= c[3] && -c[3] <= c[1] && c[1] <= c[3];
      float margin = std::min(std::min(c[3] - c[0], c[3] + c[0]), std::min(c[3] - c[1], c[3] + c[1]));
      if (std::fabs(margin) < 1e-2f) continue;  // too close to an edge to judge in floats
      float sg[4] = {pm[0] * 4096.f, pm[1] * 4096.f, pm[2] * 4096.f, 0.f};
      bool got = bg3_sphere_in_planes(sg, planes);
      CHECK(got == want);
      inside += want;
    }
  }
  printf("clip planes agreed on 100000 points (%d inside)\n", inside);
  {
    float row2[4] = {0.3f, -0.2f, 0.9f, 5.f};
    float sg[4] = {4096.f * 2, 4096.f * 3, 4096.f * -7, 0};
    CHECK(std::fabs(bg3_view_dist(row2, sg) - -(0.6f - 0.6f - 6.3f + 5.f)) < 1e-4f);
  }

  merc_checks(back, bg);
  {
    // a level checks out with its textures' data gone (the 3DS puts some of
    // it in VRAM), and nothing else may lie past the front
    const uint32_t front = bg3_header(bg.data())->front_size;
    std::vector<uint8_t> cut(bg.begin(), bg.begin() + front);
    CHECK(bg3_validate(cut.data(), bg.size()) == nullptr);
    auto bad = cut;
    reinterpret_cast<Bg3Header*>(bad.data())->front_size = front - 128;
    CHECK(bg3_validate(bad.data(), bg.size()) != nullptr);
    bad = bg;
    auto* t = reinterpret_cast<Bg3Texture*>(bad.data() + bg3_header(bg.data())->texture_table);
    std::swap(t[0].data, t[1].data);
    const char* w = bg3_validate(bad.data(), bad.size());
    CHECK(w && !strcmp(w, "texture data"));
  }
  {
    // the same level with every chunk in a block of its own, as on the 3DS
    g_chunk_bytes = 4096;
    const auto bg = convert_level(lev, lev.level_name, false, 1);
    g_chunk_bytes = BG3_CHUNK_BYTES;
    const Bg3Header* h = bg3_header(bg.data());
    std::vector<uint32_t> start(h->num_chunks + 1);
    memcpy(start.data(), bg.data() + h->chunk_table, start.size() * 4);
    CHECK(bg3_check_chunks(h, start.data()) == nullptr);
    CHECK(std::find(start.begin(), start.end(), h->front_size) != start.end());
    auto wrong = start;
    std::swap(wrong[1], wrong[2]);
    CHECK(bg3_check_chunks(h, wrong.data()) != nullptr);
    const size_t space = bg.size() + 4096 + start.size() * 256;
    auto* low = (uint8_t*)mmap(nullptr, space, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
    CHECK(low != MAP_FAILED);
    auto* table = (Bg3BlockTable*)low;
    table->num = h->num_chunks;
    uint8_t* at = low + space;  // laid out backwards, with gaps
    for (uint32_t i = 0; i < table->num; i++) {
      const uint32_t n = start[i + 1] - start[i];
      at -= n + 128;
      CHECK((uintptr_t)at % 4 == 0);
      memcpy(at, bg.data() + start[i], n);
      table->b[i] = {start[i], n, (uint32_t)(uintptr_t)at};
    }
    auto* f = (uint8_t*)(uintptr_t)table->b[0].addr;
    reinterpret_cast<Bg3Header*>(f)->blocks = (uint32_t)(uintptr_t)low;
    const char* why2 = bg3_validate(f, bg.size());
    if (why2) printf("in blocks: %s\n", why2);
    CHECK(why2 == nullptr);
    for (uint32_t i = 0; i < h->num_textures; i++) {
      const Bg3Texture& t = bg3_textures(f)[i];
      CHECK(bg3_in_one_piece(f, bg.size(), t.data, t.size));
      CHECK(!memcmp(bg3_at(f, t.data), bg.data() + t.data, t.size));
    }
    for (uint32_t i = 0; i < h->num_trees; i++) check_runs(f, bg3_trees(f) + i);
    for (uint32_t i = 0; i < h->num_trees; i++)
      CHECK(bg3_tris(f, bg3_trees(f) + i) == bg3_tris(bg.data(), bg3_trees(bg.data()) + i));
    CHECK(!bg3_in_one_piece(f, bg.size(), start[1] - 4, 8));
    printf("chunks: %u, each in a block of its own, read the same\n", h->num_chunks);
    // a cut through an item is refused
    for (uint32_t i = 0; i < table->num; i++)
      if (h->tree_table >= start[i] && h->tree_table < start[i + 1]) table->b[i].size = h->tree_table - start[i] + 4;
    why2 = bg3_validate(f, bg.size());
    CHECK(why2 && !strcmp(why2, "tree table"));
    munmap(low, space);
  }
  {
    // a damaged mod table is refused before anything reads it
    const Bg3MercModel* mm = bg3_merc_models(bg.data());
    const Bg3MercModel& sm = mm[2];
    const auto* E = BG3_AT(bg.data(), Bg3MercEffect, sm.effects);
    const Bg3MercEffect& be = E[1];
    CHECK(be.has_mod_draw && be.num_blerc_int > 2);
    auto bad = bg;
    memcpy(bad.data() + be.blerc_int, "\x28\0\0\0", 4);  // target index 40
    const char* w1 = bg3_validate(bad.data(), bad.size());
    CHECK(w1 && !strcmp(w1, "blerc target"));
    bad = bg;
    uint32_t far_v = be.num_mod_vertices;
    const uint32_t* bi = BG3_AT(bg.data(), uint32_t, be.blerc_int);
    uint32_t i = 0;
    while (bi[i] != 0xffffffffu) i++;
    memcpy(bad.data() + be.blerc_int + 4 * (i + 1), &far_v, 4);
    const char* w2 = bg3_validate(bad.data(), bad.size());
    CHECK(w2 && !strcmp(w2, "blerc vertex"));
    bad = bg;
    const auto* D = BG3_AT(bg.data(), Bg3MercDraw, sm.draws);
    const auto* B = BG3_AT(bg.data(), Bg3MercBatch, sm.batches);
    const Bg3MercDraw& md = D[be.first_draw + be.num_draws + be.num_fix_draws];
    uint16_t past = (uint16_t)be.mod_num_verts;
    memcpy(bad.data() + sm.indices + 2u * B[md.first_batch].first_index, &past, 2);
    const char* w3 = bg3_validate(bad.data(), bad.size());
    CHECK(w3 && !strcmp(w3, "merc index past vertices"));
    printf("merc mod tables: damaged blerc and mod indices refused\n");
  }
  merc_request_checks();
  wind_checks(back, bg);
  wind_math_checks();
  split_checks();
  tie_lod_checks();
  list_checks();
  texture_checks();

  printf(g_fail ? "FAIL %d\n" : "ALL PASS\n", g_fail);
  return g_fail != 0;
}
