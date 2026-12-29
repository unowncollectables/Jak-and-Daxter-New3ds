#!/bin/bash
# The faster paths (JAK_FAST_CHAIN, JAK_LAZY_UPLOAD) against the ones they
# replace:
#  1. vram_test.c on the host, with the sanitizers: texture pages taking
#     turns in the GS memory, sky blends between them, every texture format
#     read back. Four builds of gs_ps2.c must write the same bytes.
#  2. With an ARM compiler, tools/mips2c-gk's library and Unicorn (pip
#     package "unicorn"): chain_bench.c, an ocean frame through the game's
#     ocean programs, with and without the switches: the same bytes, and the
#     ARM instructions each takes, by function (armcount.c).
set -e
here=$(cd "$(dirname "$0")" && pwd)
src=$here/../../source-64966/source
lib=${MIPS2C_LIB:-$here/../mips2c-gk/build/libmips2c_gk.a}
out=$here/build
mkdir -p "$out"; cd "$out"
D="-DJAK_SKY=1 -DJAK_TIME_OF_DAY=1 -DJAK_TEX_UPLOAD=1 -DJAK_SPRITE=1 -DJAK_WITNESS=0 -DGS_NO_GKLITE"
host() {
  n=$1; shift
  cc -g -fsanitize=address,undefined -fno-sanitize-recover=all -O1 -std=gnu2x -w $D "$@" -I"$src" "$here/vram_test.c" "$src/gs_ps2.c" -lm -o "vram_$n"
  "./vram_$n" "vram_$n.bin" "${FRAMES:-300}" > "vram_$n.txt"
}
pids=()
host plain & pids+=($!)
host fast -DJAK_FAST_CHAIN=1 & pids+=($!)
host lazy -DJAK_LAZY_UPLOAD=1 & pids+=($!)
host both -DJAK_FAST_CHAIN=1 -DJAK_LAZY_UPLOAD=1 & pids+=($!)
host keep -DJAK_FAST_CHAIN=1 -DJAK_LAZY_UPLOAD=1 -DJAK_VRAM_KEEP=1 & pids+=($!)
for p in "${pids[@]}"; do wait "$p"; done
for n in fast lazy both keep; do cmp vram_plain.bin "vram_$n.bin"; done
cat vram_keep.txt
# the eyes, made and kept
for n in made kept; do
  k=; [ $n = made ] || k="-DJAK_LAZY_UPLOAD=1 -DJAK_FAST_CHAIN=1 -DJAK_VRAM_KEEP=1"
  cc -g -fsanitize=address,undefined -fno-sanitize-recover=all -O1 -std=gnu2x -w -DJAK_TEX_UPLOAD=1 -DJAK_MERC=1 -DJAK_SKY=1 \
    -DJAK_OCEAN=1 -DJAK_TIME_OF_DAY=1 -DJAK_SPRITE=1 -DJAK_WITNESS=0 $k -I"$src" "$here/eye_keep_test.c" "$src/gs_ps2.c" -lm -o eyes_$n
  ./eyes_$n eyes_$n.bin
done
cmp eyes_made.bin eyes_kept.bin
echo "eyes: kept and made the same: ALL PASS"
cc -O2 -std=gnu2x -ffp-contract=off -w -DJAK_OCEAN=1 -DJAK_SPRITE=1 -DJAK_TIME_OF_DAY=1 -DJAK_OCEAN_TEX_GPU=1 -I"$src" "$here/otex_build_test.c" -o otex_build_test
./otex_build_test
cc -O1 -Wall -Wextra "$here/game_clock_test.c" -o game_clock_test
./game_clock_test | tail -1
for n in all kept; do
  k=; [ $n = all ] || k=-DJAK_BONES_KEEP=1
  cc -g -fsanitize=address,undefined -fno-sanitize-recover=all -O1 -w $k -I"$src" "$here/merc_bones_test.c" -lm -o bones_$n
  ./bones_$n > bones_$n.txt
done
cmp bones_all.txt bones_kept.txt
echo "a character's bones, all sent and only the new ones: ALL PASS"
echo "GS memory: the fast paths read back the same texels: ALL PASS"
if ! command -v arm-none-eabi-gcc > /dev/null || [ ! -f "$lib" ]; then echo "ocean bench: skipped (needs arm-none-eabi-gcc and $lib)"; exit 0; fi
U=$(python3 -c 'import unicorn,os;print(os.path.dirname(unicorn.__file__))' 2> /dev/null) || { echo "ocean bench: skipped (needs the unicorn package)"; exit 0; }
cc -O2 -Wall -I"$U/include" "$here/armcount.c" -o armcount "$U"/lib/libunicorn.so.2 -Wl,-rpath,"$U/lib"
A="-march=armv6k+fp -mtune=mpcore -mfloat-abi=hard -mtp=soft"
B="-DJAK_SPRITE=1 -DJAK_TIME_OF_DAY=1 -DJAK_SKY=1 -DJAK_OCEAN=1 -DJAK_OCEAN_TEX_GPU=1 -DJAK_TEX_UPLOAD=1 -DJAK_MERC=1 -DJAK_SHADOW=1 -DJAK_GENERIC=1 -DJAK_WITNESS=0"
cat > stub.c <<'S'
/* what the mips2c library asks of the port and this bench never uses */
#include <stdint.h>
#include <stdlib.h>
uint32_t gk_kmalloc_common(uint32_t n) { (void)n; return 0; }
uint32_t gk_m2c_symbol_cell(const char* n) { (void)n; return 0; }
uint32_t gk_m2c_stack_room(void) { return 1u << 20; }
S
bench() {
  n=$1; shift
  arm-none-eabi-gcc $A -w -g -O3 -std=gnu2x -ffunction-sections -ffp-contract=off $B "$@" -I"$src" -c "$src/gs_ps2.c" -o "gs_$n.o"
  arm-none-eabi-gcc $A -w -O1 -std=gnu2x $B "$@" -I"$src" -I"$here" -c "$here/chain_bench.c" -o "bench_$n.o"
  arm-none-eabi-gcc $A -O1 -c stub.c -o "stub_$n.o"
  arm-none-eabi-g++ $A -specs=rdimon.specs -Wl,--gc-sections "bench_$n.o" "gs_$n.o" "stub_$n.o" "$lib" -o "bench_$n.elf" 2> "link_$n.txt" || { cat "link_$n.txt"; return 1; }
  ./armcount -t "${TOP:-12}" "bench_$n.elf" "ocean_$n.bin" 6 > "ocean_$n.txt"
}
bench plain & p=$!
bench fast -DJAK_FAST_CHAIN=1 -DJAK_LAZY_UPLOAD=1 -DJAK_VRAM_KEEP=1
wait $p
cmp ocean_plain.bin ocean_fast.bin
grep -h "sea texture" ocean_fast.txt
if grep -q WRONG ocean_fast.txt; then exit 1; fi
grep -q "as the port" ocean_fast.txt
grep -h "dropped" ocean_fast.txt | tail -1
echo "before: $(grep total: ocean_plain.txt)"; echo "after:  $(grep total: ocean_fast.txt)"
grep -A40 total: ocean_fast.txt | tail -n +2
echo "ocean: the fast paths give the same packets, triangles and states: ALL PASS"
