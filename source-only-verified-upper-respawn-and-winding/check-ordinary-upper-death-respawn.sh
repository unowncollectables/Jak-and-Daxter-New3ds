#!/bin/bash
set -euo pipefail
W="$PWD/jak-recovery-2026-12-13"; D="$W/qa-inspect"
B="$W/qa-warm-native-training-climb-and-portal-3nuhZx"
EXE=$(cat "$B/private-game-build")
test "$(cat "$B/exit.txt")" = "1 0"
grep -q '^QA ORIGINAL HEALTH frame=9373 current=0.000 max=3.000$' "$B/emulator.log"
grep -q '^QA BEACH frame=9373 .*state=bbeb4 .*xyz=-1316.08447,42.94587,958.08893$' "$B/emulator.log"
sha256sum -c <<<'22aba49222a559de3c00a00ae6ccdb1cf19857c63c4a74491fb3c8fff0bd9d68  '"$EXE"
sha256sum -c <<<'09a5be08385d27903f293ddbf8797179d782741e532d24ebf66e40c36cd31f2b  '"$B/play.state"
exec 9>"$W/one-active-emulator.lock"; flock -w 3500 9
L=$(mktemp -d "$W/qa-exact-upper-respawn-XXXXXX")
printf '%s\n' "$L" >"$W/current-upper-native-death-respawn-qa.txt"
S="$L/home/share/azahar-emu/sdmc/jak3ds"; mkdir -p "$S/saves3ds" "$L/shots"
A="$B/home/share/azahar-emu/sdmc/jak3ds"
for f in "$A/"*; do
 case "${f##*/}" in jak-84-witness.log|jakp0-s2-log.txt) continue;; esac
 if [ -f "$f" ]; then ln -s "$(readlink -f "$f")" "$S/${f##*/}"; fi
done
for f in "$A/saves3ds/"slot*; do if [ -f "$f" ]; then cp -L "$f" "$S/saves3ds/${f##*/}"; fi; done
for k in DE0181 DE0182 DE0184 DE0186 DE0187 DE0191 DE0193 DE0195 DE0197 DE0199 DE0202; do test -s "$S/$k.STR"; done
ln -s "$(realpath "$B/play.state")" "$L/load.state"; mkfifo "$L/control"; touch "$L/no-input"
export HOME="$L/home" XDG_DATA_HOME="$L/home/share" XDG_CONFIG_HOME="$L/home/config" XDG_CACHE_HOME="$L/home/cache"
export MESA_SHADER_CACHE_DISABLE=true EGL_PLATFORM=surfaceless LIBGL_ALWAYS_SOFTWARE=1 LP_NUM_THREADS=4 QA_QUIET=1 PYTHONDONTWRITEBYTECODE=1
unset JAK_PRIVATE_QA_WARP
(ulimit -f 5000; timeout 375 "$D/observe-exact-upper-native-death" "$PWD/b2w2-playing/front/azahar_libretro.so" "$EXE" "$L" 1 "$L/no-input" 0) >"$L/emulator.log" 2>&1 &
em=$!; trap 'kill "$em" 2>/dev/null || true' EXIT
set +e
timeout 370 python3 "$D/verify-exact-upper-respawn.py" "$L" >"$L/result.log" 2>&1; p=$?
wait "$em"; e=$?
printf '%s %s\n' "$p" "$e" >"$L/exit.txt"
cat "$L/result.log"
exit "$((p||e))"
