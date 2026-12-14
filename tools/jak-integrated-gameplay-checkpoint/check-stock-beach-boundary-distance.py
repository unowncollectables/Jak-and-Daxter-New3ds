"""Distinguish a supported stock walk, crossing authored geometry, and active Beach."""
import argparse
import json
from math import hypot
from pathlib import Path
import re

def cross(a,b):
    return a[0]*b[1]-a[1]*b[0]

def sub(a,b):
    return a[0]-b[0],a[1]-b[1]

def segment_cross(a,b,c,d):
    move,edge=sub(b,a),sub(d,c)
    den=cross(move,edge)
    if abs(den)<=1e-10:return None
    q=sub(c,a)
    along=cross(q,edge)/den
    across=cross(q,move)/den
    return along if 0<=along<=1 and 0<=across<=1 else None

def distance(p,a,b):
    u=sub(b,a)
    s=sub(p,a)
    norm=u[0]*u[0]+u[1]*u[1]
    k=max(0,min(1,(u[0]*s[0]+u[1]*s[1])/norm)) if norm else 0
    return hypot(s[0]-k*u[0],s[1]-k*u[1])

def authored(d):
    wanted={"cmd":3,"args":[{"symbol":"beach"},{"symbol":"display"}]}
    b=[row for row in d["records"] if row["flags"]==2 and len(row["points"])==4
       and row["forward"]==row["backward"]==wanted]
    if len(b)!=1:raise ValueError("Wrong original Beach boundary input")
    a=b[0]
    q=[(x/4096,z/4096) for x,z in a['points']]
    return list(zip(q,q[1:])),a['bottom']/4096,a['top']/4096

def inspect(q,driver,front,guest):
    assert 'Stock Sandover save, no warp:' in driver
    rows=[(int(f),int(l,16),float(x),float(y),float(z))
          for f,l,x,y,z in re.findall(
          r'^QA BEACH frame=(\d+) .*? name=([a-f0-9]+) xyz=([-0-9.]+),([-0-9.]+),([-0-9.]+) draw=\d+',front,re.M)
          if l in ('2d98','2dc0')]
    assert rows and rows[0][1]==0x2d98
    edges,low,high=authored(q)
    hit=[]
    for a,b in zip(rows,rows[1:]):
        for c,d in edges:
            u=segment_cross((a[2],a[4]),(b[2],b[4]),c,d)
            if u is not None and low<=a[3]+u*(b[3]-a[3])<=high:
                hit.append((a[0],b[0],a[4],b[4]))
    x,y,z=rows[-1][2:]
    return {
        "measured_stock_position_m":[x,y,z],
        "distance_to_authored_line_m":round(min(distance((x,z),s,t) for s,t in edges),4),
        "geometry_crossing_samples":hit,
        "beach_display_fired":"Displaying level beach [display]" in guest,
        "target_assigned_beach":any(a[1]==0x2dc0 for a in rows),
        "gameplay_entered_beach":"GAMEPLAY: enter beach" in guest,
        "terminal_native_level":f'{rows[-1][1]:04x}',
    }

if __name__=='__main__':
    a=argparse.ArgumentParser(description=__doc__)
    a.add_argument('typed_original_boundary',type=Path)
    a.add_argument('completed_lane',type=Path)
    v=a.parse_args()
    p=v.completed_lane
    read=lambda f: (p/f).read_text(errors='replace')
    if read('exit.txt').strip()!='0 0':raise SystemExit('Incomplete QA lane')
    print(json.dumps(inspect(json.loads(v.typed_original_boundary.read_text()),read('result.log'),
          read('emulator.log'),read('home/share/azahar-emu/sdmc/jak3ds/jakp0-s2-log.txt')),indent=2))
