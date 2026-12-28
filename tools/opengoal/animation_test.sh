#!/bin/sh
# The game's own animation code: which two pictures of an animation it takes
# and how far between them (build-requests!), the pictures unpacked for 71
# joints, and the weights of the face shapes (pc-merc-blend-shape). Taken from
# the pinned jak-project checkout, compiled by the ARMv6 goalc and run under
# qemu-arm against the same rules in C, twice: as the compiler writes it, where
# (the int x) destroys x, and repaired by repair_lanes.py. The first must be
# wrong and the second right. Nothing of the game's code is kept.
#   JAK_PROJECT=/path/to/jak-project GOALC=/path/inside/a/jak-project/goalc-armv6-slice sh animation_test.sh
set -eu
here=$(cd "$(dirname "$0")" && pwd)
J=${JAK_PROJECT:?set JAK_PROJECT to a jak-project checkout}
GOALC=${GOALC:-$J/armv6-bin/goalc-armv6-slice}
want=$(cat "$here/UPSTREAM_COMMIT")
have=$(git -C "$J" rev-parse HEAD 2>/dev/null || echo unknown)
[ "$have" = "$want" ] || { echo "jak-project is at $have, expected $want" >&2; exit 1; }
t=$(mktemp -d)
trap 'rm -r "$t"' EXIT
a=engine/anim/joint.gc
python3 "$here/goal_forms.py" "$J/goal_src/jak1" $a:joint-decomp-request $a:blend-tree-stack-frame \
  $a:new-joint-decompressor-work $a:build-requests! $a:fderef-s16 $a:deref-f32 $a:QUAT_SCALE $a:SCALE_SCALE \
  $a:add-scaled-matrix! $a:decomp-fixed $a:decomp-frame engine/gfx/foreground/bones.gc:pc-merc-blend-shape > "$t/corpus.gc"
(cd "$J" && "$GOALC" --corpus "$t/corpus.gc" --out-slice "$t/raw.s" --out-manifest "$t/manifest.h") > "$t/log" 2>&1 ||
  { tail -20 "$t/log" >&2; exit 1; }
python3 "$here/repair_lanes.py" "$t/raw.s" "$t/repaired.s" > "$t/repair.log"
for s in raw repaired; do
  arm-none-eabi-gcc -march=armv6k+fp -mfloat-abi=hard -O1 -Wall -Wno-unused-variable -specs=rdimon.specs -I"$t" "$here/animation_test.c" \
    "$here/animation_test_call.s" "$t/$s.s" -lm -o "$t/$s"
done
echo "as the compiler writes it:"
rc=0
${QEMU:-qemu-arm} "$t/raw" || rc=$?
[ $rc = 1 ] || { echo "FAIL: the compiler's own output gave $rc, expected the known fault (1)"; exit 1; }
echo "repaired:"
${QEMU:-qemu-arm} "$t/repaired"
echo "ALL PASS"
