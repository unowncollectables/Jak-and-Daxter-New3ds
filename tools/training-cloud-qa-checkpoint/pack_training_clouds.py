"""Append the two original Training cloud meshes to an exact private sky stage."""
import argparse
from hashlib import sha256
from pathlib import Path
from struct import pack
import numpy as np
from original_training_cloud_geometry import stage
from merge_village_daylight_roof import decode

EXACT='15fb01489b4e8155ad54fe25f6a39effa5a107862bb09f4e480d3d2645631c8f'
TAG=0

def authored(base, cloud):
    assert sha256(base).hexdigest()==EXACT
    tex,v,i,d=decode(base)
    assert (len(tex),len(v),len(i),len(d))==(4,24278,57636,8)
    assert d[0]==(0,12,3,0x30000)
    pos,uv,col,rgba=stage(cloud)
    assert np.all(rgba[:,:,3]==128) and np.array_equal(rgba[:,:,0],rgba[:,:,1]) and np.array_equal(rgba[:,:,1],rgba[:,:,2])
    verts=np.empty((72,8),dtype='<f4')
    p=pos.reshape(-1,3)
    # Finite port prototype, anchored strictly to the qualified Geyser Rock view.
    # Both original mesh bands and relative draw order are unchanged.
    verts[:,:3]=p*np.array([13.,106.,13.],dtype=np.float32)+np.array([-1305.,13.,1044.],dtype=np.float32)
    verts[:,3:5]=uv.reshape(-1,2)
    colors=col.reshape(-1,4).astype('f4')
    verts[:,5:]=colors[:,:3]*(colors[:,3:]/(256.*128.))
    yy,xx=np.indices((64,64))
    sw=64*((yy>>3)*8+(xx>>3))
    for j in range(3):sw+=((xx>>j)&1)<<(2*j);sw+=((yy>>j)&1)<<(2*j+1)
    raw=np.empty((4096,4),dtype='u1')
    raw[sw.ravel()]=rgba[:,:,::-1].reshape(-1,4)
    new_tex=pack('<HHBBI',64,64,4,0,16384)+raw.tobytes()
    tris=np.array([0,1,2,0,2,3],dtype=np.int32)
    cloud_i=((np.arange(18)[:,None]*4+tris[None,:])+12).astype('<u2').ravel()
    assert max(cloud_i)==83 and len(cloud_i)==108
    ii=np.concatenate([i[:12],cloud_i,(i[12:]+72).astype('<u2')])
    vv=np.concatenate([v[:12],verts,v[12:]])
    dd=[d[0],(12,54,4,TAG),(66,54,4,TAG)]
    dd+= [(a+108,n,t,f) for a,n,t,f in d[1:]]
    out=(pack('<4sII',b'J3DL',3,5)+b''.join(tex)+new_tex+
         pack('<4I',1,len(vv),len(ii),len(dd))+vv.tobytes()+ii.tobytes()+
         b''.join(pack('<IIiI',*draw) for draw in dd))
    at,av,ai,ad=decode(out)
    assert at[:4]==tex and np.array_equal(av[:12],v[:12]) and np.array_equal(av[84:],v[12:])
    assert np.array_equal(ai[:12],i[:12]) and np.array_equal(ai[120:]-72,i[12:])
    assert ad[0]==d[0] and [(a-108,n,t,f) for a,n,t,f in ad[3:]]==d[1:]
    return out,verts[:,3:5].tobytes()

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for n in ('base','cloud','out','uv'):p.add_argument(n,type=Path)
    a=p.parse_args();out,uv=authored(a.base.read_bytes(),a.cloud)
    for dest,data in ((a.out,out),(a.uv,uv)):
        with dest.open('xb') as f:f.write(data)
    print('Private stage',len(out),sha256(out).hexdigest(),'UV table',len(uv),sha256(uv).hexdigest())
