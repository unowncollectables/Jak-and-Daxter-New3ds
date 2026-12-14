#!/usr/bin/env python3
"""Restore the original main Beach terrain toward the first authored Orb.

Inputs are the exact already-admitted J3DL pack and the authorized locally
extracted original beach-background GLB. The original reader is the
project's previously checkpointed pack_village_sector.py. This tool changes
neither collision, level selection, water, save data nor the original files.
Output is private derived game art, not a source checkpoint asset.
"""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack,unpack_from
from collections import Counter
import numpy as np
from pack_village_sector import Background,meshes

BASE_SHA="287e16994897c8d84d488844af742bcf046d339db9ca2790a3e3f90e22ff2563"
ORIGINAL_SHA="d9d3dc97304301c0001e762b38edfbd3174e718800382f61b76bcf4a2ceae242"
LO=np.array((-161,-5,-221),dtype=np.float32)
HI=np.array((-87,38,-140),dtype=np.float32)

def read(data):
    magic,v,n=unpack_from("<4sII",data)
    if (magic,v)!=(b"J3DL",3) or not 0<n<=128:
        raise ValueError("wrong stage texture container")
    at=12
    tex=[]
    for _ in range(n):
        w,h,f,m,s=unpack_from("<HHBBI",data,at)
        if not (8<=w<=1024 and 8<=h<=1024 and w&(w-1)==h&(h-1)==0 and
                f==4 and m==0 and s==4*w*h and at+10+s<=len(data)):
            raise ValueError("invalid original encoded texture")
        tex.append(data[at:at+10+s]);at+=10+s
    number,=unpack_from("<I",data,at);at+=4
    if not 0<number<=16:
        raise ValueError("unexpected number of native scene chunks")
    ch=[]
    for _ in range(number):
        begin=at; nv,ni,nd=unpack_from("<III",data,at);at+=12
        if not (0<nv<=60000 and 0<ni<=360000 and 0<nd<=128):
            raise ValueError("invalid native chunk budget")
        v=np.frombuffer(data,dtype="<f4",offset=at,count=nv*8).reshape(-1,8)
        at+=nv*32
        ids=np.frombuffer(data,dtype="<u2",offset=at,count=ni)
        at+=ni*2
        if not np.isfinite(v).all() or len(ids) and int(ids.max())>=nv:
            raise ValueError("invalid native vertex/index")
        draws=[]
        for _ in range(nd):
            i,num,m,f=unpack_from("<IIiI",data,at);at+=16
            if i+num>ni or num%3 or not -1<=m<len(tex):
                raise ValueError("invalid native draw")
            draws.append((i,num,m,f))
        ch.append((data[begin:at],v,ids,draws))
    if at!=len(data):
        raise ValueError("trailing bytes beyond native scene")
    return tex,ch

def intersect(tris):
    return np.all((tris.max(axis=1)>=LO)&(tris.min(axis=1)<=HI),axis=1)

def key(t):
    # Match the same authored positions despite sub-millimeter Float32
    # packing variation. Winding, UV, and tint in new data stay untouched.
    return tuple(sorted(map(tuple,np.rint(t*2000).astype(np.int64))))

