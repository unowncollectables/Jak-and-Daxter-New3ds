#!/bin/sh
# Builds gkslice-wide.s, the port's compiled engine code with the functions
# repaired that lost half of a 64-bit argument (README.md). Linux or WSL.
#
#   SLICE=/path/to/source-64966/source WORK=<that of make-level-code.sh> \
#     sh tools/wide-args/make-slice.sh
#
# Run tools/level-code/make-level-code.sh first: this uses the compiler and the
# engine source text it leaves in WORK. SLICE holds the owner's gkslice.s;
# gkslice-wide.s is written beside it and gkslice.s is only read. Neither may
# be committed: they are the game's code. No disc image. About a minute.
set -eu
here=$(cd "$(dirname "$0")" && pwd)
repo=$(cd "$here/../.." && pwd)
SLICE=${SLICE:-$repo/source-64966/source}
WORK=${WORK:-$HOME/jak-level-code-work}
[ -f "$SLICE/gkslice.s" ] || { echo "no gkslice.s in $SLICE: set SLICE" >&2; exit 1; }
[ -f "$WORK/last-run" ] || { echo "run tools/level-code/make-level-code.sh with this WORK first" >&2; exit 1; }
corpus=$(cat "$WORK/last-run")/context/compile/corpus-b84.gc
jp="$WORK/jak-project"
run=$(mktemp -d "$WORK/wide.XXXXXX")
compile() { # name, then VAR=value for the compiler
  name=$1
  shift
  (cd "$jp" && env "$@" armv6-bin/goalc-armv6-slice --corpus "$corpus" --out-slice "$run/$name.raw.s" \
    --out-manifest "$run/$name.h" --seed-symbols "$repo/tools/opengoal/seed-symbols-b35.txt") > "$run/$name.log" 2>&1 ||
    { tail -20 "$run/$name.log" >&2; exit 1; }
  python3 "$repo/tools/opengoal/legalize_slice.py" "$run/$name.raw.s" "$run/$name.s" > "$run/$name.legal.log" ||
    { cat "$run/$name.legal.log" >&2; exit 1; }
}
compile plain WIDE=0
compile wide GOALC_WIDE_ARGS=1
python3 "$here/merge_slice.py" --plain "$run/plain.s" --wide "$run/wide.s" --slice "$SLICE/gkslice.s" \
  --out "$run/merged.s"
python3 "$repo/tools/opengoal/repair_lanes.py" "$run/merged.s" "$SLICE/gkslice-wide.s"
echo "wrote $SLICE/gkslice-wide.s (work files: $run)"
