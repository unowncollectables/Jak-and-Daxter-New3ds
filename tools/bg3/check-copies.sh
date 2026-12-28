#!/bin/sh
# The game tree carries copies of the BG3 runtime core; they must match the
# tested ones here byte for byte.
set -eu
here=$(cd "$(dirname "$0")" && pwd)
tree=${1:-$here/../../source-64966/source}
for f in bg3_format.h bg3_runtime.h bg3_runtime.c; do
  cmp "$here/$f" "$tree/$f" || { echo "$tree/$f differs from tools/bg3/$f" >&2; exit 1; }
done
echo "runtime copies match"
