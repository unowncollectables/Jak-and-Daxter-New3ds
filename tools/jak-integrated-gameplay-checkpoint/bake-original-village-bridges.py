"""Rest-pose visual witness for the two authored Sandover rope bridges.

Skins the original art with the authored spring-rest chain and placement.
This is not the spring simulation, dynamic collision, or a release asset.
"""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack
import json
import gzip
import re
import numpy as np
from live_ocean_archive import decode
from pack_village_sector import Background, DIM

BASE="c5a9020269de856cd7f9d452213829e9025705f5080e798fc2866f0da23446fb"
NAMES={"ropebridge-4","ropebridge-5"}
DIM["MAT4"]=16


def rest(source):
    _,marker,after=source.partition("(define *ropebridge-32-rest-state*")
    if not marker:
        raise ValueError("Original bridge rest state not found")
    block=after.split("(define ",1)[0]
    q=[dict(re.findall(r":([xyzw])\s+([-+]?[0-9.]+)",s))
       for s in re.findall(r"\(new 'static 'vector([^)]*)\)",block)]
    if len(q)!=16 or len(q[0])!=4:
        raise ValueError("Unexpected 16-board rest state")
    y=np.asarray([0.]+[float(t.get("x","0"))/4096 for t in q])
    z=np.asarray([0.]+[float(t["y"])/4096 for t in q])
    assert z[-1]==32 and np.all(np.diff(z)>1.99) and y.min()<-1.
    return np.column_stack((np.zeros(17),y,z))


def quaternion_matrix(q):
    x,y,z,w=np.asarray(q,dtype=float)
    assert abs(x*x+y*y+z*z+w*w-1.)<2e-6
    return np.array([[1-2*(y*y+z*z),2*(x*y-z*w),2*(x*z+y*w)],
                     [2*(x*y+z*w),1-2*(x*x+z*z),2*(y*z-x*w)],
                     [2*(x*z-y*w),2*(y*z+x*w),1-2*(x*x+y*y)]])


def joints(rope):
    mats=np.repeat(np.eye(4)[None,:,:],20,axis=0)
    mats[2,2,3]=-2.
    for i in range(17):
        t=0. if i==16 else -np.arctan2(rope[i+1,1]-rope[i,1],rope[i+1,2]-rope[i,2])
        c,s=np.cos(t),np.sin(t)
        mats[i+3,1:3,1:3]=[[c,-s],[s,c]]
        mats[i+3,:3,3]=rope[i]
    return mats


