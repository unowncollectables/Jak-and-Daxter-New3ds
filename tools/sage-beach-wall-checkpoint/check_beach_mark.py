"""Read actual scene camera and compare ray hits in the native cut and full Beach."""
from argparse import ArgumentParser
from pathlib import Path
from struct import unpack_from
import sys
import numpy as np

HERE=Path(__file__).resolve().parent
for loc in (HERE.parent,HERE.parent/"sage-native-beach-layers-checkpoint",HERE.parent/"sage-native-beach-layers"):
 if (loc/"merge_scene_e_beach_layers.py").is_file():
  sys.path.insert(0,str(loc));break
from merge_scene_e_beach_layers import decode
for loc in (HERE.parents[2],HERE.parent/"village-sector-checkpoint",HERE.parent/"village-sector"):
 if (loc/"pack_village_sector.py").is_file():
  sys.path.insert(0,str(loc));break
from pack_village_sector import Background

def camera(b,f):
    mag,v,n,fps,_,nc,nb=unpack_from("<4s6I",b)
    assert (mag,v,n,fps,nc,nb)==(b"J3CA",1,1531,30,7,13) and 0<=f<n
    base=40+(nc+nb)*8
    assert len(b)==base+n*80
    chan=max((unpack_from("<II",b,40+8*i) for i in range(nc)
              if unpack_from("<I",b,40+8*i)[0]<=f))[1]
    a=np.array(unpack_from("<10f",b,base+80*f+40*chan))
    eye,F,U=a[:3],a[3:6],a[6:9]
    assert abs(np.linalg.norm(F)-1)<.01 and abs(np.linalg.norm(U)-1)<.01
    R=np.cross(F,U);R/=np.linalg.norm(R)
    # Exact perspective scale from the native camera bridge; the declared
    # author FOV is narrowed by importing tan(half-angle)*0.75.
    return eye,F,np.cross(R,F),R,np.tan(a[9]/2)*.75

def mesh(b):
    all_tri={}
    for i in b.g["scenes"][0]["nodes"]:
        r=b.g["nodes"][i]
        tris=[]
        for j in r.get("children",[]):
            n=b.g["nodes"][j]
            if "mesh" not in n:continue
            M=np.asarray(n.get("matrix",np.eye(4).ravel()),np.float32).reshape(4,4).T
            for p in b.g["meshes"][n["mesh"]]["primitives"]:
                assert p["mode"]==4
                xyz=b.array(p["attributes"]["POSITION"])
                idx=b.array(p["indices"]).reshape(-1,3)
                tris.append(xyz[idx]@M[:3,:3].T+M[:3,3])
        if tris:
            all_tri[r["name"]]=np.concatenate(tris).astype(np.float32)
    return all_tri

def closest(eye,vec,t):
    E=(t[:,1]-t[:,0]).astype(np.float32)
    H=(t[:,2]-t[:,0]).astype(np.float32)
    P=np.cross(vec,H)
    det=np.einsum("ij,ij->i",E,P)
    ok=np.abs(det)>1e-6
    delta=eye-t[:,0]
    u=np.einsum("ij,ij->i",delta,P)/np.where(ok,det,1)
    ok&=(u>=0)&(u<=1)
    q=np.cross(delta,E)
    v=q@vec/np.where(ok,det,1)
    ok&=(v>=0)&((u+v)<=1)
    k=np.einsum("ij,ij->i",H,q)/np.where(ok,det,1)
    ok&=(k>=.35)&(k<=450)
    if not np.any(ok):return float("inf")
    return float(min(k[ok]))

def report(camera_bytes, full, native, frames, marks):
    for px,py in marks:
        print("pixel",px,py)
        for f in frames:
            eye,F,U,R,k=camera(camera_bytes,f)
            d=F+R*(px/200-1)*(5/3)*k+U*(1-py/120)*k
            # d is parameterized by camera depth, not Euclidean distance.
            layers=sorted((closest(eye,d,v),n) for n,v in full.items())
            dist,name=layers[0]
            live=closest(eye,d,native)
            point=() if np.isinf(dist) else tuple(np.round(eye+d*dist,2))
            print(f,"full",round(dist,2),name if not np.isinf(dist) else "sky",point,
                     "native",round(live,2))

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    for k in ("camera","full_background","native_stage"):p.add_argument(k,type=Path)
    p.add_argument("--stage-base-draws",type=int,default=58)
    a=p.parse_args()
    _,verts,idx,draw=decode(a.native_stage.read_bytes())
    # Only original stage terrain between the roof/sea and collector suffix.
    lo=draw[2][0]; hi=draw[a.stage_base_draws][0] if len(draw)>a.stage_base_draws else len(idx)
    t=verts[idx[lo:hi].reshape(-1,3),:3]
    report(a.camera.read_bytes(),mesh(Background(a.full_background)),t,
           (943,973,1003,1040,1075,1130),((140,35),(264,204)))
