#!/bin/bash
set -eu
src=$(realpath "$(dirname "$0")/coast_cue.S")
out=$(realpath -m "${1:?usage: build_coast_cue.sh OUTPUT_DIR SHORE_TOTAL [tool_prefix]}")
total=${2:?required new total draw count}
a=${3:-arm-none-eabi}
mkdir -p "$out"
"$a-as" --defsym "SHORE_TOTAL=$total" "$src" -o "$out/coast-cue.o"
"$a-ld" -Ttext=0x4c4838 -e beach_collector_cue --defsym draw_scene=0x4c4584 "$out/coast-cue.o" -o "$out/coast-cue.elf"
"$a-objcopy" -O binary -j .text "$out/coast-cue.elf" "$out/collector_cue.bin"
[ "$(stat -c %s "$out/collector_cue.bin")" -le 92 ]
