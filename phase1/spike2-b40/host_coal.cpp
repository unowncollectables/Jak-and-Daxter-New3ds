// host_coal.cpp — host prototype for Jak Build 28 (Dec 4, 2026).
// Derived from the VIS lane's vis_proto.cpp (kept verbatim through
// the cameras/partitions): same bundles, same partitions, same
// per-frame BOTH gate. On top of the B27 evaluation it runs the
// Build 28 frame-time coalescing pass over each frame's visible
// vrun list and PROVES, per frame:
//   (1) partition: the merged submissions cover the visible vrun
//       list exactly — in order, whole vruns only, no overlaps,
//       no gaps, every constituent vrun sharing the merge key
//       (tex_id, flags) and index-contiguous with its neighbour;
//   (2) drawn-set equality: merged index total == visible vrun
//       index total == the B27 BOTH tri count for the same frame;
//   (3) maximality: no two consecutive merged groups could have
//       merged with each other (same key AND contiguous) — the
//       pass merged everything the rule allows.
// Output adds B28 submissions/frame and the merge ratio next to
// the B27 baseline numbers, so a run is directly comparable to
// the vis-integration spec SS6 table.
//
// vis_proto.cpp — host prototype for the Jak VIS lane (Dec 4, 2026).
//
// Loads a J3DL v3 bundle with a J3DV trailer (fr3_to_j3d_vis --vis),
// rebuilds the harness's spatial-cell partition EXACTLY as
// spike2-b25/source/main.c does (buildCellPartition for plain
// bundles, buildCellPartitionInPlace for the re-tiled lavatube
// bundle), merges cells + visgroup segments into per-chunk vruns
// (maximal runs constant in cell x group), and flies the harness's
// own cameras (generic orbit incl. the +-2 m eye bob; the village1
// 5-shot tour with its blend windows, shotPose/shotAt verbatim)
// evaluating four gates per frame:
//
//   NONE  everything (the denominator)
//   VIS   visgroup sphere test only (shrub ungated, always drawn)
//   CELL  harness cell AABB test only (cellVisible, verbatim math)
//   BOTH  vruns: cell test AND group test — the Build 27 design
//
// Frustum constants are the harness's: 60 deg vertical FOV,
// 400/240 aspect, near 0.5, far = --far (900, or 600 for lavatube's
// farclamp). The sphere test is the plane-distance analogue of
// cellVisible's AABB p-vertex tests (same plane set).
//
// usage: vis_proto <bundle> <tour|orbit> [cell_size] [far]
//   orbit mode reads the camera from the level table baked below
//   by bundle filename (village2/citadel/lavatube); tour = village1.
// Output: one line per gate with drawn-% of NONE, plus run stats
// (visible groups/frame, vrun submissions/frame) for the cost model.
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <string>
#include <vector>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int32_t s32;

static u32 rd32(const u8* p) { u32 v; memcpy(&v, p, 4); return v; }
static float rdf(const u8* p) { float v; memcpy(&v, p, 4); return v; }

struct Draw { u32 istart, icount; s32 tex; u32 flags; };
struct Seg { u32 draw, istart, icount, sphere; };
struct Chunk {
  std::vector<float> pos;  // vcount * 3
  std::vector<u16> idx;
  std::vector<Draw> draws;
  std::vector<Seg> segs;         // empty when no trailer
  std::vector<s32> tri_sphere;   // per chunk tri (icount/3), -1 ungated
};
struct Sphere { float c[3], r; };
static std::vector<Chunk> g_chunks;
static std::vector<Sphere> g_spheres;
static bool g_has_vis = false;

