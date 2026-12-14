#!/usr/bin/env python3
"""Verify the original full charge on the isolated fixture, not a route."""
from pathlib import Path
import math
import sys
import re
p=Path(sys.argv[1])
if not __debug__:raise SystemExit("Run this verification without Python optimization.")
s=(p/'result.log').read_text()
q=(p/'emulator.log').read_text()
assert 'Cold evidence and exact autosave bank digest validated without emulator-state restore' in s
assert 'Begin explicitly warp-assisted vent isolation' in s
r=re.search(r"QA VENT ISOLATION PLACEMENT frame=(\d+) ok=1",q)
assert r
placed=int(r[1])
prior=next(line for line in s.splitlines() if line.startswith('Cold candidate near vent, before walking in:'))
assert ' active=0 ' in prior and ' ticks=0' in prior
charge=re.compile(r'clock=(\d+) start=(\d+) timeout=(\d+) full=(\d+) ticks=(\d+)')
for line in s.splitlines():
    if not line.startswith('Ordinary pad within the isolated setup:') or ' linked=1 ' not in line:continue
    f=re.findall(r' frame=(\d+)',line)
    assert len(set(f))==1 and int(f[0])>placed, line
    assert ' kind=3 amount=5.000000 ' in line and ' active=1 kind=3 ' in line
    assert ' fact=0 ' not in line and ' root=0 ' not in line
    clock,start,duration,full,ticks=map(int,charge.search(line).groups())
    assert duration>full==6000 and full*.99<=ticks<=full
    assert ticks==duration-(clock-start)
    xyz=tuple(map(float,re.search(r' xyz=([-\d.]+),([-\d.]+),([-\d.]+)',line).groups()))
    assert math.dist(xyz,(-1307.97546,29.54925,854.21075))<.05
    print('Checked native vent contact and full effective Blue charge in isolated Azahar QA; not an ordinary route.')
    break
else:raise AssertionError('No verified native vent charge in the observed isolated setup.')
