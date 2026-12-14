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
    assert (mag,ver)==(b'J3DL',3) and 0<=nt<=64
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

def base_layer(roof):
    # Same position ordering as the original sky-base polygons; the
    # renderer draws an untextured bottom cap behind real scene geometry.
    base=roof.copy()
    base[2::3,1]=-123.0
    base[:,3:5]=0.
    base[:,5:8]=np.array((3.,18.,113.),dtype=np.float32)/255.
    return base

def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument('sector',type=Path)
    p.add_argument('original_h7_roof',type=Path)
    p.add_argument('out',type=Path)
    p.add_argument('--base',action='store_true')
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
    added_verts=v
    added_indices=roofi
    added_draws=[(0,len(roofi),t,roofd[0][3])]
    if a.base:
        # Reverse the roof winding for the reflected lower hemisphere.
        under=roofi.reshape(-1,3)[:,(0,2,1)].ravel()+len(v)
        added_verts=np.concatenate((v,base_layer(v))).astype('<f4')
        added_indices=np.concatenate((roofi,under)).astype('<u2')
        added_draws.append((len(roofi),len(under),-1,0))
    shift_vertices=len(added_verts)
    shift_indices=len(added_indices)
    assert t+1<=64 and sum(len(x)-10 for x in text+rooftex)<=4*1024*1024
    assert len(bverts)+shift_vertices<=60000 and len(bind)+shift_indices<=360000
    assert len(draw)+len(added_draws)<=128
    scene=(pack('<4sII',b'J3DL',3,t+1)+b''.join(text+rooftex)
           +pack('<4I',1,len(bverts)+shift_vertices,len(bind)+shift_indices,len(draw)+len(added_draws))
           +added_verts.tobytes()+bverts.tobytes()+added_indices.tobytes()
           +(bind+shift_vertices).astype('<u2').tobytes()
           +b''.join(pack('<IIiI',*row) for row in added_draws)
           +b''.join(pack('<IIiI',start+shift_indices,count,tex,flags) for start,count,tex,flags in draw))
    with a.out.open('xb') as f:f.write(scene)
    print('Original dawn sky-roof study only:',len(scene),sha256(scene).hexdigest())
if __name__=='__main__': main()
