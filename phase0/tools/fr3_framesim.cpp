// fr3_framesim.cpp — Phase 0 frame-load simulation (Jak 1 New 3DS port research).
// Loads an .fr3 with upstream's tfrag3 code, unpacks a chosen LOD scene
// (tfrag geo + tie geo + shrub counted always-visible), builds an exact
// bounding sphere per visibility group from its own vertices, then tests a
// grid of ground-level cameras (5 positions x 8 headings) against a
// 400x240 frustum. Reports visible vis-groups (= draw calls at one call per
// visible group), triangles, indices, and strip runs per frame.
// Original code written for this project; links upstream libcommon.

#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

#include "common/custom_data/Tfrag3Data.h"
#include "common/util/FileUtil.h"
#include "common/util/Serializer.h"
#include "common/util/compress.h"

namespace {

struct Vec3 {
  float x, y, z;
};
Vec3 operator-(Vec3 a, Vec3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
Vec3 operator+(Vec3 a, Vec3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
Vec3 operator*(Vec3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
float dot(Vec3 a, Vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
Vec3 cross(Vec3 a, Vec3 b) {
  return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
float len(Vec3 a) { return std::sqrt(dot(a, a)); }
Vec3 norm(Vec3 a) {
  float l = len(a);
  return l > 0 ? a * (1.f / l) : a;
}

struct Group {
  u32 draw_id;
  Vec3 center;
  float radius;
  u32 tris;
  u32 inds;
  u32 runs;
};

struct Frustum {
  // 6 planes: n . p + d >= 0 inside
  Vec3 n[6];
  float d[6];
};

Frustum make_frustum(Vec3 pos, Vec3 fwd, Vec3 up, float vfov_deg, float aspect, float near_d,
                     float far_d) {
  Vec3 right = norm(cross(fwd, up));
  Vec3 true_up = cross(right, fwd);
  float tv = std::tan(vfov_deg * 0.5f * 3.14159265f / 180.f);
  float th = tv * aspect;
  Frustum f;
  auto plane = [](Vec3 n, Vec3 p) {
    return std::pair<Vec3, float>{n, -dot(n, p)};
  };
  // near / far
  auto [nn, nd] = plane(fwd, pos + fwd * near_d);
  f.n[0] = nn; f.d[0] = nd;
  auto [fn, fd] = plane(fwd * -1.f, pos + fwd * far_d);
  f.n[1] = fn; f.d[1] = fd;
  // Side planes: each contains pos and one frustum edge direction; the
  // inward-normal sign is fixed by testing against the inward axis.
  Vec3 edge_l = norm(fwd - right * th);
  Vec3 edge_r = norm(fwd + right * th);
  Vec3 edge_b = norm(fwd - true_up * tv);
  Vec3 edge_t = norm(fwd + true_up * tv);
  f.n[2] = norm(cross(edge_l, true_up)) * -1.f;  // left: inward = +right side
  if (dot(f.n[2], right) < 0) f.n[2] = f.n[2] * -1.f;
  f.d[2] = -dot(f.n[2], pos);
  f.n[3] = norm(cross(edge_r, true_up));
  if (dot(f.n[3], right) > 0) f.n[3] = f.n[3] * -1.f;
  f.d[3] = -dot(f.n[3], pos);
  f.n[4] = norm(cross(edge_b, right));
  if (dot(f.n[4], true_up) < 0) f.n[4] = f.n[4] * -1.f;  // bottom: inward points up
  f.d[4] = -dot(f.n[4], pos);
  f.n[5] = norm(cross(edge_t, right));
  if (dot(f.n[5], true_up) > 0) f.n[5] = f.n[5] * -1.f;  // top: inward points down
  f.d[5] = -dot(f.n[5], pos);
  return f;
}

bool sphere_visible(const Frustum& f, Vec3 c, float r) {
  for (int i = 0; i < 6; i++) {
    if (dot(f.n[i], c) + f.d[i] < -r) return false;
  }
  return true;
}

template <typename VertVec>
void add_draw_groups(const tfrag3::StripDraw& draw, const VertVec& verts, bool use_strips,
                     std::vector<Group>& out, u32 draw_id) {
  // build the index stream exactly like unpack() does
  std::vector<u32> stream;
  std::vector<u32> run_starts;  // stream offset where each run begins
  for (auto& run : draw.runs) {
    run_starts.push_back((u32)stream.size());
    for (u32 ri = 0; ri < run.length; ri++) stream.push_back(run.vertex0 + ri);
    if (use_strips) stream.push_back(UINT32_MAX);
  }
  stream.insert(stream.end(), draw.plain_indices.begin(), draw.plain_indices.end());

  size_t off = 0;
  for (auto& vg : draw.vis_groups) {
    Group g{};
    g.draw_id = draw_id;
    g.tris = vg.num_tris;
    g.inds = vg.num_inds;
    g.runs = 0;
    // centroid of referenced verts
    double cx = 0, cy = 0, cz = 0;
    u32 cnt = 0;
    size_t end = std::min(stream.size(), off + vg.num_inds);
    for (size_t i = off; i < end; i++) {
      u32 idx = stream[i];
      if (idx == UINT32_MAX || idx >= verts.size()) continue;
      cx += verts[idx].x; cy += verts[idx].y; cz += verts[idx].z;
      cnt++;
    }
    if (cnt == 0) { off += vg.num_inds; continue; }
    g.center = {(float)(cx / cnt), (float)(cy / cnt), (float)(cz / cnt)};
    float r = 0;
    for (size_t i = off; i < end; i++) {
      u32 idx = stream[i];
      if (idx == UINT32_MAX || idx >= verts.size()) continue;
      Vec3 p{verts[idx].x, verts[idx].y, verts[idx].z};
      r = std::max(r, len(p - g.center));
    }
    g.radius = r;
    for (u32 rs : run_starts) {
      if (rs >= off && rs < off + vg.num_inds) g.runs++;
    }
    out.push_back(g);
    off += vg.num_inds;
  }
}

struct SimResult {
  u64 groups, tris, inds, runs;
};

}  // namespace

int main(int argc, char** argv) {
  if (argc < 3) {
    fprintf(stderr, "usage: fr3_framesim <file.fr3> <tie/tfrag geo>\n");
    return 2;
  }
  int geo = atoi(argv[2]);
  auto data = file_util::read_binary_file(std::string(argv[1]));
  auto decomp = compression::decompress_zstd(data.data(), data.size());
  tfrag3::Level lev;
  Serializer ser(decomp.data(), decomp.size());
  lev.serialize(ser);

  std::vector<Group> groups;
  u32 draw_serial = 0;
  // tfrag
  for (auto& tree : lev.tfrag_trees[geo]) {
    tree.unpack();
    for (auto& d : tree.draws) add_draw_groups(d, tree.unpacked.vertices, tree.use_strips, groups, draw_serial++);
  }
  // tie
  for (auto& tree : lev.tie_trees[geo]) {
    tree.unpack();
    for (auto& d : tree.static_draws)
      add_draw_groups(d, tree.unpacked.vertices, tree.use_strips, groups, draw_serial++);
  }
  printf("scene geo=%d groups=%zu (shrub/merc excluded, counted separately)\n", geo, groups.size());

  // camera ground positions from tfrag geo0 tree0 bounds (main tree)
  auto& main_tree = lev.tfrag_trees[0][0];
  float mnx = 1e30f, mxx = -1e30f, mnz = 1e30f, mxz = -1e30f;
  for (auto& v : main_tree.unpacked.vertices) {
    mnx = std::min(mnx, v.x); mxx = std::max(mxx, v.x);
    mnz = std::min(mnz, v.z); mxz = std::max(mxz, v.z);
  }
  float cx = (mnx + mxx) / 2, cz = (mnz + mxz) / 2;
  float sx = (mxx - mnx) / 4, sz = (mxz - mnz) / 4;
  const float cam_y = 8192.f;  // ~2 m above origin plane
  std::vector<Vec3> cams = {{cx, cam_y, cz},
                            {cx - sx, cam_y, cz - sz},
                            {cx + sx, cam_y, cz - sz},
                            {cx - sx, cam_y, cz + sz},
                            {cx + sx, cam_y, cz + sz}};
  SimResult worst{0, 0, 0, 0};
  u64 worst_draws = 0;
  double sum_g = 0, sum_t = 0, sum_i = 0, sum_r = 0, sum_d = 0;
  int nviews = 0;
  for (auto& cam : cams) {
    for (int h = 0; h < 8; h++) {
      float ang = h * 3.14159265f / 4.f;
      Vec3 fwd{std::cos(ang), 0, std::sin(ang)};
      Frustum f = make_frustum(cam, fwd, {0, 1, 0}, 55.f, 400.f / 240.f, 2000.f, 3e6f);
      SimResult r{0, 0, 0, 0};
      u64 draw_mask[256] = {0};
      for (auto& g : groups) {
        if (sphere_visible(f, g.center, g.radius)) {
          r.groups++; r.tris += g.tris; r.inds += g.inds; r.runs += g.runs;
          draw_mask[g.draw_id / 64] |= 1ull << (g.draw_id % 64);
        }
      }
      u64 distinct = 0;
      for (u64 w : draw_mask) distinct += __builtin_popcountll(w);
      if (distinct > worst_draws) worst_draws = distinct;
      sum_d += distinct;
      if (r.tris > worst.tris) worst = r;
      sum_g += r.groups; sum_t += r.tris; sum_i += r.inds; sum_r += r.runs;
      nviews++;
    }
  }
  printf("views=%d  WORST  groups(draws)=%llu tris=%llu inds=%llu runs=%llu\n", nviews,
         (unsigned long long)worst.groups, (unsigned long long)worst.tris,
         (unsigned long long)worst.inds, (unsigned long long)worst.runs);
  printf("          MEAN   groups(draws)=%.0f tris=%.0f inds=%.0f runs=%.0f\n", sum_g / nviews,
         sum_t / nviews, sum_i / nviews, sum_r / nviews);
  printf("  coalesced draw calls (distinct draws with >=1 visible group): WORST=%llu MEAN=%.0f\n",
         (unsigned long long)worst_draws, sum_d / nviews);
  return 0;
}
