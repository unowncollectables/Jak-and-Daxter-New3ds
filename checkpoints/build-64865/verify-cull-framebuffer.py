#!/usr/bin/env python3
"""Verify exact RGB rows and conservative draw savings for static Azahar A/B."""
import argparse
from hashlib import sha256
from pathlib import Path
import re
import sys

SHOTS=((2,720,229,244),(3,310,274,289),(3,1120,319,334),(3,1500,364,379))
LINE=re.compile(r"^AB part=(\d+) artist=(\d+) cull=([01]) n=1 skip_draws=(\d+) skip_tris=(\d+) cpu_ticks=\d+$", re.M)
W,H,SCREEN_HEIGHT=400,480,240

def top_rgb(path):
    content=path.read_bytes()
    prefix=f"P6\n{W} {H}\n255\n".encode("ascii")
    if not content.startswith(prefix) or len(content)!=len(prefix)+W*H*3:
        raise ValueError(f"Not an exact {W}x{H} native RGB frame")
    rgb=content[len(prefix):len(prefix)+W*SCREEN_HEIGHT*3]
    if len({rgb[i:i+3] for i in range(0,len(rgb),3)})<1000:
        raise ValueError("No populated top-screen rendering")
    return rgb

def check(shots,log):
    if "AB stage loaded: chunks=5 draws=252 verts=160694 eligible=251" not in log:
        raise ValueError("The known original Sandover packet was not active")
    counts={}
    for p,f,mode,n,t in LINE.findall(log):
        key=(int(p),int(f),int(mode))
        value=(int(n),int(t))
        if counts.setdefault(key,value)!=value:
            raise ValueError("Same pose/mode changed static draw counts")
    for p,f,a,b in SHOTS:
        off=counts.get((p,f,0))
        on=counts.get((p,f,1))
        if off!=(0,0) or not on or not (0<on[0]<252 and on[1]>0):
            raise ValueError(f"No proven culling A/B for part {p}, frame {f}")
        image=top_rgb(shots/f"f{a:06}.ppm")
        if image!=top_rgb(shots/f"f{b:06}.ppm"):
            raise ValueError(f"Actual top-screen pixels changed for part {p}, frame {f}")
        print(f"part {p} artist frame {f}: 252 -> {252-on[0]} draws, "
              f"{on[1]} triangles skipped; 96,000 matched RGB pixels; sha256 {sha256(image).hexdigest()}")
    print("PASS four fixed original camera poses; static rendering only; no hardware FPS claim")

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("shots",type=Path)
    p.add_argument("log",type=Path)
    a=p.parse_args()
    try:
        check(a.shots,a.log.read_text())
    except (OSError,ValueError) as e:
        p.exit(1, str(e)+"\n")
