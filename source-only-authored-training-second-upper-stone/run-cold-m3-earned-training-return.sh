#!/bin/bash
set -euo pipefail
W="$PWD/jak-recovery-2026-12-13"; E="$W/qa-host-recovery"
P=${PLAYED_RETURN_PARENT:?exact same-build played return lane required}
python3 "$E/verify-earned-training-return-bank.py" "$W" "$P"
receipt="$P/earned-four-cell-native-cold-input.json"
mapfile -t fields < <(python3 -c 'import json,sys;p=json.load(open(sys.argv[1]));print(*(p[k] for k in ("bank","name","sha256","builds_sha")),sep="\n")' "$receipt")
[ "${#fields[@]}" = 4 ]
[ "${fields[1]}" = slot3.a ] || [ "${fields[1]}" = slot3.b ]
EXE=$(cat "$P/private-game-build")
sha256sum -c <<<"${fields[3]}  $EXE"
J=$(head -1 "$W/current-private-m3-builder-full-owned-stage.txt")/disposable-package/jak3ds
test -f "$J/TRA.DGO" && test -f "$J/village1-opening.j3dl"
exec 9>"$W/one-active-emulator.lock"; flock -w 2700 9
L=$(mktemp -d "$W/jak-m3-earned-training-return-cold-XXXXXX")
printf '%s\n' "$L" >"$W/current-cold-m3-earned-training-return-qa.txt"
H="$L/home/share/azahar-emu"; S="$H/sdmc/jak3ds"
mkdir -p "$S/saves3ds" "$L/shots" "$L/home/"{config,cache}
for f in "$J/"*; do [ ! -f "$f" ] || ln -s "$f" "$S/${f##*/}"; done
if [ "${fields[3]}" = 22aba49222a559de3c00a00ae6ccdb1cf19857c63c4a74491fb3c8fff0bd9d68 ]; then
 # Match the actual ordinary run's derived animation file as well as its
 # executable. The older private stage predates the finished swim clip.
 clip="$P/home/share/azahar-emu/sdmc/jak3ds/eichar-swim-lod0.j3da"
 sha256sum -c <<<"38a9823b95be4d61bc4d2f763b9a22529d4f2b7cdbf7f6bebf7ca8735a19565a  $clip"
 if [ ! -e "$S/eichar-swim-lod0.j3da" ]; then
  ln -s "$(readlink -f "$clip")" "$S/eichar-swim-lod0.j3da"
 else
  sha256sum -c <<<"38a9823b95be4d61bc4d2f763b9a22529d4f2b7cdbf7f6bebf7ca8735a19565a  $S/eichar-swim-lod0.j3da"
 fi
fi
cp "${fields[0]}" "$S/saves3ds/${fields[1]}"
sha256sum -c <<<"${fields[2]}  $S/saves3ds/${fields[1]}"
cp "$receipt" "$L/source-receipt.json"
mkfifo "$L/control"; touch "$L/no-input"
printf '%s\n' "$EXE" >"$L/private-game-build"

export HOME="$L/home" XDG_DATA_HOME="$L/home/share" XDG_CONFIG_HOME="$L/home/config" XDG_CACHE_HOME="$L/home/cache"
export MESA_SHADER_CACHE_DISABLE=true EGL_PLATFORM=surfaceless LIBGL_ALWAYS_SOFTWARE=1 LP_NUM_THREADS=4 QA_QUIET=1 PYTHONDONTWRITEBYTECODE=1
case "${fields[3]}" in
 22aba49222a559de3c00a00ae6ccdb1cf19857c63c4a74491fb3c8fff0bd9d68) OBS="$(cat "$W/current-original-swim-author-keyed-draw.txt")/observe-current";;
 90c781498cf7af4181b914a56a4246c54248bafb7a2c1fe7d885981467ca7f42) OBS="$(cat "$W/current-training-pond-native-state-parents.txt")/observe-current";;
 aa231bd77bb6e67ae6ce62725f391d957b33ad57c8cf41a5d44112230189c3c1) OBS="$(cat "$W/current-native-training-pond-visibility.txt")/observe-current";;
 4396c0c49e0ca3ff01afaf42aebd6655f6d4cadf2bc1837f65b19e989747e249) OBS="$(cat "$W/current-original-blue-state-link.txt")/observe-current";;
 ec1f3d41af0445a502b04a776e24e4217ed91cc96ba9d43c1b2c6f607152fc41) OBS="$(cat "$W/current-original-iris-native-appendix.txt")/observe-current";;
 16eeec6378a33c831ef150b4ee281a2376b63a59e186608589980413a42e402b) OBS=/tmp/play-read-stock-swim-late-bind-qa;;
 42415a5b0295fa5e89bd086706120eb3c0c3e5569a7a77b36e7a1914ebe6a353) OBS=/tmp/play-read-bounded-goal-stack-qa;;
 154c6f230028fdc0d2388babe7b584bfb00394b194b96b3c423477f9bc679ba2) OBS=/tmp/play-read-m4-side-physics-qa;;
 c96308b6cccb755821d1ffada26960db9b9df239f05650d460b25455b736815d) OBS=/tmp/play-read-m4-actor-lifecycle-qa;;
 e289dfc955d783406d662703e951ab46feedd3e4a99fffd9fe9bc071f5d21218) OBS=/tmp/play-read-geyser-m3-exact-native;;
 *) exit 23;;
esac
unset JAK_PRIVATE_QA_WARP
(ulimit -f 49152; exec timeout 1700 "$OBS" "$PWD/b2w2-playing/front/azahar_libretro.so" "$EXE" "$L" 6150 "$L/no-input" 0) >"$L/emulator.log" 2>&1 &
em=$!
trap 'kill "$em" 2>/dev/null || true' EXIT
set +e
timeout 1620 python3 "$E/verify-cold-m3-earned-training-return.py" "$L" >"$L/result.log" 2>&1
ret=$?; wait "$em"; emret=$?
printf '%s %s\n' "$ret" "$emret" >"$L/exit.txt"
tail -n 35 "$L/result.log"
exit "$((ret||emret))"
