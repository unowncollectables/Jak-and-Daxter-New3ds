#!/bin/bash
# One-shot toolchain setup for WSL Ubuntu (22.04/24.04). Everything heavy
# lands in $JAK_TOOLCHAIN (default ~/jak-toolchain), not on the Windows drive.
set -euo pipefail
source "$(dirname "$0")/common.sh"
mkdir -p "$TC"
echo "== apt packages"
sudo apt-get update
sudo apt-get install -y build-essential git cmake ninja-build nasm python3 wget curl unzip \
  xz-utils binutils gcc-arm-none-eabi libnewlib-arm-none-eabi
echo "== devkitPro (devkitARM + 3ds tools)"
if [ ! -x "$DEVKITPRO/devkitARM/bin/arm-none-eabi-gcc" ]; then
  wget -q -O /tmp/install-devkitpro-pacman https://apt.devkitpro.org/install-devkitpro-pacman
  chmod +x /tmp/install-devkitpro-pacman
  sudo /tmp/install-devkitpro-pacman
  sudo dkp-pacman -S --noconfirm 3ds-dev
fi
echo "== matched libctru 0347d0d + citro3d 9f21cf7 -> $TC/ctru-b36-prefix"
"$ROOT/scripts/build-ctru-prefix.sh"
echo "== makerom"
if [ ! -x "$TC/bin/makerom" ]; then
  mkdir -p "$TC/bin"
  wget -q -O /tmp/makerom.zip https://github.com/3DSGuy/Project_CTR/releases/download/makerom-v0.18.4/makerom-v0.18.4-ubuntu_x86_64.zip
  unzip -o -q /tmp/makerom.zip -d "$TC/bin" && chmod +x "$TC/bin/makerom"
fi
echo "== qemu-arm-static 7.2 (Debian bookworm package; qemu 8+/10 cannot map the gate's low ELF)"
if [ ! -x "$TC/bin/qemu-arm-static-7.2" ]; then
  mkdir -p "$TC/bin"
  POOL=https://deb.debian.org/debian/pool/main/q/qemu/
  DEB=$(curl -s "$POOL" | grep -o 'qemu-user-static_7\.2+dfsg-7+deb12u[0-9]*_amd64\.deb' | sort -uV | tail -1)
  wget -q -O /tmp/qemu.deb "$POOL$DEB"
  rm -rf /tmp/qemu-x && mkdir /tmp/qemu-x && dpkg-deb -x /tmp/qemu.deb /tmp/qemu-x
  cp /tmp/qemu-x/usr/bin/qemu-arm-static "$TC/bin/qemu-arm-static-7.2"
fi
echo "== goalc (ARMv6 slice target, -j3)"
"$ROOT/scripts/build-goalc.sh"
echo "setup done: $TC"
