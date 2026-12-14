#!/usr/bin/env python3
"""Independent terrain-pose QA over ordinary, nearly-stationary native samples."""
from argparse import ArgumentParser
from pathlib import Path
import re
import runpy
_helpers=runpy.run_path(str(Path(__file__).with_name("inspect-rendered-training-floor.py")))
read_v3,heights=(_helpers[k] for k in ("read_v3","heights"))

def run(mesh, trace):
    batches=list(read_v3(mesh))
    records={}
    lands={}
    for row in trace.read_text().splitlines():
        m=re.search(r'^QA BEACH frame=(\d+) .* name=2af8 xyz=([-\d.]+),([-\d.]+),([-\d.]+)',row)
        if m:records[int(m[1])]=tuple(map(float,m.groups()[1:]))
        m=re.search(r'^QA TARGET MOTION frame=(\d+) .* v=([-\d.]+),([-\d.]+),([-\d.]+) n=([-\d.]+),([-\d.]+),([-\d.]+)',row)
        if m and abs(float(m[3]))<=.04 and float(m[6])>=.7:lands[int(m[1])]=True
    checked=[]
    for frame in sorted(records.keys() & lands.keys()):
        x,y,z=records[frame]
        surfaces=[item[0] for item in heights(batches,x,z).get("solid",[]) if item[1]>.65]
        if not surfaces:raise ValueError(("missing original floor projection",frame,x,y,z))
        d=min(abs(y-s) for s in surfaces)
        checked.append((d,frame,x,y,z))
    if len(checked)<25:raise ValueError(("insufficient actual standing observations",len(checked)))
    maximum=max(checked)
    print(f"{len(checked)} original standing positions, maximum mesh vs. collision: {maximum[0]*1000:.2f} mm")
    print("Worst sample:",maximum)
    assert maximum[0]<.012,maximum

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    p.add_argument("mesh",type=Path);p.add_argument("trace",type=Path)
    args=p.parse_args()
    run(args.mesh,args.trace)
