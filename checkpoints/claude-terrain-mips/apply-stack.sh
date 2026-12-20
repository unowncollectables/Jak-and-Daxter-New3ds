#!/bin/sh
# Apply the stacked FPS build to a copy of the exact 64945 tree: Dot's endpoint
# trim, Dot's Journal bottom-only flush, then the terrain mipmaps.
# Usage: apply-stack.sh /path/to/64945-tree   (build with JAK_TERRAIN_MIPS=1)
set -eu
here=$(cd "$(dirname "$0")" && pwd)
dot="$here/../64945-fps-handoff/dot"
tree=$1
check() { printf '%s  %s\n' "$1" "$2" | sha256sum -c --quiet -; }
check 0ea849e476e0e878d9b250020aedcfe47803d0d194eadda34e4c1e935d5dd653 "$dot/geyser-endpoint-normal.patch"
check 92e24a0ddd5fdafd509bf4e24c9569fa222d52443e22768ed6149eff8c4f509e "$dot/journal-bottom-only.patch"
cd "$tree"
for p in "$dot/geyser-endpoint-normal.patch" "$dot/journal-bottom-only.patch" "$here/terrain-mips.patch"; do
  git apply --ignore-space-change --ignore-whitespace "$p"
  echo "applied $(basename "$p")"
done
