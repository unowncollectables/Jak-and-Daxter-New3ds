#!/usr/bin/env bash
set -euo pipefail
here="$(cd -- "$(dirname -- "$0")" && pwd -P)"
src="$(cd -- "${1:?usage: run-test.sh path/to/patched/source-or-frozen/source}" && pwd -P)"
scratch="$(mktemp -d)"
trap 'rm -rf -- "$scratch"' EXIT
mkdir -p "$scratch/sdmc:/jak3ds"
"${CC:-cc}" -std=c11 -O1 -Wall -Wextra -Werror -fsanitize=address,undefined -fno-pie -no-pie \
  -I"$here/mock" -I"$src" "$here/test-spatial-ambient.c" \
  "$src/gk-native-gameplay-audio.c" "$src/gk-native-sound-packet.c" \
  "$src/gk-native-sbk-meta.c" -lm -o "$scratch/test-spatial-ambient"
cd -- "$scratch"
ulimit -c 0
# The process sandbox blocks LSan's thread inspector; use ASan/UBSan only.
ASAN_OPTIONS=detect_leaks=0 UBSAN_OPTIONS=halt_on_error=1 ./test-spatial-ambient
