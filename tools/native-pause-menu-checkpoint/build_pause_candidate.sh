#!/bin/bash
# Build from an exact, locally supplied private reference; never packages retail assets.
set -euo pipefail
test "$#" -eq 3 || { echo "usage: $0 ARM_TOOL_PREFIX REFERENCE_CXI NEW_OUTPUT_DIRECTORY" >&2; exit 2; }
PRE=$(realpath "$1" 2>/dev/null || true)
BASE=$(realpath "$2"); SRC=$(cd "$(dirname "$0")" && pwd)
mkdir -m 700 "$3"
cd "$3"
python3 "$SRC/make_pause_art.py" panel.raw
"$PRE-gcc" -march=armv6k -marm -mfloat-abi=hard -mfpu=vfp -Oz \
  -ffreestanding -fno-builtin -fno-stack-protector -fno-unwind-tables \
  -fno-asynchronous-unwind-tables -fno-jump-tables -c "$SRC/pause_overlay.c" -o overlay.o
"$PRE-ld" -T "$SRC/menu.ld" overlay.o -o overlay.elf
"$PRE-objcopy" -j .text -O binary overlay.elf overlay.bin
"$PRE-nm" -n overlay.elf > overlay.symbols
python3 "$SRC/patch_pause.py" "$BASE" overlay.bin panel.raw candidate.cxi \
  --entry "$(awk '/present_pause$/{print $1}' overlay.symbols)"
