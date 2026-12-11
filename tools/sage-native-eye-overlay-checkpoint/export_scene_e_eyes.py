#!/usr/bin/env python3
"""Bake native eye tiles from private PS2 assets. Nothing retail is bundled.

Inputs are the exact SAISE sectors, their independently linked annotations,
and the extracted source texture directory. Clock is the original whole
artist frame (30 Hz), separate from aliased skeletal clips. The D2 fixture is
only calibration; none of its motion or precomposited tiles is exported.
"""
from argparse import ArgumentParser
from collections import defaultdict
from hashlib import sha256
from pathlib import Path
from struct import pack
import sys

import numpy as np
from PIL import Image

HERE=Path(__file__).resolve().parent
for location in (HERE.parent,HERE.parent/"sage-cast-animation",HERE.parent/"sage-cast-animation-checkpoint"):
    if (location/"inspect_sage_animation.py").is_file():
        sys.path.insert(0,str(location))
        break
from inspect_sage_animation import chunks, load_annotation, read_string, unpack, word

STARTS=(0,118,236,354,471,589,707,824,942,1060,1177,1295,1413,1531)
SCENE="sage-intro-sequence-e"
EYES={
    "eichar": (11,12,"eichar/bam-iris-16x16","common/autoeye-lid"),
    "sage": (24,25,"village1-vis-pris/mentoreye","village1-vis-pris/mentoreyelid"),
    "sidekick": (2,3,"eichar/bam-iris-16x16","sidekick-lod0/sk-eye-lid"),
}

def words(stream, annotations):
    by_actor=defaultdict(list)
    for i, chunk in enumerate(chunks(stream)):
        data,kinds,_=load_annotation((annotations/f"{SCENE}+{i}-ag.asm").read_text(),chunk)
        if kinds.get(0)!="art-group" or word(data,12)!=4:
            raise ValueError("not the linked Scene E actor group")
        span=STARTS[i+1]-STARTS[i]
        eyes={}
        for p in unpack(data,32,"4I"):
            name=read_string(data,kinds,word(data,p+28))
            if name not in EYES:
                continue
            q=word(data,p)
            if kinds.get(p-4)!="art-joint-anim" or q%4 or q+8>len(data):
                raise ValueError("invalid eye control pointer")
            n=1+unpack(data,q,"h")[0]
            if not 0<n<=128 or q+8+16*n>len(data) or name in eyes:
                raise ValueError("invalid eye control bounds")
            eyes[name]=[data[q+8+16*min(f,n-1):q+24+16*min(f,n-1)] for f in range(span)]
        if set(eyes)!=set(EYES):
            raise ValueError("missing original eye track")
        for k,v in eyes.items():
            by_actor[k].extend(v)
    if any(len(track)!=STARTS[-1] for track in by_actor.values()):
        raise ValueError("incomplete authored timeline")
    return dict(by_actor)

Y,X=np.meshgrid(np.arange(32)+0.5,np.arange(32)+0.5,indexing="ij")

def sample_sprite(pixels,x0,y0,width,height):
    if width<=0 or height<=0:
        return np.zeros((32,32,4)),np.zeros((32,32),dtype=bool)
    u,v=(X-x0)/width,(Y-y0)/height
    mask=(u>=0)&(v>=0)&(u<1)&(v<1)
    h,w,_=pixels.shape
    u=u*w-0.5
    v=v*h-0.5
    xi,yi=np.floor(u).astype(int),np.floor(v).astype(int)
    wu,wv=(u-xi)[...,None],(v-yi)[...,None]
    a,b=xi.clip(0,w-1),(xi+1).clip(0,w-1)
    c,d=yi.clip(0,h-1),(yi+1).clip(0,h-1)
    return (((1-wu)*pixels[c,a]+wu*pixels[c,b])*(1-wv)
            +((1-wu)*pixels[d,a]+wu*pixels[d,b])*wv),mask

def compose(maps,controls):
    iris,pupil,lid=maps
    x,y,blink,_,ir,pup,lid_scale,_=unpack(controls,0,"4b4B")
    cx,cy=16+x/4,16+y/4
    out=np.broadcast_to(iris[0,0],(32,32,4)).copy().astype(float)
    for tex, scale, blend in [(iris,ir,False),(pupil,pup,True)]:
        half=scale/4
        src,mask=sample_sprite(tex,cx-half,cy-half,2*half,2*half)
        if blend:
            alpha=src[...,3:4].clip(0,128)/128
            src=src*alpha+out*(1-alpha)
        out[mask]=src[mask]
    # The old eye drawing pass addresses the lid from one tile above the eye.
    # Negative authored positions wrap into its visible 0..31 range.
    src,mask=sample_sprite(lid,0,-32+(blink%128)/4,32,lid_scale/2)
    out[mask]=src[mask]
    out[...,3]=255
    return np.uint8(np.clip(np.rint(out),0,255))

def swizzle():
    def i(x,y):
        return 64*(4*(y//8)+x//8)+(x&1)+2*(y&1)+2*(x&2)+4*(y&2)+4*(x&4)+8*(y&4)
    return np.argsort([i(x,y) for y in range(32) for x in range(32)])

ORDER=swizzle()

def tile(rgba):
    return rgba.reshape(-1,4)[ORDER,::-1].tobytes()

def bake(frames, maps, left, right, *, first=0, version=2):
    tiles={}
    controls={}
    ledger=[]
    for pair in frames:
        if len(pair)!=16:
            raise ValueError("bad eye frame length")
        for eye in (pair[:8],pair[8:]):
            if eye not in controls:
                data=tile(compose(maps,eye))
                controls[eye]=tiles.setdefault(data,len(tiles))
            ledger.append(controls[eye])
    if not 0<len(tiles)<=512:
        raise ValueError("private tile budget exceeded")
    return (pack("<4s5I2H",b"J3EY",version,first,len(frames),len(tiles),4096,left,right)
            +pack(f"<{len(ledger)}H",*ledger)+b"".join(tiles))

def maps_for(root,actor):
    _,_,iris,lid=EYES[actor]
    def load(n):
        with Image.open(root/(n+".png")) as src:
            if not all(1<=s<=32 for s in src.size):
                raise ValueError("unexpected eye texture dimensions")
            return np.asarray(src.convert("RGBA"))
    return [load(n) for n in (iris,"common/autoeye-pupil",lid)]

def main():
    p=ArgumentParser(description=__doc__)
    for arg in ("stream","annotations","textures","out"):
        p.add_argument(arg,type=Path)
    a=p.parse_args()
    for actor,track in words(a.stream.read_bytes(),a.annotations).items():
        left,right,*_=EYES[actor]
        payload=bake(track,maps_for(a.textures,actor),left,right)
        a.out.mkdir(exist_ok=True,parents=True)
        target=a.out/f"{actor}-e.j3ey"
        with target.open("xb") as f:
            f.write(payload)
        print(actor,len(track),len(payload),sha256(payload).hexdigest())
if __name__=="__main__":
    main()
