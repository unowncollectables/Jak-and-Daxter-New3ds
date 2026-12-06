#!/bin/bash
# Device build + CIA. Usage: scripts/build.sh   (BUILD_NUM comes from the tree:
# source/main.c BUILD_NUM, Makefile APP_DESCRIPTION, build-cia.sh BUILD_NUM -- bump all three)
set -euo pipefail
source "$(dirname "$0")/common.sh"
export PATH="$DEVKITPRO/tools/bin:$DEVKITARM/bin:$PATH"
cd "$TREE"
make CTRULIB="$TC/ctru-b36-prefix" -j3
[ "$(arm-none-eabi-nm "$(basename "$TREE").elf" | grep -c __wrap___system_allocateHeaps)" -ge 1 ] || { echo "heap-pin wrap missing"; exit 1; }
MAKEROM="$TC/bin/makerom" bash ./build-cia.sh
python3 cia_parseback.py JakP0-Build*.cia
sha1sum JakP0-Build*.cia
