"""Measure standable plank contact from native snapshots, not screenshots."""
from argparse import ArgumentParser
from pathlib import Path
from hashlib import sha256
import re
import numpy as np
from live_ocean_archive import decode

EXPECTED="edea1e5e3c7211c1f9175dddb41d94e63a6258a719629feda0b6f6ad2d0552c6"
STOCK=np.array([-155.9717,33.8353,187.986])

def support(triangles,x,z):
    a=triangles[:,0]; b=triangles[:,1]-a; c=triangles[:,2]-a
    q,w=x-a[:,0],z-a[:,2]
    det=b[:,0]*c[:,2]-b[:,2]*c[:,0]
    valid=abs(det)>1e-5
    de=np.where(valid,det,1.)
    u=(q*c[:,2]-w*c[:,0])/de; v=(b[:,0]*w-b[:,2]*q)/de
    return (a[:,1]+u*b[:,1]+v*c[:,1])[valid & (u>=0)&(v>=0)&(u+v<=1)]

def qualify(p,mesh):
    raw=mesh.read_bytes()
    if sha256(raw).hexdigest()!=EXPECTED:raise ValueError("Wrong live bridge build")
    _,vertices,indices,_=decode(raw)
    tri=indices.reshape(-1,3)
    deck=vertices[tri[np.all(tri>=55955,axis=1)]][:,:,:3]
    assert len(deck)==1000
    assert (p/"emulator.log").is_file()
    log=(p/"emulator.log").read_text(errors="replace")
    points={}
    for fr,state,scene,x,y,z,n in re.findall(r"^QA BEACH frame=(\d+) .*? state=([0-9a-f]+) .*? name=([0-9a-f]+) xyz=([-0-9.]+),([-0-9.]+),([-0-9.]+) draw=(\d+)\b",log,re.M):
        if scene=="2d98" and n=="57139":
            points[int(fr)]=(state,np.array([float(x),float(y),float(z)]))
    if not points:
        print("No qualified loaded Village frame yet")
        return
    start=next(iter(points.values()))[1]
    assert np.linalg.norm(start-STOCK)<0.9, "Did not start at the stock Village continue"
    print("Stock continue validated;",len(points),"native position samples")
    for name,mask in [("ropebridge-5",deck[:,:,2].min(axis=1)>139),("ropebridge-4",deck[:,:,2].max(axis=1)<134)]:
        b=deck[mask]
        assert len(b)==500
        allowed=[]
        for fr,(state,(x,y,z)) in points.items():
            q=support(b,x,z)
            if len(q) and min(abs(q-y))<=0.42:
                allowed.append((fr,state,round(x,3),round(y,3),round(z,3)))
        if allowed:
            print(name,"contact samples",len(allowed),"north/south span",round(max(r[4] for r in allowed)-min(r[4] for r in allowed),3),"m")
            for record in [allowed[0],allowed[-1]]:print("  frame/state/x/y/z",record)
        else:print(name,"no deck-contact sample yet")

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    p.add_argument("lane",type=Path);p.add_argument("pack",type=Path);a=p.parse_args()
    qualify(a.lane,a.pack)
