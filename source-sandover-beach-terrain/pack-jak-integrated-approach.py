#!/usr/bin/env python3
"""Append bounded authored Village/Beach scenery to the live Village J3DL.

The original visible chunk, UVs, textures, draw indices, and save/collision data
are unchanged. Retail inputs and the resulting private asset are never checked in.
"""
import argparse
from collections import defaultdict
from hashlib import sha256
from pathlib import Path
from struct import pack
import numpy as np
from live_ocean_archive import decode
from pack_village_sector import Background, meshes

SCOPES = (
    (('tfrag-normal', 'tfrag-dirt'),
     ((-222,-20,-52),(112,112,245))),
    (('tie-0', 'tie-1', 'tie-2'),
     ((-174,-12,55),(-63,92,231))),
)
MAX_VERTICES = 50000
MAX_INDICES = 180000
MAX_DRAWS = 96
MAX_TEXTURE_BYTES = 8 * 1024**2
MAX_EXTRA_CHUNKS = 4

def signatures(points):
    """Sort the quantized XYZ corners; originals keep their actual float values."""
    q = np.rint(points.astype(np.float64) * 2048).astype('<i4')
    q = np.ascontiguousarray(q.reshape(-1,3,3))
    xyz = q.view(np.dtype([('x','<i4'),('y','<i4'),('z','<i4')])).reshape(-1,3)
    return np.sort(xyz,axis=1).view('V36').ravel()

def join(original, backgrounds, coast):
    textures, v, index, draws = decode(original)
    base = pack('<III',len(v),len(index),len(draws)) + v.tobytes() + index.tobytes()
    base += b''.join(pack('<IIiI',*d) for d in draws)
    # Register exact rendered geometry once, even when it occurs in both levels.
    seen=set()
    seen.update(c.tobytes() for c in signatures(v[index.reshape(-1,3),:3]))
    out_tex=list(textures)
    chunks=[]
    merged=defaultdict(list)
    def add(verts, ids, tex, flags):
        ids=np.asarray(ids).reshape(-1,3)
        keep=np.zeros(len(ids),dtype=bool)
        for k,sig in enumerate(signatures(verts[ids,:3])):
            q=sig.tobytes()
            if q not in seen:seen.add(q);keep[k]=True
        if not keep.any():return 0
        if tex is None: tid=-1
        else:
            try:tid=out_tex.index(tex)
            except ValueError:tid=len(out_tex);out_tex.append(tex)
        i=ids[keep]; ui,inv=np.unique(i,return_inverse=True)
        merged[tid,flags].append((verts[ui],inv.ravel()))
        return len(i)

    for bg,(roots,bounds) in zip(backgrounds,SCOPES,strict=True):
        gs,counts=meshes(bg,set(roots),np.asarray(bounds,dtype=np.float32))
        image={}
        kept=0
        for (tid,mode,flags),items in gs.items():
            if mode=='BLEND':continue
            if tid not in image:image[tid]=bg.texture(tid,128) if tid>=0 else None
            for verts,ids in items:kept+=add(verts,ids,image[tid],flags)
        print('Authored Village groups:',dict(counts),'nonduplicate faces:',kept)

    tx,cv,ci,cd=decode(coast)
    if len(cd)!=75 or cd[1][2]!=-1 or cd[2][2]!=-1:
        raise ValueError('expected the authored Beach pack with its original wave archive')
    # Do not import sky, sea, waves, or the private non-draw index archive.
    # Keep whole original mesh triangles from the corridor otherwise not visible in Village.
    before=sum(len(run[1])//3 for runs in merged.values() for run in runs)
    lo=np.array((-157,-10,-91));hi=np.array((-83,50,-26))
    for off,n,tid,flags in cd[3:-1]:
        if tid<0:continue
        ids=ci[off:off+n].reshape(-1,3)
        world=cv[ids,:3]
        bounded=np.all((np.max(world,axis=1)>=lo)&(np.min(world,axis=1)<=hi),axis=1)
        add(cv,ids[bounded],tx[tid],flags)
    print('Extra original Beach connector faces:',
          sum(len(run[1])//3 for runs in merged.values() for run in runs)-before)
    if not merged or sum(len(t)-10 for t in out_tex)>MAX_TEXTURE_BYTES:
        raise ValueError('missing geometry or texture budget exceeded')
    per_v,per_i,per_d=[],[],[]
    nv=ni=0
    def flush():
        nonlocal nv,ni
        if not ni:return
        chunks.append(pack('<III',nv,ni,len(per_d))+b''.join(per_v+per_i)+b''.join(pack('<IIiI',*d) for d in per_d))
        per_v.clear();per_i.clear();per_d.clear();nv=ni=0
    for (tid,flags),runs in merged.items():
        for vv,ii in runs:
            if len(vv)>MAX_VERTICES or len(ii)>MAX_INDICES:raise ValueError('original group exceeds a chunk')
            if nv+len(vv)>MAX_VERTICES or ni+len(ii)>MAX_INDICES or len(per_d)>=MAX_DRAWS:flush()
            per_v.append(vv.astype('<f4',copy=False).tobytes())
            per_i.append((ii+nv).astype('<u2').tobytes())
            if per_d and per_d[-1][2:]==(tid,flags):
                a,n,_,_=per_d.pop()
                per_d.append((a,n+len(ii),tid,flags))
            else:per_d.append((ni,len(ii),tid,flags))
            nv+=len(vv);ni+=len(ii)
    flush()
    if not 0<len(chunks)<=MAX_EXTRA_CHUNKS:raise ValueError('extra chunk budget exceeded')
    assert out_tex[:len(textures)]==textures and all(len(c)>12 for c in chunks)
    print('Base triangles',len(index)//3,'extra chunks',len(chunks),'textures',len(out_tex),
          'texture RAM',sum(len(t)-10 for t in out_tex))
    return pack('<4sII',b'J3DL',3,len(out_tex))+b''.join(out_tex)+pack('<I',len(chunks)+1)+base+b''.join(chunks)

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for name in ('base','village','beach_pack','output'):p.add_argument(name,type=Path)
    a=p.parse_args()
    village=Background(a.village)
    b=join(a.base.read_bytes(),(village,village),a.beach_pack.read_bytes())
    with a.output.open('xb') as f:f.write(b)
    print(len(b),sha256(b).hexdigest())
