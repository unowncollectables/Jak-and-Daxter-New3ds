#!/bin/sh
# Host check of the packed Training terrain vertices: extracts the exact
# packing functions from source-64965 and checks the shader-side decode.
set -eu
here=$(cd "$(dirname "$0")" && pwd)
tmp=$(mktemp -d)
sed -n '/^enum { SOURCE_PACK_LINEAR_RESERVE/p;/^static bool source_training_uv_shift/,/^}/p;/^static void source_training_pack_vertices/,/^}/p' \
  "$here/../../source-64965/source/native-source-world.inc" > "$tmp/pack.inc"
cp "$here/test_packed_vertices.c" "$tmp/test_pack.c"
cc -O2 -Wall -Wno-unused-function -o "$tmp/test" "$tmp/test_pack.c" -lm
"$tmp/test"
