#!/bin/sh
# The port's render-sky-tng against the game's own source of it.
#   JAK_PROJECT=/path/to/jak-project sh tools/sky/check.sh
set -eu
here=$(cd "$(dirname "$0")" && pwd)
J=${JAK_PROJECT:?set JAK_PROJECT to a jak-project checkout}
t=$(mktemp -d)
gcc -O1 -Wall -Wno-int-to-pointer-cast -Wno-pointer-to-int-cast -Wno-comment -no-pie -fno-pie "$here/sky_tng_test.c" -o "$t/test"
"$t/test" > "$t/port.txt"
python3 -I "$here/goal_ref.py" "$J" > "$t/game.txt"
calls=$(grep -c "^[a-z].*-" "$t/game.txt")
words=$(grep -c "^[0-9a-f]*:" "$t/game.txt")
[ "$calls" -gt 100 ] && [ "$words" -gt 100 ]
diff "$t/game.txt" "$t/port.txt"
rm -r "$t"
echo "render-sky-tng: $calls calls and $words quadwords of DMA the same as the game's own source"
