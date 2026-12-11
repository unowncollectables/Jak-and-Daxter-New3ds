#!/bin/bash
# libctru/citro3d at the commits Build 36 linked (tools/ctru/COMMITS.txt), into a
# private prefix; the system devkitPro libctru is left alone.
set -euo pipefail
source "$(dirname "$0")/common.sh"
P="$TC/ctru-b36-prefix"; SRC="$TC/ctru-src"
[ -f "$P/lib/libcitro3d.a" ] && { echo "prefix present: $P"; exit 0; }
CTRU=$(sed -n 1p "$ROOT/tools/ctru/COMMITS.txt"); C3D=$(sed -n 2p "$ROOT/tools/ctru/COMMITS.txt")
mkdir -p "$SRC" "$P/lib" "$P/include"
[ -d "$SRC/libctru" ] || git clone -q https://github.com/devkitPro/libctru.git "$SRC/libctru"
[ -d "$SRC/citro3d" ] || git clone -q https://github.com/devkitPro/citro3d.git "$SRC/citro3d"
git -C "$SRC/libctru" checkout -q "$CTRU"; git -C "$SRC/citro3d" checkout -q "$C3D"
export PATH="$DEVKITPRO/tools/bin:$DEVKITARM/bin:$PATH"
make -C "$SRC/libctru/libctru" -j3
cp -r "$SRC/libctru/libctru/include/." "$P/include/"; cp "$SRC/libctru/libctru/lib/"*.a "$P/lib/"
make -C "$SRC/citro3d" -j3 CTRULIB="$P"
cp -r "$SRC/citro3d/include/." "$P/include/"; cp "$SRC/citro3d/lib/"*.a "$P/lib/"
printf '%s\n%s\n' "$CTRU" "$C3D" > "$P/COMMITS.txt"
echo "prefix: $P"
