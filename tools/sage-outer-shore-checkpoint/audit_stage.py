"""Identify original coast surfaces missing at the authored cutaway camera."""
from ctypes import CDLL,c_float,c_int,c_size_t,c_void_p
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess,sys
from argparse import ArgumentParser
from dataclasses import dataclass

import numpy as np

HERE=Path(__file__).resolve().parent
for a in (HERE.parent/"ray-audit",HERE.parent/"sage-beach-wall-checkpoint",HERE.parent/"sage-beach-wall"):
    if (a/"check_beach_mark.py").is_file():
        sys.path.insert(0,str(a))
        break
from check_beach_mark import camera, decode, Background, closest


@dataclass
class Primitive:
    root:str
    node:str
    prim:int
    start:int
    end:int
    layer:dict
    pos:np.ndarray
    indices:np.ndarray


def triangles(glb):
    groups=[]
    meta=[]
    count=0
    for i in glb.g["scenes"][0]["nodes"]:
        root=glb.g["nodes"][i]
        # Water and shrubs have non-opaque passes; not valid coast occluders.
        if root["name"] not in ("beach-tfrag-normal","beach-tie-0"):
            continue
        for j in root["children"]:
            node=glb.g["nodes"][j]
            if "mesh" not in node:
                continue
            m=np.array(node.get("matrix",np.eye(4).ravel()),dtype=np.float32).reshape(4,4).T
            for k,p in enumerate(glb.g["meshes"][node["mesh"]]["primitives"]):
                mat,mode,_=glb.material(p["material"])
                if mode not in ("MASK","OPAQUE") or mat<0:
                    continue
                q=glb.array(p["indices"]).reshape(-1,3)
                pos=glb.array(p["attributes"]["POSITION"])@m[:3,:3].T+m[:3,3]
                groups.append(pos[q])
                meta.append(Primitive(root["name"],node["name"],k,count,count+len(q),p,pos,q))
                count+=len(q)
    return np.concatenate(groups),meta


class Ray:
    def __init__(self):
        self.tmp=TemporaryDirectory()
        o=Path(self.tmp.name)/"trace.so"
        subprocess.run(["gcc","-std=c11","-O3","-Wall","-Werror","-shared","-fPIC",
                        str(HERE/"ray_grid.c"),"-o",str(o),"-lm"],check=True)
        self.lib=CDLL(str(o))
        self.f=self.lib.coast_trace
        self.f.argtypes=(c_void_p,c_size_t,c_void_p,c_int,c_int,c_float,c_void_p,c_void_p)
        self.f.restype=None
    def close(self):
        self.tmp.cleanup()
    def trace(self,tri,pose,nx=80,ny=48):
        tri=np.ascontiguousarray(tri,dtype="<f4")
        ori=np.array(pose[:4],dtype="<f4")
        z=np.empty((ny,nx),dtype="<f4")
        ids=np.empty(z.shape,dtype="<i4")
        self.f(tri.ctypes.data,len(tri),ori.ctypes.data,nx,ny,pose[-1],z.ctypes.data,ids.ctypes.data)
        return z,ids


def stage_triangles(stage,n=64):
    _,v,ix,d=decode(stage)
    return v[ix[d[2][0]:d[n][0]].reshape(-1,3),:3]


def uncovered(a,b,bi,threshold=2.0):
    return (bi>=0) & ((a>1e30) | (a-b>threshold))


def main():
    p=ArgumentParser(description=__doc__)
    for x in ("glb","camera","stage"):
        p.add_argument(x,type=Path)
    p.add_argument("--base-draws",type=int,default=64)
    p.add_argument("--frames",nargs="+",type=int,default=[1183,1205,1225,1245,1265,1285,1305])
    a=p.parse_args()
    asset=Background(a.glb)
    full,meta=triangles(asset)
    st=stage_triangles(a.stage.read_bytes(),a.base_draws)
    data=a.camera.read_bytes()
    end=[x.end for x in meta]
    count=np.zeros(len(meta),int)
    ids=np.zeros(len(full),int)
    ray=Ray()
    try:
        for k in a.frames:
            pose=camera(data,k)
            depth,ii=ray.trace(full,pose)
            tz,ti=ray.trace(st,pose)
            missing=uncovered(tz,depth,ii)
            hits=ii[missing]
            here=np.bincount(np.searchsorted(end,hits,side="right"),minlength=len(meta))
            np.add.at(ids,hits,1)
            count+=here
            print("art",k,"original",int((ii>=0).sum()),"missing",len(hits),
                  "sky holes",int((missing&(ti<0)).sum()),end=" ")
            for idx in np.argsort(here)[-8:][::-1]:
                if here[idx]:print(f"{meta[idx].node}:{meta[idx].prim}={here[idx]}",end=" ")
            print()
        print("Total missing ray samples",int(count.sum()))
        for i in np.argsort(count)[-24:][::-1]:
            if count[i]:
                m=meta[i]
                q=full[m.start:m.end][ids[m.start:m.end]>0]
                print(m.root,m.node,m.prim,count[i],len(q),
                      q.reshape(-1,3).min(axis=0).round(1),q.reshape(-1,3).max(axis=0).round(1))
    finally:
        ray.close()


if __name__=="__main__":
    main()
