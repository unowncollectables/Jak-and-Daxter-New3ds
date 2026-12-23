#!/bin/sh
set -eu
cd "$(dirname "$0")"
for f in source/gkslice.s source/goalc_training_iris_appendix.s \
         source/goalc_training_pond_appendix.s source/private-coast-authored.inc; do
  if [ ! -f "$f" ]; then
    printf 'Missing owner-local build input: %s\n' "$f" >&2
    exit 1
  fi
done
sha256sum -c --quiet build-inputs.sha256
exec make NO_SMDH=1 TARGET=jak-64966 JAK_FRAME_TRACE=1 JAK_GPU_HEROES=1 JAK_TRAINING_RANGE_CULL=1 JAK_TRAINING_RANGE_PLANES=1 JAK_TRAINING_RGB8=1 JAK_TERRAIN_SPARSE=1 JAK_TERRAIN_MIPS=1 JAK_TERRAIN_MIPS_RGBA8=1 JAK_VILLAGE_MIPS=1 JAK_TERRAIN_PACKED_VERTS=1 JAK_BG3=1 JAK_BG3_LEVELS=1 JAK_TIME_OF_DAY=1 JAK_LINEAR_EXTRA_MB=8 JAK_NATIVE_D24=0 JAK_QA_SMALL_HEAP=0 "$@"
