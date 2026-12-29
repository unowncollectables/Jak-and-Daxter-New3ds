// The .tlod file that tools/bg3/tie-lod.patch makes OpenGOAL's extractor
// write beside each level's .fr3: for every tie tree and model (geom), what
// the game's own choice of each instance's model needs and the .fr3 leaves
// out. All little-endian:
//   "TLOD", u32 version (1), then records:
//   u32 "TREE" (0x45455254), u32 geom, u32 tree index (in the .fr3's
//   tie_trees[geom]),
//   u32 n, n prototypes: u32 flags, f32 dists[4], f32 envmap_rfade, f32 envmap_fade_far
//   u32 n, n instances: u32 (id | prototype << 16), f32 bsphere[4] (game units)
//   u32 n (the tree's static draws), per draw: u32 n, n groups:
//       u32 (instance id | prototype << 16), u32 num_tris, u32 num_inds
// A draw's groups are the .fr3's before OpenGOAL moves them to the
// instance's parent node and merges them: merged only within one instance.
#pragma once
#include <cstdint>
#include <map>
#include <string>
#include <utility>
#include <vector>

struct TieLodProto {
  uint32_t flags = 0;
  float dists[4] = {0, 0, 0, 0};
  float envmap_rfade = 0, envmap_fade_far = 0;
  bool operator==(const TieLodProto&) const = default;
};
struct TieLodInstance {
  uint16_t id = 0, proto = 0;
  float sphere[4] = {0, 0, 0, 0};
  bool operator==(const TieLodInstance&) const = default;
};
struct TieLodGroup {
  uint16_t id = 0, proto = 0;
  uint32_t num_tris = 0, num_inds = 0;
};
struct TieLodTree {
  std::vector<TieLodProto> protos;
  std::vector<TieLodInstance> instances;
  std::vector<std::vector<TieLodGroup>> draws;
};
// by (geom, tree index)
using TieLodSide = std::map<std::pair<int, uint32_t>, TieLodTree>;

// Reads a .tlod; throws std::runtime_error when it is not one.
TieLodSide parse_tie_lod(const std::vector<uint8_t>& bytes);
// Writes one (for the self-test's made-up levels).
std::vector<uint8_t> write_tie_lod(const TieLodSide& side);

// The .tlod of the level being converted; empty = none (ties keep model 0
// only, as without it).
extern TieLodSide g_tie_lod;
