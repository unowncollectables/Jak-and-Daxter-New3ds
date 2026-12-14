#!/usr/bin/env python3
"""A/B the exact original merc palette and stance at every authored key."""
from argparse import ArgumentParser
from pathlib import Path
from hashlib import sha256
import importlib.util
import numpy as np

def run(path,anim_path,mesh_path):
    spec=importlib.util.spec_from_file_location("hero_validator",path)
    helper=importlib.util.module_from_spec(spec)
    spec.loader.exec_module(helper)
    anims=helper.parse_j3da(anim_path)
    clip=anims["anims"]["eichar-stance-loop"]
    j=anims["joints"]
    verts,bones,weights,_=helper.load_j3dm_model(mesh_path,"eichar-lod0")
    assert len(j)==83 and len(verts)==3328 and clip["num_frames"]==11
    t=clip["tq"][0,0]
    local=np.eye(4)
    local[:3,:3]=helper.quat_matrix(t[3:7])*t[7:,None]
    local[:3,3]=t[:3]  # unscaled metres in the actual J3DA parser
    invmain=np.linalg.inv(local)
    data=[]
    for phase in range(clip["num_frames"]):
        world=helper.walk(j,clip,phase,full=True)
        old=helper.skin_verts(j,world,verts,bones,weights,comp=invmain)
        fixed=helper.skin_verts(j,world,verts,bones,weights)
        data.append((float(np.min(old[:,1])),float(np.min(fixed[:,1]))))
    old,fixed=np.array(data).T
    assert np.max(old)<-1.02 and np.min(old)>-1.06
    assert np.max(np.abs(fixed))<.012 and (fixed-old).min()>1.0
    for tag,arr in (("old live cinema fold",old),("stock live floor anchor",fixed)):
        print(f"{tag}: minimum sole {arr.min():+.5f} to {arr.max():+.5f} m across {len(arr)} original frames")
    print("Game mesh SHA-256",sha256(mesh_path.read_bytes()).hexdigest())
    print("Stance source SHA-256",sha256(anim_path.read_bytes()).hexdigest())

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    for n in ("helper","animation","mesh"):p.add_argument(n,type=Path)
    a=p.parse_args()
    run(a.helper,a.animation,a.mesh)
