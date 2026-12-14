"""Join original water geometry and the qualified outer-shore cutaway.

This is a private static-phase candidate for the eventual live wave hook.
Every old indexed vertex payload and original material is retained exactly.
"""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack
import sys
import numpy as np

HERE=Path(__file__).resolve().parent
for p in (HERE.parent/"coast-ocean-surface",HERE.parent/"sage-near-wave",
          HERE.parent/"sage-near-wave-checkpoint"):
    if (p/"bake_near_wave_stage.py").is_file():
        sys.path.insert(0,str(p));break
from bake_near_wave_stage import decode,mesh,WAVE_SHA

SHORE_SHA="71cd263e30d69a1cdcded41408cea78f4c84dc9cf02f49161b0db67f1e3728ab"


def stable_identical(v, ix):
    """Merge only exact 32-byte payloads; preserve first occurrence order."""
    inds=np.ascontiguousarray(v,dtype="<f4").view("V32").reshape(-1)
    _,first,reverse=np.unique(inds,return_inverse=True,return_index=True)
    order=np.argsort(first)
    ordered=v[first[order]]
    old_to_new=np.empty(len(order),dtype="<u2")
    old_to_new[order]=np.arange(len(order),dtype="<u2")
    new_ix=old_to_new[reverse[ix]]
    if v[ix].tobytes()!=ordered[new_ix].tobytes():
        raise ValueError("vertex byte identity lost during packing")
    return ordered,new_ix


def bake(stage,waves,tick):
    if sha256(stage).hexdigest()!=SHORE_SHA or sha256(waves).hexdigest()!=WAVE_SHA:
        raise ValueError("expected exact qualified coast and original wave inputs")
    tex,v,ix,d=decode(stage)
    assert (len(v),len(ix),len(d),d[1])==(58551,134526,81,(12,12012,-1,0))
    v0,i0=stable_identical(v,ix)
    begin,count,mat,flags=d[1]
    tail=begin+count
    far,water,iw,samples,weights=mesh(v0,i0[begin:tail],waves,tick,bindings=True)
    first=len(v0)
    assert first==52850 and len(water)==3201 and len(iw)==18432
    assert first+len(water)<60000 and i0.dtype==np.dtype("<u2")
    index=np.concatenate((i0[:begin],far,(iw+first).astype("<u2"),i0[tail:]))
    delta=len(far)+len(iw)-count
    dr=d[:1]+[(begin,count+delta,mat,flags)]+[(a+delta,n,t,f) for a,n,t,f in d[2:]]
    assert len(dr)==81
    output=(pack("<4sII",b"J3DL",3,len(tex))+b"".join(tex)
            +pack("<4I",1,first+len(water),len(index),len(dr))
            +v0.tobytes()+water.tobytes()+index.tobytes()
            +b"".join(pack("<IIiI",*r) for r in dr))
    nt,nv,ni,nd=decode(output)
    assert nt==tex and nd==dr
    assert nv[ni[:begin]].tobytes()==v[ix[:begin]].tobytes()
    assert nv[ni[tail+delta:]].tobytes()==v[ix[tail:]].tobytes()
    binding=(pack("<4sIII",b"J3WB",1,first,len(water))+samples.tobytes()
             +bytes(-samples.nbytes%4)+weights.tobytes())
    print("Joined original walls + frozen waves:",len(nv),"verts",len(ni),
          "indices;",sha256(output).hexdigest(),"sidecar",sha256(binding).hexdigest())
    return output,binding


if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    for n in ("stage","waves","private_output","private_sidecar"):
        p.add_argument(n,type=Path)
    p.add_argument("--tick",required=True,type=int)
    a=p.parse_args()
    q,b=bake(a.stage.read_bytes(),a.waves.read_bytes(),a.tick)
    with a.private_output.open("xb") as out:
        out.write(q)
    with a.private_sidecar.open("xb") as out:
        out.write(b)
