"""Compare real standing frames with their authored non-camera-occluding platform."""
import argparse
import math
from pathlib import Path
import re
from inspect_rendered_training_floor import heights, read_v3

def check(mesh, trace, x, z, target_chunk, target_draw, min_support=4, max_mm=15):
    b=list(read_v3(mesh))
    t=trace.read_text(errors="strict")
    pos=dict((int(k),(float(a),float(y),float(c))) for k,a,y,c in
        re.findall(r"^QA BEACH frame=(\d+).*? name=2af8 xyz=([-\d.]+),([-\d.]+),([-\d.]+)",t,re.M))
    rows=[]
    for frame,mask in re.findall(r"^QA TARGET MOTION frame=(\d+) flags=([\da-f]+)",t,re.M):
        k=int(frame)
        if not int(mask,16)&1 or k not in pos:
            continue
        px,py,pz=pos[k]
        if math.hypot(px-x,pz-z)>.20:
            continue
        samples=heights(b,px,pz)
        platforms=[h for h in samples.get('other',()) if h[1]>.68 and h[2:4]==(target_chunk,target_draw)]
        if not platforms:continue
        floor=min(platforms,key=lambda h:abs(h[0]-py))
        error=abs(floor[0]-py)*1000
        if error>max_mm:continue
        under=[h for h in samples.get('solid',()) if h[1]>.68 and h[0]<floor[0]-1.5]
        if not under:continue
        rows.append((k,py,floor[0],error,max(h[0] for h in under)))
    useful=sorted(set(rows))
    assert len(useful)>=min_support,('not enough distinct grounded matches',useful)
    return useful

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('mesh',type=Path);p.add_argument('trace',type=Path)
    p.add_argument('--x',type=float,required=True);p.add_argument('--z',type=float,required=True)
    p.add_argument('--chunk',type=int,required=True);p.add_argument('--draw',type=int,required=True)
    a=p.parse_args()
    for f,y,ground,error,under in check(a.mesh,a.trace,a.x,a.z,a.chunk,a.draw):
        print(f'{f}: standing {y:.5f} m, visible floor {ground:.5f} m, residual {error:.2f} mm, lower camera-marked floor {under:.5f} m')
