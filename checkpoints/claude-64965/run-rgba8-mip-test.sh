#!/bin/sh
# Host check of the RGBA8 terrain mip generator: extracts the exact functions
# from source-64965 and compares every level with an independent reference.
set -eu
here=$(cd "$(dirname "$0")" && pwd)
tmp=$(mktemp -d)
sed -n '/^static unsigned source_rgba8_texel/,/^}/p;/^static bool source_training_make_rgba8_mips/,/^}/p' \
  "$here/../../source-64965/source/native-source-world.inc" > "$tmp/mips_rgba8.inc"
cp "$here/test_rgba8_mips.c" "$tmp/"
cc -O2 -Wall -Wno-unused-function -o "$tmp/test" "$tmp/test_rgba8_mips.c"
"$tmp/test"
