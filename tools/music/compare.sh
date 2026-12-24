#!/bin/sh
# Builds compare (see compare.cpp) from the pinned OpenGOAL checkout and,
# given a folder with the disc's *.MUS files, runs it on every one.
#   JAK_PROJECT=/path/to/jak-project sh compare.sh [MUS folder] [seconds] [WAV folder]
# Each plays with the flava the game gives it when nothing asks for another
# (gsound.gc's flava table): 0, but 1 for Lava Tube and 2 for the credits.
# Lava Tube has no notes in flava 0. FLAVA=<n> plays all of them in that one.
set -eu
here=$(cd "$(dirname "$0")" && pwd)
J=${JAK_PROJECT:?set JAK_PROJECT to a jak-project checkout}
want=$(cat "$here/../opengoal/UPSTREAM_COMMIT")
have=$(git -C "$J" rev-parse HEAD 2>/dev/null || echo unknown)
[ "$have" = "$want" ] || { echo "jak-project is at $have, expected $want" >&2; exit 1; }
b="$here/build"; mkdir -p "$b"
S="$J/game/sound"
inc="-I$here/shim -I$J -I$J/third-party/fmt/include -I$J/third-party -I$J/third-party/cubeb/cubeb/include"
pids=
for f in 989snd/player 989snd/loader 989snd/ame_handler 989snd/midi_handler 989snd/musicbank 989snd/vagvoice \
         989snd/blocksound_handler 989snd/sfxblock 989snd/sfxgrain 989snd/lfo 989snd/plugin 989snd/util \
         common/synth common/voice common/envelope; do
  g++ -std=c++20 -O2 -w -DFMT_HEADER_ONLY $inc -c "$S/$f.cpp" -o "$b/$(basename $f).o" & pids="$pids $!"
done
g++ -std=c++20 -O2 -Wall -DFMT_HEADER_ONLY $inc -c "$here/compare.cpp" -o "$b/compare.o" & pids="$pids $!"
cc -std=c11 -O2 -DGK_MUS_HOST -c "$here/../../source-64966/source/gk-native-music-core.c" -o "$b/port.o" & pids="$pids $!"
for p in $pids; do wait "$p"; done
g++ "$b"/player.o "$b"/loader.o "$b"/ame_handler.o "$b"/midi_handler.o "$b"/musicbank.o "$b"/vagvoice.o \
  "$b"/blocksound_handler.o "$b"/sfxblock.o "$b"/sfxgrain.o "$b"/lfo.o "$b"/plugin.o "$b"/util.o "$b"/synth.o \
  "$b"/voice.o "$b"/envelope.o "$b"/compare.o "$b"/port.o -lpthread -o "$b/compare"
echo "built $b/compare"
[ $# -ge 1 ] || exit 0
secs=${2:-60}; out=${3:-}
[ -z "$out" ] || mkdir -p "$out"
ls "$1"/*.MUS | grep -v TWEAKVAL > "$b/list"
bad=0
OUT=$out FLAVA=${FLAVA:-} xargs -a "$b/list" -d '\n' -P "$(nproc)" -I{} sh -c '
  n=$(basename "$1" .MUS)
  case $n in LAVATUBE) v=1;; CREDITS) v=2;; *) v=0;; esac; v=${FLAVA:-$v}
  if [ -n "$OUT" ]; then "$2" "$1" "$3" $v "$OUT/$n"; else "$2" "$1" "$3" $v; fi' - {} "$b/compare" "$secs" || bad=1
[ "$bad" = 0 ] && echo "every file ok" || echo "some files differ (DIFF, REFUSED or NOT STARTED above)"
[ "$bad" = 0 ]