static bool load_bundle(const char* path) {
  FILE* f = fopen(path, "rb");
  if (!f) { fprintf(stderr, "cannot open %s\n", path); return false; }
  fseek(f, 0, SEEK_END);
  long sz = ftell(f);
  fseek(f, 0, SEEK_SET);
  std::vector<u8> d((size_t)sz);
  if (fread(d.data(), 1, (size_t)sz, f) != (size_t)sz) return false;
  fclose(f);
  if (sz < 16 || memcmp(d.data(), "J3DL", 4)) { fprintf(stderr, "bad magic\n"); return false; }
  u32 ver = rd32(&d[4]), ntex = rd32(&d[8]);
  if (ver != 3) { fprintf(stderr, "version %u\n", ver); return false; }
  size_t off = 12;
  for (u32 i = 0; i < ntex; i++) { u32 tb = rd32(&d[off + 6]); off += 10 + tb; }
  u32 nch = rd32(&d[off]); off += 4;
  for (u32 c = 0; c < nch; c++) {
    Chunk ch;
    u32 vc = rd32(&d[off]), ic = rd32(&d[off + 4]), dc = rd32(&d[off + 8]);
    off += 12;
    ch.pos.resize((size_t)vc * 3);
    for (u32 v = 0; v < vc; v++)
      for (int a = 0; a < 3; a++) ch.pos[(size_t)v * 3 + a] = rdf(&d[off + (size_t)v * 32 + a * 4]);
    off += (size_t)vc * 32;
    ch.idx.resize(ic);
    memcpy(ch.idx.data(), &d[off], (size_t)ic * 2);
    off += (size_t)ic * 2;
    for (u32 i = 0; i < dc; i++) {
      Draw dr{rd32(&d[off]), rd32(&d[off + 4]), (s32)rd32(&d[off + 8]), rd32(&d[off + 12])};
      ch.draws.push_back(dr);
      off += 16;
    }
    ch.tri_sphere.assign(ic / 3, -1);
    g_chunks.push_back(std::move(ch));
  }
  if (off < (size_t)sz) {
    if (memcmp(&d[off], "J3DV", 4)) { fprintf(stderr, "trailing bytes not J3DV\n"); return false; }
    off += 4;
    if (rd32(&d[off]) != 1) { fprintf(stderr, "J3DV version\n"); return false; }
    off += 4;
    u32 ns = rd32(&d[off]); off += 4;
    for (u32 i = 0; i < ns; i++) {
      Sphere s;
      for (int a = 0; a < 3; a++) s.c[a] = rdf(&d[off + a * 4]);
      s.r = rdf(&d[off + 12]);
      off += 16;
      g_spheres.push_back(s);
    }
    u32 ncv = rd32(&d[off]); off += 4;
    if (ncv != nch) { fprintf(stderr, "J3DV chunk count\n"); return false; }
    for (u32 c = 0; c < nch; c++) {
      u32 nsg = rd32(&d[off]); off += 4;
      for (u32 i = 0; i < nsg; i++) {
        Seg s{rd32(&d[off]), rd32(&d[off + 4]), rd32(&d[off + 8]), rd32(&d[off + 12])};
        off += 16;
        g_chunks[c].segs.push_back(s);
        const Draw& dr = g_chunks[c].draws[s.draw];
        u32 lo = (s.istart - dr.istart) / 3;
        for (u32 k = 0; k < s.icount / 3; k++)
          g_chunks[c].tri_sphere[(s.istart / 3) + k] = (s32)s.sphere;
        (void)lo;
      }
    }
    g_has_vis = true;
  }
  return off == (size_t)sz;
}

// ---- harness cell partitions -------------------------------------
struct Cell {
  u32 draw, istart, icount;
  float bmin[3], bmax[3];
};
// One chunk after partitioning: cells + the tri sequence in
// SUBMISSION order (permuted for buildCellPartition, identity for
// in-place), each position carrying its sphere id (-1 = ungated).
struct PartChunk {
  std::vector<Cell> cells;
  std::vector<u32> cell_of_pos;   // per submission position (tri units)
  std::vector<s32> sphere_of_pos; // per submission position
  u32 ntri = 0;
};

