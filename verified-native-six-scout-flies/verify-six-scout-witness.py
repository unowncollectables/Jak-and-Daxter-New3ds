"""Verify actual native sixth-scout transition from a controller trace, not a render."""
from pathlib import Path
import math
import re
import sys

def certify(trace, buttons):
    assert 'QA RESTORE 1' in trace
    inputs = [line.split() for line in buttons.splitlines() if line.strip()]
    assert inputs and all(re.fullmatch(
        r'(?:[0-9a-f]+ \d+ \d+|p -?\d+ -?\d+ [0-9a-f]+ \d+ \d+)', ' '.join(row))
        for row in inputs)
    assert sum((row[0] if len(row)==3 else row[3]) == '2' for row in inputs) >= 2
    stages = [
        (2688,0x5f000000,5,'ba174'),
        (2850,0x5f000030,5,'762c4'),
        (3017,0x5f000064,6,'6a6b4'),
    ]
    for frame, perm, flies, state in stages:
        assert re.search(rf'^QA GEYSER ACTOR frame={frame} aid=17632 .* perm={perm:x} ', trace, re.M)
        assert re.search(rf'^QA ORIGINAL TRAINING LEDGER frame={frame} cells=1 orbs=13 flies={flies} ', trace, re.M)
        row = re.search(rf'^QA BEACH frame={frame} .* state={state} .* name=2af8 xyz=(-?[0-9.]+),(-?[0-9.]+),(-?[0-9.]+)$',trace,re.M)
        assert row
        x,y,z = map(float,row.groups())
        assert math.hypot(x+1158.17517,z-994.58057)<1.35 and 15.2<y<17.6
    assert 'QA CAPTURE frame 3017\n' in trace
    assert re.search(r'^QA SAVE frame 3018 ok 1 bytes [1-9][0-9]*$',trace,re.M)
    return stages[-1][0]

if __name__ == '__main__':
    assert len(sys.argv) == 3
    print('Original sixth Scout Fly witnessed at frame', certify(
        Path(sys.argv[1]).read_text(), Path(sys.argv[2]).read_text()))
