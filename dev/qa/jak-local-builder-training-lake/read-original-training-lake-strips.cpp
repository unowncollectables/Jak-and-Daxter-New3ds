// Export the single original Training pond draw's strip indices from a local FR3.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string_view>
#include <vector>
#include <zstd.h>
#include "common/custom_data/Tfrag3Data.h"

[[noreturn]] void private_assert_failed(const char* expr, const char* file, int line,
                                        const char*, const char* msg) {
  std::fprintf(stderr, "%s:%d: %s (%s)\n", file, line, expr, msg);
  std::exit(4);
}

[[noreturn]] void private_assert_failed(const char* expr, const char* file, int line,
                                        const char* fn, const std::string_view& msg) {
  std::string str(msg);
  private_assert_failed(expr, file, line, fn, str.c_str());
}

int main(int argc, char** argv) {
  if (argc != 2) {
    std::fputs("usage: read-original-training-lake-strips MATCHING_TRAINING_FR3\n", stderr);
    return 1;
  }
  std::ifstream source(argv[1], std::ios::binary | std::ios::ate);
  const auto size = source.tellg();
  if (size < 16 || size > 16 * 1024 * 1024) return 2;
  source.seekg(0);
  std::vector<unsigned char> compressed(static_cast<size_t>(size));
  if (!source.read(reinterpret_cast<char*>(compressed.data()), size)) return 2;
  constexpr unsigned hdr = 8;
  uint64_t prefixed_size = 0;
  for (unsigned i = 0; i < hdr; ++i)
    prefixed_size |= uint64_t(compressed[i]) << (8 * i);
  const auto n = ZSTD_getFrameContentSize(compressed.data() + hdr, compressed.size() - hdr);
  if (n == ZSTD_CONTENTSIZE_UNKNOWN || n == ZSTD_CONTENTSIZE_ERROR ||
      n != prefixed_size || n > 128 * 1024 * 1024) return 2;
  std::vector<unsigned char> saved(n);
  if (ZSTD_decompress(saved.data(), saved.size(), compressed.data() + hdr,
                      compressed.size() - hdr) != n) return 3;
  tfrag3::Level level;
  Serializer ser(saved.data(), saved.size());
  level.serialize(ser);
  const auto& group = level.merc_data;
  for (const auto& mesh : group.models) {
    if (mesh.name != "water-anim-training-lake-lod0") continue;
    if (mesh.effects.size() != 1 || mesh.effects[0].all_draws.size() != 1) return 6;
    const auto& draw = mesh.effects[0].all_draws[0];
    if (draw.index_count != 2272 || draw.first_index > group.indices.size() ||
        draw.index_count > group.indices.size() - draw.first_index) return 7;
    for (unsigned i = 0; i < draw.index_count; ++i) {
      const auto idx = group.indices[draw.first_index + i];
      if (idx == UINT32_MAX) {
        std::puts("-1");
      } else {
        if (idx >= group.vertices.size()) return 8;
        std::printf("%u\n", idx);
      }
    }
    return 0;
  }
  return 5;
}
