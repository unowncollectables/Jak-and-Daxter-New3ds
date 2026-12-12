"""Compare exported original entry surfaces to native Azahar contact witnesses."""
from argparse import ArgumentParser
from pathlib import Path
import numpy as np
from merge_scene_e_beach_layers import decode

def heights(raw,x,z):
    _,v,i,_=decode(raw)
    t=v[i.reshape(-1,3),:3].astype(np.float64)
    ab=t[:,1]-t[:,0]; ac=t[:,2]-t[:,0]
    det=ab[:,0]*ac[:,2]-ab[:,2]*ac[:,0]
    ok=np.abs(det)>1e-8
    ab,ac,t,det=ab[ok],ac[ok],t[ok],det[ok]
    dx,dz=x-t[:,0,0],z-t[:,0,2]
    a=(dx*ac[:,2]-dz*ac[:,0])/det
    c=(ab[:,0]*dz-ab[:,2]*dx)/det
    inside=(a>=-1e-6)&(c>=-1e-6)&(a+c<=1+1e-6)
    return sorted({round(y,4) for y in (t[:,0,1]+a*ab[:,1]+c*ac[:,1])[inside]})

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    p.add_argument("beach_only",type=Path)
    p.add_argument("combined",type=Path)
    a=p.parse_args()
    isolated,merged=a.beach_only.read_bytes(),a.combined.read_bytes()
    for x,y,z in ((-123.2813,2.3139,-54.5688),(-120.5079,2.1696,-53.5233),(-114.372,2.078,-68.935)):
        assert not heights(isolated,x,z),"The Beach-only negative fixture changed"
        got=heights(merged,x,z)
        assert got and min(abs(h-y) for h in got)<.035,(x,y,z,got)
        print(f"Original floor matches near ({x:.3f}, {y:.3f}, {z:.3f}): {got}")
