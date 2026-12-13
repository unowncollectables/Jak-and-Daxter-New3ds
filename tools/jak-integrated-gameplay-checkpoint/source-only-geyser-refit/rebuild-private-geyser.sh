#!/usr/bin/env bash
# Use a local owned-game extraction. No installer or game payload is published.
set -euo pipefail
if [[ $# != 5 ]]; then
  echo "Usage: $0 CHECKPOINT_ARCHIVE_TREE CHECKPOINT_GIT OPEN_GOAL_JAK1_OUTPUT PRIOR_PRIVATE_ASSETS NEW_PRIVATE_OUTPUT" >&2
  exit 2
fi
archive=$1
repo=$2
original=$3
prior=$4
dest=$5
[[ ! -e "$dest" ]]
mkdir -p "$dest/authored-stage"
export PYTHONDONTWRITEBYTECODE=1 OMP_NUM_THREADS=1 OPENBLAS_NUM_THREADS=1
export PYTHONPATH="$repo/tools/jak-integrated-gameplay-checkpoint:$repo/tools/village-sector-checkpoint:$archive/source-authored-geyser-background:$archive/source-authored-misty-cinematics"
check() { printf '%s  %s\n' "$1" "$2" | sha256sum -c; }
check 392ae983d84e361b8b90f58b48a87396110929de730fce35beec05c1349dcf1a "$prior/training-cliffs-original.j3dl"
check 568d1cbf567df428e75d9e392a59153849a045267843cb47c6f4cc2c29f69123 "$prior/beach-original-sky-roof.j3dl"
tex="$original/textures/training-vis-alpha"
python3 "$archive/training-morning-sky/make_training_morning_sky.py" \
  "$repo/tools/village-sector-checkpoint" "$prior/training-cliffs-original.j3dl" \
  "$prior/beach-original-sky-roof.j3dl" "$tex" "$dest/morning.j3dl"
python3 "$archive/training-cloud-qa/pack_training_clouds.py" \
  "$dest/morning.j3dl" "$tex/vil1-clouds.png" "$dest/clouds.j3dl" "$dest/cloud-uv.bin"
python3 "$archive/source-authored-training-world/pack-training-original-visuals.py" \
  "$dest/clouds.j3dl" "$prior/training-full-tfrag.j3dl" "$prior/training-spawn-tie-only.j3dl" \
  "$prior/training-walls-0.j3dl" "$prior/training-walls-1.j3dl" "$prior/training-walls-2.j3dl" \
  "$prior/water-anim-training-lake.j3dl" "$original/entities/training-actors.json" "$dest/layers.j3dl"
glb="$original/levels/training/training-background.glb"
python3 "$archive/source-authored-geyser-background/pack-authored-geyser-background.py" \
  "$glb" "$dest/layers.j3dl" "$dest/full.j3dl"
python3 "$archive/native-training-shrub-row-origin/repair-original-training-shrub-origin.py" \
  "$glb" "$dest/full.j3dl" "$dest/training-full-tfrag.j3dl"
check 3cde1231a0bf87d92a341f5c5e9076ec31f4213380919aa034197616129f6043 "$dest/training-full-tfrag.j3dl"

cast="$archive/source-authored-misty-cinematics/port-original-opening-cast.py"
anim="$archive/source-authored-misty-cinematics/inspect_sage_animation.py"
python3 "$archive/source-authored-geyser-orb/pack-original-geyser-orb.py" \
  "$original/levels/common/money-lod0.glb" "$cast" "$dest/orb"
python3 "$archive/native-boot-anchor-and-rewards/pack-original-geyser-rewards.py" \
  "$original" "$original/levels/common" "$cast" "$dest/rewards"
python3 "$archive/native-geyser-victory-audio-and-original-props/pack-original-training-pontoon.py" \
  "$original/levels/training/pontoonfive-lod0.glb" "$original/raw_obj/pontoonfive-ag.go" \
  "$original/pontoonfive-ag.asm" "$cast" "$anim" "$dest/pontoon"
python3 "$archive/combined-opening-v141-iris-source-candidate/pack-original-training-door.py" \
  "$original/levels/training/jng-iris-door-lod0.glb" "$original/raw_obj/jng-iris-door-ag.go" \
  "$original/jng-iris-door-ag.asm" "$cast" "$anim" "$dest/iris"
cp "$dest"/{orb,rewards,pontoon,iris}/*.j3d? "$dest/authored-stage/"