static void tri_centroid(const Chunk& ch, u32 tri, float& cx, float& cz) {
  cx = 0; cz = 0;
  for (int k = 0; k < 3; k++) {
    const float* p = &ch.pos[(size_t)ch.idx[tri * 3 + k] * 3];
    cx += p[0]; cz += p[2];
  }
  cx /= 3.0f; cz /= 3.0f;
}
static void cell_aabb(const Chunk& ch, const std::vector<u32>& tris, Cell& cell) {
  for (int a = 0; a < 3; a++) { cell.bmin[a] = 1e30f; cell.bmax[a] = -1e30f; }
  for (u32 t : tris)
    for (int k = 0; k < 3; k++) {
      const float* p = &ch.pos[(size_t)ch.idx[t * 3 + k] * 3];
      for (int a = 0; a < 3; a++) {
        if (p[a] < cell.bmin[a]) cell.bmin[a] = p[a];
        if (p[a] > cell.bmax[a]) cell.bmax[a] = p[a];
      }
    }
}

// buildCellPartition (main.c): sort by (draw, gx, gz), src tiebreak.
static PartChunk partition_sort(const Chunk& ch, float cell_size) {
  PartChunk pc;
  u32 ntri = (u32)ch.idx.size() / 3;
  pc.ntri = ntri;
  struct TS { uint64_t key; u32 src; };
  std::vector<TS> ts;
  ts.reserve(ntri);
  for (u32 d = 0; d < ch.draws.size(); d++) {
    u32 start = ch.draws[d].istart, cnt = ch.draws[d].icount;
    for (u32 i = start; i + 2 < start + cnt; i += 3) {
      float cx, cz;
      tri_centroid(ch, i / 3, cx, cz);
      s32 gx = (s32)floorf(cx / cell_size), gz = (s32)floorf(cz / cell_size);
      uint64_t key = ((uint64_t)d << 48) | ((uint64_t)(u32)(gx + 65536) << 24) |
                     (uint64_t)(u32)(gz + 65536);
      ts.push_back({key, i / 3});
    }
  }
  std::sort(ts.begin(), ts.end(), [](const TS& a, const TS& b) {
    if (a.key != b.key) return a.key < b.key;
    return a.src < b.src;
  });
  pc.cell_of_pos.resize(ntri);
  pc.sphere_of_pos.resize(ntri);
  for (u32 i = 0; i < ntri;) {
    u32 j = i;
    while (j < ntri && ts[j].key == ts[i].key) j++;
    Cell cell;
    cell.draw = (u32)(ts[i].key >> 48);
    cell.istart = i * 3;
    cell.icount = (j - i) * 3;
    std::vector<u32> tris;
    for (u32 k = i; k < j; k++) {
      tris.push_back(ts[k].src);
      pc.cell_of_pos[k] = (u32)pc.cells.size();
      pc.sphere_of_pos[k] = ch.tri_sphere[ts[k].src];
    }
    cell_aabb(ch, tris, cell);
    pc.cells.push_back(cell);
    i = j;
  }
  return pc;
}

// buildCellPartitionInPlace (main.c): maximal same-cell runs in the
// existing order, per draw.
static PartChunk partition_inplace(const Chunk& ch, float cell_size) {
  PartChunk pc;
  u32 ntri = (u32)ch.idx.size() / 3;
  pc.ntri = ntri;
  pc.cell_of_pos.resize(ntri);
  pc.sphere_of_pos.resize(ntri);
  for (u32 pos = 0; pos < ntri; pos++) pc.sphere_of_pos[pos] = ch.tri_sphere[pos];
  for (u32 d = 0; d < ch.draws.size(); d++) {
    u32 start = ch.draws[d].istart, cnt = ch.draws[d].icount;
    u32 i = start;
    while (i < start + cnt) {
      float cx, cz;
      tri_centroid(ch, i / 3, cx, cz);
      s32 gx = (s32)floorf(cx / cell_size), gz = (s32)floorf(cz / cell_size);
      u32 j = i;
      std::vector<u32> tris;
      while (j < start + cnt) {
        float tx, tz;
        tri_centroid(ch, j / 3, tx, tz);
        if ((s32)floorf(tx / cell_size) != gx || (s32)floorf(tz / cell_size) != gz) break;
        tris.push_back(j / 3);
        j += 3;
      }
      Cell cell;
      cell.draw = d;
      cell.istart = i;
      cell.icount = j - i;
      cell_aabb(ch, tris, cell);
      u32 ci = (u32)pc.cells.size();
      for (u32 t : tris) pc.cell_of_pos[t] = ci;
      pc.cells.push_back(cell);
      i = j;
    }
  }
  return pc;
}

