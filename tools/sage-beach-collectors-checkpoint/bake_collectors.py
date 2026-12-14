"""Restore authentic prop geometry for the original Scene E Beach shot.

Input original private stage, matching OpenGOAL extracted prop GLBs, and the
actual Beach entity list. No input or output game assets are bundled.
"""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack
import json,sys
import numpy as np

HERE=Path(__file__).resolve().parent
for loc in (HERE.parent, HERE.parent/"sage-native-beach-layers-checkpoint", HERE.parent/"sage-native-beach-layers"):
    if (loc/"merge_scene_e_beach_layers.py").is_file():
        sys.path.insert(0,str(loc));break
from merge_scene_e_beach_layers import decode
for loc in (HERE.parents[2], HERE.parent/"village-sector-checkpoint", HERE.parent/"village-sector"):
    if (loc/"pack_village_sector.py").is_file():
        sys.path.insert(0,str(loc));break
from pack_village_sector import Background,DIM
DIM["MAT4"]=16
NAMES={
    "ecoventrock":{f"ecoventrock-{i}" for i in range(3,8)},
    "harvester":{f"harvester-{i}" for i in range(87,92)},
}
HASHES={
    "stage":"5633c44d4377888dc3cee9eb71c28db366a157e144b5be853a8e09ba03e657c7",
    "actors":"e7c062353bc4a49e5436f5b6c4309cdd40891b365886598db14b7e3c2b238fec",
    "ecoventrock":"6267afe3fee4e594ba07155a3a89d85bf6cf42fd55a2f773a54c5ef4eac1fa3f",
    "harvester":"43ae8ab161c3477d66c9e002b50950b1fcfa8e74b8e61386f17119db7fb30bba",
}
ANIM={"ecoventrock":None,"harvester":"harvester-inflate"}

def matrix(q):
    x,y,z,w=np.asarray(q,dtype=float)
    assert abs(x*x+y*y+z*z+w*w-1)<0.01
    x,y,z,w=np.array([x,y,z,w])/np.linalg.norm([x,y,z,w])
    return np.array([[1-2*(y*y+z*z),2*(x*y-z*w),2*(x*z+y*w)],
                      [2*(x*y+z*w),1-2*(x*x+z*z),2*(y*z-x*w)],
                      [2*(x*z-y*w),2*(y*z+x*w),1-2*(x*x+y*y)]])

def mat4(a):
    return np.asarray(a,dtype=float).reshape(4,4).T

def pose(b,key):
    n=b.g["nodes"]
    s=b.g["skins"][n[0]["skin"]]
    inds=s["joints"]
    channel={}
    if key is not None:
        a,=[i for i in b.g["animations"] if i["name"]==key]
        for c in a["channels"]:
            t=c["target"]; x=a["samplers"][c["sampler"]]
            assert abs(float(b.array(x["input"])[0,0]))<1e-7
            channel.setdefault(t["node"],{})[t["path"]]=b.array(x["output"])[0]
    parents={target:i for i,node in enumerate(n) for target in node.get("children",[])}
    def world(i):
        if i in channel:
            c=channel[i]
            assert set(c)=={"translation","rotation","scale"}
            m=np.eye(4);m[:3,:3]=matrix(c["rotation"])*c["scale"];m[:3,3]=c["translation"]
        else:
            m=mat4(n[i].get("matrix",np.eye(4).ravel()))
        return world(parents[i])@m if i in parents else m
    transforms=np.stack([world(i)@mat4(q) for i,q in zip(inds,b.array(s["inverseBindMatrices"]))])
    assert np.isfinite(transforms).all()
    return transforms

