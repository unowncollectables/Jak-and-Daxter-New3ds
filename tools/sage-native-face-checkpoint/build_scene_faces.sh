#!/bin/bash
set -eu
cd "$(dirname "$0")"
A=${1:-arm-none-eabi}
for unit in eye_overlay scene_e_sage face_skin; do
  "$A-gcc" -Os -marm -march=armv6k -mfpu=vfp -mfloat-abi=softfp -ffreestanding -fno-pic -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fno-stack-protector -fomit-frame-pointer -ffunction-sections -fdata-sections -c "$unit.c" -o "$unit.o"
done
"$A-as" draw_wrapper.S -o draw.o
"$A-as" compact_draw.S -o compact_draw.o
"$A-ld" -T sage_e_layout.ld draw.o scene_e_sage.o eye_overlay.o compact_draw.o face_skin.o -o scene-e-faces.elf
for section in release initialize bridge eyes metadata drawband; do
  "$A-objcopy" -O binary -j ".$section" scene-e-faces.elf "$section.bin"
done
"$A-nm" --defined-only scene-e-faces.elf > symbols.txt
wc -c release.bin initialize.bin bridge.bin eyes.bin metadata.bin drawband.bin
