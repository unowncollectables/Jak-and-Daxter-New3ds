#!/bin/bash
# One-shot toolchain setup for WSL Ubuntu (22.04/24.04). Everything heavy
# lands in $JAK_TOOLCHAIN (default ~/jak-toolchain), not on the Windows drive.
set -euo pipefail
source "$(dirname "$0")/common.sh"
mkdir -p "$TC"

# Privilege helper: passwordless sudo, already-root, or fail with a clear WSL tip.
# On Windows hosts without passwordless sudo, apt can be pre-installed via:
#   wsl -u root -e bash -lc 'apt-get update && apt-get install -y ...'
run_priv() {
  if [ "$(id -u)" -eq 0 ]; then
    "$@"
  elif sudo -n true 2>/dev/null; then
    sudo "$@"
  else
    echo "ERROR: need root for: $*" >&2
    echo "From PowerShell (no sudo password needed):" >&2
    echo "  wsl -u root -e bash -lc '$*'" >&2
    return 1
  fi
}

need_apt=0
for bin in cmake ninja nasm arm-none-eabi-gcc; do
  command -v "$bin" >/dev/null 2>&1 || need_apt=1
done
# newlib headers ship with the gcc-arm-none-eabi package on Ubuntu; presence of the
# compiler is enough to treat the apt set as installed once the packages land.
if [ "$need_apt" -eq 1 ]; then
  echo "== apt packages"
  export DEBIAN_FRONTEND=noninteractive
  run_priv apt-get update
  run_priv apt-get install -y build-essential git cmake ninja-build nasm python3 wget curl unzip \
    xz-utils binutils gcc-arm-none-eabi libnewlib-arm-none-eabi libssl-dev
else
  echo "== apt packages (already present, skip)"
fi
# OpenGOAL's bundled curl needs OpenSSL headers even when the rest of apt is present.
if [ ! -f /usr/include/openssl/ssl.h ]; then
  echo "== apt: libssl-dev (required by goalc/curl)"
  export DEBIAN_FRONTEND=noninteractive
  run_priv apt-get install -y libssl-dev
fi

echo "== devkitPro (devkitARM + 3ds tools)"
if [ ! -x "$DEVKITPRO/devkitARM/bin/arm-none-eabi-gcc" ]; then
  wget -q -O /tmp/install-devkitpro-pacman https://apt.devkitpro.org/install-devkitpro-pacman
  chmod +x /tmp/install-devkitpro-pacman
  run_priv /tmp/install-devkitpro-pacman
  run_priv dkp-pacman -S --noconfirm 3ds-dev
else
  echo "devkitARM present: $DEVKITPRO/devkitARM"
fi
echo "== matched libctru 0347d0d + citro3d 9f21cf7 -> $TC/ctru-b36-prefix"
"$ROOT/scripts/build-ctru-prefix.sh"
echo "== makerom"
if [ ! -x "$TC/bin/makerom" ]; then
  mkdir -p "$TC/bin"
  wget -q -O /tmp/makerom.zip https://github.com/3DSGuy/Project_CTR/releases/download/makerom-v0.18.4/makerom-v0.18.4-ubuntu_x86_64.zip
  unzip -o -q /tmp/makerom.zip -d "$TC/bin" && chmod +x "$TC/bin/makerom"
else
  echo "makerom present: $TC/bin/makerom"
fi
echo "== qemu-arm-static 7.2 (Debian bookworm package; qemu 8+/10 cannot map the gate's low ELF)"
if [ ! -x "$TC/bin/qemu-arm-static-7.2" ]; then
  mkdir -p "$TC/bin"
  POOL=https://deb.debian.org/debian/pool/main/q/qemu/
  # Allow optional Debian binNMU suffix (+bN), e.g. ...deb12u18+b3_amd64.deb
  DEB=$(curl -fsS "$POOL" | grep -oE 'qemu-user-static_7\.2\+dfsg-7\+deb12u[0-9]+(\+b[0-9]+)?_amd64\.deb' | sort -uV | tail -1 || true)
  if [ -z "$DEB" ]; then
    echo "ERROR: could not find qemu-user-static 7.2 deb in $POOL" >&2
    exit 1
  fi
  echo "fetching $DEB"
  wget -q -O /tmp/qemu.deb "$POOL$DEB"
  rm -rf /tmp/qemu-x && mkdir /tmp/qemu-x && dpkg-deb -x /tmp/qemu.deb /tmp/qemu-x
  cp /tmp/qemu-x/usr/bin/qemu-arm-static "$TC/bin/qemu-arm-static-7.2"
else
  echo "qemu-arm 7.2 present: $TC/bin/qemu-arm-static-7.2"
fi
echo "== goalc (ARMv6 slice target, -j3)"
"$ROOT/scripts/build-goalc.sh"
echo "setup done: $TC"
