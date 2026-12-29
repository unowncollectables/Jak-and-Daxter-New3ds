#!/bin/bash
# The ground with JAK_BG3_FAST against the ground without it: ground_bench.c
# (the game's own native-bg3.inc and the real citro3d, for ARM, on the
# Unicorn emulator) draws a made-up level both ways; ground_compare.c checks
# that the GPU gets the same triangles in the same order with the same state,
# less ones wholly outside the view, and with JAK_FAST_C3D the same command
# words; armcount.c counts the instructions.
#
#   EXT=dir tools/speed/ground_check.sh     (EXT as for matrix.sh)
set -e
here=$(cd "$(dirname "$0")" && pwd)
src=${TREE:-$here/../../source-64966}/source
: "${EXT:?set EXT to the folder with libctru, citro3d and picasso}"
out=${OUT:-$here/build/ground}
mkdir -p "$out/lib" "$out/inc"; cd "$out"
for n in bg3_ground bg3_etie; do
  "$EXT/picasso/picasso" -o "inc/$n.shbin" "$src/$n.v.pica"
  printf 'extern const u8 %s_shbin[];\nextern const u32 %s_shbin_size;\n' $n $n > "inc/${n}_shbin.h"
  python3 - $n <<'P' > "inc/$n.c"
import sys
b=open(f'inc/{sys.argv[1]}.shbin','rb').read()
print(f'const unsigned char {sys.argv[1]}_shbin[] __attribute__((aligned(4))) = {{{",".join(map(str,b))}}};\nconst unsigned long {sys.argv[1]}_shbin_size = {len(b)};')
P
done
A="-march=armv6k+fp -mtune=mpcore -mfloat-abi=hard -mtp=soft"
I="-I$src -Iinc -I$EXT/libctru/libctru/include -I$EXT/citro3d/include -D__3DS__"
U=$(python3 -c 'import unicorn,os;print(os.path.dirname(unicorn.__file__))')
cc -O2 -w -I"$U/include" "$here/armcount.c" -o armcount "$U"/lib/libunicorn.so.2 -Wl,-rpath,"$U/lib"
cc -O2 -Wall "$here/ground_compare.c" -o compare
cc -g -O1 -fsanitize=address,undefined -fno-sanitize-recover=all -Wall "$here/tod_test.c" -lm -o tod_test
./tod_test
c3d=$EXT/citro3d/source
for f in "$c3d"/{base,attribs,buffers,drawElements,effect,texenv,texture,uniforms,light,lightenv,proctex,gas,fog,framebuffer,immediate}.c "$c3d"/maths/*.c \
         "$EXT"/libctru/libctru/source/gpu/{gpu,shaderProgram,shbin}.c inc/*.c "$src/fast_c3d.c"; do
  echo "$f"
done | xargs -P"${JOBS:-4}" -I{} sh -c 'arm-none-eabi-gcc -DJAK_FAST_C3D=1 -DJAK_C3D_AGAIN=1 '"$A $I -I$EXT/libctru/libctru/source"' -g -w -O2 -std=gnu11 -ffunction-sections -c "$1" -o "lib/$(basename "$1" .c).o"' _ {}
build() {
  n=$1; shift
  link=; case " $* " in *JAK_FAST_C3D*) link="-Wl,--wrap=GPUCMD_Add -Wl,--wrap=C3D_UpdateUniforms";; esac
  arm-none-eabi-gcc $A $I -g -Wall -Wno-unused-function -O3 -std=gnu2x -ffunction-sections -ffp-contract=off -DJAK_BG3=1 -DJAK_BG3_LEVELS=1 -DJAK_FAST_CHAIN=1 "$@" -c "$here/ground_bench.c" -o "$n.o"
  arm-none-eabi-gcc $A -specs=rdimon.specs -Wl,--gc-sections $link "$n.o" lib/*.o -lm -o "$n.elf" 2> "$n.link" || { grep -v "in function" "$n.link" | sort -u | head -30; return 1; }
}
run() { mkdir -p "$1/sdmc:/jak3ds/bg3"; (cd "$1" && ../armcount -t "${TOP:-14}" "../$1.elf" out.bin "${FRAMES:-16}" "${WARM:-40}" > ../$1.txt) || { cat "$1.txt"; return 1; }; }
one() { build "$@" && run "$1"; }
pids=()
one plain & pids+=($!)
one fast -DJAK_BG3_FAST=1 & pids+=($!)
one c3d -DJAK_FAST_C3D=1 & pids+=($!)
one both -DJAK_BG3_FAST=1 -DJAK_FAST_C3D=1 & pids+=($!)
one lamps -DJAK_BG3_FAST=1 -DJAK_FAST_C3D=1 -DJAK_BG3_LAMPS=1 & pids+=($!)
one again -DJAK_BG3_FAST=1 -DJAK_FAST_C3D=1 -DJAK_BG3_LAMPS=1 -DJAK_C3D_AGAIN=1 & pids+=($!)
for p in "${pids[@]}"; do wait "$p"; done
for n in c3d fast both lamps again; do echo -n "$n: "; ./compare plain/out.bin $n/out.bin; done
./compare plain/out.bin c3d/out.bin | grep -q "every command word the same"
./compare fast/out.bin both/out.bin | grep -q "every command word the same"
./compare both/out.bin lamps/out.bin | grep -q "every command word the same"
./compare lamps/out.bin again/out.bin | grep -q "every command word the same"
for n in plain c3d fast both lamps again; do echo "$n: $(grep -h "^frames=" $n.txt) $(grep -h "^total:" $n.txt)"; done
grep -A40 "^total:" again.txt | tail -n +2
echo "ground: the GPU gets the same picture: ALL PASS"
