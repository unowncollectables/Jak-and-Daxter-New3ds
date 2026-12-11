"""Append exact owner-provided Beach sky and sea to the bounded trial sector."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack, unpack_from
import numpy as np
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

def merge(terrain,sky,sea):
    groups=[]
    for data in (sky,terrain,sea):
        groups.append(decode(data))
    roof=groups[0][1].copy()
    # A bounded static dome, centered on the original camera's exterior path.
    # Preserve original texture, relief proportions and winding. It neither
    # claims dynamic time-of-day nor changes authored camera/land coordinates.
    assert roof.shape==(12,8) and groups[0][3]==[(0,12,0,196608)]
    roof[:,:3]=roof[:,:3]*5.7+np.array((-186,-7,-286),dtype=np.float32)
    texture,_,ix,d=groups[0]
    groups[0]=(texture,roof,ix,d)
    blobs=[];vs=[];indices=[];draw=[]
    nv=ni=0
    # Seascape first, then original opaque/alpha terrain passes; the original
    # height, winding, UV, vertex shade and local material entries are used.
    for t,v,i,dr in (groups[0],groups[2],groups[1]):
        tex0=len(blobs)
        blobs.extend(t);vs.append(v)
        indices.append((i+nv).astype('<u2'))
        for first,n,tex,flags in dr:draw.append((first+ni,n,tex+tex0 if tex>=0 else -1,flags))
        nv+=len(v);ni+=len(i)
    assert nv<=60000 and ni<=360000 and len(blobs)<=64 and len(draw)<=128
    assert sum(len(blob)-10 for blob in blobs)<4*1024*1024
    d=pack('<4sII',b'J3DL',3,len(blobs))+b''.join(blobs)+pack('<4I',1,nv,ni,len(draw))
    d+=b''.join(v.tobytes() for v in vs)+b''.join(i.tobytes() for i in indices)
    d+=b''.join(pack('<IIiI',*e) for e in draw)
    new_t,new_v,new_i,new_d=decode(d)
    old_t,old_v,old_i,old_d=groups[1]
    start=len(groups[0][1])+len(groups[2][1])
    start_i=len(groups[0][2])+len(groups[2][2])
    assert new_v[start:].tobytes()==old_v.tobytes() and np.array_equal(new_i[start_i:]-start,old_i)
    assert new_t[len(groups[0][0])+len(groups[2][0]):]==old_t
    assert all(a==(first+start_i,k,j+1 if j>=0 else -1,flag) for a,(first,k,j,flag) in zip(new_d[2:],old_d))
    return d

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    for a in ('terrain','sky','sea','out'):p.add_argument(a,type=Path)
    a=p.parse_args()
    d=merge(*(getattr(a,k).read_bytes() for k in ('terrain','sky','sea')))
    with a.out.open('xb') as f:f.write(d)
    print('Private Beach static layer A/B:',len(d),sha256(d).hexdigest())
