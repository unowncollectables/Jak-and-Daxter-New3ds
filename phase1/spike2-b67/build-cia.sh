#!/bin/bash
# Build 41 (PROPER-3 gaps G1-G5, tree spike2-b41): package the harness as a CIA.
# Recipe follows Sam Build 0's build-cia.sh: devkitARM ELF +
# SMDH icon + makerom, no HOME-menu banner (FBI installs the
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
#
# Build 24 icon (carried): jak.icn in this tree is the icon pass's drop-in
# SMDH (~/workspace/programme-support/icons/smdh/jak.icn --
# original code-built art, dedicated 48px + 24px designs). It is
# passed straight to makerom; Build 23's smdhtool step, which
# baked the stock devkitPro default icon, is gone. The .3dsx
# fallback's SMDH comes from jak-icon.png via the Makefile's
# ICON (smdhtool downscales its 24px; the CIA is the real icon).
#
# Build 55: package THIS tree's elf. Build 54 stamped tmd 54.0.0 on
# spike2-b45.elf because cp -a left a hardcoded ancestor name.
set -e
cd "$(dirname "$0")"
BUILD_NUM=67  # tree spike2-b67
MAKEROM=${MAKEROM:-$HOME/workspace/fbi-release/host-tools/bin/makerom}
export DEVKITPRO=${DEVKITPRO:-/opt/devkitpro}

TREE_ELF=$(basename "$(pwd)").elf
CIA_ELF=$(basename "$(pwd)")-cia.elf

# The CIA's ELF must carry the same 48 MiB linear-heap request
# the .3dsx header patch applies (crt0 words at .text +0x10/14).
cp "$TREE_ELF" "$CIA_ELF"
python3 - "$CIA_ELF" <<'EOF'
import struct, sys
p = sys.argv[1]
data = bytearray(open(p, 'rb').read())
heap, linear = struct.unpack_from('<II', data, 0x1000 + 0x10)
assert heap == 25165824, heap
assert linear in (33554432, 50331648), linear
struct.pack_into('<I', data, 0x1000 + 0x14, 50331648)
open(p, 'wb').write(data)
print('CIA ELF', p, 'linear heap -> 50331648 (48 MiB)')
EOF

# Build 64: the CIA version is 16 bits = major(6).minor(6).micro(4), so
# major tops out at 63. Builds 64..126 ship as 63.(BUILD-63).0 -- still
# strictly increasing, so FBI sees each as an upgrade. Needs Nate's call
# on a long-term scheme (see build64-worklog).
if [ "$BUILD_NUM" -le 63 ]; then CIA_VER=$((BUILD_NUM << 10)); else CIA_VER=$(((63 << 10) | ((BUILD_NUM - 63) << 4))); fi
"$MAKEROM" -f cia -o "JakP0-Build$BUILD_NUM.cia" \
  -elf "$CIA_ELF" -rsf jak-178.rsf -icon jak.icn \
  -target t -ver $CIA_VER
echo "built: JakP0-Build$BUILD_NUM.cia"
