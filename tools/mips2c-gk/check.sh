#!/bin/sh
# Compile-checks OpenGOAL's mips2c functions for the port's ARMv6 target
# with this folder's shims, and runs the SSE shim test on the host.
#   JAK_PROJECT=/path/to/jak-project sh check.sh
set -eu
here=$(cd "$(dirname "$0")" && pwd)
J=${JAK_PROJECT:?set JAK_PROJECT to a jak-project checkout}
want=$(cat "$here/../opengoal/UPSTREAM_COMMIT")
have=$(git -C "$J" rev-parse HEAD 2>/dev/null || echo unknown)
[ "$have" = "$want" ] || { echo "jak-project is at $have, expected $want" >&2; exit 1; }
g++ -std=c++20 -O1 -msse4.1 -I"$here" "$here/test_shim.cpp" -o /tmp/gk_test_shim && /tmp/gk_test_shim
# the port's xgkick for the shadow VU1 program, on the host
g++ -std=c++20 -O1 -msse4.1 -DFMT_HEADER_ONLY -I"$here/shim" -I"$J" -I"$J/third-party/fmt/include" -I"$J/third-party" \
  "$here/shadow_test.cpp" "$here/shadow_vu1_gk.cpp" "$J/game/graphics/opengl_renderer/Shadow_PS2.cpp" -o /tmp/gk_shadow_test &&
  /tmp/gk_shadow_test
# a whole shadow: OpenGOAL's shadow functions, the port's DMA walk
# (gs_ps2.c), the VU1 program and the port's clip matrix, against where the
# shadow of a box has to be
ps="$here/../../source-64966/source"
sf=$(mktemp -d)
sed -n '/^static bool merc_clip_matrix/,/^}/p' "$ps/native-merc.inc" > "$sf/merc_clip_matrix.h"
sd="-DJAK_SHADOW=1 -DJAK_SPRITE=1 -DJAK_MERC=1 -DJAK_WITNESS=0"
hi="-DFMT_HEADER_ONLY -I$J -I$J/third-party/fmt/include -I$J/third-party"
gcc -std=gnu2x -O1 -w $sd -I"$ps" -c "$ps/gs_ps2.c" -o "$sf/gs.o"
g++ -std=c++20 -O1 -msse4.1 $hi $sd -I"$ps" -I"$sf" -c "$here/shadow_frame_test.cpp" -o "$sf/test.o"
g++ -std=c++20 -O1 -msse4.1 -w $hi -c "$J/game/mips2c/jak1_functions/shadow.cpp" -o "$sf/shadow.o"
for f in "$here/shadow_vu1_gk.cpp" "$J/game/graphics/opengl_renderer/Shadow_PS2.cpp"; do
  g++ -std=c++20 -O1 -msse4.1 -I"$here/shim" $hi -c "$f" -o "$sf/$(basename "$f" .cpp).o"