def bake(base,bg,actors,rest_src):
    if sha256(base).hexdigest()!=BASE:
        raise ValueError("Unknown exact Village approach")
    tx,v,i,d=decode(base)
    if (len(tx),len(v),len(i),len(d))!=(62,55955,192093,126):
        raise ValueError("Unknown approach mesh layout")
    src=rest(rest_src)
    placements=[a for a in actors if a.get("etype")=="ropebridge" and
                a["lump"].get("name") in NAMES]
    assert len(placements)==2 and {a["lump"]["name"] for a in placements}==NAMES
    assert all(a["lump"]["scale"]==[1.,1.,1.,1.] and not a["lump"].get("art-name") for a in placements)
    skin=bg.g["skins"][0]
    assert [bg.g["nodes"][j]["name"] for j in skin["joints"]]==[
        "align","prejoint","head",*(f"board{k}" for k in range(1,18))]
    inv=bg.array(skin["inverseBindMatrices"]).reshape((20,4,4)).transpose(0,2,1)
    jmat=joints(src)@inv
    out_t=list(tx); pieces=[]; indices=[]; refs=[]
    n=len(v); at=len(i)
    for prim in bg.g["meshes"][0]["primitives"]:
        assert prim["mode"]==4
        b=prim["attributes"]
        ids, local=np.unique(bg.array(prim["indices"]).ravel(),return_inverse=True)
        pos=bg.array(b["POSITION"])[ids]
        w=bg.array(b["WEIGHTS_0"])[ids]
        j=bg.array(b["JOINTS_0"])[ids]
        assert np.allclose(w.sum(axis=1),1) and j[w>0].max()<20
        j=np.where(w>0,j,0)
        h=np.column_stack((pos,np.ones(len(ids))))
        local_xyz=(np.einsum("vjik,vk->vji",jmat[j],h)[:,:,:3]*w[:,:,None]).sum(axis=1)
        uv=bg.array(b["TEXCOORD_0"])[ids]
        colors=bg.array(b["COLOR_0"])[ids,:3]
        tex,mode,sampler=bg.material(prim["material"])
        assert tex>=0 and mode=="MASK"
        image=bg.texture(tex,128)
        if image not in out_t:out_t.append(image)
        start=at
        for a in placements:
            r=quaternion_matrix(a["quat"]); center=np.array(a["trans"][:3])
            xyz=(local_xyz-np.array([0,0,16.])) @ r.T+center
            deck=src[[0,16]]-np.array([0,0,16.])
            deck=deck @ r.T+center
            assert np.isfinite(xyz).all()
            print(a["lump"]["name"],"deck anchors",np.round(deck,3).tolist())
            new=np.ascontiguousarray(np.column_stack([xyz,uv,colors]),dtype="<f4")
            indices.append((local+n).astype("<u2"));pieces.append(new)
            n+=len(new);at+=len(local)
        # The live scene loader rejects low alpha-test flags. The two
        # decoded original bridge textures are fully opaque, so alpha>0
        # and alpha disabled yield exactly the same fragments here.
        assert all(x==255 for x in image[10::4])
        refs.append((start,at-start,out_t.index(image),sampler))
    assert len(out_t)<=64 and len(d)+len(refs)<=128 and n<=60000 and at<=360000
    rr=np.concatenate([v]+pieces)
    ix=np.concatenate([i]+indices)
    dd=list(d)+refs
    # Release one draw slot without dropping any authored geometry.
    # Merge one matching wrap-state group into an existing opaque draw.
    moved=dd[-1]
    assert all(x==255 for x in out_t[moved[2]][10::4])
    eligible=[k for k,(o,c,t,f) in enumerate(d) if t==moved[2] and f==0 and k>=9]
    assert len(eligible)==1 and moved[:2]==(len(ix)-moved[1],1080)
    k=eligible[0]; off,count,m,f=dd[k]; after=off+count
    tail=ix[moved[0]:]
    ix=np.concatenate((ix[:after],tail,ix[after:moved[0]]))
    dd[k]=(off,count+len(tail),m,f)
    dd[k+1:-1]=[(a+len(tail),b,c,e) for a,b,c,e in dd[k+1:-1]]
    dd.pop()
    assert len(dd)<128
    for (o,c,t,f),(oo,cc,tt,ff) in zip(d,dd):
        assert (t,f)==(tt,ff) and cc>=c and np.array_equal(i[o:o+c],ix[oo:oo+c])
    out=pack("<4sII",b"J3DL",3,len(out_t))+b"".join(out_t)+pack("<4I",1,n,at,len(dd))
    out+=rr.tobytes()+ix.tobytes()+b"".join(pack("<IIiI",*q) for q in dd)
    tt,vv,ii,dd0=decode(out)
    assert tt[:len(tx)]==tx and np.array_equal(vv[:len(v)],v) and np.array_equal(ii,ix) and dd0==dd
    print(f"{n-len(v)} bridge vertices; {(at-len(i))//3} original posed triangles; {len(out_t)} textures; {len(dd)} draws")
    return out

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    for k in ("approach","bridge_glb","village_actors","ropebridge_source","out"):
        p.add_argument(k,type=Path)
    a=p.parse_args()
    raw=a.approach.read_bytes()
    if a.approach.suffix==".gz":raw=gzip.decompress(raw)
    b=bake(raw,Background(a.bridge_glb),json.loads(a.village_actors.read_text()),a.ropebridge_source.read_text())
    with a.out.open("xb") as f:f.write(b)
    print(len(b),sha256(b).hexdigest())