def append(base,bg):
    textures,chunks=read(base)
    seen=set()
    for _,v,i,ds in chunks:
        for s,n,m,_ in ds:
            if m<0 or not n:
                continue
            t=v[i[s:s+n].reshape(-1,3),:3]
            seen.update(key(x) for x in t[intersect(t)])
    for root in bg.g['scenes'][bg.g.get('scene',0)]['nodes']:
        name=bg.g['nodes'][root]['name']
        if not name.startswith('beach-'):
            raise ValueError("unexpected original Beach background layer")
        bg.g['nodes'][root]['name']='village1-'+name[6:]
    gs,layers=meshes(bg,['tfrag-normal','tie-0','shrub-0'],np.array([LO,HI],dtype='f4'))
    assert layers.keys()=={'tfrag-normal','tie-0','shrub-0'}
    material={}
    verts=[]
    indices=[]
    draws=[]
    counts=Counter()
    nv=ni=0
    for k,runs in sorted(gs.items(),key=lambda kv:(kv[0][1]=='MASK',kv[0][0],kv[0][2])):
        iid,mode,wrap=k
        if iid<0 or mode not in ('MASK','OPAQUE'):
            raise ValueError("not original solid or cutout scenery")
        candidates=[]
        for v,i in runs:
            for tri in i.reshape(-1,3):
                xyz=v[tri,:3]; h=key(xyz)
                if h in seen or len(set(h))!=3:
                    continue
                seen.add(h)
                candidates.append(v[tri])
        if not candidates:
            continue
        v=np.ascontiguousarray(np.vstack(candidates),dtype="<f4")
        flat,idx=np.unique(v.view("V32").ravel(),return_inverse=True)
        v=flat.view("<f4").reshape(-1,8)
        if iid not in material:
            img=bg.texture(iid,128)
            if img not in textures:
                textures.append(img)
            material[iid]=textures.index(img)
        cutoff=0
        if mode=='MASK':
            cutoffs={j.get('alphaCutoff',.5) for mi,j in enumerate(bg.g['materials']) if bg.material(mi)==k}
            if len(cutoffs)!=1:
                raise ValueError("no unique original alpha cutoff")
            cutoff255=255*next(iter(cutoffs))
            if abs(cutoff255-round(cutoff255))>1e-4:
                raise ValueError("cutoff is not encoded in original UNORM8")
            cutoff=min(255,2*int(round(cutoff255)))
        # C3D renderer uses GPU_GREATER. Current image encoder doubles PS2 alpha.
        # Skip the alpha test only if every texel passes it already.
        alpha=textures[material[iid]][10::4]
        flags=wrap if not cutoff or min(alpha)>=cutoff else wrap|4|((cutoff-1)<<8)
        draws.append((ni,len(idx),material[iid],flags))
        verts.append(v.tobytes())
        indices.append(np.asarray(idx+nv,dtype="<u2").tobytes())
        nv+=len(v);ni+=len(idx)
        counts['masked' if flags&4 else 'all_texels_pass']+=len(idx)//3
    if not (0<nv<38000 and 0<ni<=43500 and ni%3==0 and 1<=len(draws)<=48 and
            len(textures)<=128 and sum(len(t)-10 for t in textures)<=10*1024*1024):
        raise ValueError("new authored seam exceeds conservative scene budget")
    payload=pack("<III",nv,ni,len(draws))+b''.join(verts+indices)+b''.join(pack("<IIiI",*d) for d in draws)
    new=pack("<4sII",b"J3DL",3,len(textures))+b''.join(textures)+pack("<I",len(chunks)+1)
    new+=b''.join(c[0] for c in chunks)+payload
    tex0,ch0=read(base)
    tex1,ch1=read(new)
    if tex1[:len(tex0)]!=tex0 or [c[0] for c in ch1[:-1]]!=[c[0] for c in ch0]:
        raise AssertionError("changed pre-existing scene textures or chunks")
    print("Original Beach corridor addition",dict(layers),"unique triangles",ni//3,"new vertices",nv,"new draws",len(draws),
          "additional textures",len(tex1)-len(tex0),"source cutout outcomes",dict(counts),flush=True)
    return new

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    p.add_argument("qualified_beach_j3dl",type=Path)
    p.add_argument("original_beach_background_glb",type=Path)
    p.add_argument("new_local_beach_j3dl",type=Path)
    q=p.parse_args()
    base=q.qualified_beach_j3dl.read_bytes()
    original=q.original_beach_background_glb
    if sha256(base).hexdigest()!=BASE_SHA or sha256(original.read_bytes()).hexdigest()!=ORIGINAL_SHA:
        raise SystemExit("Wrong private original or cumulative Beach baseline.")
    result=append(base,Background(original))
    with q.new_local_beach_j3dl.open("xb") as f:
        f.write(result)
    print(len(result),sha256(result).hexdigest(),flush=True)
