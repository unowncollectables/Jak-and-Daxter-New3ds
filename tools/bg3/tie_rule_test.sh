#!/bin/sh
# bg3_tie_geom (the port's choice of a tie instance's model) against the
# game's own, OpenGOAL's translation of draw-inline-array-instance-tie,
# compiled from the pinned checkout (never copied here). No game data.
#   JAK_PROJECT=/path/to/jak-project sh tie_rule_test.sh
set -eu
here=$(cd "$(dirname "$0")" && pwd)
J=${JAK_PROJECT:?set JAK_PROJECT to a jak-project checkout}
want=$(cat "$here/../opengoal/UPSTREAM_COMMIT")
have=$(git -C "$J" rev-parse HEAD 2>/dev/null || echo unknown)
[ "$have" = "$want" ] || { echo "jak-project is at $have, expected $want" >&2; exit 1; }
t=$(mktemp -d)
hi="-DFMT_HEADER_ONLY -I$J -I$J/third-party/fmt/include -I$J/third-party"
gcc -std=c99 -O1 -ffp-contract=off -I"$here" -c "$here/bg3_runtime.c" -o "$t/rt.o"
g++ -std=c++20 -O1 -msse4.1 -ffp-contract=off -w $hi -c "$J/game/mips2c/jak1_functions/tie_methods.cpp" -o "$t/tie.o"
g++ -std=c++20 -O1 -msse4.1 -ffp-contract=off $hi -I"$here" -c "$here/tie_rule_test.cpp" -o "$t/test.o"
g++ "$t"/*.o -lm -o "$t/tie_rule_test"
"$t/tie_rule_test"
rm -r "$t"
