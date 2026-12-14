"""Append original visual TIE fragments along the last coastal approach.

Retains the source terrain and both rendered bridges. This does not
synthesize collision, activate levels or relocate the player.
"""
import argparse
from hashlib import sha256
from pathlib import Path
from struct import pack
import numpy as np
from pack_village_sector import Background, meshes
from live_ocean_archive import decode

BASE="edea1e5e3c7211c1f9175dddb41d94e63a6258a719629feda0b6f6ad2d0552c6"
BOUNDS=((-111,5,-8),(-94,15,15))


def key(a,b,c):
    return min((a,b,c),(b,c,a),(c,a,b))


def append(base,bg):
    if sha256(base).hexdigest()!=BASE:
        raise ValueError("Expected exact native bridge/terrain stage")
    t,v,i,d=decode(base)
    g,c=meshes(bg,["tie-0"],np.asarray(BOUNDS,dtype='f4'))
    groups=[]; cache={}
    for (m,mode,f),runs in g.items():
        if m<0 or mode=="BLEND": raise ValueError("Expected opaque Village approach TIE scenery")
        if m not in cache:cache[m]=bg.texture(m,128)
        mat=t.index(cache[m])
        slot=next((j for j,(_,_,p,q) in enumerate(d) if j>=9 and p==mat and q==f),None)
        if slot is None:raise ValueError("Original scenery needs an unbudgeted draw")
        groups.extend((slot,a,b) for a,b in runs)
    allv=np.ascontiguousarray(np.vstack([v]+[a for _,a,_ in groups]),dtype='<f4')
    u,inv=np.unique(allv.view('V32').ravel(),return_inverse=True)
    finalv=u.view('<f4').reshape(-1,8)
    assert np.array_equal(allv.view('V32'),finalv[inv].view('V32'))
    assert len(finalv)<=60000
    ii=inv[:len(v)][i].astype('<u2')
    extras={};seen={}
    for s,(o,n,m,f) in enumerate(d):
        k=m,f
        seen.setdefault(k,set()).update(key(*map(int,q)) for q in ii[o:o+n].reshape(-1,3))
        extras[s]=[]
    cursor=len(v)
    for s,a,j in groups:
        k=d[s][2:]
        idx=inv[cursor:cursor+len(a)][j].reshape(-1,3)
        cursor+=len(a)
        keep=[]
        for q in idx:
            qs=tuple(map(int,q))
            sk=key(*qs)
            if sk not in seen[k]:
                seen[k].add(sk)
                keep.append(qs)
        if keep:extras[s].append(np.asarray(keep,dtype='<u2').ravel())
    outd=[]; outi=[]; cursor=0
    for s,(o,n,m,f) in enumerate(d):
        j=np.concatenate([ii[o:o+n]]+extras[s])
        assert np.array_equal(finalv[j[:n]].view('V32'),v[i[o:o+n]].view('V32'))
        outi.append(j)
        outd.append((cursor,len(j),m,f))
        cursor+=len(j)
    allix=np.concatenate(outi)
    assert len(allix)<=360000
    data=pack('<4sII',b'J3DL',3,len(t))+b''.join(t)+pack('<4I',1,len(finalv),len(allix),len(outd))
    data+=finalv.tobytes()+allix.tobytes()+b''.join(pack('<IIiI',*q) for q in outd)
    print('Exact original TIE fragments appended:',(len(allix)-len(i))//3,
          'total vertices',len(finalv),'draws',len(outd),'textures',len(t))
    return data

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for n in ('village','original_glb','output'):p.add_argument(n,type=Path)
    a=p.parse_args()
    data=append(a.village.read_bytes(),Background(a.original_glb))
    with a.output.open('xb') as f:f.write(data)
    print(len(data),sha256(data).hexdigest())