// ---- frustum (harness formulas) ----------------------------------
static float fr_eye[3], fr_fwd[3], fr_rgt[3], fr_up[3];
static float fr_cosH, fr_sinH, fr_cosV, fr_sinV, fr_far = 900.0f;

static void frustum_arm(float ex, float ey, float ez, float tx, float ty, float tz) {
  fr_eye[0] = ex; fr_eye[1] = ey; fr_eye[2] = ez;
  float fx = tx - ex, fy = ty - ey, fz = tz - ez;
  float fl = sqrtf(fx * fx + fy * fy + fz * fz);
  fr_fwd[0] = fx / fl; fr_fwd[1] = fy / fl; fr_fwd[2] = fz / fl;
  float rx = -fr_fwd[2], rz = fr_fwd[0];
  float rl = sqrtf(rx * rx + rz * rz);
  fr_rgt[0] = rx / rl; fr_rgt[1] = 0.0f; fr_rgt[2] = rz / rl;
  fr_up[0] = fr_rgt[1] * fr_fwd[2] - fr_rgt[2] * fr_fwd[1];
  fr_up[1] = fr_rgt[2] * fr_fwd[0] - fr_rgt[0] * fr_fwd[2];
  fr_up[2] = fr_rgt[0] * fr_fwd[1] - fr_rgt[1] * fr_fwd[0];
  float tanV = tanf(30.0f * (float)M_PI / 180.0f);
  float tanH = tanV * (400.0f / 240.0f);
  fr_cosV = cosf(30.0f * (float)M_PI / 180.0f);
  fr_sinV = sinf(30.0f * (float)M_PI / 180.0f);
  fr_cosH = 1.0f / sqrtf(1.0f + tanH * tanH);
  fr_sinH = tanH * fr_cosH;
}

static void view_coords(const float* p, float& vx, float& vy, float& vz) {
  float d[3] = {p[0] - fr_eye[0], p[1] - fr_eye[1], p[2] - fr_eye[2]};
  vx = d[0] * fr_rgt[0] + d[1] * fr_rgt[1] + d[2] * fr_rgt[2];
  vy = d[0] * fr_up[0] + d[1] * fr_up[1] + d[2] * fr_up[2];
  vz = -(d[0] * fr_fwd[0] + d[1] * fr_fwd[1] + d[2] * fr_fwd[2]);
}

// cellVisible (main.c), verbatim.
static bool cellVisible(const float* bmin, const float* bmax) {
  float c[3], e[3];
  for (int a = 0; a < 3; a++) {
    c[a] = (bmin[a] + bmax[a]) * 0.5f;
    e[a] = (bmax[a] - bmin[a]) * 0.5f;
  }
  float vx, vy, vz;
  view_coords(c, vx, vy, vz);
  float ex = fabsf(fr_rgt[0]) * e[0] + fabsf(fr_rgt[1]) * e[1] + fabsf(fr_rgt[2]) * e[2];
  float ey = fabsf(fr_up[0]) * e[0] + fabsf(fr_up[1]) * e[1] + fabsf(fr_up[2]) * e[2];
  float ez = fabsf(fr_fwd[0]) * e[0] + fabsf(fr_fwd[1]) * e[1] + fabsf(fr_fwd[2]) * e[2];
  if (vz - ez > -0.5f) return false;
  if (vz + ez < -fr_far) return false;
  if (-vx * fr_cosH - vz * fr_sinH + (ex * fr_cosH + ez * fr_sinH) < 0.0f) return false;
  if ( vx * fr_cosH - vz * fr_sinH + (ex * fr_cosH + ez * fr_sinH) < 0.0f) return false;
  if (-vy * fr_cosV - vz * fr_sinV + (ey * fr_cosV + ez * fr_sinV) < 0.0f) return false;
  if ( vy * fr_cosV - vz * fr_sinV + (ey * fr_cosV + ez * fr_sinV) < 0.0f) return false;
  return true;
}

