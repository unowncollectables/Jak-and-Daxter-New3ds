#!/bin/sh
# Builds LEVELS.GKM, the game's level code for the port: every villager,
# enemy, moving platform and water volume the level files define, compiled
# from the pinned OpenGOAL source for the 3DS. Linux or WSL.
#
#   OUT=/path/to/sd/jak3ds sh tools/level-code/make-level-code.sh
#
# Nothing it writes may be committed: LEVELS.GKM is the game's code.
# Needs git, cmake, ninja, nasm, python3, a C++20 compiler and
# arm-none-eabi-as (ARM_AS, for example devkitARM's). About 4 GB in WORK.
# No disc image. Steps:
#  1. a separate clone of jak-project at tools/opengoal/UPSTREAM_COMMIT with
#     the port's ARMv6 patch, goalc-level.patch and ../wide-args; builds the
#     two compilers;
#  2. the engine as compile context (types, macros, constants), rebuilt by
#     checkpoints/native-toolchain-recovery/rebuild-b84-context.sh;
#  3. each level source file compiled as its own relocatable object;
#  4. pack.py puts them into LEVELS.GKM.
set -eu
here=$(cd "$(dirname "$0")" && pwd)
repo=$(cd "$here/../.." && pwd)
OUT=${OUT:?set OUT to the SD folder (sdmc:/jak3ds)}
WORK=${WORK:-$HOME/jak-level-code-work}
ARM_AS=${ARM_AS:-arm-none-eabi-as}
JOBS=${JOBS:-3}
command -v "$ARM_AS" >/dev/null || { echo "set ARM_AS to arm-none-eabi-as" >&2; exit 1; }
commit=$(cat "$repo/tools/opengoal/UPSTREAM_COMMIT")
jp="$WORK/jak-project"
mkdir -p "$WORK" "$OUT"
if [ ! -d "$jp/.git" ]; then
  git init -q "$jp"
  git -C "$jp" remote add origin https://github.com/open-goal/jak-project.git
fi
git -C "$jp" cat-file -e "$commit^{commit}" 2>/dev/null || git -C "$jp" fetch -q --depth 1 origin "$commit"
git -C "$jp" checkout -q --force --detach "$commit"
git -C "$jp" clean -fdq # files an earlier run's patches added
git -C "$jp" apply "$repo/tools/opengoal/armv6-goalc-target.patch"
git -C "$jp" apply "$here/goalc-level.patch"
git -C "$jp" apply "$here/../wide-args/goalc-wide-args.patch"
cp "$here/armv6_level_main.cpp" "$jp/goalc/"
cmake -S "$jp" -B "$WORK/build" -G Ninja -DCMAKE_BUILD_TYPE=Release -DSDL_UNIX_CONSOLE_BUILD=ON \
  -DSDL_X11=OFF -DSDL_WAYLAND=OFF > "$WORK/cmake.log" 2>&1 || { tail -20 "$WORK/cmake.log" >&2; exit 1; }
ninja -C "$WORK/build" -j"$JOBS" goalc-armv6-slice goalc-armv6-level > "$WORK/ninja.log" 2>&1 ||
  { grep -A5 'error' "$WORK/ninja.log" | head -40 >&2; exit 1; }
# the compilers look for a folder named jak-project above themselves
mkdir -p "$jp/armv6-bin"
cp "$WORK/build/goalc/goalc-armv6-slice" "$WORK/build/goalc/goalc-armv6-level" "$jp/armv6-bin/"
# each run gets new folders, so nothing left from an earlier one is packed
run=$(mktemp -d "$WORK/run.XXXXXX")
bash "$repo/checkpoints/native-toolchain-recovery/rebuild-b84-context.sh" "$jp" \
  "$jp/armv6-bin/goalc-armv6-slice" "$run/context" > "$run/context.log" 2>&1 ||
  { tail -20 "$run/context.log" >&2; exit 1; }
python3 "$here/level_objects.py" "$jp" > "$run/objects.txt"
mkdir "$run/obj"
(cd "$jp" && GOALC_WIDE_ARGS=1 armv6-bin/goalc-armv6-level --context "$run/context/compile/corpus-b84.gc" \
  --list "$run/objects.txt" --out "$run/obj") > "$run/level.log" 2>&1 ||
  { grep -A12 'FAILED\|Compilation Error' "$run/level.log" | head -60 >&2; exit 1; }
tail -1 "$run/level.log"
while read -r name _; do
  python3 "$repo/tools/opengoal/legalize_slice.py" "$run/obj/$name.s" "$run/obj/$name.legal.s" > "$run/legal.log" ||
    { echo "$name:" >&2; cat "$run/legal.log" >&2; exit 1; }
  "$ARM_AS" -o "$run/obj/$name.o" "$run/obj/$name.legal.s"
done < "$run/objects.txt"
python3 "$here/pack.py" --objects "$run/objects.txt" --dir "$run/obj" --out "$OUT/LEVELS.GKM"
echo "$run" > "$WORK/last-run" # for ../wide-args/make-slice.sh
echo "wrote $OUT/LEVELS.GKM (work files: $run)"
