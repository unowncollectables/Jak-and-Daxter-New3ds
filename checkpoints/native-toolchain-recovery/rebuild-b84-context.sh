#!/usr/bin/env bash
# Original B84 declaration context and baseline integration reference only.
# Usage: rebuild-b84-context.sh PATCHED_OPENGOAL ROOTED_SLICE_COMPILER NEW_OUT
set -euo pipefail
(($#==3)) || { echo "expected patched OpenGOAL, slice compiler, new output" >&2; exit 2; }
repo="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd -P)"
export JAK_PROJECT="$(realpath -e "$1")"
export LADDER_GOALC="$(realpath -e "$2")"
out="$(realpath -m "$3")"
test -x "$LADDER_GOALC"
test "$(git -C "$JAK_PROJECT" rev-parse HEAD)" = "$(cat "$repo/tools/opengoal/UPSTREAM_COMMIT")"
case "$out/" in "$repo/"*|"$JAK_PROJECT/"*) echo 'use a separate output directory' >&2; exit 2;; esac
umask 077
mkdir "$out"
rung="$out/tools/rung3"
mkdir -p "$out/tools" "$out/phase1" "$out/compile"
cp -a "$repo/tools/rung3" "$repo/tools/opengoal" "$out/tools/"
for build in 41 83 84; do
    p="$out/phase1/spike2-b$build"
    mkdir -p "$p/source"
    cp -a "$repo/phase1/spike2-b$build/gklite" "$p/"
done
export RUNG3_OUT="$out/rung3" RUNG3_GAME_OUT="$out/rung3-game"
export CORPUS_TREE="$out/phase1/spike2-b84"
python3 "$rung/mkcorpus.py"
cp "$out/phase1/spike2-b41/gklite/corpus-b40.gc" "$CORPUS_TREE/gklite/"
python3 "$rung/mkcorpus_boot.py"
python3 "$rung/mkcorpus_game.py"
record="$out/phase1/spike2-b83/gklite/ladder-b77-stop326.json"
LADDER_OUT="$out/ladder" LADDER_REPLAY="$record" python3 "$rung/game_ladder.py" 326
base="$CORPUS_TREE/gklite/corpus-b61.gc"
o="$out/compile"
# The runtime's ordinary callback registry must come from this same ladder.
# Fail closed if the pinned source scan accidentally missed the PC shims.
cp "$CORPUS_TREE/source/gk_gapfns.h" "$o/gk_gapfns.h"
for callback in adgif-shader\<-texture-with-update! ripple-execute-init ripple-create-wave-table ripple-apply-wave-table; do
    grep -Fqx $'\t"'"$callback"'",' "$o/gk_gapfns.h"
done
python3 "$rung/mkb84_title.py" "$base" "$o/b84-title-corpus.gc" "$o/b84-title-record.json"
cat "$base" "$o/b84-title-corpus.gc" "$rung"/{w64-tests,a8-tests,b78-dgo-tests,b79-gs-tests,b81-symstr-tests,b83-stack-tests,b84-title-tests}.gc > "$o/corpus-b84.gc"
sed -i 's/^(defconstant SYM_TO_STRING_OFFSET #x20000)$/(defconstant SYM_TO_STRING_OFFSET #x1ef000)/' "$o/corpus-b84.gc"
cd "$JAK_PROJECT"
"$LADDER_GOALC" --corpus "$o/corpus-b84.gc" --out-slice "$o/gkslice.raw.s" \
    --out-manifest "$o/gkmanifest.h" --seed-symbols "$repo/tools/opengoal/seed-symbols-b35.txt" \
    > "$o/goalc.log" 2>&1
python3 "$repo/tools/opengoal/legalize_slice.py" "$o/gkslice.raw.s" "$o/gkslice.s"
sed -i '/^ \*   image static/ s#\*/#*_/#g' "$o/gkmanifest.h"
python3 "$rung/mkb84_infofix.py" "$JAK_PROJECT/goal_src/jak1/engine/level/level-info.gc" \
    "$o/gkmanifest.h" "$o/b84_infofix.h"
sha256sum "$o/"{gkslice.s,gkmanifest.h,b84_infofix.h,gk_gapfns.h}
