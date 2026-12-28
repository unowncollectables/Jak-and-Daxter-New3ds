#!/bin/sh
# process_time_test.c, with gklite.c's own block.
set -e
here=$(cd "$(dirname "$0")" && pwd)
out=${OUT:-$here/build}; mkdir -p "$out"
sed -n '/^\/\* Where the game.s own time goes, by the type of the process/,/^#else$/p' "$here/../../source-64966/source/gklite.c" | sed '$d' > "$out/process_time_block.inc"
grep -q gk_process_times "$out/process_time_block.inc"
cc -g -O1 -std=gnu2x -Wall -Wno-unused-function -fsanitize=address,undefined -fno-sanitize-recover=all -I"$out" "$here/process_time_test.c" -o "$out/process_time_test"
"$out/process_time_test"
