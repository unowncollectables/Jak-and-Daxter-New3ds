#!/bin/sh
# The game's own new-bones-mtx-calc-asm (bones.gc: the skinning matrices
# merc and the shadows use), taken from the pinned jak-project checkout,
# compiled by the ARMv6 goalc and run under qemu-arm against the same maths
# in C. Shows that the port's build of it is right for bones that are not
# zero. Nothing of the game's code is kept: it is built in a temporary folder.
#   JAK_PROJECT=/path/to/jak-project GOALC=/path/inside/a/jak-project/goalc-armv6-slice sh bones_test.sh
set -eu
here=$(cd "$(dirname "$0")" && pwd)
J=${JAK_PROJECT:?set JAK_PROJECT to a jak-project checkout}
GOALC=${GOALC:-$J/armv6-bin/goalc-armv6-slice}
want=$(cat "$here/UPSTREAM_COMMIT")
have=$(git -C "$J" rev-parse HEAD 2>/dev/null || echo unknown)
[ "$have" = "$want" ] || { echo "jak-project is at $have, expected $want" >&2; exit 1; }
t=$(mktemp -d)
trap 'rm -r "$t"' EXIT
bones=$J/goal_src/jak1/engine/gfx/foreground/bones.gc
form() { awk -v h="$2" 'index($0, h) == 1 {p = 1} p {if ($0 == "") exit; print}' "$1"; echo; }
{
  form "$J/goal_src/jak1/engine/math/vector-h.gc" "(defmacro init-vf0-vector "
  form "$bones" "(defmacro .cross.vf "
  form "$bones" "(defun new-bones-mtx-calc-asm "
} > "$t/corpus.gc"
(cd "$J" && "$GOALC" --corpus "$t/corpus.gc" --out-slice "$t/slice.s" --out-manifest "$t/manifest.h") > "$t/log" 2>&1 ||
  { tail -20 "$t/log" >&2; exit 1; }
arm-none-eabi-gcc -march=armv6k+fp -mfloat-abi=hard -O1 -Wall -specs=rdimon.specs "$here/bones_test.c" \
  "$here/bones_test_call.s" "$t/slice.s" -lm -o "$t/bones_test"
${QEMU:-qemu-arm} "$t/bones_test"
