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
echo "render-sky-tng: $calls calls and $words quadwords of DMA the same as the game's own source"
# the whole sky, from OpenGOAL's own drawing functions to the port's triangles
S="$here/../../source-64966/source"
sed -n '/^typedef struct { double inv/,/^static void sky_texenv/p' "$S/native-sky.inc" | sed '$d' > "$t/sky_unproject.h"
python3 -I - "$J/goal_src/jak1/engine/gfx/sky/sky-tng.gc" > "$t/sky_polygons.h" <<'PY'
import re, sys
src = open(sys.argv[1]).read()
print('static struct Fill { Fill() {')
for name in ('roof', 'base'):
    body = src[src.index('(define sky-%s-polygons' % name):]
    body = body[:body.index('\n(define ', 1)]
    v = re.split(r"'sky-vertex", body)[1:]
    assert len(v) == 12
    for i, one in enumerate(v):
        for part, at in ((':pos', 0), (':stq', 4), (':col', 8)):
            m = re.search(part + r"\s*\(new 'static 'vector([^)]*)\)", one)
            for axis, x in re.findall(r':([xyzw]) ([-\d.]+)', m.group(1) if m else ''):
                print(f"{name}[{i}][{at + 'xyzw'.index(axis)}] = {float(x)}f;")
print('} } fill;')
PY
F="-I$t -I$S -I$here/../mips2c-gk -DJAK_SKY=1 -DJAK_SPRITE=1 -DJAK_TIME_OF_DAY=1 -DJAK_WITNESS=0 -fno-pie"
H="-std=c++20 -O1 -msse4.1 -w -DFMT_HEADER_ONLY -I$J -I$J/third-party/fmt/include -I$J/third-party"
gcc -std=gnu2x -O1 -w $F -c "$S/gs_ps2.c" -o "$t/gs.o"
gcc -std=gnu2x -O1 -w $F -c "$S/gk-native-sky-tng.c" -o "$t/tng.o"
g++ $H -fno-pie -c "$J/game/mips2c/jak1_functions/sky_tng.cpp" -o "$t/m2c.o"
g++ $H $F -c "$here/frame_test.cpp" -o "$t/frame.o"
g++ -no-pie "$t"/*.o -lm -o "$t/frame"
"$t/frame"
rm -r "$t"
