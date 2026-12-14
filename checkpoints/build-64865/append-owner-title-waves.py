#!/usr/bin/env python3
"""Refine four original title-ocean cells using the owner's original wave data."""
import argparse
from hashlib import sha256
import importlib.util
from pathlib import Path
from struct import pack
import sys
import numpy as np

ROOT=Path(__file__).resolve().parents[2]
for p in ("sage-near-wave-checkpoint","sage-ocean-waves-checkpoint"):
    sys.path.insert(0,str(ROOT/"tools"/p))
from bake_near_wave_stage import mesh
from decode_original_ocean_waves import packed_source, grid

BASE="cc60cdfeb74140dbd08e59fdbfb69f8b55cb931d571b8148a95a280cd866f15d"
WAVES="2484e2ad9e28332c7662f357cc9228277b153244bad5ee76ffac335784e01257"
CELLS=((-288,96),(-288,192),(-192,192),(-192,288))
STRIDE=4
MARKER=0x01000000

def readers():
    p=Path(__file__).with_name("append-owner-title-scenery.py")
    spec=importlib.util.spec_from_file_location("source_title_scenery",p)
    m=importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m.containers(),m.serialize

def bake(raw,source):
    if sha256(raw).hexdigest()!=BASE:
        raise ValueError("expected the verified cumulative title coast")
    wave=packed_source(source.read_text())
    if sha256(wave).hexdigest()!=WAVES:
        raise ValueError("expected the actual original wave table")
    read,serialize=readers()
    tex,ch=read(raw); v,ix,ds=ch[0]
    start,n,tid,flags=ds[92]
    if len(ch)!=6 or len(ds)!=93 or n!=12012 or flags!=0x04000000 or start+n!=len(ix):
        raise ValueError("expected the exact original mid-ocean draw")
    far,surface,fine,sample,weight=mesh(v,ix[start:],wave,0,cells=CELLS,bindings=True)
    blocks=fine.reshape(len(CELLS),32,32,6)
    a=blocks[:,::STRIDE,::STRIDE,0]
    b=blocks[:,::STRIDE,STRIDE-1::STRIDE,2]
    c=blocks[:,STRIDE-1::STRIDE,::STRIDE,1]
    d=blocks[:,STRIDE-1::STRIDE,STRIDE-1::STRIDE,3]
    low=np.stack((a,c,b,d,b,c),axis=-1).reshape(-1)
    used,local=np.unique(low,return_inverse=True)
    if len(far)!=11988 or len(used)>512 or len(low)!=1536:
        raise ValueError("unexpected title-ocean geometry budget")
    out_v=surface[used].copy()
    out_v[:,1]=0.  # safe flat fallback without a matching owner data sidecar
    out_ix=np.asarray(local,dtype="<u2")
    new_ds=[*ds[:92],(start,len(far),tid,flags)]
    new_ix=np.concatenate((ix[:start],far))
    body=(v,new_ix,new_ds)
    dynamic=(out_v,out_ix,[(0,len(low),tid,flags|MARKER)])
    out=serialize(tex,[body,*ch[1:],dynamic])
    tt,aa=read(out)
    if serialize(tt,[ch[0],*aa[1:6]])!=raw or aa[0][0].tobytes()!=v.tobytes() or aa[0][1][:start].tobytes()!=ix[:start].tobytes():
        raise ValueError("non-ocean bytes changed")
    sample=sample[used]; weight=weight[used]
    phase=[]
    for key in range(64):
        h=grid(wave,key*32).ravel()[sample]*weight
        if not np.isfinite(h).all() or h[weight==0].any() or abs(h).max()>3.:
            raise ValueError("invalid source heights or shoreline seam")
        phase.append(h)
    if len({h.tobytes() for h in phase})!=64:
        raise ValueError("the sampled source did not move at all original keys")
    side=(pack("<4sIII",b"J3TW",1,len(used),64)+wave+
          sample.astype("<u2").tobytes()+weight.astype("<f4").tobytes())
    print(f"{len(used)} animated vertices, {len(out_ix)//3} wave triangles, 64 distinct source phases")
    return out,side

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for n in ("title_scenery","owner_ocean_wave_source","new_geometry","new_private_wave_bindings"):
        p.add_argument(n,type=Path)
    a=p.parse_args()
    data,side=bake(a.title_scenery.read_bytes(),a.owner_ocean_wave_source)
    if a.new_geometry.exists() or a.new_private_wave_bindings.exists():
        raise FileExistsError("choose two new private output files")
    with a.new_geometry.open("xb") as f:f.write(data)
    with a.new_private_wave_bindings.open("xb") as f:f.write(side)
    print("geometry",sha256(data).hexdigest(),"bindings",sha256(side).hexdigest())
