#!/bin/bash
# Device build + CIA. Usage: scripts/build.sh   (BUILD_NUM comes from the tree:
# source/main.c BUILD_NUM, Makefile APP_DESCRIPTION, build-cia.sh BUILD_NUM -- bump all three)
set -euo pipefail
source "$(dirname "$0")/common.sh"
export PATH="$DEVKITPRO/tools/bin:$DEVKITARM/bin:$PATH"
cd "$TREE"
# Build 60: gklite.c #includes gkmanifest.h (func/sym counts). Make does
# not track that header, so a fresh slice can leave a stale gklite.o —
# B59 hardware saw funcs=510 against a 632-func slice. Always rebuild
# the slice units after hostgate regenerates them.
rm -f build/gklite.o build/gkslice.o build/gmath.o
[ -f source/gkslice.s ] || { echo "source/gkslice.s missing (untracked since B62): run scripts/hostgate.sh first" >&2; exit 1; }
make CTRULIB="$TC/ctru-b36-prefix" -j3
[ "$(arm-none-eabi-nm "$(basename "$TREE").elf" | grep -c __wrap___system_allocateHeaps)" -ge 1 ] || { echo "heap-pin wrap missing"; exit 1; }
# Guard: gklite.o must be newer than gkmanifest.h
if [ build/gklite.o -ot source/gkmanifest.h ]; then
  echo "FAIL: build/gklite.o older than source/gkmanifest.h (stale slice link)" >&2
  exit 1
fi
MAKEROM="$TC/bin/makerom" bash ./build-cia.sh
python3 cia_parseback.py JakP0-Build*.cia
sha1sum JakP0-Build*.cia
