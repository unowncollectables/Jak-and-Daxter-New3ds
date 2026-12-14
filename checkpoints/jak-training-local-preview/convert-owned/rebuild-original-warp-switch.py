#!/usr/bin/env python3
"""Recreate the verified portal switch sidecar from the owner's Training GLB."""
import argparse
from hashlib import sha256
from pathlib import Path
from struct import pack
import sys

INPUT_SHA="705ec8651f0a506fc5f8293b5a67418f6c7041f8785a5c1535456ee7194231d7"
J3DL_SHA="6cc288a7e80614354043e6e2b851db1d0048f7b91bf079c91db506cd0cbb5613"

def convert(source, packer_directory):
    if sha256(source.read_bytes()).hexdigest()!=INPUT_SHA:
        raise ValueError("Choose warp-gate-switch-lod0.glb from the original Training extraction.")
    if not (packer_directory/"pack_village_sector.py").is_file():
        raise ValueError("The local source checkpoint is missing pack_village_sector.py.")
    sys.path.insert(0,str(packer_directory))
    from pack_village_sector import Background
    import numpy as np
    g=Background(source)
    rig,=g.g["skins"]
    joints=[g.g["nodes"][i]["name"] for i in rig["joints"]]
    if joints!=["align","prejoint","main","button"]:
        raise ValueError("Warp switch rig does not match its original joint names.")
    root,=[n for n in g.g["nodes"] if n.get("skin")==0 and "mesh" in n]
    original=g.g["meshes"][root["mesh"]]["primitives"]
    if len(original)!=3 or any(p["mode"]!=4 for p in original):
        raise ValueError("Warp switch topology did not match the tested source.")
    a=original[0]["attributes"]
    if any(p["attributes"]!=a for p in original):
        raise ValueError("Warp switch material groups must share the same vertex index.")
    if [g.material(p["material"])[0] for p in original]!=[0,3,5]:
        raise ValueError("Warp switch has unexpected material IDs.")
    input_idx=[g.array(p["indices"]).ravel() for p in original]
    if list(map(len,input_idx))!=[72,72,36]:
        raise ValueError("Warp switch has unexpected submesh sizes.")
    used,inv=np.unique(np.concatenate(input_idx),return_inverse=True)
    if len(used)!=99:
        raise ValueError("Warp switch has unexpected vertex count.")
    positions=g.array(a["POSITION"])[used]
    uv=g.array(a["TEXCOORD_0"])[used]
    src=g.array(a["COLOR_0"])[used,:3]
    light=np.minimum(.5,np.rint(src*255)/256+.11).astype('<f4')
    verts=np.column_stack((positions,uv,light)).astype('<f4')
    triangles=inv.reshape(-1,3).copy()
    # Keep the tested legacy sidecar's index and center-mask winding.
    for start,end,mask in ((0,24,False),(24,48,False),(48,60,True)):
        triangles[start:end:2]=triangles[start:end:2][:,[1,2,0]]
        triangles[start+1:end:2]=triangles[start+1:end:2][:,[0,2,1] if mask else [2,0,1]]
    tex=b"".join(g.texture(i,1024) for i in (3,5,0))
    draws=[(0,72,2,0),(72,72,0,0),(144,36,1,0)]
    sidecar=(pack("<4sII",b"J3DL",3,3)+tex+pack("<4I",1,99,180,3)+
             verts.tobytes()+triangles.astype("<u2").tobytes()+
             b"".join(pack("<IIiI",*d) for d in draws))
    if sha256(sidecar).hexdigest()!=J3DL_SHA:
        raise ValueError("Generated warp switch did not match the private Builder checklist.")
    return sidecar

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("local_training_glb",type=Path)
    p.add_argument("local_packer_directory",type=Path)
    p.add_argument("new_sidecar",type=Path,nargs="?")
    a=p.parse_args()
    b=convert(a.local_training_glb,a.local_packer_directory)
    if a.new_sidecar is not None:
        if a.new_sidecar.name!="warp-gate-switch.j3dl":
            raise ValueError("Keep the verified asset's filename: warp-gate-switch.j3dl")
        with a.new_sidecar.open("xb") as w:w.write(b)
    print("Original Training portal switch verified, 99 vertices, 180 indices, 3 draws,",
          len(b),"bytes, SHA-256",J3DL_SHA)
if __name__=="__main__":
    main()
