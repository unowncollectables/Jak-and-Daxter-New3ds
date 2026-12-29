#!/bin/sh
# gpu-early.c's hand-over rules (JAK_GPU_EARLY) against stand-ins for libctru
# and citro3d, under qemu-arm: off changes nothing; on, every hand-over to the
# GPU after the early one is flushed first, and C3D_FrameEnd's is not flushed
# twice. Needs arm-linux-gnueabihf-gcc and qemu-arm-static.
#   CTRU=<libctru>/libctru C3D=<citro3d> SYSLOCK=<folder holding sys/lock.h> sh gpu_early_test.sh
set -eu
here=$(cd "$(dirname "$0")" && pwd)
src="$here/../../source-64966/source"
t=$(mktemp -d)
arm-linux-gnueabihf-gcc -O1 -Wall -DJAK_GPU_EARLY=1 -D__3DS__ -I"$SYSLOCK" -I"$CTRU/include" -I"$C3D/include" -I"$src" \
  "$here/gpu_early_test.c" "$src/gpu-early.c" -o "$t/t" -static
${QEMU:-qemu-arm-static} "$t/t"
