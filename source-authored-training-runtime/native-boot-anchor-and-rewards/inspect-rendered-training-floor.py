#!/usr/bin/env python3
"""Sample the exact packed renderer's near terrain triangles at native positions."""
from argparse import ArgumentParser
from collections import defaultdict
from pathlib import Path
from struct import unpack_from
import numpy as np

CULLABLE=0x20000000
CAMERA_SOLID=0x10000000
def read_v3(file):
    raw=file.read_bytes()
    sig,ver,nt=unpack_from("<4sII",raw)
    assert (sig,ver)==(b"J3DL",3) and 0<nt<=256
    at=12
    for _ in range(nt):
        w,h,fmt,mip,sz=unpack_from("<HHBBI",raw,at)
        assert w>=8 and h>=8 and fmt==4 and mip==0 and sz==w*h*4
        at+=10+sz
    nch,=unpack_from("<I",raw,at);at+=4
    for c in range(nch):
        nv,ni,nd=unpack_from("<III",raw,at);at+=12
        vs=np.frombuffer(raw,dtype="<f4",offset=at,count=nv*8).reshape(nv,8)[:,:3].copy()
        at+=nv*32
        idx=np.frombuffer(raw,dtype="<u2",offset=at,count=ni)
        at+=ni*2
        for d in range(nd):
            first,length,tex,flags=unpack_from("<IIiI",raw,at);at+=16
            assert length%3==0 and first+length<=ni
            if c!=0 and c!=nch-1:
                yield c,d,tex,flags,vs[idx[first:first+length].reshape(-1,3)]
    assert at==len(raw)

def heights(batches,px,pz):
    columns=defaultdict(set)
    for region,draw,texture,flags,tri in batches:
        if not flags&CULLABLE:continue
        low=tri.min(axis=1); high=tri.max(axis=1)
        ir=np.flatnonzero((low[:,0]-1e-5<=px)&(high[:,0]+1e-5>=px)&
                          (low[:,2]-1e-5<=pz)&(high[:,2]+1e-5>=pz))
        a,b,c=np.moveaxis(tri[ir].astype(np.float64),1,0)
        u,v=b-a,c-a
        det=u[:,0]*v[:,2]-u[:,2]*v[:,0]
        ok=np.abs(det)>1e-9
        f=np.divide((px-a[:,0])*v[:,2]-(pz-a[:,2])*v[:,0],det,where=ok,out=np.full(len(det),-9.))
        g=np.divide(u[:,0]*(pz-a[:,2])-u[:,2]*(px-a[:,0]),det,where=ok,out=np.full(len(det),-9.))
        face=np.cross(u,v)
        slope=np.divide(abs(face[:,1]),np.linalg.norm(face,axis=1),where=ok,out=np.zeros(len(det)))
        use=np.flatnonzero(ok&(f>=-1e-6)&(g>=-1e-6)&(f+g<=1+1e-6))
        for i in use:
            h=a[i,1]+u[i,1]*f[i]+v[i,1]*g[i]
            columns["solid" if flags&CAMERA_SOLID else "other"].add(
                (round(h,5),round(slope[i],3),region,draw,texture,int(ir[i]),flags))
    return {n:sorted(rows) for n,rows in columns.items()}

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    p.add_argument("j3dl",type=Path)
    p.add_argument("positions",nargs="+",help="x,y,z as comma-separated triples")
    args=p.parse_args()
    batches=list(read_v3(args.j3dl))
    for columns in args.positions:
        x,y,z=map(float,columns.split(","))
        print(f"At x={x:.6f}, y={y:.6f}, z={z:.6f}:")
        for kind,rows in heights(batches,x,z).items():
            for h,s,r,d,t,i,flags in rows:
                print(f"  {kind:5} surface y={h:.5f} target minus surface={y-h:+.5f} m upward={s:.3f}"
                      f" chunk={r} draw={d} tex={t} face={i} flags={flags:x}")
