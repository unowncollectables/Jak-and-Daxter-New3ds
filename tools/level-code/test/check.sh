#!/bin/sh
# Test the level code loader under qemu-arm with the real engine code.
#   SLICE=<folder with gkslice.s, gkmanifest.h and the other owner-local
#          headers> LEVELS=<LEVELS.GKM> META=<the .meta files of
#          make-level-code.sh, $WORK/run.*/obj> CTRU=<libctru> C3D=<citro3d>
#   (WIDE=1: the other kind, with gkslice-wide.s, LEVELS-WIDE.GKM and its .meta
#   files in run.*/obj-wide; use another WORK for it. SHORT=1: with the engine
#   code shortened as JAK_SHORT_CODE does)
#   JAK=<the jak-project checkout> OBJECTS=<output of level_objects.py> WORK=<scratch folder> sh check.sh
# Needs arm-linux-gnueabihf-gcc, -g++ and qemu-arm-static. Every level's own object
# list is run by itself, then all 183 files together.
set -eu
here=$(cd "$(dirname "$0")" && pwd)
src="$here/../../../source-64966/source"
W=${WORK:-/tmp/level-code-test}
WIDE=${WIDE:-0}
mkdir -p "$W/src/sys" "$W/obj" "$W/jak3ds-gate"
cp -u "$src"/*.c "$src"/*.h "$src"/*.inc "$src"/*.s "$W/src/"
cp -p "$SLICE"/*.h "$W/src/" # over the tree's own
rm -f "$W/src/gkslice-wide.s"
if [ "$WIDE" = 1 ]; then slice=gkslice-wide.s gkm=LEVELS-WIDE.GKM; else slice=gkslice.s gkm=LEVELS.GKM; fi
# (repaired as the run's own copy must be: PC-RUN.md)
python3 "$here/../../opengoal/repair_lanes.py" "$SLICE/$slice" "$W/slice.new" > "$W/repair.txt"
if grep -q "STACK gkfn_rand_uint31_gen" "$W/repair.txt"; then
  rm -f "$W/slice.rand"
  python3 "$here/../../../source-authored-misty-cinematics/repair-original-rand-uint31-arm.py" "$W/slice.new" "$W/slice.rand" && mv "$W/slice.rand" "$W/slice.new"
fi
# SHORT=1: the engine code as a JAK_SHORT_CODE build has it
if [ "${SHORT:-0}" = 1 ]; then
  python3 "$here/../../opengoal/shorten_slice.py" "$W/slice.new" "$W/slice.short"
  mv "$W/slice.short" "$W/slice.new"
fi
cmp -s "$W/slice.new" "$W/src/gkslice.s" || cp "$W/slice.new" "$W/src/gkslice.s"
head -1 "$W/repair.txt"
echo 'typedef int _LOCK_T; typedef int _LOCK_RECURSIVE_T;' > "$W/src/sys/lock.h"
cp -u "$LEVELS" "$W/jak3ds-gate/$gkm"
F="-marm -march=armv6k -mfpu=vfpv2 -mfloat-abi=hard -O1 -w -fno-pie -std=gnu2x -ffp-contract=off"
ARENA=${ARENA:-0} # 1: the levels' code in its own room, as with JAK_ARENA_HEAP
D="-DJAK_WITNESS=0 -DJAK_WITNESS_NET=0 -DJAK_PACKAGE_BUILD=64966 -DJAK_LEVEL_CODE=1 -DJAK_ONE_SYMBOL=1 -DJAK_LEVEL_ACTORS=1 -DJAK_JOINT_MATH=1 -DJAK_WIDE_ARGS=$WIDE -DJAK_SHARED_STACKS=${STACKS:-1} -DGK_LEVEL_FOREGROUND_TEST -DJAK_ARENA_HEAP=$ARENA -DJAK_MIPS2C=1 -DJAK_MIPS2C_JOINT=1 -DJAK_MIPS2C_TEXTURE=1 -DJAK_MIPS2C_RIPPLE=$WIDE"
export F D W CTRU C3D
cd "$W"
# the engine's side only: nothing that draws or plays
ls src/*.c | grep -vE "/(main|bg3_runtime|gk-native-music|gk-native-music-core|gk-native-sfx|gk-native-sfx-core|gk-cinema-voice|gk-native-gameplay-audio|bottomui|texcache|foreground-cache|gmath)\.c" |
xargs -P4 -I{} sh -c 'o=obj/$(basename {} .c).o; [ $o -nt {} ] || arm-linux-gnueabihf-gcc $F $D -c -Isrc -I$CTRU/include -I$C3D/include -o $o {}'
for s in src/*.s; do
  o=obj/$(basename "$s").o
  [ "$o" -nt "$s" ] || arm-linux-gnueabihf-as -mfpu=vfpv2 -march=armv6k -mfloat-abi=hard -o "$o" "$s"
done
rm -f obj/test.o obj/stubs.o
# the game's own helpers the port takes from OpenGOAL's translations
# (tools/mips2c-gk), as the 3DS build has them in libmips2c_gk.a
m2c="$here/../../mips2c-gk" J=$(cd "$JAK" && pwd)
mkdir -p m2c/game/mips2c m2c/game/common
sed -f "$m2c/jalr-arm.sed" "$J/game/mips2c/mips2c_private.h" > m2c/new.h
cmp -s m2c/new.h m2c/game/mips2c/mips2c_private.h || cp m2c/new.h m2c/game/mips2c/mips2c_private.h
export X="-std=gnu++20 -marm -march=armv6k -mfpu=vfpv2 -mfloat-abi=hard -O2 -w -fno-exceptions -fno-rtti -fno-pie -DGK_MIPS2C
  -DFMT_HEADER_ONLY -DFMT_EXCEPTIONS=0 -D__forceinline=inline -I$W/m2c -I$m2c/shim -I$J -I$J/third-party/fmt/include -I$J/third-party"
{ for f in $(sed -n 's/.*MIPS2C_FILES:-\([^}]*\)}.*/\1/p' "$m2c/check.sh"); do echo "$J/game/mips2c/jak1_functions/$f.cpp"; done
  echo "$m2c/mips2c_gk.cpp"; echo "$m2c/fast_gk.cpp"; } |
