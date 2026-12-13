#!/usr/bin/env python3
"""Use same-frame root and motion receipts; compare to the original drawn floor."""
from argparse import ArgumentParser
from pathlib import Path
import re
import runpy
p=ArgumentParser(description=__doc__)
p.add_argument("mesh_reader",type=Path)
p.add_argument("mesh",type=Path)
p.add_argument("trace",type=Path,nargs='+')
a=p.parse_args()
m=runpy.run_path(str(a.mesh_reader)); batches=list(m['read_v3'](a.mesh))
all_samples=[]
for trace in a.trace:
    pos={}; grounded=set()
    for row in trace.read_text(errors='replace').splitlines():
        q=re.search(r'^QA BEACH frame=(\d+) .* name=2af8 xyz=([-.\d]+),([-.\d]+),([-.\d]+)',row)
        if q: pos[int(q[1])]=tuple(map(float,q.groups()[1:]))
        q=re.search(r'^QA TARGET MOTION frame=(\d+) flags=([a-f0-9]+) .* v=([-.\d]+),([-.\d]+),([-.\d]+) n=([-.\d]+),([-.\d]+),([-.\d]+)',row)
        if q and int(q[2],16)&1 and abs(float(q[4]))<=.04 and float(q[7])>=.7:
            grounded.add(int(q[1]))
    this=[]
    for frame in sorted(pos.keys()&grounded):
        x,y,z=pos[frame]
        nearby=[h[0] for h in m['heights'](batches,x,z).get('solid',[]) if h[1]>.65]
        assert nearby,('original drawn floor missing under stable player root',trace,frame,x,y,z)
        d=min(abs(y-floor) for floor in nearby)
        this.append(d)
        all_samples.append(d)
    print(f'{trace.parent.name}: {len(this)} stable grounded samples, worst anchor/floor difference {max(this)*1000:.2f} mm')
assert len(all_samples)>=25
assert max(all_samples)<.012
print(f'PASS {len(all_samples)} stable root positions from {len(a.trace)} runs, not air, attacks or untested terrain.')
