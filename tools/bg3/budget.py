#!/usr/bin/env python3
"""How many bytes of textures each level may take so that every two levels the
game holds at once fit in the 3DS's memory together.

  budget.py JAK_PROJECT SIZES            prints "file bytes" (or "file all")
  budget.py JAK_PROJECT SIZES --check BG3_DIR
                                         says for each pair whether it fits

SIZES has one line per level: file name, then what fr3_to_bg3 --sizes prints
(level name, bytes without textures, vertex colour bytes the game allocates,
bytes of the game's own textures). The pairs come from the game's own level
tables: the two levels of every continue point (level-info.gc) and every load
boundary (load-boundary-data.gc).

FREE_MB (default 60) is the linear memory free before the first level loads,
which the game logs. native-bg3.inc keeps 12 MB clear after the first
level's file and 6 MB after the second's; the colours of the first are
allocated before the second loads.
"""
import os, re, sys

MB = 1 << 20
free = float(os.environ.get('FREE_MB', '60')) * MB
root, sizes = sys.argv[1], sys.argv[2]
check = sys.argv[4] if len(sys.argv) > 4 and sys.argv[3] == '--check' else None
level = {}
for line in open(sizes):
    f, name, fixed, colours, tex = line.split()
    level[name] = (f, int(fixed), int(colours), int(tex))

gc = root + '/goal_src/jak1/engine/level/'
pairs = set()
for a, b in re.findall(r":lev0 '([\w-]+)\s+:disp0 '[\w-]+\s+:lev1 '([\w-]+)", open(gc + 'level-info.gc').read()):
    pairs.add(frozenset((a, b)))
for a, b in re.findall(r"\(load ([\w-]+) ([\w-]+)\)", open(gc + 'load-boundary-data.gc').read()):
    pairs.add(frozenset((a, b)))
if len(pairs) < 20: sys.exit('budget.py: the level tables were not read')
pairs = sorted(tuple(sorted(p)) for p in pairs if len(p) == 2 and p <= set(level))

def room(a, b):
    """bytes the two files may take together, whichever loads first"""
    return free - 6 * MB - max(level[a][2], level[b][2])

if check:
    size = {n: os.path.getsize(f'{check}/{level[n][0]}.bg3') for n in level}
    short = 0
    for n in sorted(level):
        if size[n] > free - 12 * MB:
            short += 1
            print(f'DOES NOT FIT alone: {n} {size[n] / MB:.1f} MB of {free / MB - 12:.1f}')
    for a, b in pairs:
        left = room(a, b) - size[a] - size[b]
        short += left < 0
        print(f'{"fits" if left >= 0 else "DOES NOT FIT"}: {a} {size[a] / MB:.1f} MB + {b} {size[b] / MB:.1f} MB, '
              f'{abs(left) / MB:.1f} MB {"to spare" if left >= 0 else "too much"}')
    print(f'{len(pairs)} pairs, {short} too large')
    sys.exit(0)

for n, (f, fixed, colours, tex) in sorted(level.items()):
    may = free - 12 * MB - fixed
    for a, b in pairs:
        if n in (a, b):
            other = level[b if n == a else a]
            left = room(a, b) - fixed - other[1]
            if left < tex + other[3]: may = min(may, left * tex / max(1, tex + other[3]))
    print(f, 'all' if may >= tex else max(0, int(may)))
