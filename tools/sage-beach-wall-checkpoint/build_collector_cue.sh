#!/bin/bash
set -eu
cd "$(dirname "$0")"
A=${1:-arm-none-eabi}
"$A-as" collector_cue.S -o collector_cue.o
"$A-ld" -Ttext=0x4c4838 -e beach_collector_cue --defsym draw_scene=0x4c4584 collector_cue.o -o collector_cue.elf
"$A-objcopy" -O binary -j .text collector_cue.elf collector_cue.bin
