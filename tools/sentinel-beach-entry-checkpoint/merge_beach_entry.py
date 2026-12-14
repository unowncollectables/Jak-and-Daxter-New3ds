"""Join private original village-side approach and Beach terrain in one safe sector."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack
from merge_scene_e_beach_layers import decode

def join(first,second):
    a,va,ia,da=decode(first)
    b,vb,ib,db=decode(second)
    mats=list(a)
    ids=[]
    for t in b:
        if t not in mats:mats.append(t)
        ids.append(mats.index(t))
    nv=len(va)+len(vb); ni=len(ia)+len(ib)
    draws=da+[(i+len(ia),n,ids[t] if t>=0 else -1,f) for i,n,t,f in db]
    if nv>60000 or ni>360000 or len(mats)>64 or len(draws)>128:
        raise ValueError("Native one-sector budgets exceeded")
    if sum(len(m)-10 for m in mats)>4*1024*1024:
        raise ValueError("Texture budget exceeded")
    out=(pack('<4sII',b'J3DL',3,len(mats))+b''.join(mats)+pack('<4I',1,nv,ni,len(draws))
         +va.tobytes()+vb.tobytes()+ia.tobytes()+(ib+len(va)).astype('<u2').tobytes()
         +b''.join(pack('<IIiI',*d) for d in draws))
    decode(out)
    return out

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    for n in ("village","beach","result"):p.add_argument(n,type=Path)
    a=p.parse_args()
    b=join(a.village.read_bytes(),a.beach.read_bytes())
    with a.result.open("xb") as f:f.write(b)
    print(len(b),sha256(b).hexdigest())
