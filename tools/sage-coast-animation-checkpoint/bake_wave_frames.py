"""Bake immutable original Scene E wave samples for the exact cutaway only."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack
import sys
import numpy as np

HERE=Path(__file__).resolve().parent
for p in (HERE.parent/"coast-wave-join",HERE.parent/"sage-coast-wave-join-checkpoint"):
    if (p/"combine_wave_and_shore.py").is_file():
        sys.path.insert(0,str(p));break
from combine_wave_and_shore import stable_identical,SHORE_SHA,WAVE_SHA,decode
from bake_near_wave_stage import mesh,NEAR

ART0,ART1,STEP=1160,1312,4
PHASES=[min(k,ART1) for k in range(ART0,ART0+256,STEP)]
LOD_STEP=4 # original 3 m grid; retain every fourth sample
SLOT=2048
IDX_MARKER=0x48000
ARCHIVE=0x24000
ND=82

def decimate(iw):
    fine=iw.reshape(len(NEAR),32,32,6)
    a=fine[:,::LOD_STEP,::LOD_STEP,0]
    b=fine[:,::LOD_STEP,LOD_STEP-1::LOD_STEP,2]
    c=fine[:,LOD_STEP-1::LOD_STEP,::LOD_STEP,1]
    d=fine[:,LOD_STEP-1::LOD_STEP,LOD_STEP-1::LOD_STEP,3]
    return np.stack((a,c,b,d,b,c),axis=-1).ravel()

def bake(stage,waves,frozen=False):
    assert sha256(stage).hexdigest()==SHORE_SHA
    assert sha256(waves).hexdigest()==WAVE_SHA
    tex,v,ix,d=decode(stage)
    assert (len(v),len(ix),len(d),d[1])==(58551,134526,81,(12,12012,-1,0))
    ov,oi=stable_identical(v,ix)
    assert len(ov)==52850
    all_vertices=[ov]
    phases=np.zeros((len(PHASES),SLOT),dtype="<u2")
    lookup={p.tobytes():j for j,p in enumerate(ov)}
    count=len(ov)
    for row,frame in enumerate(PHASES):
        far,water,iw=mesh(ov,oi[12:12024],waves,(ART0 if frozen else frame)*2)
        near=decimate(iw)
        assert len(near)==1152 and len(far)==11994
        chosen,reverse=np.unique(near,return_inverse=True)
        new_indices=[]
        for p in water[chosen]:
            k=p.tobytes()
            if k not in lookup:
                lookup[k]=count;count+=1
                all_vertices.append(p[None,:])
            new_indices.append(lookup[k])
        assert count<=60000,count
        phases[row,:len(near)]=np.array(new_indices,dtype="<u2")[reverse]
    static=np.concatenate((oi[:12],far,phases[0,:1152],oi[12024:]))
    assert len(static)<ARCHIVE and ARCHIVE+phases.size<=IDX_MARKER
    index=np.zeros(IDX_MARKER,dtype="<u2")
    index[:len(static)]=static
    index[ARCHIVE:ARCHIVE+phases.size]=phases.ravel()
    draws=[(0,12,*d[0][2:]),(12,len(far),*d[1][2:]),(12+len(far),1152,-1,0)]
    draws += [(a+len(far)+1152-12012,n,t,f) for a,n,t,f in d[2:]]
    assert len(draws)==ND and len(draws[:-10])==72
    # The original loader requires sequential draw ranges over all indices.
    # The CPU cue retains this final archive in memory but never submits it.
    draws.append((len(static),IDX_MARKER-len(static),-1,0))
    assert sum(n for _,n,_,_ in draws)==IDX_MARKER
    for j,(start,count,_,_) in enumerate(draws):
        assert count%3==0 and start==sum(x[1] for x in draws[:j])
    vert=np.concatenate(all_vertices)
    out=pack("<4sII",b"J3DL",3,len(tex))+b"".join(tex)
    out+=pack("<4I",1,len(vert),len(index),len(draws))+vert.tobytes()+index.tobytes()
    out+=b"".join(pack("<IIiI",*r) for r in draws)
    tt,vv,ii,dd=decode(out)
    assert tt==tex and dd==draws and len(ii)==IDX_MARKER
    for (a,n,t,f),(b,m,u,g) in zip(d[:1]+d[2:],dd[:1]+dd[3:]):
        assert (n,t,f)==(m,u,g) and v[ix[a:a+n]].tobytes()==vv[ii[b:b+m]].tobytes()
    assert np.array_equal(vv[ii[12:12+len(far)]],ov[far])
    return out

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    for v in ("stage","waves","output"):
        p.add_argument(v,type=Path)
    p.add_argument("--frozen-control",action="store_true")
    a=p.parse_args()
    data=bake(a.stage.read_bytes(),a.waves.read_bytes(),a.frozen_control)
    with a.output.open("xb") as out:out.write(data)
    print("Immutable wave stage",sha256(data).hexdigest(),len(data),decode(data)[1].shape)
