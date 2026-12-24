#!/bin/sh
# Jak sets himself upright at the rate his surface gives him. The game's own
# surfaces, surface-mult! and turning functions, taken from the pinned
# jak-project checkout and compiled by the ARMv6 goalc, run under qemu-arm:
# on the Stone surface he is up in a moment from any tilt; with
# *swim-surface* at 0, as the port had it, his rates are 0 and he never is.
# Also builds the port's own gk-native-ground-material.c and checks that it
# gives both names their Stone surface. Nothing of the game's code is kept.
#   JAK_PROJECT=/path/to/jak-project GOALC=/path/inside/a/jak-project/goalc-armv6-slice sh jak_upright_test.sh
set -eu
here=$(cd "$(dirname "$0")" && pwd)
J=${JAK_PROJECT:?set JAK_PROJECT to a jak-project checkout}
GOALC=${GOALC:-$J/armv6-bin/goalc-armv6-slice}
want=$(cat "$here/UPSTREAM_COMMIT")
have=$(git -C "$J" rev-parse HEAD 2>/dev/null || echo unknown)
[ "$have" = "$want" ] || { echo "jak-project is at $have, expected $want" >&2; exit 1; }
t=$(mktemp -d)
trap 'rm -r "$t"' EXIT
src=$here/../../source-64966/source
cc -std=gnu2x -Wall -Wextra -I"$src" "$here/ground_material_test.c" "$src/gk-native-ground-material.c" -o "$t/ground"
"$t/ground"
{
  python3 "$here/goal_forms.py" "$J/goal_src/jak1" \
    engine/math/vector-h.gc:init-vf0-vector engine/math/trigonometry.gc:sin engine/math/trigonometry.gc:cos \
    engine/math/vector-h.gc:new-stack-vector0 engine/math/matrix-h.gc:new-stack-matrix0 engine/math/vector.gc:vector-cross! engine/math/vector.gc:vector-length engine/math/vector-h.gc:vector-dot \
    "engine/math/quaternion.gc:quaternion->matrix" engine/math/quaternion.gc:quaternion-normalize! "engine/math/quaternion.gc:quaternion*!" \
    engine/math/quaternion.gc:vector-y-quaternion! \
    engine/geometry/geometry.gc:quaternion-from-two-vectors-max-angle! \
    engine/collide/surface-h.gc:surface-flags engine/collide/surface-h.gc:surface \
    engine/collide/surface-h.gc:surface-mult! "engine/collide/surface-h.gc:*walk-mods*" \
    "engine/collide/surface-h.gc:*stone-surface*"
  cat "$here/jak_upright_test.gc"
} > "$t/corpus.gc"
(cd "$J" && "$GOALC" --corpus "$t/corpus.gc" --out-slice "$t/slice.s" --out-manifest "$t/manifest.h") > "$t/log" 2>&1 ||
  { tail -20 "$t/log" >&2; exit 1; }
arm-none-eabi-gcc -march=armv6k+fp -mfloat-abi=hard -O1 -Wall -specs=rdimon.specs -I"$t" "$here/jak_upright_test.c" \
  "$here/jak_upright_test_call.s" "$t/slice.s" -lm -o "$t/upright"
${QEMU:-qemu-arm} "$t/upright"