done
g++ "$sf"/*.o -lm -o /tmp/gk_shadow_frame_test && /tmp/gk_shadow_frame_test
rm -r "$sf"
# the port's do-joint-math! (JAK_JOINT_MATH), its joints against joint.cpp
jt=$(mktemp -d)
hi="-DFMT_HEADER_ONLY -I$J -I$J/third-party/fmt/include -I$J/third-party"
g++ -std=c++20 -O1 -msse4.1 $hi -c "$here/joint_ref.cpp" -o "$jt/ref.o"
g++ -std=c++20 -O1 -msse4.1 -w -ffunction-sections -fno-pie $hi -c "$J/game/mips2c/jak1_functions/joint.cpp" -o "$jt/joint.o"
gcc -O1 -w -no-pie -fno-pie "$here/joint_test.c" "$here/../../source-64966/source/native-joint-matrix.c" \
  "$jt/ref.o" "$jt/joint.o" -Wl,--gc-sections -lstdc++ -lm -o /tmp/gk_joint_test && /tmp/gk_joint_test
rm -r "$jt"
# The ocean texture VU1 program: OpenGOAL's OceanTexture_PC.cpp, copied
# from the checkout into the build folder (so that its #include
# "OceanTexture.h" finds the port's stand-in, shim/ocean/), never into the
# repo; and the port's driver for it, on the host
out="$here/build"
mkdir -p "$out/ocean"
cp "$J/game/graphics/opengl_renderer/ocean/OceanTexture_PC.cpp" "$out/ocean/OceanTexture_PC.cpp"
g++ -std=c++20 -O1 -msse4.1 -DFMT_HEADER_ONLY -I"$here/shim/ocean" -I"$here/shim" -I"$J" -I"$J/third-party/fmt/include" \
  -I"$J/third-party" "$here/ocean_tex_test.cpp" "$here/ocean_tex_gk.cpp" "$out/ocean/OceanTexture_PC.cpp" \
  -o /tmp/gk_ocean_tex_test && /tmp/gk_ocean_tex_test
# The mid and near ocean VU1 programs: OpenGOAL's OceanMid_PS2.cpp and
# OceanNear_PS2.cpp, copied the same way, against the port's stand-ins;
# the port's XGKICK for them, on the host
for f in OceanMid_PS2 OceanNear_PS2; do
  awk -f "$here/local-vu.awk" "$J/game/graphics/opengl_renderer/ocean/$f.cpp" > "$out/ocean/$f.cpp"
done
g++ -std=c++20 -O1 -msse4.1 -DFMT_HEADER_ONLY -I"$here/shim/ocean" -I"$here/shim" -I"$J" -I"$J/third-party/fmt/include" \
  -I"$J/third-party" "$here/ocean_vu1_test.cpp" "$here/ocean_vu1_gk.cpp" "$out/ocean/OceanMid_PS2.cpp" \
  "$out/ocean/OceanNear_PS2.cpp" -o /tmp/gk_ocean_vu1_test && /tmp/gk_ocean_vu1_test
out="$here/build"
mkdir -p "$out/patched/game/mips2c" "$out/obj"
sed -f "$here/jalr-arm.sed" "$J/game/mips2c/mips2c_private.h" > "$out/patched/game/mips2c/mips2c_private.h"
# vu.h and mips2c_private.h with their lane loops inlined and unrolled (see
# inline-vu.sed); GK_VU_OUTLINE=1 leaves them as they are
if [ "${GK_VU_OUTLINE:-0}" = 1 ]; then
  rm -f "$out/patched/game/common/vu.h"
else
  mkdir -p "$out/patched/game/common"
  sed -f "$here/inline-vu.sed" "$J/game/common/vu.h" > "$out/patched/game/common/vu.h"
  sed -i -f "$here/inline-vu.sed" "$out/patched/game/mips2c/mips2c_private.h"
  [ "$(grep -c "always_inline)) inline" "$out/patched/game/common/vu.h")" -ge 25 ] ||
    { echo "inline-vu.sed did not apply to vu.h" >&2; exit 1; }
fi
grep -q "gk_m2c_call_goal8(addr" "$out/patched/game/mips2c/mips2c_private.h" ||
  { echo "jalr patch did not apply" >&2; exit 1; }
[ "$(grep -c "gk_m2c_misaligned(g" "$out/patched/game/mips2c/mips2c_private.h")" = 2 ] ||
  { echo "lqc2/sqc2 alignment patch did not apply" >&2; exit 1; }
# ARM_CXX / ARM_AR: devkitARM's arm-none-eabi-g++ / -ar for a real 3DS build
CXXA=${ARM_CXX:-arm-none-eabi-g++}
ARA=${ARM_AR:-arm-none-eabi-ar}
flags="-std=gnu++20 -march=armv6k+fp -mtune=mpcore -mfloat-abi=hard -mtp=soft -O2 -Wall -fno-exceptions -fno-rtti
  -DGK_MIPS2C -DFMT_HEADER_ONLY -DFMT_EXCEPTIONS=0 -D__forceinline=__attribute__((always_inline))
  -I$out/patched -I$here/shim -I$J -I$J/third-party/fmt/include -I$J/third-party"
for f in ${MIPS2C_FILES:-sparticle_launcher sparticle joint texture sky_tng shadow ocean ocean_vu0 ripple generic_effect generic_merc collide_mesh collide_cache}; do
  $CXXA $flags -c "$J/game/mips2c/jak1_functions/$f.cpp" -o "$out/obj/$f.o"
  echo "$f.cpp: compiles for ARMv6"
done
$CXXA $flags -c "$here/mips2c_gk.cpp" -o "$out/obj/mips2c_gk.o"
$CXXA $flags -c "$here/fast_gk.cpp" -o "$out/obj/fast_gk.o"
# the port's own code for two of them against the translations, as an ARM
# program (where there is a qemu-arm and a toolchain with semihosting)
Q=$(command -v qemu-arm || command -v qemu-arm-static || true)
if [ -n "$Q" ] && arm-none-eabi-g++ $flags -I"$here" -specs=rdimon.specs "$here/fast_test.cpp" "$out/obj/fast_gk.o" \
  "$out/obj/sparticle.o" "$out/obj/ocean.o" "$out/obj/sky_tng.o" -o "$out/fast_test.elf" 2> "$out/fast_test.log"; then
  "$Q" "$out/fast_test.elf"
else
  echo "fast_gk.cpp: not compared here (no qemu-arm, or no semihosting)"
fi
# the shadow VU1 program: OpenGOAL's translation, against the port's
# ShadowRenderer stand-in (shim/), and the port's side of it
$CXXA $flags -c "$J/game/graphics/opengl_renderer/Shadow_PS2.cpp" -o "$out/obj/shadow_ps2.o"
echo "Shadow_PS2.cpp: compiles for ARMv6"
$CXXA $flags -c "$here/shadow_vu1_gk.cpp" -o "$out/obj/shadow_vu1_gk.o"
# the ocean texture VU1 program and the port's driver for it
$CXXA $flags -I"$here/shim/ocean" -c "$out/ocean/OceanTexture_PC.cpp" -o "$out/obj/ocean_texture_pc.o"
echo "OceanTexture_PC.cpp: compiles for ARMv6"
$CXXA $flags -I"$here/shim/ocean" -c "$here/ocean_tex_gk.cpp" -o "$out/obj/ocean_tex_gk.o"
for f in OceanMid_PS2 OceanNear_PS2; do
  $CXXA $flags -I"$here/shim/ocean" -c "$out/ocean/$f.cpp" -o "$out/obj/$f.o"
  echo "$f.cpp: compiles for ARMv6"
done
$CXXA $flags -I"$here/shim/ocean" -c "$here/ocean_vu1_gk.cpp" -o "$out/obj/ocean_vu1_gk.o"
arm-none-eabi-as -march=armv6k -mfpu=vfpv2 "$here/mips2c_gk_arm.s" -o "$out/obj/mips2c_gk_arm.o"
rm -f "$out/libmips2c_gk.a"
$ARA rcs "$out/libmips2c_gk.a" "$out"/obj/*.o
echo "bridge: compiles and assembles for ARMv6; $out/libmips2c_gk.a"
# Link check: everything the library needs, apart from the port's own
# symbols (link_check.c stands in for those), must come from libc/libstdc++.
arm-none-eabi-gcc -march=armv6k+fp -mfloat-abi=hard -mtp=soft -O1 -c "$here/link_check.c" -o "$out/obj_link_check.o"
$CXXA -march=armv6k+fp -mfloat-abi=hard -mtp=soft -specs=nosys.specs "$out/obj_link_check.o" "$out/libmips2c_gk.a" \
  -lstdc++ -o "$out/link_check.elf" 2>"$out/link_check.log" || { cat "$out/link_check.log" >&2; exit 1; }
echo "bridge: links with libc and libstdc++ alone"
