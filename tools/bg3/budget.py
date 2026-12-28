#!/usr/bin/env python3
"""How many bytes of textures each level may take so that every two levels the
game holds at once fit in the 3DS's memory together.

  budget.py JAK_PROJECT SIZES            prints "file bytes" (or "file all")
  budget.py JAK_PROJECT SIZES --check BG3_DIR
                                         says for each pair whether it fits

SIZES has one line per level: file name, then what fr3_to_bg3 --sizes prints
(level name, bytes without textures, vertex colour bytes the game allocates,
bytes of the game's own textures, and the least the converter can bring those
to). The pairs are the ones the game draws
together, from its own level tables: every load boundary
(load-boundary-data.gc), every continue point that displays both its levels
(level-info.gc), the title over Sandover (title-obs.gc), the opening. Beside Geyser
Rock and Misty Island, Sandover is held but not drawn ("special"), so those
three do not limit each other in play; the opening shows Sandover and Misty at
once for its Misty shots, so those two are a pair as well.

FREE_MB (default 58, in MiB) is the linear memory free for levels: what the
game logs as linear_free after GAME.bg3, 60,507,776 bytes = 57.7 MiB in run 6
with JAK_LINEAR_EXTRA_MB=8, so 59.7 with the 10 that the builds with
JAK_BG3_BOTH use, less about 1.5 for what else is allocated on the way.
A build with JAK_ARENA_HEAP=1 has 14,024,704 bytes (13.4 MiB) more: FREE_MB=71
for its files. Files made for 71 suit only such a build; files made for 58 work
in it too, with some pairs refused that 71 would have made fit.
native-bg3.inc keeps 12 MiB clear after the first level's file and 6 MiB after
the second's; the colours of the first are allocated before the second loads.
"""
import os, re, sys

MB = 1 << 20
free = float(os.environ.get('FREE_MB', '58')) * MB
root, sizes = sys.argv[1], sys.argv[2]
check = sys.argv[4] if len(sys.argv) > 4 and sys.argv[3] == '--check' else None
level = {}
for line in open(sizes):
    f, name, *n = line.split()
    level[name] = (f, *map(int, n))  # file, fixed, colours, tex, least

gc = root + '/goal_src/jak1/engine/level/'
pairs = set()
for a, b in re.findall(r":lev0 '([\w-]+)\s+:disp0 'display\s+:lev1 '([\w-]+)\s+:disp1 'display\b", open(gc + 'level-info.gc').read()):
    pairs.add(frozenset((a, b)))
for a, b in re.findall(r"\(load ([\w-]+) ([\w-]+)\)", open(gc + 'load-boundary-data.gc').read()):
    pairs.add(frozenset((a, b)))
pairs.add(frozenset(('title', 'village1')))
pairs.add(frozenset(('misty', 'village1')))  # the opening
if len(pairs) < 20: sys.exit('budget.py: the level tables were not read')
pairs = sorted(tuple(sorted(p)) for p in pairs if len(p) == 2 and p <= set(level))

# With JAK_BG3_BOTH native-bg3.inc keeps textures in VRAM too: 6 MiB less the
# screen's 0.75 and the 1.25 it leaves alone, less a little lost at the ends.
VRAM = float(os.environ.get('VRAM_MB', '3.75')) * MB
def alone(n):
    """bytes one level's file may take (Geyser Rock uses VRAM for itself)"""
    return free - 12 * MB + (0 if n == 'training' else VRAM)
def room(a, b):
    """bytes the two files may take together, whichever loads first"""
    return free + VRAM - 6 * MB - max(level[a][2], level[b][2])

for n in ('village1', 'beach', 'jungle', 'training', 'misty'):
    if n not in level: print(f'budget.py: no {n} among the levels', file=sys.stderr)

if check:
    size = {n: os.path.getsize(f'{check}/{level[n][0]}.bg3') for n in level}
    short = 0
    for n in sorted(level):
        if size[n] > alone(n):
            short += 1
            print(f'DOES NOT FIT alone: {n} {size[n] / MB:.1f} MiB of {alone(n) / MB:.1f}')
    for a, b in pairs:
        left = room(a, b) - size[a] - size[b]
        short += left < 0
        print(f'{"fits" if left >= 0 else "DOES NOT FIT"}: {a} {size[a] / MB:.1f} MiB + {b} {size[b] / MB:.1f} MiB, '
              f'{abs(left) / MB:.1f} MiB {"to spare" if left >= 0 else "too much"}')
    print(f'{len(pairs)} pairs, {short} too large')
    sys.exit(0)

# Two levels that do not fit even with every texture at its smallest are not
# held together (the game draws the one Jak or the camera is in), so they
# cost each other nothing.
spare = {p: room(*p) - sum(level[n][1] + level[n][4] for n in p) for p in pairs}
for p, left in spare.items():
    if left < 0:
        print(f'{p[0]} + {p[1]}: {-left / MB:.1f} MiB too large with everything compressed, not held together',
              file=sys.stderr)
for n, (f, fixed, colours, tex, least) in sorted(level.items()):
    may = alone(n) - fixed
    for p, left in spare.items():
        if n in p and left >= 0:
            # each gets its least, then the rest by how much more it could use
            more = sum(level[k][3] - level[k][4] for k in p)
            if left < more: may = min(may, least + left * (tex - least) / more)
    print(f, 'all' if may >= tex else max(0, int(may)))
