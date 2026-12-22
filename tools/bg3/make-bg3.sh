#!/bin/sh
# Builds the BG3 files for every level from the owner's own disc image.
# Runs on Linux or WSL. Nothing it produces may be committed: the .fr3 and
# .bg3 files are game data.
#
#   ISO=/path/to/jak1.iso OUT=/path/to/sd/jak3ds/bg3 sh tools/bg3/make-bg3.sh
#
# Steps:
#  1. clone jak-project at the commit the port's goalc comes from
#     (tools/opengoal/UPSTREAM_COMMIT) and build its extractor;
#  2. run OpenGOAL's own extractor on the ISO (it checks the disc itself and
#     writes one .fr3 per level to jak-project/out/jak1/fr3/);
#  3. convert every .fr3 to .bg3 with fr3_to_bg3, printing per-tree counts.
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
cmake -S "$WORK/jak-project" -B "$WORK/jak-project/build" -DCMAKE_BUILD_TYPE=Release
cmake --build "$WORK/jak-project/build" --target extractor decompiler -j"$(nproc)"
"$WORK/jak-project/build/decompiler/extractor" "$ISO" --proj-path "$WORK/jak-project" -e -d
JAK_PROJECT="$WORK/jak-project" sh "$here/build.sh"
"$here/build/fr3_to_bg3" --self-test
n=0
for f in "$WORK/jak-project/out/jak1/fr3/"*.fr3; do
  name=$(basename "$f" .fr3)
  echo "== $name"
  "$here/build/fr3_to_bg3" "$f" "$OUT/$name.bg3" --report
  n=$((n + 1))
done
echo "wrote $n BG3 files to $OUT"
