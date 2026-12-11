"""Private visual test: add the original dawn sky roof behind the Village sector.

This uses the original borrowed texture and roof from a verified preview.
It does not simulate time of day, stars, or the original animated cloud layers.
"""
from hashlib import sha256
from pathlib import Path
from argparse import ArgumentParser
from struct import pack, unpack_from
import numpy as np

SKY_SHA='568d1cbf567df428e75d9e392a59153849a045267843cb47c6f4cc2c29f69123'

def decode(b):
    mag,ver,nt=unpack_from('<4sII',b)
    assert (mag,ver)==(b'J3DL',3) and 0<nt<=64
    o=12
    tex=[]
    for i in range(nt):
        w,h,f,levels,n=unpack_from('<HHBBI',b,o)
        assert all(8<=x<=512 and (x&(x-1))==0 for x in (w,h))
        assert levels==0 and f==4 and n==w*h*4
        q=o+10+n
        assert q<=len(b)
        tex.append(b[o:q])
        o=q
    one,nv,ni,nd=unpack_from('<4I',b,o);o+=16
    assert one==1 and 0<nv<=60000 and 0<ni<=360000 and 0<nd<=128
    verts=np.frombuffer(b,dtype='<f4',count=nv*8,offset=o).reshape(nv,8);o+=nv*32
    ix=np.frombuffer(b,dtype='<u2',count=ni,offset=o);o+=ni*2
    assert ix.max()<nv and len(b)==o+16*nd
    draw=[unpack_from('<IIiI',b,o+16*i) for i in range(nd)]
    assert sum(n for _,n,_,_ in draw)==ni
    assert np.isfinite(verts).all()
    return tex,verts,ix,draw

def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument('sector',type=Path)
    p.add_argument('original_h7_roof',type=Path)
    p.add_argument('out',type=Path)
    a=p.parse_args()
    text,bverts,bind,draw=decode(a.sector.read_bytes())
    original=a.original_h7_roof.read_bytes()
    assert sha256(original).hexdigest()==SKY_SHA
    rooftex,roofv,roofi,roofd=decode(original)
    assert len(rooftex)==len(roofd)==1 and roofv.shape==(12,8) and len(roofi)==12
    # Match the original roof directions, proportions, UV and tint. Use a
    # finite anchor/radius for this strictly bounded proof, not a dynamic sky.
    v=roofv.copy()
    v[:,:3]=v[:,:3]*1.6+np.array((-145.,37.,205.),dtype=np.float32)
    t=len(text)
    assert t+1<=64 and sum(len(x)-10 for x in text+rooftex)<=4*1024*1024
    assert len(bverts)+len(v)<=60000 and len(bind)+len(roofi)<=360000 and len(draw)+1<=128
    scene=(pack('<4sII',b'J3DL',3,t+1)+b''.join(text+rooftex)
           +pack('<4I',1,len(bverts)+len(v),len(bind)+len(roofi),len(draw)+1)
           +v.tobytes()+bverts.tobytes()+roofi.tobytes()+(bind+len(v)).astype('<u2').tobytes()
           +pack('<IIiI',0,len(roofi),t,roofd[0][3])
           +b''.join(pack('<IIiI',start+len(roofi),count,tex,flags) for start,count,tex,flags in draw))
    with a.out.open('xb') as f:f.write(scene)
    print('Original dawn sky-roof study only:',len(scene),sha256(scene).hexdigest())
if __name__=='__main__': main()
