#!/bin/bash
set -eu
P=$(cd "$(dirname "$0")";pwd)
A=${1:-arm-none-eabi}
for f in companion_hud.c; do
 "$A-gcc" -Os -marm -march=armv6k -mfpu=vfp -mfloat-abi=softfp -ffreestanding -fno-pic -fno-pie -fno-unwind-tables -fno-asynchronous-unwind-tables -fno-stack-protector -ffunction-sections -fdata-sections -c "$P/$f" -o "$P/${f%.c}.o"
done
for f in hud_tick.S hud_entries.S; do "$A-as" "$P/$f" -o "$P/${f%.S}.o"; done
"$A-ld" -T "$P/layout.ld" "$P/companion_hud.o" "$P/hud_tick.o" "$P/hud_entries.o" -o "$P/companion_hud.elf"
for s in old_init old_status old_load old_select old_present; do
 "$A-objcopy" -O binary -j ".$s" "$P/companion_hud.elf" "$P/$s.bin"
done
"$A-nm" -n "$P/companion_hud.elf" > "$P/companion_hud.symbols"
wc -c "$P"/old_*.bin