// Sphere analogue: same planes, plane distance >= -r.
static bool sphereVisible(const Sphere& s) {
  float vx, vy, vz;
  view_coords(s.c, vx, vy, vz);
  float r = s.r;
  if (vz - r > -0.5f) return false;
  if (vz + r < -fr_far) return false;
  if (-vx * fr_cosH - vz * fr_sinH < -r) return false;
  if ( vx * fr_cosH - vz * fr_sinH < -r) return false;
  if (-vy * fr_cosV - vz * fr_sinV < -r) return false;
  if ( vy * fr_cosV - vz * fr_sinV < -r) return false;
  return true;
}

// ---- cameras ------------------------------------------------------
// Generic orbit (main.c sceneRender): eye bobs +-2 m at 0.23 rad/s.
static void orbit_pose(float cx, float cz, float r, float ey, float ly,
                       float period, float t, float* e, float* tg) {
  float th = t * (2.0f * (float)M_PI / period);
  e[0] = cx + r * sinf(th);
  e[2] = cz + r * cosf(th);
  e[1] = ey + 2.0f * sinf(t * 0.23f);
  tg[0] = cx; tg[1] = ly; tg[2] = cz;
}

// village1 tour: shotPose/shotAt verbatim from main.c.
static const float SAGE_POS[3] = {-132.659f, 46.203f, 213.468f};
static int shotAt(float t) {
  static const float BLEND_END[4] = {25.5f, 48.5f, 63.5f, 78.5f};
  int s = 0;
  for (int i = 0; i < 4; i++)
    if (t >= BLEND_END[i]) s = i + 1;
  return s;
}
static void shotPose(int shot, float t, float* ex, float* ey, float* ez,
                     float* tx, float* ty, float* tz) {
  if (shot == 0) {
    float th = t * (2.0f * (float)M_PI / 75.0f);
    *ex = 36.6f + 55.0f * sinf(th);
    *ez = 20.8f + 55.0f * cosf(th);
    *ey = 9.0f + 2.0f * sinf(t * 0.23f);
    *tx = 36.6f; *ty = 3.0f; *tz = 20.8f;
    return;
  }
  static const float ORB[4][8] = {
      {35.0f, 1.5f, -78.0f, 22.0f, 7.0f, 1.2f, 30.0f, 0.0f},
      {-58.901f, 11.0f, 33.158f, 3.2f, 12.55f, 12.35f, 18.0f, 0.0f},
      {-134.468f, 34.141f, 202.410f, 3.4f, 35.74f, 35.45f, 18.0f, 0.0f},
      {0.0f, 0.0f, 0.0f, 5.5f, 0.0f, 0.0f, 22.0f, 0.0f},
  };
  const float* o = ORB[shot - 1];
  float cx = o[0], cz = o[2], eyv = o[4], ly = o[5];
  if (shot == 4) {
    cx = SAGE_POS[0]; cz = SAGE_POS[2];
    eyv = SAGE_POS[1] + 1.7f; ly = SAGE_POS[1] + 1.45f;
  }
  float th = t * (2.0f * (float)M_PI / o[6]);
  *ex = cx + o[3] * sinf(th);
  *ez = cz + o[3] * cosf(th);
  *ey = eyv;
  *tx = cx; *ty = ly; *tz = cz;
}
static void tour_pose(float t, float* e, float* tg) {
  float ex, ey, ez, tx, ty, tz;
  shotPose(shotAt(t), t, &ex, &ey, &ez, &tx, &ty, &tz);
  static const float BLEND_T[4] = {23.0f, 46.0f, 61.0f, 76.0f};
  for (int i = 0; i < 4; i++) {
    float b = (t - BLEND_T[i]) / 2.5f;
    if (b > 0.0f && b < 1.0f) {
      float e2, e2y, e2z, t2x, t2y, t2z;
      shotPose(i + 1, t, &e2, &e2y, &e2z, &t2x, &t2y, &t2z);
      b = b * b * (3.0f - 2.0f * b);
      ex += (e2 - ex) * b; ey += (e2y - ey) * b; ez += (e2z - ez) * b;
      tx += (t2x - tx) * b; ty += (t2y - ty) * b; tz += (t2z - tz) * b;
    }
  }
  e[0] = ex; e[1] = ey; e[2] = ez;
  tg[0] = tx; tg[1] = ty; tg[2] = tz;
}

