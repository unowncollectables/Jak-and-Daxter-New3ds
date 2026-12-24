#!/bin/sh
# Builds sfx_compare (see sfx_compare.cpp) from the pinned OpenGOAL checkout,
# runs it on made-up banks and, given a folder with the disc's *.SBK files,
# on every sound of each.
#   JAK_PROJECT=/path/to/jak-project sh sfx_compare.sh [SBK folder] [seconds] [WAV folder]
set -eu
here=$(cd "$(dirname "$0")" && pwd)
J=${JAK_PROJECT:?set JAK_PROJECT to a jak-project checkout}
want=$(cat "$here/../opengoal/UPSTREAM_COMMIT")
have=$(git -C "$J" rev-parse HEAD 2>/dev/null || echo unknown)
[ "$have" = "$want" ] || { echo "jak-project is at $have, expected $want" >&2; exit 1; }
b="$here/build/sfx"; mkdir -p "$b"
G="$J/game"
inc="-I$here/shim_sfx -I$here/shim -I$J -I$J/third-party/fmt/include -I$J/third-party -I$J/third-party/cubeb/cubeb/include"
src=$here/../../source-64966/source
pids=
for f in sound/989snd/player sound/989snd/loader sound/989snd/ame_handler sound/989snd/midi_handler \
         sound/989snd/musicbank sound/989snd/vagvoice sound/989snd/blocksound_handler sound/989snd/sfxblock \
         sound/989snd/sfxgrain sound/989snd/lfo sound/989snd/plugin sound/989snd/util sound/common/synth \
         sound/common/voice sound/common/envelope overlord/common/ssound overlord/jak1/ssound; do
  o=$(echo "$f" | tr / _)
  g++ -std=c++20 -O2 -fwrapv -w -DFMT_HEADER_ONLY $inc -c "$G/$f.cpp" -o "$b/$o.o" & pids="$pids $!"
done
g++ -std=c++20 -O2 -Wall -Wno-pragmas -DFMT_HEADER_ONLY $inc -c "$here/sfx_compare.cpp" -o "$b/main.o" & pids="$pids $!"
for f in gk-native-sfx-core gk-native-music-core gk-native-sbk-meta; do
  cc -std=c11 -O2 -Wall -Wextra -DGK_MUS_HOST -DGK_SFX_RAND_EXTERNAL -c "$src/$f.c" -o "$b/$f.o" & pids="$pids $!"
done
for p in $pids; do wait "$p"; done
g++ "$b"/*.o -lpthread -o "$b/../sfx_compare"
echo "built $here/build/sfx_compare"
"$b/../sfx_compare" --random "${RANDOM_BANKS:-400}"
[ $# -ge 1 ] || exit 0
secs=${2:-4}; out=${3:-}
[ -z "$out" ] || mkdir -p "$out"
ls "$1"/*.SBK > "$b/list"
bad=0
OUT=$out xargs -a "$b/list" -d '\n' -P "$(nproc)" -I{} sh -c '
  n=$(basename "$1" .SBK); if [ -n "$OUT" ]; then "$2" "$1" "$3" "$OUT/$n"; else "$2" "$1" "$3"; fi' - {} "$b/../sfx_compare" "$secs" || bad=1
[ "$bad" = 0 ] && echo "every bank ok" || echo "some sounds differ (DIFF or REFUSED above)"
[ "$bad" = 0 ]
