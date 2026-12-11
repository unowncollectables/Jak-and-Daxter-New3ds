#!/bin/bash
# Regenerate the slice (PROPER corpus + engine/math + KERNEL boot objects)
# and run the PROPER host gate under qemu-arm 7.2. Exit 0 only on
# "verdict=ALL-PASS".
set -euo pipefail
source "$(dirname "$0")/common.sh"
OUT="$TC/out"; mkdir -p "$OUT/regen"
# Keep the math corpus fresh, then layer KERNEL.CGO forms that the
# ARMv6 boot inventory already proved compile (Build 57).
python3 "$ROOT/tools/rung3/mkcorpus.py"
# mkcorpus still writes spike2-b41; sync into the active TREE if needed.
if [ -f "$ROOT/phase1/spike2-b41/gklite/corpus-b40.gc" ]; then
  cp "$ROOT/phase1/spike2-b41/gklite/corpus-b40.gc" "$TREE/gklite/corpus-b40.gc"
fi
CORPUS_TREE="$TREE" python3 "$ROOT/tools/rung3/mkcorpus_boot.py"
# Build 58+: layer early GAME.CGO forms (geometry/transform/timer/…)
if [ -f "$ROOT/tools/rung3/mkcorpus_game.py" ] && \
   { [ -f "$HOME/jak-toolchain/out/rung3-game/game_inventory.json" ] || \
     [ -f "$ROOT/tools/rung3/game_inventory.json" ]; }; then
  CORPUS_TREE="$TREE" python3 "$ROOT/tools/rung3/mkcorpus_game.py"
  if [ -f "$TREE/gklite/corpus-b59.gc" ]; then
    CORPUS="$TREE/gklite/corpus-b59.gc"
  else
    CORPUS="$TREE/gklite/corpus-b58.gc"
  fi
else
  CORPUS="$TREE/gklite/corpus-b57.gc"
fi
# Build 61: GAME.CGO ladder corpus (tools/rung3/game_ladder.py) layers
# every compilable form of the game.gd objects up to main.o on top of
# corpus-b59. It must have been generated from the current b59 base.
# Build 63: corpus-b61.gc (~3 MB) is tracked gzipped (clean-guard 3 MB cap);
# the .gz is the exact ladder output (replay can't reproduce retry order).
# Build 64: index-based ladder records replay byte-exact, so the corpus is
# rebuilt from the tracked record (gklite/ladder-*.json) in seconds.
LREC=$(ls "$TREE"/gklite/ladder-b*.json 2>/dev/null | tail -1)
if [ -n "$LREC" ] && [ "${GAME_LADDER:-1}" = 1 ]; then
  STOP=$(python3 -c "import json,sys;print(json.load(open(sys.argv[1]))['stop'])" "$LREC")
  env -u LADDER_RETRY -u LADDER_BOOTSTRAP CORPUS_TREE="$TREE" LADDER_OUT="$OUT/ladder-replay" \
    LADDER_REPLAY="$LREC" python3 "$ROOT/tools/rung3/game_ladder.py" "$STOP" | tail -1
elif [ -f "$TREE/gklite/corpus-b61.gc.gz" ] && [ "${GAME_LADDER:-1}" = 1 ]; then
  gzip -dc "$TREE/gklite/corpus-b61.gc.gz" > "$TREE/gklite/corpus-b61.gc"
fi
if [ -f "$TREE/gklite/corpus-b61.gc" ] && [ "${GAME_LADDER:-1}" = 1 ]; then
  python3 - "$CORPUS" "$TREE/gklite/corpus-b61.gc" <<'PY' || { echo "ERROR: corpus-b61 stale vs $CORPUS - rerun tools/rung3/game_ladder.py" >&2; exit 1; }
import sys; b=open(sys.argv[1]).read(); l=open(sys.argv[2]).read(); sys.exit(0 if l.startswith(b) else 1)
PY
  CORPUS="$TREE/gklite/corpus-b61.gc"
fi
if [ ! -f "$CORPUS" ]; then
  echo "ERROR: missing $CORPUS (mkcorpus_boot/game failed)" >&2
  exit 1
