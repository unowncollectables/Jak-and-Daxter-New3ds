#!/bin/bash
# Build 23: package the harness as a CIA (the port's first).
# Recipe follows Sam Build 0's build-cia.sh: devkitARM ELF +
# smdhtool icon + makerom, no HOME-menu banner (FBI installs the
# NCCH without -banner fine).
#
# Frozen identity (Build 23, never moves again):
#   UniqueId 0x4A4D0, ProductCode CTR-P-JAK1,
#   TitleId 0x0004000004A4D000. Build number rides in the CIA
#   version field's major slot (makerom drops minor/micro):
#   Build N -> -ver (N << 10) -> version N.0.0.
# Memory spec (jak-178.rsf, shared Sam/JK template): SystemMode
# 80MB + SystemModeExt 178MB, CpuSpeed 804MHz, L2 cache on,
# Core2 access -- the title declares its own grant instead of
# inheriting the Homebrew Launcher's (.3dsx) one.
set -e
cd "$(dirname "$0")"
BUILD_NUM=23
MAKEROM=${MAKEROM:-$HOME/workspace/fbi-release/host-tools/bin/makerom}
export DEVKITPRO=${DEVKITPRO:-/opt/devkitpro}

# The CIA's ELF must carry the same 48 MiB linear-heap request
# the .3dsx header patch applies (crt0 words at .text +0x10/14).
cp spike2-b23.elf spike2-b23-cia.elf
python3 - <<'EOF'
import struct
p = 'spike2-b23-cia.elf'
data = bytearray(open(p, 'rb').read())
heap, linear = struct.unpack_from('<II', data, 0x1000 + 0x10)
assert heap == 25165824, heap
assert linear in (33554432, 50331648), linear
struct.pack_into('<I', data, 0x1000 + 0x14, 50331648)
open(p, 'wb').write(data)
print('CIA ELF linear heap -> 50331648 (48 MiB)')
EOF

"$DEVKITPRO/tools/bin/smdhtool" --create "Jak and Daxter 3DS" \
  "Build $BUILD_NUM" "Ghost" \
  "$DEVKITPRO/libctru/default_icon.png" jak.icn
"$MAKEROM" -f cia -o "JakP0-Build$BUILD_NUM.cia" \
  -elf spike2-b23-cia.elf -rsf jak-178.rsf -icon jak.icn \
  -target t -ver $((BUILD_NUM << 10))
echo "built: JakP0-Build$BUILD_NUM.cia"
