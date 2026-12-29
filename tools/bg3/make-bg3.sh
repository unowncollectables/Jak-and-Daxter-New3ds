#!/bin/sh
# Builds the BG3 files for every level from the owner's own disc image.
# Runs on Linux or WSL. Nothing it produces may be committed: the .fr3 and
# .bg3 files are game data.
#
#   ISO=/path/to/jak1.iso OUT=/path/to/sd/jak3ds/bg3 sh tools/bg3/make-bg3.sh
#
# Steps:
#  1. clone jak-project at the commit the port's goalc comes from
#     (tools/opengoal/UPSTREAM_COMMIT) and build its extractor (no window is
#     ever opened, so its SDL is built without X11 and Wayland, whose
#     development packages a plain WSL does not have);
#  2. run OpenGOAL's own extractor on the ISO (it checks the disc itself and
#     writes one .fr3 per level to jak-project/out/jak1/fr3/, and with
#     tie-lod.patch a .tlod beside each, which fr3_to_bg3 reads);
#  3. work out how large each level's textures may be so that neighbouring
#     levels fit in memory together (budget.py says what FREE_MB, default 58
#     MiB, stands for; 71 for a build with JAK_ARENA_HEAP=1, else leave it);
#  4. convert every .fr3 to .bg3 with fr3_to_bg3, printing per-tree counts and
#     every texture that had to be compressed, then check each pair again.
# Needs git, cmake, a C++20 compiler, and about 15 GB of free space.
set -eu
here=$(cd "$(dirname "$0")" && pwd)
ISO=${ISO:?set ISO to the disc image}
OUT=${OUT:?set OUT to the SD folder for .bg3 files (sdmc:/jak3ds/bg3)}
WORK=${WORK:-$HOME/jak-bg3-work}
commit=$(cat "$here/../opengoal/UPSTREAM_COMMIT")
mkdir -p "$WORK" "$OUT"
if [ ! -d "$WORK/jak-project/.git" ]; then
  git clone https://github.com/open-goal/jak-project.git "$WORK/jak-project"
fi
git -C "$WORK/jak-project" fetch origin "$commit"
git -C "$WORK/jak-project" checkout --detach "$commit"
git -C "$WORK/jak-project" submodule update --init --recursive
# the port's one change to the extractor: each tie instance's level-of-detail
# data written beside each .fr3 as .tlod (TIE-DISTANCE.md); put on afresh
git -C "$WORK/jak-project" checkout -- decompiler/level_extractor
git -C "$WORK/jak-project" apply "$here/tie-lod.patch"
cmake -S "$WORK/jak-project" -B "$WORK/jak-project/build" -DCMAKE_BUILD_TYPE=Release \
  -DSDL_UNIX_CONSOLE_BUILD=ON -DSDL_X11=OFF -DSDL_WAYLAND=OFF
cmake --build "$WORK/jak-project/build" --target extractor decompiler -j"$(nproc)"
"$WORK/jak-project/build/decompiler/extractor" "$ISO" --proj-path "$WORK/jak-project" -e -d
JAK_PROJECT="$WORK/jak-project" sh "$here/build.sh"
"$here/build/fr3_to_bg3" --self-test
fr3="$WORK/jak-project/out/jak1/fr3"
: > "$WORK/sizes.txt"
for f in "$fr3/"*.fr3; do
  sizes=$("$here/build/fr3_to_bg3" "$f" --sizes)
  echo "$(basename "$f" .fr3) $sizes" >> "$WORK/sizes.txt"
done
python3 "$here/budget.py" "$WORK/jak-project" "$WORK/sizes.txt" > "$WORK/budget.txt" 2> "$WORK/pairs.txt"
cat "$WORK/pairs.txt"
echo "== file, level, bytes without textures, vertex colours, the game's own textures, the least they can be"
cat "$WORK/sizes.txt"
echo "== texture bytes each level may take"
cat "$WORK/budget.txt"
n=0
while read -r name bytes; do
  echo "== $name"
  if [ "$bytes" = all ]; then set --; else set -- --texture-bytes "$bytes"; fi
  "$here/build/fr3_to_bg3" "$fr3/$name.fr3" "$OUT/$name.bg3" --report "$@"
  n=$((n + 1))
done < "$WORK/budget.txt"
echo "wrote $n BG3 files to $OUT"
python3 "$here/budget.py" "$WORK/jak-project" "$WORK/sizes.txt" --check "$OUT"
