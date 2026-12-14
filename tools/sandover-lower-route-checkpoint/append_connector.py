"""Append original northern connector triangles without altering the proved Sandover sector."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack
import numpy as np
from pack_village_sector import Background,meshes,export
from merge_village_daylight_roof import decode

BASE='1b2c00634d74071ec83ea8df254415dfd20b5855036d1d7ba92aab47c09a1b74'
GLB='dd32a0d20a689267ebb31095e2fed624adb0b4004f84a05e4f146480bf6ea958'
ROOTS=['tfrag-normal','tfrag-dirt','tie-0','tie-1']

def extend(base,bg,limits):
    t,v,i,d=decode(base)
    assert (len(t),len(v),len(i),len(d))==(60,54670,137949,94)
    # The proved outdoor sector authored world meshes start at Z 160.89.
    # The roof and infinite water are unaffected. Only add authored triangles
    # strictly north of that start to avoid overlapping an existing triangle.
    gs,_=meshes(bg,ROOTS,np.asarray(limits,dtype='f4'))
    cleaned={}
    for key,runs in gs.items():
        filtered=[]
        for verts,ids in runs:
            ids=ids.reshape(-1,3)
            nz=verts[ids,2].max(axis=1)<160.88
            if nz.any():
                k,idx=np.unique(ids[nz],return_inverse=True)
                filtered.append((verts[k],idx.ravel()))
        if filtered:cleaned[key]=filtered
    extra,vert,idx,draw=decode(export(bg,cleaned,128))
    materials=list(t)
    remap={}
    for j,s in enumerate(extra):
        if s not in materials:materials.append(s)
        remap[j]=materials.index(s)
    nd=[(k+len(i),n,remap[tex] if tex>=0 else -1,f) for k,n,tex,f in draw]
    print(f'Northern connector: +{len(vert)} vertices, +{len(idx)//3} original triangles, +{len(materials)-len(t)} textures, +{len(nd)} draw groups.')
    assert len(materials)<=64 and len(v)+len(vert)<=60000 and len(d)+len(nd)<=128
    assert sum(len(k)-10 for k in materials)<=4*1024*1024
    assert vert[:,2].max()<160.88
    out=(pack('<4sII',b'J3DL',3,len(materials))+b''.join(materials)
       +pack('<4I',1,len(v)+len(vert),len(i)+len(idx),len(d)+len(nd))
       +v.tobytes()+vert.tobytes()+i.tobytes()+(idx+len(v)).astype('<u2').tobytes()
       +b''.join(pack('<IIiI',*q) for q in d+nd))
    tt,vv,ii,dd=decode(out)
    assert tt[:len(t)]==t and dd[:len(d)]==d
    assert np.array_equal(vv[:len(v)],v) and np.array_equal(ii[:len(i)],i)
    assert max(ii)<len(vv)
    return out

def main():
    p=ArgumentParser(description=__doc__)
    for q in ('old','glb','out'):p.add_argument(q,type=Path)
    p.add_argument('--bounds',nargs=6,type=float,default=(-172,8,85,-85,44,159))
    a=p.parse_args()
    raw=a.old.read_bytes()
    assert sha256(raw).hexdigest()==BASE
    assert sha256(a.glb.read_bytes()).hexdigest()==GLB
    new=extend(raw,Background(a.glb),np.asarray(a.bounds).reshape(2,3))
    with a.out.open('xb') as f:f.write(new)
    print(sha256(new).hexdigest())

if __name__=='__main__':main()
