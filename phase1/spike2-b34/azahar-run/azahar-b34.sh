#!/usr/bin/env bash
# azahar-b29.sh -- Azahar smoke runner for Jak Build 34 (walk merge).
# Adapted from the walk branch's azahar-walk.sh: stages village1
# (all card files except the other levels' geometry), config carries
# autofirst=1 + autowalk=1 so the harness enters WALK mode with no
# pad input: Jak stands at the spawn, banks/grid/irrst initialise,
# WALK POS lines tick at 1 Hz. bench_seconds does not end a walk;
# the WALL timeout ends the run and the mid-log copy is the evidence.
# Usage: azahar-b29.sh [WALL_SECONDS]
set -uo pipefail
WALL="${1:-420}"
ROOT="$HOME/workspace/jak-3ds-port"
AZAHAR_SH="$HOME/workspace/toolchain/azahar/azahar.sh"
GLSHIM="$HOME/workspace/toolchain/azahar/glshim"
SRC="$ROOT/builds/sdcard-b34/jak3ds"
ROM="$ROOT/phase1/spike2-b34/spike2-b34.3dsx"
OUT="$ROOT/phase1/spike2-b34/azahar-run"
DISPLAY_NUM=99
USERDIR="$OUT/user-village1"
SDMC="$USERDIR/sdmc"
EVID="$OUT/evidence-walk-$(date +%Y%m%d-%H%M%S)"
rm -rf "$SDMC/jak3ds"; mkdir -p "$USERDIR/config" "$USERDIR/nand" "$USERDIR/log" "$SDMC/jak3ds" "$SDMC/3ds" "$EVID"
if [ ! -f "$USERDIR/config/qt-config.ini" ]; then
  cp "$HOME/user/config/qt-config.ini" "$USERDIR/config/qt-config.ini"
fi
sed -i "s|^sdmc_directory=.*|sdmc_directory=$SDMC/|; s|^nand_directory=.*|nand_directory=$USERDIR/nand/|" \
  "$USERDIR/config/qt-config.ini"
[ -f "$HOME/user/sdmc/3ds/dspfirm.cdc" ] && cp -n "$HOME/user/sdmc/3ds/dspfirm.cdc" "$SDMC/3ds/" 2>/dev/null
for f in "$SRC"/*; do
  case "$(basename "$f")" in
    village2-full-shrub-geo0.bin|citadel-full-shrub-geo0.bin|lavatube-full-shrub-geo0.bin) ;;
    *) cp "$f" "$SDMC/jak3ds/" ;;
  esac
done
printf 'autofirst=1\nautowalk=1\nbench_seconds=0\nrepeat=1\n' > "$SDMC/jak3ds/config.txt"
if ! xdpyinfo -display :"$DISPLAY_NUM" >/dev/null 2>&1; then
  rm -f /tmp/.X11-unix/X"$DISPLAY_NUM" /tmp/.X"$DISPLAY_NUM"-lock
  Xvfb :"$DISPLAY_NUM" -screen 0 1280x1024x24 >"$EVID/xvfb.log" 2>&1 &
  sleep 2
fi
export DISPLAY=:"$DISPLAY_NUM"
export LD_LIBRARY_PATH="$GLSHIM${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
echo "== launching Azahar (walk, Build 34): $ROM wall=${WALL}s"
(cd "$OUT" && timeout -s KILL "$WALL" "$AZAHAR_SH" "$ROM" >"$EVID/azahar-stdout.log" 2>&1) &
AZPID=$!
sleep $(( WALL / 2 ))
cp -f "$SDMC/jak3ds/jakp0-s2-log.txt" "$EVID/mid-log.txt" 2>/dev/null || true
wait "$AZPID" 2>/dev/null
sleep 1
cp -f "$SDMC/jak3ds/jakp0-s2-log.txt" "$EVID/" 2>/dev/null || true
cp -f "$SDMC/jak3ds/jakp0-s2-log-crash.txt" "$EVID/" 2>/dev/null || true
cp -f "$USERDIR/log/azahar_log.txt" "$EVID/" 2>/dev/null || true
echo "== evidence: $EVID"
[ -f "$EVID/jakp0-s2-log.txt" ] && grep -E "WALK|runmode|LOGWRITER" "$EVID/jakp0-s2-log.txt" | head -40
