// Read owner-local OpenGOAL FR3 renderer data used by the legacy 3DS format.
// Build against pinned OpenGOAL libcommon; never ship FR3 data or generated
// tables. The output contains selected raw model strips and source textures.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "common/custom_data/Tfrag3Data.h"
#include "common/util/FileUtil.h"
#include "common/util/Serializer.h"
#include "common/util/compress.h"

namespace {
struct Vertex {
  float pos[3], normal[3], uv[2];
  u8 rgba[4], mats[3], pad;
  float weights[3];
};
static_assert(sizeof(Vertex) == 52);

const std::set<std::string> kAllowed = {
    "eichar-lod0", "sidekick-lod0", "assistant-lod0", "sage-lod0", "sidekick-human-lod0",
    "buzzer-lod0", "crate-iron-lod0", "crate-wood-lod0", "money-lod0", "fuel-cell-lod0"};
// The pose and camera streams are extracted separately. These are the
// original drawables selected by the English title state, not replacements.
const std::set<std::string> kStartupModels = {
    "ndi-lod0", "ndi-volumes-lod0", "logo-english-lod0",
    "logo-volumes-english-lod0", "logo-black-lod0"};

void put(FILE* f, const void* buffer, size_t size) {
  if (size && fwrite(buffer, 1, size, f) != size) {
    fputs("could not write the local table\n", stderr);
    exit(2);
  }
}
void word(FILE* f, u32 value) { put(f, &value, 4); }
void text(FILE* f, const std::string& v) {
  word(f, v.size());
  put(f, v.data(), v.size());
}
Vertex convert(const tfrag3::MercVertex& v) {
  Vertex out{};
  for (int k = 0; k < 3; ++k) {
    out.pos[k] = v.pos[k] / 4096.0f;
    out.normal[k] = v.normal[k];
    out.weights[k] = v.weights[k];
  }
  memcpy(out.uv, v.st, 8);
  memcpy(out.rgba, v.rgba, 4);
  memcpy(out.mats, v.mats, 3);
  return out;
}
}  // namespace

int main(int argc, char** argv) {
  const bool startup = argc == 4 && !strcmp(argv[3], "--startup");
  if (argc != 3 && !startup) {
    fputs("Usage: Extract-Original-Merc-Tables OWNED_LEVEL.fr3 NEW_LOCAL_TABLE [--startup]\n",
          stderr);
    return 2;
  }
  const auto compressed = file_util::read_binary_file(std::string(argv[1]));
  auto bytes = compression::decompress_zstd(compressed.data(), compressed.size());
  tfrag3::Level level;
  Serializer serializer(bytes.data(), bytes.size());
  level.serialize(serializer);
  if (level.version != tfrag3::TFRAG3_VERSION || level.version2 != tfrag3::TFRAG3_VERSION) {
    fputs("wrong original OpenGOAL level format\n", stderr);
    return 2;
  }
  const auto& merc = level.merc_data;
  const auto& allowed = startup ? kStartupModels : kAllowed;
  std::vector<const tfrag3::MercModel*> models;
  std::set<std::string> found;
  std::set<u32> palette;
  std::set<u32> selected_verts;
  for (const auto& m : merc.models) {
    if (!allowed.count(m.name)) continue;
    if (startup && !found.insert(m.name).second) {
      fprintf(stderr, "duplicate original title drawable: %s\n", m.name.c_str());
      return 2;
    }
    models.push_back(&m);
    for (const auto& e : m.effects) for (const auto& d : e.all_draws) {
      if (d.tree_tex_id < 0 || (size_t)d.tree_tex_id >= level.textures.size() ||
          (size_t)d.first_index > merc.indices.size() ||
          d.index_count > merc.indices.size() - d.first_index) {
        fputs("wrong selected original model data\n", stderr);
        return 2;
      }
      palette.insert(d.tree_tex_id);
      for (size_t j = d.first_index; j < (size_t)d.first_index + d.index_count; ++j) {
        u32 value = merc.indices[j];
        if (value == std::numeric_limits<u32>::max()) continue;
        if (value >= merc.vertices.size()) {
          fputs("original strip points outside vertex bounds\n", stderr);
          return 2;
        }
        selected_verts.insert(value);
      }
    }
  }
  if (startup && found != kStartupModels) {
    for (const auto& name : kStartupModels)
      if (!found.count(name)) fprintf(stderr, "missing original title drawable: %s\n", name.c_str());
    return 2;
  }
  if (models.empty() || palette.empty() || selected_verts.empty()) return 2;
  FILE* f = fopen(argv[2], "wbx");
  if (!f) {
    fputs("could not create new local table; refusing to overwrite\n", stderr);
    return 2;
  }
  put(f, "J3MR", 4);
  word(f, 1);
  word(f, selected_verts.size());
  for (u32 i : selected_verts) {
    word(f, i);
    const auto v = convert(merc.vertices[i]);
    put(f, &v, sizeof(v));
  }
  word(f, palette.size());
  for (u32 i : palette) {
    const auto& t = level.textures[i];
    word(f, i); word(f, t.combo_id); word(f, t.w); word(f, t.h);
    word(f, t.data.size());
    put(f, t.data.data(), 4 * t.data.size());
  }
  word(f, models.size());
  for (const auto* m : models) {
    text(f, m->name);
    word(f, m->max_bones);
    size_t count = 0;
    for (const auto& e : m->effects) count += e.all_draws.size();
    word(f, count);
    for (const auto& e : m->effects) for (const auto& d : e.all_draws) {
      word(f, d.tree_tex_id);
      word(f, d.eye_id);
      word(f, (d.mode.get_clamp_s_enable() ? 1 << 16 : 0) |
              (d.mode.get_clamp_t_enable() ? 1 << 17 : 0));
      word(f, d.index_count);
      put(f, merc.indices.data() + d.first_index, 4 * d.index_count);
    }
  }
  return fclose(f) != 0;
}
