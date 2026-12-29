#!/bin/bash
# The scenery's four models drawn by the game tree's native-bg3.inc with the
# real citro3d, for ARM, on the Unicorn emulator (tie_lod_bench.c), with and
# without JAK_BG3_FAST. Needs what ground_check.sh needs.
#   EXT=dir tools/speed/tie_lod_check.sh
set -e
here=$(cd "$(dirname "$0")" && pwd)
src=${TREE:-$here/../../source-64966}/source
: "${EXT:?set EXT to the folder with libctru, citro3d and picasso}"
out=${OUT:-$here/build/tielod}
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
c3d=$EXT/citro3d/source
for f in "$c3d"/{base,attribs,buffers,drawElements,effect,texenv,texture,uniforms,light,lightenv,proctex,gas,fog,framebuffer,immediate}.c "$c3d"/maths/*.c \
         "$EXT"/libctru/libctru/source/gpu/{gpu,shaderProgram,shbin}.c inc/*.c; do
  echo "$f"
done | xargs -P"${JOBS:-4}" -I{} sh -c 'arm-none-eabi-gcc '"$A $I -I$EXT/libctru/libctru/source"' -g -w -O2 -std=gnu11 -ffunction-sections -c "$1" -o "lib/$(basename "$1" .c).o"' _ {}
for n in plain fast; do
  extra=; [ $n = fast ] && extra=-DJAK_BG3_FAST=1
  arm-none-eabi-gcc $A $I -g -Wall -Wno-unused-function -O2 -std=gnu2x -ffunction-sections -ffp-contract=off -DJAK_BG3=1 \
    -DJAK_BG3_LEVELS=1 $extra -c "$here/tie_lod_bench.c" -o "$n.o"
  arm-none-eabi-gcc $A -specs=rdimon.specs -Wl,--gc-sections "$n.o" lib/*.o -lm -o "$n.elf"
  mkdir -p "$n/sdmc:/jak3ds/bg3"
  (cd "$n" && ../armcount -t 1 "../$n.elf" "${FRAMES:-40}" > ../$n.txt) || { cat $n.txt; exit 1; }
  echo "$n: $(grep -h '^tie lod' $n.txt | head -2 | tr '\n' ' ')"
  grep -q "tie lod drawing: ALL PASS" $n.txt
  # the same walk with every instance in model 0, as without levels of detail
  mkdir -p "$n-0/sdmc:/jak3ds/bg3"
  (cd "$n-0" && ../armcount -t 1 "../$n.elf" "${FRAMES:-40}" model0 > ../$n-0.txt) || { cat $n-0.txt; exit 1; }
  echo "$n, model 0 only: $(grep -h '^tie lod' $n-0.txt | head -2 | tr '\n' ' ')"
  grep -q "tie lod drawing: ALL PASS" $n-0.txt
done
echo "tie lod: every instance drawn in the game's model: ALL PASS"
