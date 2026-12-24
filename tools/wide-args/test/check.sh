#!/bin/sh
# Test the wide-argument engine code under qemu-arm.
#   SLICE=<folder with gkslice-wide.s (or gkslice.s), gkmanifest.h and the
#          other owner-local headers> CTRU=<libctru> C3D=<citro3d>
#   WORK=<scratch folder> sh check.sh
# TEST=<another test's .c>, DEFS=<more -D switches> and SKIP=<a source file,
# without .c, that the test includes itself>: tools/pause-menu uses these.
# Needs arm-linux-gnueabihf-gcc and qemu-arm-static.
set -eu
here=$(cd "$(dirname "$0")" && pwd)
src="$here/../../../source-64966/source"
W=${WORK:-/tmp/wide-args-test}
mkdir -p "$W/src/sys" "$W/obj"
cp -u "$src"/*.c "$src"/*.h "$src"/*.inc "$src"/*.s "$W/src/"
cp -p "$SLICE"/*.h "$W/src/" # over the tree's own
s="$SLICE/gkslice-wide.s"
[ -f "$s" ] || s="$SLICE/gkslice.s"
echo "testing $s"
rm -f "$W/src/gkslice-wide.s"
cmp -s "$s" "$W/src/gkslice.s" || cp "$s" "$W/src/gkslice.s"
echo 'typedef int _LOCK_T; typedef int _LOCK_RECURSIVE_T;' > "$W/src/sys/lock.h"
F="-marm -march=armv6k -mfpu=vfpv2 -mfloat-abi=hard -O1 -w -fno-pie -std=gnu2x -ffp-contract=off"
D="-DJAK_WITNESS=0 -DJAK_WITNESS_NET=0 -DJAK_PACKAGE_BUILD=64966 -DJAK_ONE_SYMBOL=1 -DJAK_LEVEL_CODE=1 -DJAK_LEVEL_ACTORS=1 -DJAK_JOINT_MATH=1 -DJAK_WIDE_ARGS=1 ${DEFS:-}"
export F D W CTRU C3D
cd "$W"
# the engine's side only: nothing that draws or plays
ls src/*.c | grep -vE "/(main|bg3_runtime|gk-native-music|gk-native-music-core|gk-native-sfx|gk-native-sfx-core|gk-cinema-voice|gk-native-gameplay-audio|bottomui|texcache|foreground-cache|gmath|${SKIP:-main})\.c" |
xargs -P4 -I{} sh -c 'o=obj/$(basename {} .c).o; [ $o -nt {} ] || arm-linux-gnueabihf-gcc $F $D -c -Isrc -I$CTRU/include -I$C3D/include -o $o {}'
for s in src/*.s; do
  o=obj/$(basename "$s").o
  [ "$o" -nt "$s" ] || arm-linux-gnueabihf-as -mfpu=vfpv2 -march=armv6k -mfloat-abi=hard -o "$o" "$s"
done
rm -f obj/test.o obj/stubs.o
arm-linux-gnueabihf-gcc $F $D -c -Isrc -I$CTRU/include -I$C3D/include -o obj/test.o "${TEST:-$here/wide_args_test.c}"
# system calls and the drawing side: answer 0
link() { arm-linux-gnueabihf-gcc -marm -static -no-pie -Wl,-z,muldefs -o test.elf obj/*.o -lm 2>&1; }
link | sed -n "s/.*undefined reference to \`\([A-Za-z0-9_]*\)'.*/\1/p" | sort -u > missing.txt || true
sed 's/.*/int &(void){return 0;}/' missing.txt > stubs.c
arm-linux-gnueabihf-gcc $F -c -o obj/stubs.o stubs.c
link | grep -v warning | grep "undefined\|error" && exit 1
timeout 120 qemu-arm-static ./test.elf
