#!/bin/bash
set -eu
d=$(realpath "$(dirname "$0")")
o=$(realpath -m "${1:?usage: build_wave_selector.sh OUTPUT_DIR [tool_prefix]}")
a=${2:-arm-none-eabi}
mkdir -p "$o"
"$a-as" "$d/wave_selector.S" -o "$o/wave_selector.o"
"$a-ld" -Ttext=0x4c4838 -e beach_wave_cue --defsym draw_scene=0x4c4584 "$o/wave_selector.o" -o "$o/wave_selector.elf"
"$a-objcopy" -O binary -j .text "$o/wave_selector.elf" "$o/wave_selector.bin"
test "$(stat -c %s "$o/wave_selector.bin")" -eq 92
