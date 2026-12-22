#!/bin/sh
# Compile-checks OpenGOAL's mips2c functions for the port's ARMv6 target
# with this folder's shims, and runs the SSE shim test on the host.
#   JAK_PROJECT=/path/to/jak-project sh check.sh
set -eu
here=$(cd "$(dirname "$0")" && pwd)
J=${JAK_PROJECT:?set JAK_PROJECT to a jak-project checkout}
want=$(cat "$here/../opengoal/UPSTREAM_COMMIT")
have=$(git -C "$J" rev-parse HEAD 2>/dev/null || echo unknown)
[ "$have" = "$want" ] || { echo "jak-project is at $have, expected $want" >&2; exit 1; }
g++ -std=c++20 -O1 -msse4.1 -I"$here" "$here/test_shim.cpp" -o /tmp/gk_test_shim && /tmp/gk_test_shim
for f in ${MIPS2C_FILES:-sparticle_launcher}; do
  arm-none-eabi-g++ -std=gnu++20 -march=armv6k+fp -mfloat-abi=hard -fsyntax-only -Wall \
    '-D__forceinline=__attribute__((always_inline))' -DFMT_HEADER_ONLY \
    -I"$here/shim" -I"$J" -I"$J/third-party/fmt/include" -I"$J/third-party" \
    "$J/game/mips2c/jak1_functions/$f.cpp"
  echo "$f.cpp: compiles for ARMv6"
done