xargs -P4 -I{} sh -c 'o=obj/m2c_$(basename {} .cpp).o; [ $o -nt {} ] || arm-linux-gnueabihf-g++ $X -c -o $o {}'
arm-linux-gnueabihf-as -mfpu=vfpv2 -march=armv6k -mfloat-abi=hard -o obj/m2c_arm.o "$m2c/mips2c_gk_arm.s"
mkdir -p tests
for t in level_code_test level_draw_test stacks_test lanes_test math_test collide_test; do arm-linux-gnueabihf-gcc $F $D -c -Isrc -o tests/$t.o "$here/$t.c"; done
# system calls and the drawing side: answer 0 (named so a crash can be told)
link() { arm-linux-gnueabihf-gcc -marm -static -no-pie -Wl,-z,muldefs -o ${2:-test}.elf tests/${1:-level_code_test}.o obj/*.o -lstdc++ -lm 2>&1; }
link | sed -n "s/.*undefined reference to \`\([A-Za-z0-9_]*\)'.*/\1/p" | sort -u > missing.txt || true
sed 's/.*/int &(void){return 0;}/' missing.txt > stubs.c
arm-linux-gnueabihf-gcc $F -c -o obj/stubs.o stubs.c
if [ "$ARENA" = 1 ]; then arm-linux-gnueabihf-gcc $F -c -o obj/arena_stubs.o "$here/arena_stubs.c"; else rm -f obj/arena_stubs.o; fi
link | grep -v warning | grep "undefined\|error" && exit 1
link level_draw_test draw | grep -v warning | grep "undefined\|error" && exit 1
link stacks_test stacks | grep -v warning | grep "undefined\|error" && exit 1
link lanes_test lanes | grep -v warning | grep "undefined\|error" && exit 1
link math_test math | grep -v warning | grep "undefined\|error" && exit 1
link collide_test collide | grep -v warning | grep "undefined\|error" && exit 1
echo "stubbed for the test: $(wc -l < missing.txt)"
rc=0
timeout 100 qemu-arm-static ./stacks.elf > log.stacks 2>&1 || rc=1
tail -1 log.stacks
timeout 100 qemu-arm-static ./lanes.elf > log.lanes 2>&1 || rc=1
tail -5 log.lanes
# (gkslice.s keeps the port's first rewrites: make-slice.sh puts the game's results into the wide one)
timeout 100 qemu-arm-static ./math.elf junglesnake > log.math 2>&1 || [ "$WIDE" = 0 ] || rc=1
tail -3 log.math
timeout 100 qemu-arm-static ./collide.elf > log.collide 2>&1 || [ "$WIDE" = 0 ] || rc=1
tail -8 log.collide
types() { for o in $1; do awk '$1=="type"{print $2}' "$META/$o.meta"; done; }
one() {
  types "$2" > "types.$1"
  printf '%s: ' "$1"
  timeout 60 qemu-arm-static ./test.elf "types.$1" $2 > "log.$1" 2>&1 || rc=1
  grep -v "^LEVELCODE\|\.\.\." "log.$1" | tail -5
}
# each level's actors with stand-in art: does the game ask to have them drawn?
# (Dark Cave is only ever loaded beside Spider Cave, whose light control it uses)
drawn() {
  types "$2" > "types.$1"
  printf 'drawn %s: ' "$1"
  timeout 100 qemu-arm-static ./draw.elf "types.$1" $2 > "log.draw.$1" 2>&1 || rc=1
  grep "^river" "log.draw.$1" || true
  tail -1 "log.draw.$1"
}
for g in tra vi1 bea jun jub mis fic vi2 rol sun swa ogr vi3 mai rob dar sno lav cit fin; do
  list=$(grep -oE '"[A-Za-z0-9_+-]+\.o"' "$JAK/goal_src/jak1/dgos/$g.gd" | tr -d '"' | sed 's/\.o$//' |
         while read -r o; do grep -q "^$o " "$OBJECTS" && echo "$o"; done || true)
  one "$g" "$(echo $list)"
  [ $g = mai ] && mai=$(echo $list)
  [ $g = dar ] && list="$mai $list"
  drawn "$g" "$(echo $list)"
done
# all 183 together only in a level heap: a level's own code room holds one level's
[ "$ARENA" = 1 ] || one all "$(awk '{print $1}' "$OBJECTS" | tr '\n' ' ')"
# the other kind of file must be refused, not run
other=0; [ "$WIDE" = 1 ] || other=1
printf "\\$(printf %03o $other)" | dd of="$W/jak3ds-gate/$gkm" bs=1 seek=12 conv=notrunc 2>/dev/null
timeout 60 qemu-arm-static ./test.elf types.jub $(awk '{print $1}' "$OBJECTS" | tail -3) > log.other 2>&1 || true
rm -f "$W/jak3ds-gate/$gkm"
if grep -q "REFUSED: $gkm was compiled" log.other && grep -q "^linked 0 " log.other; then
  echo "the other kind of $gkm: refused"
else echo "the other kind of $gkm was not refused"; rc=1; fi
[ $rc = 0 ] && echo "level code: PASS" || echo "level code: FAIL"
exit $rc
