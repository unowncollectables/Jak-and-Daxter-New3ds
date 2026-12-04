#!/usr/bin/env bash
# azahar-b27.sh -- Azahar smoke runner for Jak Build 27.
# Stages an SD card with ONE level's geometry so autofirst=1 flies it
# directly. Usage: azahar-b27.sh lavatube|village1 [BENCH_EMU_SECONDS] [WALL]
set -uo pipefail
MODE="${1:?mode}"; BENCH="${2:-10}"; WALL="${3:-500}"
ROOT="$HOME/workspace/jak-3ds-port"
AZAHAR_SH="$HOME/workspace/toolchain/azahar/azahar.sh"
GLSHIM="$HOME/workspace/toolchain/azahar/glshim"
SRC="$ROOT/builds/sdcard-b27/jak3ds"
ROM="$ROOT/phase1/spike2-b27/spike2-b27.3dsx"
OUT="$ROOT/phase1/spike2-b27/azahar-run"
DISPLAY_NUM=99
USERDIR="$OUT/user-$MODE"
SDMC="$USERDIR/sdmc"
EVID="$OUT/evidence-$MODE-$(date +%Y%m%d-%H%M%S)"
rm -rf "$SDMC/jak3ds"; mkdir -p "$USERDIR/config" "$USERDIR/nand" "$USERDIR/log" "$SDMC/jak3ds" "$SDMC/3ds" "$EVID"
if [ ! -f "$USERDIR/config/qt-config.ini" ]; then
  cp "$HOME/user/config/qt-config.ini" "$USERDIR/config/qt-config.ini"
fi
sed -i "s|^sdmc_directory=.*|sdmc_directory=$SDMC/|; s|^nand_directory=.*|nand_directory=$USERDIR/nand/|" \
  "$USERDIR/config/qt-config.ini"
[ -f "$HOME/user/sdmc/3ds/dspfirm.cdc" ] && cp -n "$HOME/user/sdmc/3ds/dspfirm.cdc" "$SDMC/3ds/" 2>/dev/null
if [ "$MODE" = lavatube ]; then
  cp "$SRC/lavatube-full-shrub-geo0.bin" "$SRC/lavatube.j3dt" "$SRC/lavatube-merc.j3dm" "$SRC/probe.j3dt" "$SDMC/jak3ds/"
  cp "$SRC"/assistant-lavatube-*-lod0.j3da "$SRC"/energybase-lod0.j3da "$SRC"/energyhub-lod0.j3da "$SDMC/jak3ds/" 2>/dev/null
else
  # village1: everything except the other levels' geometry bundles
  for f in "$SRC"/*; do
    case "$(basename "$f")" in
      village2-full-shrub-geo0.bin|citadel-full-shrub-geo0.bin|lavatube-full-shrub-geo0.bin) ;;
      *) cp "$f" "$SDMC/jak3ds/" ;;
    esac
  done
fi
printf 'autofirst=1\nbench_seconds=%s\nrepeat=1\n' "$BENCH" > "$SDMC/jak3ds/config.txt"
if ! xdpyinfo -display :"$DISPLAY_NUM" >/dev/null 2>&1; then
  rm -f /tmp/.X11-unix/X"$DISPLAY_NUM" /tmp/.X"$DISPLAY_NUM"-lock
  Xvfb :"$DISPLAY_NUM" -screen 0 1280x1024x24 >"$EVID/xvfb.log" 2>&1 &
  sleep 2
fi
export DISPLAY=:"$DISPLAY_NUM"
export LD_LIBRARY_PATH="$GLSHIM${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
echo "== launching Azahar: $ROM mode=$MODE bench=${BENCH}s wall=${WALL}s"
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
[ -f "$EVID/jakp0-s2-log.txt" ] && tail -n 30 "$EVID/jakp0-s2-log.txt"