fi
# Build 65: 64-bit register-pair tests ride at the end of the gate corpus
B78_GC=""; [ -f "$TREE/gensrc/.b78-dgo" ] && B78_GC="$ROOT/tools/rung3/b78-dgo-tests.gc"  # Build 78
[ -f "$TREE/gensrc/.b79-gs" ] && B78_GC="$B78_GC $ROOT/tools/rung3/b79-gs-tests.gc"  # Build 79
[ -f "$TREE/gensrc/.b81-symstr" ] && B78_GC="$B78_GC $ROOT/tools/rung3/b81-symstr-tests.gc"  # Build 81
[ -f "$TREE/gensrc/.b83-stack" ] && B78_GC="$B78_GC $ROOT/tools/rung3/b83-stack-tests.gc"  # Build 83
# Build 84: layer the title level's own code (static-screen + title-obs,
# from the jak-project checkout) on top of the ladder corpus, and append
# the B84 receipt/probe helpers at the end of the gate corpus.
B84_GC=""
if [ -f "$TREE/gensrc/.b84-title" ]; then
  CORPUS_TREE="$TREE" python3 "$ROOT/tools/rung3/mkb84_title.py" "$CORPUS" \
      "$OUT/regen/b84-title-corpus.gc" "$TREE/gklite/b84-title-record.json"
  B84_GC="$OUT/regen/b84-title-corpus.gc"
  B78_GC="$B78_GC $ROOT/tools/rung3/b84-title-tests.gc"  # Build 84
fi
cat "$CORPUS" $B84_GC "$ROOT/tools/rung3/w64-tests.gc" "$ROOT/tools/rung3/a8-tests.gc" $B78_GC > "$OUT/regen/corpus-gate.gc"
CORPUS="$OUT/regen/corpus-gate.gc"
# Build 81: symbol->string reads sym + SYM_TO_STRING_OFFSET; gk-lite keeps the
# name table at GK_SYMSTR_DELTA (OpenGOAL's 0x20000 is inside the statics here)
if [ -f "$TREE/gensrc/.b81-symstr" ]; then
  sed -i 's/^(defconstant SYM_TO_STRING_OFFSET #x20000)$/(defconstant SYM_TO_STRING_OFFSET #x1ef000)/' "$CORPUS"
  grep -q '^(defconstant SYM_TO_STRING_OFFSET #x1ef000)$' "$CORPUS" || { echo "ERROR: SYM_TO_STRING_OFFSET not rewritten" >&2; exit 1; }
fi
echo "hostgate corpus=$CORPUS"
( cd "$JAK_PROJECT" && ./armv6-bin/goalc-armv6-slice --corpus "$CORPUS" \
    --out-slice "$OUT/regen/gkslice.s" --out-manifest "$OUT/regen/gkmanifest.h" \
    --seed-symbols "$ROOT/tools/opengoal/seed-symbols-b35.txt" > "$OUT/regen/goalc.log" 2>&1 ) \
  || { sed 's/\x1b\[[0-9;]*m//g' "$OUT/regen/goalc.log" | tail -40; exit 1; }
python3 "$ROOT/tools/opengoal/legalize_slice.py" "$OUT/regen/gkslice.s" "$OUT/regen/gkslice.legal.s"  # Build 61
cp "$OUT/regen/gkslice.legal.s" "$TREE/source/gkslice.s"; # Build 61: static-string previews in the manifest comment can contain "*/"
sed -i '/^ \*   image static/ s#\*/#*_/#g' "$OUT/regen/gkmanifest.h"
cp "$OUT/regen/gkmanifest.h" "$TREE/source/gkmanifest.h"
# Build 84 attempt 2: regenerate the level-info repair table from the
# fresh manifest (continue-point statics grouped per level).
if [ -f "$TREE/gensrc/.b84-title" ]; then
  python3 "$ROOT/tools/rung3/mkb84_infofix.py" \
      "$JAK_PROJECT/goal_src/jak1/engine/level/level-info.gc" \
      "$TREE/source/gkmanifest.h" "$TREE/source/b84_infofix.h"
