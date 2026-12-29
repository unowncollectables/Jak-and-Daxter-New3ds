#!/bin/bash
# Compiles main.c, gs_ps2.c, gklite.c and gklite_dgo.c of source-64966 (or
# $TREE) for ARM with every switch set PC-RUN.md builds, plus all switches
# together, without linking: catches a switch set that no longer builds.
# Needs arm-none-eabi-gcc, and the public libctru, citro3d and picasso
# checkouts under $EXT (picasso built).
#
#   EXT=dir [JOBS=n] tools/speed/matrix.sh [file.c ...]
# (ONLY="alll A" takes those sets alone)
here=$(cd "$(dirname "$0")" && pwd)
src=${TREE:-$here/../../source-64966}/source
: "${EXT:?set EXT to the folder with libctru, citro3d and picasso}"
out=${OUT:-$here/build/matrix}
mkdir -p "$out/inc"
for f in "$src"/*.v.pica; do
  n=$(basename "$f" .v.pica)
  "$EXT/picasso/picasso" -o "$out/inc/$n.shbin" "$f" || exit 1
  printf 'extern const u8 %s_shbin_end[];\nextern const u8 %s_shbin[];\nextern const u32 %s_shbin_size;\n' $n $n $n > "$out/inc/${n}_shbin.h"
done
# the owner's own coast file is not in the repo
[ -f "$src/private-coast-authored.inc" ] || : > "$out/inc/private-coast-authored.inc"
base="JAK_FRAME_TRACE JAK_GPU_HEROES JAK_TRAINING_RANGE_CULL JAK_TRAINING_RANGE_PLANES JAK_TRAINING_RGB8 JAK_TERRAIN_SPARSE JAK_TERRAIN_MIPS JAK_TERRAIN_MIPS_RGBA8 JAK_VILLAGE_MIPS JAK_TERRAIN_PACKED_VERTS JAK_BG3 JAK_BG3_LEVELS JAK_TIME_OF_DAY"
sets=(); add() { sets+=("$1:$2"); }
A="$base"; add A "$A"
B="$A JAK_MERC JAK_LEVEL_ACTORS"; add B "$B"
C="$B JAK_TEX_UPLOAD"; add C "$C"
D="$C JAK_MIPS2C JAK_MIPS2C_JOINT JAK_MIPS2C_TEXTURE JAK_SPRITE"; add D "$D"
E="$D JAK_MIPS2C_SKY JAK_SKY"; add E "$E"
F="$E JAK_MIPS2C_SHADOW JAK_SHADOW"; add F "$F"
G="$F JAK_MIPS2C_OCEAN JAK_OCEAN JAK_MIPS2C_RIPPLE"; add G "$G"
H="$G JAK_FOG"; add H "$H"
I="$H JAK_MIPS2C_GENERIC JAK_GENERIC"; add I "$I"
J="$I JAK_SPRITE_MIPS JAK_SPRITE_DISTORT JAK_OCEAN_MIPS JAK_BG3_LOWRES JAK_BG3_ENVMAP"; add J "$J"
K="$J JAK_MUSIC"; add K "$K"
L="$K JAK_NO_LOADING_BAR"; add L "$L"
M="$L JAK_DIRECT"; add M "$M"
N="$M JAK_BG3_VIS"; add N "$N"
O="$N JAK_BG3_HUB"; add O "$O"
add P "$O JAK_GAME_CAMERA"
Q="$O JAK_GAME_CAMERA JAK_OPENING_GAME"; add Q "$Q"
add R "$L JAK_OCEAN_TEX_GPU"
add S "$O JAK_ONE_SYMBOL"
speed="JAK_FAST_CHAIN JAK_LAZY_UPLOAD"
add Cs "$C $speed"
add Ds "$D $speed"
add Ls "$L $speed"
add Rs "$L JAK_OCEAN_TEX_GPU $speed"
add Af "$A JAK_FAST_CHAIN"
ground="JAK_BG3_FAST JAK_FAST_C3D"
add Ag "$A $ground"
add Rg "$L JAK_OCEAN_TEX_GPU JAK_ONE_SYMBOL JAK_JOINT_MATH $speed $ground"
add V "$O JAK_ONE_SYMBOL JAK_JOINT_MATH JAK_BG3_BOTH JAK_BG3_PREFETCH $speed $ground"
# run 8's Y and Y2: on V, so with JAK_ONE_SYMBOL (without it the Beach never lets Jak go)
Y="$O JAK_ONE_SYMBOL JAK_JOINT_MATH JAK_BG3_BOTH JAK_BG3_PREFETCH JAK_OCEAN_TEX_GPU $speed"
add Y "$Y"
add Y2 "$Y $ground"
all="$Q JAK_OCEAN_TEX_GPU JAK_ONE_SYMBOL JAK_JOINT_MATH JAK_BG3_PREFETCH JAK_BG3_BOTH JAK_TITLE_GAME JAK_LEVEL_CODE $speed"
add all "$all"
add allg "$all $ground"
add alll "$all $ground JAK_MIPS2C_FAST JAK_C3D_AGAIN JAK_BONES_KEEP JAK_BG3_LAMPS JAK_VRAM_KEEP JAK_REAL_CLOCK JAK_FRAME_PACE JAK_BG3_TRAINING JAK_BG3_HUB JAK_SHORT_CODE"
[ -z "$ONLY" ] || { keep=(); for s in "${sets[@]}"; do case " $ONLY " in *" ${s%%:*} "*) keep+=("$s");; esac; done; sets=("${keep[@]}"); }
files=("$@"); [ ${#files[@]} -gt 0 ] || files=(main.c gs_ps2.c gklite.c gklite_dgo.c fast_c3d.c)
for s in "${sets[@]}"; do
  for f in "${files[@]}"; do printf '%s\n' "${s%%:*}|$f|${s#*:}"; done
done > "$out/jobs"
export src out EXT
one() {
  IFS='|' read -r name f sw <<< "$1"
  d=""; for w in $sw; do d+=" -D$w=1"; done
  log=$out/$name.$f.log
  if arm-none-eabi-gcc -c -g -Wall -O${OPT:-1} -std=gnu2x -mword-relocations -ffunction-sections -ffp-contract=off \
      -march=armv6k+fp -mtune=mpcore -mfloat-abi=hard -mtp=soft -D__3DS__ -DJAK_PACKAGE_BUILD=64966 -DJAK_WITNESS=0 \
      -DJAK_WITNESS_NET=0 -DJAK_ORB_VISIBILITY=1 -DJAK_LINEAR_EXTRA_MB=8 $d \
      -I"$src" -I"$out/inc" -I"$EXT/libctru/libctru/include" -I"$EXT/citro3d/include" "$src/$f" -o "$out/$name.$f.o" 2> "$log"
  then echo "ok   $name $f warnings=$(grep -c 'warning:' "$log")"
  else echo "FAIL $name $f: $(grep -m1 'error' "$log")"; fi
  rm -f "$out/$name.$f.o"
}
export -f one
xargs -a "$out/jobs" -d '\n' -P "${JOBS:-$(nproc)}" -I{} bash -c 'one "$1"' _ {} > "$out/result"
sort -k1,1 -k3,3 -k2,2 "$out/result" | awk '{k=$1" "$3; for(i=4;i<=NF;i++)k=k" "$i; if(!(k in s))o[++n]=k; s[k]=s[k]" "$2} END{for(i=1;i<=n;i++)print o[i]":"s[o[i]]}'
! grep -q '^FAIL' "$out/result"
