#!/bin/sh
# Builds fr3_to_bg3 on Linux, macOS or MSYS2 with a C++20 compiler.
#   JAK_PROJECT=/path/to/jak-project sh build.sh
# jak-project must be checked out at tools/opengoal/UPSTREAM_COMMIT, the same
# commit the port's goalc comes from, so the .fr3 layout (tfrag3 version 43)
# matches. Then run:  ./build/fr3_to_bg3 --self-test
set -eu
here=$(cd "$(dirname "$0")" && pwd)
J=${JAK_PROJECT:?set JAK_PROJECT to a jak-project checkout}
want=$(cat "$here/../opengoal/UPSTREAM_COMMIT")
have=$(git -C "$J" rev-parse HEAD 2>/dev/null || echo unknown)
[ "$have" = "$want" ] || { echo "jak-project is at $have, expected $want" >&2; exit 1; }
CXX=${CXX:-g++}
CC=${CC:-gcc}
out="$here/build"
mkdir -p "$out/obj"
inc="-I$J -I$J/third-party/fmt/include -I$J/third-party -I$J/third-party/zstd/lib -I$here"
for f in "$J"/third-party/zstd/lib/common/*.c "$J"/third-party/zstd/lib/compress/*.c "$J"/third-party/zstd/lib/decompress/*.c; do
  $CC -O2 -DZSTD_DISABLE_ASM -I"$J/third-party/zstd/lib" -I"$J/third-party/zstd/lib/common" -c "$f" -o "$out/obj/zstd_$(basename "$f" .c).o"
done
for f in common/custom_data/TFrag3Data.cpp common/custom_data/pack_helpers.cpp common/util/compress.cpp; do
  $CXX -std=c++20 -O2 -DFMT_HEADER_ONLY $inc -c "$J/$f" -o "$out/obj/$(basename "$f" .cpp).o"
done
$CC -std=c99 -O2 -Wall -Wextra -I"$here" -c "$here/bg3_runtime.c" -o "$out/obj/bg3_runtime.o"
# The self-test checks bg3_wind_math against OpenGOAL's own do_wind_math,
# taken from this checkout's Tie3.cpp at build time (not copied here).
{
  echo '#include "common/common_types.h"'
  echo '#include "common/math/Vector.h"'
  echo '#include <array>'
  echo 'struct Tie3 { struct WindWork { u32 paused; u32 pad[3]; math::Vector4f wind_array[64];'
  echo '  math::Vector4f wind_normal; math::Vector4f wind_temp; float wind_force[64]; u32 wind_time; u32 pad2[3]; }; };'
  echo 'namespace upstream {'
  sed -n '/^void vector_min_in_place/,/^void Tie3::render_tree_wind/p' "$J/game/graphics/opengl_renderer/background/Tie3.cpp" | sed '$d'
  echo '}'
  echo 'void upstream_do_wind_math(u16 i, float* v, const void* w, float s, float m[4][4]) {'
  echo '  std::array<math::Vector4f, 4> mat; for (int c = 0; c < 4; c++) for (int r = 0; r < 4; r++) mat[c][r] = m[c][r];'
  echo '  upstream::do_wind_math(i, v, *(const Tie3::WindWork*)w, s, mat);'
  echo '  for (int c = 0; c < 4; c++) for (int r = 0; r < 4; r++) m[c][r] = mat[c][r]; }'
} > "$out/upstream_wind.cpp"
grep -q "void do_wind_math" "$out/upstream_wind.cpp" || { echo "do_wind_math not found in Tie3.cpp" >&2; exit 1; }
$CXX -std=c++20 -O2 -DFMT_HEADER_ONLY $inc -c "$out/upstream_wind.cpp" -o "$out/obj/upstream_wind.o"
for f in fr3_to_bg3 self_test stubs; do
  $CXX -std=c++20 -O2 -Wall -pthread -DFMT_HEADER_ONLY $inc -c "$here/$f.cpp" -o "$out/obj/$f.o"
done
$CXX -pthread -o "$out/fr3_to_bg3" "$out"/obj/*.o
echo "built $out/fr3_to_bg3"
