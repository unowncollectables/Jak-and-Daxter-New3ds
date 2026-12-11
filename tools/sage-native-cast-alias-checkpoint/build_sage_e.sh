#!/bin/bash
set -eu
cd "$(dirname "$0")"
A=${1:-arm-none-eabi}
"$A-gcc" -Os -marm -march=armv6k -mfpu=vfp -mfloat-abi=softfp -ffreestanding -fno-pic -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fno-stack-protector -ffunction-sections -fdata-sections -c scene_e_sage.c -o sage.o
"$A-as" draw_wrapper.S -o draw.o
"$A-ld" -T sage_e_layout.ld draw.o sage.o -o sage-e-bridge.elf
for a in release initialize bridge metadata;do "$A-objcopy" -O binary -j ".$a" sage-e-bridge.elf "$a.bin";done
wc -c release.bin initialize.bin bridge.bin metadata.bin
