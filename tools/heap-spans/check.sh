#!/bin/sh
# Runs newlib's malloc over source-64966/source/gk-heap-spans.h under
# qemu-arm. Needs arm-none-eabi-gcc with newlib and qemu-arm(-static).
set -e
here=$(cd "$(dirname "$0")" && pwd)
q=$(command -v qemu-arm-static || command -v qemu-arm) || { echo "heap-spans: no qemu-arm" >&2; exit 2; }
out=$(mktemp -d); trap 'rm -rf "$out"' EXIT
arm-none-eabi-gcc -std=gnu2x -O2 -Wall -march=armv6k+fp -mfloat-abi=hard -mtp=soft -specs=rdimon.specs \
	-I"$here/../../source-64966/source" "$here/spans_test.c" -o "$out/t.elf" -Wl,--wrap=_sbrk_r
"$q" "$out/t.elf"
