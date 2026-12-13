"""Verify the exact lower Geyser route from native normal-input records."""
import re
import sys
from pathlib import Path

lane = Path(sys.argv[1])
assert (lane / "exit.txt").read_text().split() == ["0", "0"]
inp = (lane / "normal-inputs.log").read_text().splitlines()
assert len(inp) > 50 and all(re.fullmatch(r"(?:[0-9a-f]+ \d+ \d+|p -?\d+ -?\d+ [0-9a-f]+ \d+ \d+)", c)
                            for c in inp)
rows = (lane / "result.log").read_text().splitlines()
assert any(r.startswith("Backtracking around original collision wall") for r in rows)
def orb(r):
    n = re.search(r"wallet=(\d+) lifetime=(\d+) index=\d+ mapped=\d+ local=(\d+)", r)
    return tuple(map(int, n.groups()))
assert orb(next(r for r in rows if r.startswith("Continuing from earned upper shelf Orbs:"))) == (16, 16, 16)
orbs = [r for r in rows if r.startswith("Collected original lower Orb:")]
assert len(orbs) == 6
orbframes = []
for r, aid, n in zip(orbs, (17546, 17545, 17544, 20717, 17541, 17540), range(17, 23)):
    frame, counter, player = map(int, re.findall(r" frame=(\d+)", r))
    assert frame == counter == player
    orbframes.append(frame)
    assert f"Orb: {aid} " in r and f" aid={aid} " in r
    assert int(re.search(r" perm=([0-9a-f]+)", r)[1], 16) & 4
    assert orb(r) == (n, n, n)
assert orbframes == sorted(set(orbframes))
eco = [r for r in rows if r.startswith("Distinct original lower Blue Eco charge:")]
assert len(eco) == 2
charges = []
for r, aid in zip(eco, (17619, 17620)):
    assert f"charge: {aid} " in r and f" aid={aid} " in r and " state=bc2a4 " in r
    frame, clock, start, duration, left = map(int, re.search(
        r"frame=(\d+) owned=1 active=1 kind=3 .* clock=(\d+) start=(\d+) timeout=(\d+) .* ticks=(\d+)", r).groups())
    assert duration == 1500 and left == start + duration - clock > 0
    charges.append((frame, start, duration))
assert orbframes[2] < charges[0][0] < charges[1][0] < orbframes[3]
assert charges[1][1] > sum(charges[0][1:])
assert orb(next(r for r in rows if r.startswith("Six lower original Orbs verified"))) == (22, 22, 22)
assert any(r.startswith("Disposable evidence replay point: earned-lower-six-original-orbs") for r in rows)
print("Normal lower trail verified: 6 distinct Orbs, 22 total, and both original Blue Eco charges.")
