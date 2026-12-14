"""Bake original 64-height-key ocean geometry for the live Beach sector.

Vertices and phase indices are immutable. Only the CPU draw range changes
at runtime; the separately archived indices are never drawn as another mesh.
The original far-ocean mask, daytime art, terrain and collision stay intact.
"""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack
import sys
import numpy as np

here=Path(__file__).resolve().parent
sys.path.extend(str(here.parent/k) for k in (
    "sage-coast-wave-join-checkpoint","sage-near-wave-checkpoint",
    "sage-ocean-waves-checkpoint","sage-native-beach-layers-checkpoint"))
from combine_wave_and_shore import stable_identical,decode,WAVE_SHA
from bake_near_wave_stage import mesh,NEAR
from decode_original_ocean_waves import TICKS_PER_FRAME,NFRAMES

STAGE_SHA="f98e48fc66fb1999257a89fc5fe5c669b8a35bb26423546cf779053712dea778"
ARCHIVE=0x21000
MARKER=0x42000
SLOT=2048
TERRAIN_DRAWS=74
LEVEL_STRIDE=4

def decimate(iw):
    fine=iw.reshape(len(NEAR),32,32,6)
    k=LEVEL_STRIDE
    a=fine[:,::k,::k,0]; b=fine[:,::k,k-1::k,2]
    c=fine[:,k-1::k,::k,1]; d=fine[:,k-1::k,k-1::k,3]
    return np.stack((a,c,b,d,b,c),axis=-1).reshape(-1)

def stage(stage_bytes,waves,frozen=False):
    if sha256(stage_bytes).hexdigest()!=STAGE_SHA or sha256(waves).hexdigest()!=WAVE_SHA:
        raise ValueError("Unknown original terrain/wave package")
    tex,v,ix,draws=decode(stage_bytes)
    if draws[1]!=(12,12012,-1,0) or len(draws)!=73:
        raise ValueError("Unknown original ocean draw")
    vv,ii=stable_identical(v,ix)
    vertices=[vv]; lookup={r.tobytes():i for i,r in enumerate(vv)}
    table=np.zeros((NFRAMES,SLOT),dtype="<u2")
    for phase in range(NFRAMES):
        fj,w,iw=mesh(vv,ii[12:12024],waves,(0 if frozen else phase)*TICKS_PER_FRAME)
        low=decimate(iw); used,inv=np.unique(low,return_inverse=True)
        idx=[]
        for point in w[used]:
            key=point.tobytes()
            if key not in lookup:
                lookup[key]=len(lookup);vertices.append(point[None,:])
            idx.append(lookup[key])
        if len(lookup)>60000 or len(fj)!=11994 or len(low)!=1152:raise ValueError("Geometry budget changed")
        table[phase,:len(low)]=np.asarray(idx,dtype="<u2")[inv]
    start=12+len(fj); pad=MARKER
    body=np.concatenate((ii[:12],fj,table[0,:1152],ii[12024:]))
    if not len(body)<ARCHIVE or not ARCHIVE+table.size<=pad:raise ValueError("Index budget exceeded")
    out_ix=np.zeros(pad,dtype="<u2"); out_ix[:len(body)]=body
    out_ix[ARCHIVE:ARCHIVE+table.size]=table.ravel()
    offset=1152+len(fj)-12012
    out_ds=[draws[0],(12,len(fj),-1,0),(start,1152,-1,0)]
    out_ds.extend((a+offset,n,t,f) for a,n,t,f in draws[2:])
    assert len(out_ds)==TERRAIN_DRAWS
    out_ds.append((len(body),pad-len(body),-1,0))
    assert all(n%3==0 and a==sum(x[1] for x in out_ds[:i]) for i,(a,n,t,f) in enumerate(out_ds))
    out_v=np.concatenate(vertices)
    out=(pack("<4sII",b"J3DL",3,len(tex))+b"".join(tex)+pack("<4I",1,len(out_v),len(out_ix),len(out_ds))+
         out_v.tobytes()+out_ix.tobytes()+b"".join(pack("<IIiI",*r) for r in out_ds))
    tt,xx,ind,dr=decode(out)
    assert tt==tex and len(ind)==MARKER and dr==out_ds
    for (a,n,t,f),(b,m,u,g) in zip(draws[:1]+draws[2:],dr[:1]+dr[3:-1]):
        assert (n,t,f)==(m,u,g) and v[ix[a:a+n]].tobytes()==xx[ind[b:b+m]].tobytes()
    assert np.array_equal(xx[ind[12:start]],vv[fj])
    phase_surface=xx[table[:,:1152],:3]
    assert np.array_equal(phase_surface[:,:,::2],np.broadcast_to(phase_surface[0,:,::2],phase_surface[:,:,::2].shape))
    diversity=len({p.tobytes() for p in phase_surface[:,:,1]})
    if diversity!=(1 if frozen else 64):raise ValueError("Original height key evidence failed")
    print("Private live Beach archive:",len(xx),"vertices,",len(ind),"indices,",len(dr),"draw records,",diversity,"distinct phases")
    return out

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    for k in ("stage","wave_table","out"):
        p.add_argument(k,type=Path)
    p.add_argument("--frozen-control",action="store_true")
    a=p.parse_args(); raw=stage(a.stage.read_bytes(),a.wave_table.read_bytes(),a.frozen_control)
    with a.out.open("xb") as f:f.write(raw)
    print(len(raw),sha256(raw).hexdigest())
