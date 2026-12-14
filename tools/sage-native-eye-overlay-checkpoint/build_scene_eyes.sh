#!/bin/bash
set -eu
cd "$(dirname "$0")"
A=${1:-arm-none-eabi}
for unit in eye_overlay scene_e_sage; do
  "$A-gcc" -Os -marm -march=armv6k -mfpu=vfp -mfloat-abi=softfp -ffreestanding -fno-pic -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fno-stack-protector -fomit-frame-pointer -ffunction-sections -fdata-sections -c "$unit.c" -o "$unit.o"
done
"$A-as" draw_wrapper.S -o draw.o
"$A-ld" -T sage_e_layout.ld draw.o scene_e_sage.o eye_overlay.o -o scene-e-eyes.elf
for section in release initialize bridge eyes metadata; do
  "$A-objcopy" -O binary -j ".$section" scene-e-eyes.elf "$section.bin"
done
wc -c release.bin initialize.bin bridge.bin eyes.bin metadata.bin