fi
# Drop device-build objects that bake GK_*_COUNT from gkmanifest.h so
# the next scripts/build.sh cannot link a stale gklite.o (B59 failure).
rm -f "$TREE/build/gklite.o" "$TREE/build/gkslice.o" "$TREE/build/gmath.o"
cd "$TREE"
# Build 73: B69+ trees link the DGO linker and the Witness (host build:
# JAK_WITNESS=0 compiles the witness to no-op stubs).
EXTRA_SRC=""
[ -f source/gklite_dgo.c ] && EXTRA_SRC="$EXTRA_SRC source/gklite_dgo.c"
[ -f source/gs_ps2.c ] && EXTRA_SRC="$EXTRA_SRC source/gs_ps2.c source/gs_raster.c"  # Build 79: GS model
[ -f source/witness_jak.c ] && EXTRA_SRC="$EXTRA_SRC -DJAK_WITNESS=0 source/witness_jak.c"
/usr/bin/arm-none-eabi-gcc -march=armv6k -mtune=mpcore -mfpu=vfpv2 -mfloat-abi=hard -specs=rdimon.specs -O1 -g -ffp-contract=off \
  -I source -o "$OUT/hostgate.elf" gensrc/hostgate.c source/gklite.c source/gmath.c source/gkslice.s \
  source/gk_asm.s source/gk_trampoline.s $EXTRA_SRC
# Build 78: the synthetic DGO the gate links (written here, never tracked)
[ -f gensrc/.b78-dgo ] && python3 "$ROOT/tools/rung3/mk_synth_dgo.py" "$OUT/B78SYNTH.DGO" >/dev/null && cp "$OUT/B78SYNTH.DGO" B78SYNTH.DGO
[ -f gensrc/.b82-codelogin ] && python3 "$ROOT/tools/rung3/mk_synth_dgo.py" "$OUT/B82SYNTH.DGO" --b82 >/dev/null && cp "$OUT/B82SYNTH.DGO" B82SYNTH.DGO  # Build 82
# Build 84: stage the game's own data files the title path loads
# (the same TIT.DGO/ART.CGO Nate's SD carries; gate-local only, never
# tracked -- removed again below). Source: the B83 Azahar gate's SD
# image unless JAK_GATE_SD says otherwise.
if [ -f gensrc/.b84-title ]; then
  GATE_SD="${JAK_GATE_SD:-$HOME/workspace/jak-3ds-port/builds/b83-azahar-gate/user/sdmc/jak3ds}"
  mkdir -p jak3ds-gate
  cp "$GATE_SD/TIT.DGO" "$GATE_SD/ART.CGO" "$GATE_SD/COMMON.CGO" jak3ds-gate/
  # Build 84 attempt 5: the title spool streams (load-str RPC) and
  # the village1 vis the ndi/logo command lists request. Same SD
  # source, gate-local only, like the DGO/CGO files above.
  cp "$GATE_SD/VI1.DGO" jak3ds-gate/
  for strf in NDINTRO.STR LOINTRO.STR LOI2.STR LOLOOP.STR; do
    [ -f "$GATE_SD/$strf" ] && cp "$GATE_SD/$strf" jak3ds-gate/
  done
  # Build 84 attempt 8: the RAMDISK server's vis file (village1's
  # self vis, requested by vis-load as "vi1.VIS"). Same SD source,
  # gate-local only, like the STR files above.
  [ -f "$GATE_SD/VI1.VIS" ] && cp "$GATE_SD/VI1.VIS" jak3ds-gate/
  [ -f "$GATE_SD/TIT.VIS" ] && cp "$GATE_SD/TIT.VIS" jak3ds-gate/
fi
set +e
timeout 600 "$TC/bin/qemu-arm-static-7.2" "$OUT/hostgate.elf" > "$OUT/hostgate.out" 2>&1
set -e
grep -n "FAIL\|MISSING\|^GATE\|summary" "$OUT/hostgate.out" | grep -v "GK spawn FAIL: no free process slot" | cut -c1-200 || true
echo "full output: $OUT/hostgate.out"
rm -f B78SYNTH.DGO B82SYNTH.DGO
rm -rf jak3ds-gate  # Build 84: staged game data never stays in the tree
tail -1 "$OUT/hostgate.out" | grep -q "verdict=ALL-PASS"
