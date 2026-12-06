#!/bin/bash
# Regenerate the slice (PROPER corpus + real engine/math) and run the PROPER
# host gate under qemu-arm 7.2. Exit 0 only on "verdict=ALL-PASS".
set -euo pipefail
source "$(dirname "$0")/common.sh"
OUT="$TC/out"; mkdir -p "$OUT/regen"
python3 "$ROOT/tools/rung3/mkcorpus.py"
( cd "$JAK_PROJECT" && ./armv6-bin/goalc-armv6-slice --corpus "$TREE/gklite/corpus-b40.gc" \
    --out-slice "$OUT/regen/gkslice.s" --out-manifest "$OUT/regen/gkmanifest.h" \
    --seed-symbols "$ROOT/tools/opengoal/seed-symbols-b35.txt" > "$OUT/regen/goalc.log" 2>&1 ) \
  || { sed 's/\x1b\[[0-9;]*m//g' "$OUT/regen/goalc.log" | tail -20; exit 1; }
cp "$OUT/regen/gkslice.s" "$TREE/source/gkslice.s"; cp "$OUT/regen/gkmanifest.h" "$TREE/source/gkmanifest.h"
cd "$TREE"
/usr/bin/arm-none-eabi-gcc -march=armv6k -mtune=mpcore -mfpu=vfpv2 -mfloat-abi=hard -specs=rdimon.specs -O1 -g \
  -I source -o "$OUT/hostgate.elf" gensrc/hostgate.c source/gklite.c source/gmath.c source/gkslice.s \
  source/gk_asm.s source/gk_trampoline.s
set +e
timeout 120 "$TC/bin/qemu-arm-static-7.2" "$OUT/hostgate.elf" > "$OUT/hostgate.out" 2>&1
set -e
grep -n "FAIL\|MISSING\|^GATE\|summary" "$OUT/hostgate.out" | grep -v "GK spawn FAIL: no free process slot" | cut -c1-200 || true
echo "full output: $OUT/hostgate.out"
tail -1 "$OUT/hostgate.out" | grep -q "verdict=ALL-PASS"
