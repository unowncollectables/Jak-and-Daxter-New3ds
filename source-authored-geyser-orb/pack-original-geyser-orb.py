#!/usr/bin/env python3
"""Pack the extracted original Orb model, its native idle pose, and all material inputs."""
from argparse import ArgumentParser
from base64 import b64decode
from hashlib import sha256
from pathlib import Path
from struct import pack
import re
import runpy
import sys
import numpy as np
from pack_village_sector import Background

NAME="money-lod0"
POSE="money-idle"
GLB_HASH="d22828a00b53875a4af2f6adbb1ecbb958ce8bb1ad1bd96e769ad1f50bbefda3"

def encode(input_glb,tools,out):
    data=input_glb.read_bytes()
    if sha256(data).hexdigest()!=GLB_HASH:
        raise ValueError("not the exact extracted original Orb")
    bg=Background(input_glb)
    sys.path.insert(0,str(tools.parent))
    cast=runpy.run_path(str(tools))
    raw=cast['raw']
    model,atlas,v,i,d=cast['read_model'](bg,NAME)
    rig=cast['read_rig'](bg,NAME)
    title,jnames,jdata=raw.get_joints(rig)
    joints=bg.g["skins"][0]["joints"]
    assert title==NAME and len(joints)==3 and (i,d)==(672,1)
    assert jnames==["align","prejoint","egg"]
    mats=bg.g["materials"]
    m=mats[bg.g["meshes"][0]["primitives"][0]["material"]]
    maps=(m["pbrMetallicRoughness"]["baseColorTexture"]["index"],
          m["pbrMetallicRoughness"]["metallicRoughnessTexture"]["index"],
          m["extensions"]["KHR_materials_specular"]["specularColorTexture"]["index"])
    names=("egg-ndimadman","egg-ndimadman-envmap-strength","pal-environment-front")
    raw_maps=[]
    for index,label in zip(maps,names):
        src=bg.g["images"][bg.g["textures"][index]["source"]]
        assert src["name"]==label
        h,p=src["uri"].split(",",1)
        assert h=="data:image/png;base64"
        raw_maps.append(b64decode(p,validate=True))
    clip,=bg.g["animations"]
    assert clip["name"]==POSE
    default={}
    for j in joints:
        x=np.asarray(bg.g["nodes"][j]["matrix"],dtype=np.float32)
        almost=np.eye(4,dtype=np.float32).flatten(order="F")
        almost[12:15]=x[12:15]
        assert x.shape==(16,) and np.array_equal(x,almost)
        default[j]={"translation":x[12:15],"rotation":np.array([0,0,0,1],dtype=np.float32),
                    "scale":np.array([1,1,1],dtype=np.float32)}
    paths=set()
    for ch in clip["channels"]:
        target=ch["target"]
        node,k=target["node"],target["path"]
        assert node==joints[2] and k in default[node] and k not in paths
        paths.add(k)
        s=clip["samplers"][ch["sampler"]]
        t=bg.array(s["input"]); v0=bg.array(s["output"])
        assert t.size==1 and float(t.ravel()[0])==0 and v0.shape==(1,len(default[node][k]))
        default[node][k]=v0[0]
    assert paths==set(default[joints[2]])
    pose=bytearray()
    for j in joints:
        x=default[j]
        p=np.concatenate((x["translation"]*4096,x["rotation"],x["scale"]))
        assert p.size==10 and np.isfinite(p).all() and abs(np.linalg.norm(p[3:7])-1)<.001
        pose+=p.astype("<f4").tobytes()
    # Frame data come from the original key. The preview consumes the decoded
    # pose, not legacy PS2 matrix streams; the Orb must not enable apply_mtx.
    js=raw.j3da_string
    anim=(pack("<4sIII",b"J3DA",1,3,1)+js(NAME)+js("money")+js("original")+
          jdata+js(POSE)+pack("<f5I",1,1,0,0,3,0)+bytes(14*4)+
          bytes(6*8)+pack("<3I",0,3,1)+pose)
    out.mkdir(exist_ok=False)
    (out/(NAME+".j3dm")).write_bytes(model)
    (out/(NAME+".j3dl")).write_bytes(atlas)
    (out/(NAME+".j3da")).write_bytes(anim)
    for n,p in zip(names,raw_maps):
        assert re.fullmatch(r"[a-z0-9-]+",n)
        (out/(n+".png")).write_bytes(p)
    print(f"Original Orb: {v} vertices, {i//3} triangles, {d} draw, {len(joints)} bones, one original idle key")
    for q in sorted(out.iterdir()):print(q.name,q.stat().st_size,sha256(q.read_bytes()).hexdigest())

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    for key in ("model","cast_tools","output"):p.add_argument(key,type=Path)
    a=p.parse_args()
    encode(a.model,a.cast_tools,a.output)
