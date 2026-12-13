"""Verify the native normal-pad records, not a screenshot or synthetic count."""
import re
import sys
from pathlib import Path

lane = Path(sys.argv[1])
assert (lane / "exit.txt").read_text().split() == ["0", "0"]
report = (lane / "result.log").read_text()
inputs = (lane / "normal-inputs.log").read_text().splitlines()
assert len(inputs) > 10
assert all(re.fullmatch(r"(?:[0-9a-f]+ \d+ \d+|p -?\d+ -?\d+ [0-9a-f]+ \d+ \d+)", c)
           for c in inputs)
baseline = next(r for r in report.splitlines() if r.startswith("Continuing from the observed first Blue Eco charge:"))
second = next(r for r in report.splitlines() if r.startswith("Second original Blue Eco picked up after the first:"))
def eco(r):
    n = re.search(r"owned=(\d+) active=(\d+) kind=(\d+) .*clock=(\d+) start=(\d+) timeout=(\d+) .*ticks=(\d+)",
                  r)
    return tuple(map(int, n.groups()))
a, b = eco(baseline), eco(second)
assert a[:3] == b[:3] == (1, 1, 3)
assert b[3] > a[3] and a[4] == b[4] and (a[5], b[5]) == (1500, 3000)
assert a[6] == a[4] + a[5] - a[3] and b[6] == b[4] + b[5] - b[3]
assert b[6] > 0 and " aid=17617 " in second
def orb(r):
    n = re.search(r"wallet=(\d+) lifetime=(\d+) index=\d+ mapped=\d+ local=(\d+)", r)
    return tuple(map(int, n.groups()))
records = [r for r in report.splitlines() if r.startswith("Original upper-shelf Orb counted: ")]
assert len(records) == 3
frames = []
for r, aid, n in zip(records, (17553, 17555, 17557), (14, 15, 16)):
    first, second = map(int, re.findall(r" frame=(\d+)", r))
    assert first == second
    frames.append(first)
    assert f"counted: {aid} " in r and f" aid={aid} " in r
    assert int(re.search(r" perm=([0-9a-f]+)", r)[1], 16) & 4
    assert orb(r) == (n, n, n)
assert frames == sorted(set(frames))
assert orb(next(r for r in report.splitlines() if r.startswith("After original upper-shelf pickups:"))) == (16, 16, 16)
print("Second original Blue Eco stacks, and three native Orbs raise all totals to 16.")
