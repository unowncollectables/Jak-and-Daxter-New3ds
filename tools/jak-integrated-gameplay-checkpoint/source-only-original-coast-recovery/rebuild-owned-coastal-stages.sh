#!/bin/bash
# No original data belongs beside this source script.
set -euo pipefail
if [ "$#" != 6 ]; then
 printf 'Usage: %s CHECKPOINT_ARCHIVE CHECKPOINT_GIT OPEN_GOAL_JAK1_LEVELS OWNED_OCEAN_FRAMES_GC PRIOR_PRIVATE_J3DL NEW_PRIVATE_DIRECTORY\n' "$0" >&2
 exit 2
fi
arc=$1; repo=$2; levels=$3; waves=$4; prior=$5; dest=$6
test ! -e "$dest"
mkdir -p "$dest"
export PYTHONDONTWRITEBYTECODE=1 OMP_NUM_THREADS=1 OPENBLAS_NUM_THREADS=1
export PYTHONPATH="$repo/tools/village-sector-checkpoint:$repo/tools/sage-native-beach-layers-checkpoint:$repo/tools/jak-integrated-gameplay-checkpoint:$arc/village-sector"
p="$repo/tools/village-sector-checkpoint/pack_village_sector.py"
x="$levels/village1/village1-background.glb"
sea="$prior/beach-original-ocean-mid.j3dl"
sky="$prior/beach-original-sky-roof.j3dl"
check() { printf '%s  %s\n' "$1" "$2" | sha256sum -c; }
python3 "$p" "$levels/beach/beach-background.glb" "$dest/beach-base.j3dl" \
  --roots beach-tfrag-normal beach-tie-0 beach-shrub-0 --x -151 -92 --y -16 39 --z -224 -91 --texture-cap 64
python3 "$p" "$x" "$dest/village-corridor.j3dl" \
  --roots tfrag-normal tfrag-dirt tie-0 tie-1 tie-2 --x -143 -102 --y -12 34 --z -116 -27 --texture-cap 64
python3 "$arc/tools/sentinel-beach-entry-checkpoint/merge_beach_entry.py" \
  "$dest/village-corridor.j3dl" "$dest/beach-base.j3dl" "$dest/beach-corridor.j3dl"
python3 "$arc/sage-native-beach-layers/merge_scene_e_beach_layers.py" \
  "$dest/beach-corridor.j3dl" "$sky" "$sea" "$dest/beach-static.j3dl"
python3 "$arc/sage-ocean-waves/decode_original_ocean_waves.py" "$waves" --private-packed-out "$dest/ocean-key-private.bin"
python3 "$repo/tools/jak-integrated-gameplay-checkpoint/live_ocean_archive.py" \
  "$dest/beach-static.j3dl" "$dest/ocean-key-private.bin" "$dest/sentinel-beach-live.j3dl"
check 287e16994897c8d84d488844af742bcf046d339db9ca2790a3e3f90e22ff2563 "$dest/sentinel-beach-live.j3dl"
python3 "$p" "$x" "$dest/village-base.j3dl" \
  --x -161 -83 --z 153 232 --y 17 76 --roots tfrag-normal tfrag-dirt tie-0 tie-1 --texture-cap 128
python3 "$arc/village-sector/merge_village_daylight_roof.py" "$dest/village-base.j3dl" "$sky" "$dest/village-dawn.j3dl"
python3 "$arc/village-sector/merge_village_original_ocean.py" \
  "$dest/village-dawn.j3dl" "$sea" "$dest/village-sea.j3dl" --neutral-material
python3 "$arc/source-sandover-beach-terrain/pack-jak-integrated-approach.py" \
  "$dest/village-sea.j3dl" "$x" "$dest/sentinel-beach-live.j3dl" "$dest/village1-opening.j3dl"
check fa0c9d2451efd7de5765e187550b0c261580d2d416a188855e2f794951324339 "$dest/village1-opening.j3dl"