// ---- vruns ---------------------------------------------------------
// Per chunk: maximal runs in submission order constant in
// (cell, sphere). sphere -1 = ungated (shrub): passes the group
// gate unconditionally. istart is the run's offset into the
// chunk's partitioned index buffer (index units): vruns tile the
// buffer contiguously in list order (visBuildVruns in main.c
// emits index_start = pos*3 over the same sequence), so istart
// is the cumulative sum of the preceding runs' counts.
struct VRun { u32 cell; s32 sphere; u32 ntri; u32 istart; };
static std::vector<std::vector<VRun>> g_vruns;  // per chunk

// ---- Build 28 coalescing -------------------------------------------
// The merge rule, identical in shape to the sceneRender pass in
// spike2-b28/source/main.c: walk the frame's VISIBLE vruns in
// order; a vrun extends the pending submission iff it shares the
// pending key (tex_id, flags of its cell's draw) AND starts
// exactly where the pending range ends. Anything else (a culled
// vrun in between breaks the walk the same way: the pending
// submission flushes at the cull) starts a new submission.
struct Merged {
  u32 istart, icount;   // index units
  s32 tex; u32 flags;   // the shared key
  u32 first, last;      // visible-list positions covered [first, last]
};
static u64 proof_frames = 0, proof_violations = 0;
static void proof_fail(const char* what, const char* path, int frame) {
  if (proof_violations < 10)
    fprintf(stderr, "PROOF FAIL %s frame=%d: %s\n", path, frame, what);
  proof_violations++;
}

