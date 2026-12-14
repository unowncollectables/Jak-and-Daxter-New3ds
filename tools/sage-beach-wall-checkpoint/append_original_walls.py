"""Restore two original Beach wall areas before the existing collector suffix."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
import sys
from struct import pack
from collections import defaultdict

import numpy as np
HERE=Path(__file__).resolve().parent
for p in (HERE.parent,HERE.parent/"sage-native-beach-layers-checkpoint",HERE.parent/"sage-native-beach-layers"):
    if (p/"merge_scene_e_beach_layers.py").is_file():
        sys.path.insert(0,str(p));break
from merge_scene_e_beach_layers import decode
for p in (HERE.parents[2],HERE.parent/"village-sector-checkpoint",HERE.parent/"village-sector"):
    if (p/"pack_village_sector.py").is_file():
        sys.path.insert(0,str(p));break
from pack_village_sector import Background

STAGE_SHA="2628ad09f4717fa03b8f1af8ece3434311bf0ed80d3b90ef67234b8029f7b678"
GLB_SHA="d9d3dc97304301c0001e762b38edfbd3174e718800382f61b76bcf4a2ceae242"
BASE_DRAWS=58
# Local world bounds around the upper original wall ray hit and lower lip.
# Preserve entire original faces; only select intersecting face triangles.
BOUNDS=[
    (np.array([-244,8,-596]),np.array([-175,83,-541])),
    (np.array([-219,-8,-533]),np.array([-167,29,-478])),
]
AIDS=("wall","cliff","boulder")

def tri_keys(pp):
    v=np.rint(pp*64).astype(np.int32)
    return (tuple(sorted(map(tuple,a))) for a in v)

def merge(original,b):
    assert sha256(original).hexdigest()==STAGE_SHA
    tx,v,ids,d=decode(original)
    assert len(d)==68
    tex={t:i for i,t in enumerate(tx)}
    used=set(tri_keys(v[ids[d[2][0]:d[58][0]].reshape(-1,3),:3]))
    groups=defaultdict(list)
    for root in b.g["scenes"][0]["nodes"]:
        node=b.g["nodes"][root]
        if node.get("name")!="beach-tie-0":continue
        for j in node["children"]:
            c=b.g["nodes"][j]
            if not ("mesh" in c and c["name"].lower().startswith(AIDS)):continue
            M=np.asarray(c.get("matrix",np.eye(4).ravel()),np.float32).reshape(4,4).T
            for g in b.g["meshes"][c["mesh"]]["primitives"]:
                a=g["attributes"]
                x=b.array(a["POSITION"])
                idx=b.array(g["indices"]).reshape(-1,3)
                pos=x@M[:3,:3].T+M[:3,3]
                t=pos[idx]
                low,high=t.min(1),t.max(1)
                sel=np.logical_or.reduce([np.all((high>=l)&(low<=h),axis=1) for l,h in BOUNDS])
                q=idx[sel]
                if not len(q):continue
                mask=[]
                for k in tri_keys(pos[q]):
                    mask.append(k not in used)
                    used.add(k)
                q=q[mask]
                if not len(q):continue
                k,i=np.unique(q,return_inverse=True)
                uv=b.array(a["TEXCOORD_0"])[k]
                color=b.array(a["COLOR_0"])[k,:3].clip(0,1)
                material,mode,flags=b.material(g["material"])
                assert material>=0 and mode in ("MASK","OPAQUE")
                m=b.texture(material,128)
                if m not in tex:
                    tex[m]=len(tx);tx.append(m)
                groups[(tex[m],flags)].append((np.concatenate((pos[k],uv,color),axis=1).astype("<f4"),i.reshape(-1)))
    dp=len(d)
    nv,ni=len(v),len(ids)
    split=d[BASE_DRAWS][0]
    outv=[v.tobytes()];outi=[ids[:split].tobytes()]
    moved=[];nc=split
    for (texid,flags),entries in sorted(groups.items()):
        begin=nc
        for vs,idx in entries:
            assert nv+len(vs)<60000
            outv.append(vs.tobytes());outi.append((idx+nv).astype("<u2").tobytes())
            nv+=len(vs);nc+=len(idx)
        moved.append((begin,nc-begin,texid,flags))
    outi.append(ids[split:].tobytes())
    base_count=BASE_DRAWS+len(moved)
    extra=nc-split
    new_count=dp+len(moved)
    assert 0<extra and len(tx)<=64 and nv<=60000 and ni+extra<=360000 and new_count<=128
    assert sum(len(t)-10 for t in tx)<4*1024*1024
    d2=d[:BASE_DRAWS]+moved+[(a+extra,n,t,f) for a,n,t,f in d[BASE_DRAWS:]]
    out=pack("<4sII",b"J3DL",3,len(tx))+b"".join(tx)+pack("<4I",1,nv,ni+extra,len(d2))
    out+=b"".join(outv+outi)+b"".join(pack("<IIiI",*a) for a in d2)
    _,vo,io,do=decode(out)
    assert vo[:len(v)].tobytes()==v.tobytes() and io[:split].tobytes()==ids[:split].tobytes()
    assert io[nc:].tobytes()==ids[split:].tobytes()
    assert do[:BASE_DRAWS]==d[:BASE_DRAWS] and len(d2)==new_count
    return out,base_count,new_count,extra//3,nv-len(v)

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    for k in ("stage","glb","output"):p.add_argument(k,type=Path)
    a=p.parse_args()
    assert sha256(a.glb.read_bytes()).hexdigest()==GLB_SHA
    b,plain,total,tri,verts=merge(a.stage.read_bytes(),Background(a.glb))
    with a.output.open("xb") as f:f.write(b)
    print("Draw counts",plain,total,"Wall triangles",tri,"new vertices",verts,"size",len(b),"SHA",sha256(b).hexdigest())
