#!/usr/bin/env bash
set -euo pipefail
src="$(cd -- "$(dirname -- "$0")" && pwd)"
tmp="$(mktemp -d)"
trap 'rm -f -- "$tmp/check"; rmdir -- "$tmp"' EXIT
"${CC:-cc}" -std=c11 -Wall -Wextra -Werror -fsanitize=address,undefined \
  -fno-omit-frame-pointer -no-pie "$src/warp_clock.c" "$src/test_warp_clock.c" -o "$tmp/check"
"$tmp/check"