int main(int argc, char** argv) {
  if (argc < 3) {
    fprintf(stderr, "usage: host_coal <bundle> <tour|orbit|orbit600> [cell_size] [inplace]\n");
    return 2;
  }
  const char* path = argv[1];
  std::string mode = argv[2];
  float cell_size = argc > 3 ? (float)atof(argv[3]) : 100.0f;
  bool inplace = argc > 4 && std::string(argv[4]) == "inplace";
  if (!load_bundle(path)) return 1;

  // Level cameras from the harness LEVELS table, by filename.
  std::string p = path;
  float ocx = 0, ocz = 0, orad = 0, oey = 0, oly = 0, oper = 75.0f;
  fr_far = 900.0f;
  if (p.find("village2") != std::string::npos) { ocx = 300; ocz = -1640; orad = 85; oey = 26; oly = 10; }
  if (p.find("citadel") != std::string::npos) { ocx = 2556; ocz = -4712; orad = 324; oey = -14; oly = -30; }
  if (p.find("lavatube") != std::string::npos) { ocx = 2075; ocz = -3928; orad = 619; oey = 10; oly = -6; }
  if (mode == "orbit600") { mode = "orbit"; fr_far = 600.0f; }

  // Build partitions + vruns.
  std::vector<PartChunk> parts;
  u64 total_tris = 0, total_cells = 0, total_vruns = 0;
  for (auto& ch : g_chunks) {
    PartChunk pc = inplace ? partition_inplace(ch, cell_size)
                           : partition_sort(ch, cell_size);
    std::vector<VRun> vr;
    u32 run_idx = 0; // cumulative index offset (vruns tile the buffer)
    for (u32 i = 0; i < pc.ntri;) {
      u32 j = i;
      while (j < pc.ntri && pc.cell_of_pos[j] == pc.cell_of_pos[i] &&
             pc.sphere_of_pos[j] == pc.sphere_of_pos[i]) j++;
      vr.push_back({pc.cell_of_pos[i], pc.sphere_of_pos[i], j - i, run_idx});
      run_idx += (j - i) * 3;
      i = j;
    }
    total_tris += pc.ntri;
    total_cells += pc.cells.size();
    total_vruns += vr.size();
    parts.push_back(std::move(pc));
    g_vruns.push_back(std::move(vr));
  }

  // Per-frame gate evaluation.
  const int FRAMES = (mode == "tour") ? 900 : 750;
  const float T_END = (mode == "tour") ? 90.0f : 75.0f;
  std::vector<char> sph_vis(g_spheres.size());
  std::vector<char> cell_vis;
  double sum_vis = 0, sum_cell = 0, sum_both = 0, sum_groups = 0, sum_subs = 0;
  double sum_coal = 0; // Build 28: coalesced submissions/frame
  for (int fi = 0; fi < FRAMES; fi++) {
    float t = T_END * (float)fi / (float)FRAMES;
    float e[3], tg[3];
    if (mode == "tour") tour_pose(t, e, tg);
    else orbit_pose(ocx, ocz, orad, oey, oly, oper, t, e, tg);
    frustum_arm(e[0], e[1], e[2], tg[0], tg[1], tg[2]);
    u32 nvis_groups = 0;
    for (size_t s = 0; s < g_spheres.size(); s++) {
      sph_vis[s] = sphereVisible(g_spheres[s]) ? 1 : 0;
      nvis_groups += sph_vis[s];
    }
    sum_groups += nvis_groups;
    u64 dvis = 0, dcell = 0, dboth = 0, subs = 0, coal = 0;
    for (size_t c = 0; c < g_chunks.size(); c++) {
      const Chunk& ch = g_chunks[c];
      const PartChunk& pc = parts[c];
      cell_vis.assign(pc.cells.size(), 0);
      for (size_t ci = 0; ci < pc.cells.size(); ci++)
        cell_vis[ci] = cellVisible(pc.cells[ci].bmin, pc.cells[ci].bmax) ? 1 : 0;
      // VIS gate: segments are in file order; shrub tris ungated.
      u64 shrub_tris = 0;
      for (u32 tt = 0; tt < pc.ntri; tt++)
        if (ch.tri_sphere[tt] < 0) shrub_tris++;
      dvis += shrub_tris;
      for (auto& s : ch.segs)
        if (sph_vis[s.sphere]) dvis += s.icount / 3;
      for (auto& cell : pc.cells)
        if (cellVisible(cell.bmin, cell.bmax)) dcell += cell.icount / 3;
      // B27 visible vrun list for this chunk/frame, in order.
      std::vector<u32> visl; // indices into g_vruns[c]
      for (u32 vi = 0; vi < (u32)g_vruns[c].size(); vi++) {
        const VRun& vr = g_vruns[c][vi];
        if (!cell_vis[vr.cell]) continue;
        if (vr.sphere >= 0 && !sph_vis[(size_t)vr.sphere]) continue;
        dboth += vr.ntri;
        subs++;
        visl.push_back(vi);
      }
      // Build 28 coalescing pass (the main.c rule, verbatim shape).
      std::vector<Merged> mg;
      for (u32 k = 0; k < (u32)visl.size(); k++) {
        const VRun& vr = g_vruns[c][visl[k]];
        const Draw& dr = ch.draws[pc.cells[vr.cell].draw];
        if (!mg.empty()) {
          Merged& p = mg.back();
          if (dr.tex == p.tex && dr.flags == p.flags &&
              vr.istart == p.istart + p.icount) {
            p.icount += vr.ntri * 3;
            p.last = k;
            continue;
          }
        }
        Merged m;
        m.istart = vr.istart; m.icount = vr.ntri * 3;
        m.tex = dr.tex; m.flags = dr.flags;
        m.first = m.last = k;
        mg.push_back(m);
      }
      coal += mg.size();
      // ---- proofs (per chunk per frame) ----
      proof_frames++;
      u64 vis_idx_total = 0, mg_idx_total = 0;
      for (u32 k = 0; k < (u32)visl.size(); k++)
        vis_idx_total += (u64)g_vruns[c][visl[k]].ntri * 3;
      for (auto& m : mg) mg_idx_total += m.icount;
      if (mg_idx_total != vis_idx_total)
        proof_fail("merged index total != visible vrun total", path, fi);
      // Partition walk: groups consume the visible list in order,
      // whole vruns, same key inside, contiguous chain inside.
      u32 expect_first = 0;
      for (size_t gi = 0; gi < mg.size(); gi++) {
        const Merged& m = mg[gi];
        if (m.first != expect_first)
          proof_fail("group does not start at next unconsumed vrun", path, fi);
        u32 chain = m.istart;
        for (u32 k = m.first; k <= m.last; k++) {
          const VRun& vr = g_vruns[c][visl[k]];
          const Draw& dr = ch.draws[pc.cells[vr.cell].draw];
          if (dr.tex != m.tex || dr.flags != m.flags)
            proof_fail("vrun inside group has a different key", path, fi);
          if (vr.istart != chain)
            proof_fail("vrun inside group is not index-contiguous", path, fi);
          chain += vr.ntri * 3;
        }
        if (chain != m.istart + m.icount)
          proof_fail("group range != sum of its vruns", path, fi);
        // Maximality vs the next group.
        if (gi + 1 < mg.size()) {
          const Merged& nx = mg[gi + 1];
          if (nx.tex == m.tex && nx.flags == m.flags &&
              nx.istart == m.istart + m.icount)
            proof_fail("adjacent groups were mergeable (under-merge)", path, fi);
        }
        expect_first = m.last + 1;
      }
      if (expect_first != (u32)visl.size())
        proof_fail("merged groups do not cover the visible list", path, fi);
    }
    sum_vis += (double)dvis;
    sum_cell += (double)dcell;
    sum_both += (double)dboth;
    sum_subs += (double)subs;
    sum_coal += (double)coal;
  }
  double T = (double)total_tris;
  printf("%s mode=%s far=%.0f cells=%llu vruns=%llu spheres=%u tris=%llu\n",
         path, mode.c_str(), fr_far, (unsigned long long)total_cells,
         (unsigned long long)total_vruns, (unsigned)g_spheres.size(),
         (unsigned long long)total_tris);
  printf("  VIS  %.1f%%  CELL %.1f%%  BOTH %.1f%%  | visible groups/frame %.0f, "
         "vrun submissions/frame %.0f\n",
         100.0 * (sum_vis / FRAMES) / T, 100.0 * (sum_cell / FRAMES) / T,
         100.0 * (sum_both / FRAMES) / T, sum_groups / FRAMES, sum_subs / FRAMES);
  printf("  COAL submissions/frame %.0f  merge %.2fx  drawn tris/frame %.0f "
         "(identical by proof 2)\n",
         sum_coal / FRAMES, (sum_coal > 0 ? sum_subs / sum_coal : 0.0),
         sum_both / FRAMES);
  printf("  PROOF frames(chunk-frames)=%llu violations=%llu  %s\n",
         (unsigned long long)proof_frames, (unsigned long long)proof_violations,
         proof_violations == 0 ? "PASS" : "FAIL");
  return proof_violations == 0 ? 0 : 1;
}
