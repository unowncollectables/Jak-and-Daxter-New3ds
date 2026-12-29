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
python3 "$here/game_math.py" "$corpus" "$run/corpus-game-math.gc" # the port's rewrites, with the game's results
compile() { # name, source text, then VAR=value for the compiler
  name=$1 text=$2
  shift 2
  (cd "$jp" && env "$@" armv6-bin/goalc-armv6-slice --corpus "$text" --out-slice "$run/$name.raw.s" \
    --out-manifest "$run/$name.h" --seed-symbols "$repo/tools/opengoal/seed-symbols-b35.txt") > "$run/$name.log" 2>&1 ||
    { tail -20 "$run/$name.log" >&2; exit 1; }
  python3 "$repo/tools/opengoal/legalize_slice.py" "$run/$name.raw.s" "$run/$name.s" > "$run/$name.legal.log" ||
    { cat "$run/$name.legal.log" >&2; exit 1; }
}
compile plain "$corpus" WIDE=0
compile wide "$run/corpus-game-math.gc" GOALC_WIDE_ARGS=1
python3 "$repo/tools/opengoal/repair_lanes.py" "$SLICE/gkslice.s" "$run/port.s"
python3 "$here/merge_slice.py" --plain "$run/plain.s" --wide "$run/wide.s" --slice "$run/port.s" \
  --out "$SLICE/gkslice-wide.s"
sed -i "1a @ turns put together as the game does (game_math.py)" "$SLICE/gkslice-wide.s" # the Makefile looks for this line
echo "wrote $SLICE/gkslice-wide.s (work files: $run)"