def prop_draws(b,key,objects,texture_map,add_tex):
    out=[]
    skin=pose(b,ANIM[key])
    for prim in b.g["meshes"][0]["primitives"]:
        a=prim["attributes"]
        assert prim["mode"]==4
        old=b.array(prim["indices"]).reshape(-1)
        rank,index=np.unique(old,return_inverse=True)
        xyz=b.array(a["POSITION"])[rank]
        joints=b.array(a["JOINTS_0"])[rank]
        w=b.array(a["WEIGHTS_0"])[rank]
        assert np.allclose(w.sum(1),1,atol=1e-4) and joints.max()<len(skin)
        ph=np.column_stack([xyz,np.ones(len(xyz))])
        p=(np.einsum("vkij,vj->vki",skin[joints],ph)*w[:,:,None]).sum(1)
        assert np.max(np.abs(p[:,:3]))<30 and np.allclose(p[:,3],1,atol=.001)
        uv=b.array(a["TEXCOORD_0"])[rank]
        c=b.array(a["COLOR_0"])[rank,:3].clip(0,1)
        tid,mode,flags=b.material(prim["material"])
        assert tid>=0 and mode in ("MASK","OPAQUE")
        if tid not in texture_map:
            texture_map[tid]=add_tex(b.texture(tid,128))
        for o in objects:
            trans=np.asarray(o["trans"][:3]);rot=matrix(o["quat"])
            scale=np.asarray(o["lump"].get("scale",[1,1,1])[:3])
            assert np.all((scale>0)&(scale<=4)) and np.max(np.abs(trans))<3000
            v=np.concatenate([((p[:,:3]*scale)@rot.T)+trans,uv,c],axis=1).astype("<f4")
            out.append((texture_map[tid],flags,v,index))
    return out

def append(stage,glib,entities):
    assert sha256(stage).hexdigest()==HASHES["stage"]
    tx,v,ix,d=decode(stage)
    nv,ni=len(v),len(ix)
    n0=len(d)
    raw=entities.read_bytes()
    assert sha256(raw).hexdigest()==HASHES['actors']
    actual=json.loads(raw)
    instances={(o["etype"],o["lump"]["name"]):o for o in actual if "name" in o.get("lump",{}) and o["etype"] in NAMES}
    verts=[v.tobytes()]; indices=[ix.tobytes()]
    texids={t:i for i,t in enumerate(tx)}
    def add(t):
        if t not in texids:
            texids[t]=len(tx);tx.append(t)
        return texids[t]
    proof=[]
    for key,names in NAMES.items():
        objs=[instances[key,n] for n in sorted(names)]
        assert len({o['aid'] for o in objs})==5
        proof.extend((o["aid"],o["lump"]["name"],o["trans"][:3]) for o in objs)
        model=glib/(key+"-lod0.glb")
        assert sha256(model.read_bytes()).hexdigest()==HASHES[key]
        got=prop_draws(Background(model),key,objs,{},add)
        for m,flags,new,j in got:
            assert nv+len(new)<60000 and len(j)%3==0
            verts.append(new.tobytes())
            indices.append((j+nv).astype('<u2').tobytes())
            if len(d)>n0 and d[-1][2:]==(m,flags):
                first,n,_,_=d[-1];d[-1]=(first,n+len(j),m,flags)
            else:d.append((ni,len(j),m,flags))
            nv+=len(new);ni+=len(j)
    assert len(tx)<=64 and sum(len(t)-10 for t in tx)<4*1024*1024
    assert nv<=60000 and ni<=360000 and len(d)<=128
    out=pack("<4sII",b"J3DL",3,len(tx))+b"".join(tx)+pack("<4I",1,nv,ni,len(d))
    out+=b"".join(verts+indices)+b"".join(pack("<IIiI",*dd) for dd in d)
    _,v2,i2,d2=decode(out)
    assert v2[:len(v)].tobytes()==v.tobytes() and i2[:len(ix)].tobytes()==ix.tobytes()
    assert d2[:n0]==d[:n0]
    return out,n0,len(d),proof

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    for key in ("stage","models","actors","destination"):p.add_argument(key,type=Path)
    a=p.parse_args()
    b,old,new,proof=append(a.stage.read_bytes(),a.models,a.actors)
    with a.destination.open("xb") as f:f.write(b)
    print("original props",proof,"native draw count",old,new,"bytes",len(b),"sha256",sha256(b).hexdigest())
