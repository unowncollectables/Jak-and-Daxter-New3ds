#!/bin/bash
set -eu
R=$PWD; J=$R/jak-recovery; V=$J/village-extraction; Q=$J/actor-observer-recovery/reward-qa
L=$(mktemp -d "${JAK_SCRATCH_PARENT:-/tmp}/native-sage-v3-wave-shape-XXXXXX")
echo "Lane: $L"; mkdir -p "$L/home/"{share,config,cache} "$L/shots"
H="$L/home/share/azahar-emu"; mkdir -p "$H/sdmc"
python3 "$J/stage_training.py" --visual "$R/library-read-3v7hs874/Jak-New3DS-Build250-Training-Preview.zip" "$H/sdmc" "$J/drive-inputs/jak3ds-FULL-b84.zip" "$J"/library-support/*.zip > "$L/stage.log"
(cd "$V/private-sage-original-inputs"; printf "%s  %s\n" b7c957c5bd7d94f01b562cfd3970f50c7d49bde77513516709755bdda37bcddd SAISE.STR 1206bc339637a0d14e13ab005d02fc61489e57071927aadc3e709051b005c8d4 SAISE.VAG | sha256sum -c -)
cp "$V/private-sage-original-inputs"/SAISE.{STR,VAG} "$H/sdmc/jak3ds/"
mv "$H/sdmc/jak3ds/village1-opening.j3dl" "$L/isolated-baseline-village1-opening.j3dl"
cp "$V/village1-live-sector-roof-and-ocean-neutral.j3dl" "$H/sdmc/jak3ds/village1-opening.j3dl"
cp "$V"/sage-cast-animation/private-clips/*-opening-e-*.j3da "$H/sdmc/jak3ds/"
cp "${BEACH_STAGE:?Set exact private stage path}" "$H/sdmc/jak3ds/beach-original-cut.j3dl"
mkdir -p "$H/sdmc/jak3ds/saves3ds"; cp "$Q/retained-qa-gen5"/slot1.? "$H/sdmc/jak3ds/saves3ds/"
sha256sum "$H/sdmc/jak3ds/village1-opening.j3dl" "$V/sage-cast-animation/beach-visual/wall-recovery/scene-e-beachwalls-private.cxi"
cp "$V/sage-cast-animation/eyes/private-assets/"*.j3ey "$H/sdmc/jak3ds/"
mkfifo "$L/control"; touch "$L/no-input"
exec 9>"$J/one-active-emulator.lock"; flock -n 9
export HOME="$L/home" XDG_DATA_HOME="$L/home/share" XDG_CONFIG_HOME="$L/home/config" XDG_CACHE_HOME="$L/home/cache"
export EGL_PLATFORM=surfaceless LIBGL_ALWAYS_SOFTWARE=1 LP_NUM_THREADS=4 QA_QUIET=1
"$J/frontend/play_egl_audio_windows" "$R/b2w2-playing/front/azahar_libretro.so" "$V/sage-cast-animation/beach-visual/wall-recovery/scene-e-beachwalls-private.cxi" "$L" 6150 "$L/no-input" 0 > "$L/emulator.log" 2>&1 &
em=$!; trap 'kill "$em" 2>/dev/null || true' EXIT
set +e
python3 "$Q/run_companion_hud_native.py" "$L" > "$L/result.log" 2>&1; rc=$?
wait "$em"; er=$?; echo "$rc $er" > "$L/exit.txt"; tail -31 "$L/result.log"
exit "$((rc || er))"
