#!/usr/bin/env python3
"""Add a bounded patch of missing original static scenery to the private title stage.

The 64864 map was cropped for the later story camera, not the original title
camera. Keep all existing authored draw packets and textures; add only exact
source triangles not yet admitted to the title shoreline. This does not
modify gameplay, original files, sky, water, logo, or camera.
"""
import argparse
from collections import defaultdict
from hashlib import sha256
from pathlib import Path
from struct import pack
import sys
import numpy as np

CHECKPOINT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(CHECKPOINT/"source-authored-geyser-background"))
from pack_village_sector import Background,meshes  # noqa: E402
import importlib.util  # noqa: E402

BASE="ff455fa48a743e41e78572c202971f51bd5345885433ee9c29b833a61b36db51"
ORIGINAL="dd32a0d20a689267ebb31095e2fed624adb0b4004f84a05e4f146480bf6ea958"
BOUNDS=np.array([[-232,-26,50],[-40,108,332]],dtype="<f4")
TITLE_SCENERY=0x02000000

def key(t):
    return tuple(sorted(map(tuple,np.rint(t*2000.).astype(np.int64))))

def containers():
    t=Path(__file__).with_name("build-owner-title-coast.py")
    spec=importlib.util.spec_from_file_location("coast_stage",t)
    mod=importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod.reader()

def serialize(textures,chunks):
    return (pack("<4sII",b"J3DL",3,len(textures))+b"".join(textures)+pack("<I",len(chunks))+
        b"".join(pack("<III",len(v),len(ix),len(ds))+v.tobytes()+ix.tobytes()+
                 b"".join(pack("<IIiI",*dr) for dr in ds) for v,ix,ds in chunks))

def build(raw,original):
    if sha256(raw).hexdigest()!=BASE or sha256(original.read_bytes()).hexdigest()!=ORIGINAL:
        raise ValueError("not the exact private title coast and original Village GLB")
    read=containers()
    textures,chunks=read(raw)
    num_tex,num_chunks=len(textures),len(chunks)
    by_data={t:i for i,t in reversed(list(enumerate(textures)))}
    seen=set()
    for v,ix,draws in chunks:
        for s,n,m,f in draws:
            if m<0 or f&(0x20000000|0x04000000):
                continue
            t=v[ix[s:s+n].reshape(-1,3),:3]
            inside=np.all((t.max(axis=1)>=BOUNDS[0])&(t.min(axis=1)<=BOUNDS[1]),axis=1)
            seen.update(key(row) for row in t[inside])
    g=Background(original)
    groups,_=meshes(g,["tie-0"],BOUNDS)
    verts=[]; indices=[]; draws=[]; count=defaultdict(int)
    nv=ni=0
    for material,runs in sorted(groups.items()):
        iid,mode,wrap=material
        if mode=="BLEND": # This change is only the solid landscape.
            continue
        selected=[]
        for v,ix in runs:
            for i in ix.reshape(-1,3):
                stamp=key(v[i,:3])
                if stamp in seen or len(set(stamp))!=3:
                    continue
                seen.add(stamp)
                selected.append(v[i])
        if not selected:
            continue
        flat=np.ascontiguousarray(np.vstack(selected),dtype="<f4")
        compact,idx=np.unique(flat.view("V32").ravel(),return_inverse=True)
        v=compact.view("<f4").reshape(-1,8)
        if nv+len(v)>60000 or ni+len(idx)>160000:
            raise ValueError("title scenery upload would be too large")
        flags=wrap|TITLE_SCENERY
        tex_id=-1
        if iid>=0:
            tex=g.texture(iid,128)
            if tex not in by_data:
                by_data[tex]=len(textures)
                textures.append(tex)
            tex_id=by_data[tex]
        if mode=="MASK":
            cutoffs={mt.get("alphaCutoff",.5) for i,mt in enumerate(g.g["materials"]) if g.material(i)==material}
            if tex_id<0 or len(cutoffs)!=1:
                raise ValueError("ambiguous material cutout")
            cutoff=min(255,2*round(255*next(iter(cutoffs))))
            if cutoff and min(textures[tex_id][10::4])<cutoff:
                flags|=4|((cutoff-1)<<8)
        draws.append((ni,len(idx),tex_id,flags))
        verts.append(v)
        indices.append((idx+nv).astype("<u2"))
        nv+=len(v); ni+=len(idx)
        count[mode]+=len(idx)//3
    if not (0<nv<=60000 and 0<ni<=160000 and 0<len(draws)<=128 and
            len(textures)<=256 and sum(len(t)-10 for t in textures)<=6*1024*1024):
        raise ValueError("title scenery exceeds the validated packet budget")
    scene=serialize(textures,[*chunks,(np.vstack(verts),np.concatenate(indices),draws)])
    after_textures,after_chunks=read(scene)
    if serialize(after_textures[:num_tex],after_chunks[:num_chunks])!=raw:
        raise ValueError("existing title art was modified")
    print(f"Added {nv} original vertices, {ni//3} triangles, {len(draws)} draws, "
          f"{len(textures)-num_tex} textures ({dict(count)})")
    return scene

if __name__=="__main__":
    cli=argparse.ArgumentParser(description=__doc__)
    for n in ("base_title_coast","original_village_glb","new_private_stage"):
        cli.add_argument(n,type=Path)
    a=cli.parse_args()
    data=build(a.base_title_coast.read_bytes(),a.original_village_glb)
    with a.new_private_stage.open("xb") as f:
        f.write(data)
    print(f"{len(data)} bytes, SHA-256 {sha256(data).hexdigest()}")
