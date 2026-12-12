#!/usr/bin/env python3
"""Select original Village/Misty terrain and shared ocean at the original C cut."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack,unpack_from
import numpy as np

ORIGINAL_OCEAN='f3fc2a4e6d81be21e2d407ae37848bd8fde044bab74970029ce6a9d20abb4b7e'
CUT=2536
FAR=1000.
def read_pack(raw):
    magic,v,nt=unpack_from('<4sII',raw)
    assert magic==b'J3DL' and v==3 and nt<=512
    textures=[]
    o=12
    for i in range(nt):
        w,h,fmt,levels,n=unpack_from('<HHBBI',raw,o)
        assert (0<n<=4*1024**2 and o+10+n<=len(raw) and
                all(8<=x<=1024 and x&(x-1)==0 for x in (w,h)))
        textures.append(raw[o:o+10+n])
        o+=10+n
    nc=unpack_from('<I',raw,o)[0];o+=4
    assert 0<nc<=128
    chunks=[]
    for i in range(nc):
        nv,ni,nd=unpack_from('<III',raw,o);o+=12
        assert 0<nv<=65535 and 0<ni<=360000 and 0<nd<=128
        vert=np.frombuffer(raw,'<f4',nv*8,o).reshape((-1,8));o+=32*nv
        index=np.frombuffer(raw,'<u2',ni,o);o+=2*ni
        draws=[unpack_from('<IIiI',raw,o+j*16) for j in range(nd)];o+=16*nd
        assert np.isfinite(vert).all() and index.max()<nv
        assert all(n>0 and n%3==0 and p+n<=ni and -1<=tid<nt for p,n,tid,f in draws)
        chunks.append((vert,index,draws))
    assert o==len(raw)
    return textures,chunks

def read_camera(raw):
    assert len(raw)==208544
    m,v,frames,fps,ticks,cuts,spans,*anchor=unpack_from('<4s6I3f',raw)
    assert (m,v,frames,fps,ticks,cuts,spans)==(b'J3CA',1,2601,30,1024,31,22)
    assert unpack_from('<II',raw,40+30*8)==(CUT,0)
    camera=np.frombuffer(raw,'<f4',frames*20,40+8*(cuts+spans)).reshape((-1,2,10))[CUT:,0,:]
    assert np.all(camera[:,2]<400) and np.all(camera[:,2]>300)
    assert np.all(camera[:,5]>.9)
    return camera

def keep_faces(world,cameras):
    eligible=np.zeros(len(world),dtype=bool)
    mid=world.mean(axis=1)
    radius=np.max(np.linalg.norm(world-mid[:,None,:],axis=2),axis=1)
    # Do not clip the source triangle or invent a visual. Test a conservative
    # bounding sphere against the horizontal projection; keep extra triangles
    # near the real cameras. The same screening runs for every authored frame.
    for pose in cameras:
        d=pose[3:6].copy()
        d[1]=0;d/=np.linalg.norm(d)
        rv=mid-pose[:3]
        along=rv@d
        side=np.abs(rv@np.array([d[2],0.,-d[0]]))
        edge=1.5*np.tan(pose[9]*.5)*(400/240)
        eligible|=((along+radius>=-.5)&(along-radius<=FAR+8)&
                   (side-radius<=np.maximum(along+radius,0.)*(edge+.15)+16.))
    return eligible

def build(inputs,cam):
    out_tex=[]; tex_keys={}; out_chunks=[]
    for name,(textures,chunks) in inputs:
        retained=0
        for vertices,index,draws in chunks:
            vv,ii,dd=[],[],[]
            nv=ni=0
            for start,n,tid,flags in draws:
                tri=index[start:start+n].reshape(-1,3)
                accepted=keep_faces(vertices[tri,:3],cam)
                tri=tri[accepted]
                if not len(tri):continue
                u,inv=np.unique(tri,return_inverse=True)
                if nv+len(u)>65535:
                    raise ValueError('chunk capacity: cannot preserve source vertices')
                tex=-1
                if tid>=0:
                    t=sha256(textures[tid]).digest()
                    if t not in tex_keys:
                        tex_keys[t]=len(out_tex);out_tex.append(textures[tid])
                    tex=tex_keys[t]
                    assert out_tex[tex]==textures[tid]
                v=vertices[u]
                assert np.array_equal(v[inv.reshape(-1,3)],vertices[tri])
                vv.append(v.tobytes());ii.append((inv.ravel()+nv).astype('<u2').tobytes())
                dd.append(pack('<IIiI',ni,tri.size,tex,flags|0x20000000))
                nv+=len(u);ni+=tri.size;retained+=len(tri)
            if dd:out_chunks.append(pack('<III',nv,ni,len(dd))+b''.join(vv+ii+dd))
        print(name,retained,'unchanged source triangles',flush=True)
        if not retained:raise ValueError('visible authored stage missing: '+name)
    assert 0<len(out_chunks)<=128 and 0<len(out_tex)<=256
    assert sum(len(t)-10 for t in out_tex)<=10*1024**2
    return pack('<4sII',b'J3DL',3,len(out_tex))+b''.join(out_tex)+pack('<I',len(out_chunks))+b''.join(out_chunks)

def main():
    p=ArgumentParser(description=__doc__)
    for arg in ('camera','village','misty','ocean','output'):p.add_argument(arg,type=Path)
    a=p.parse_args()
    o=a.ocean.read_bytes()
    assert sha256(o).hexdigest()==ORIGINAL_OCEAN
    inputs=[('shared ocean',read_pack(o)),('Village1',read_pack(a.village.read_bytes())),('Misty',read_pack(a.misty.read_bytes()))]
    raw=build(inputs,read_camera(a.camera.read_bytes()))
    read_pack(raw)
    with a.output.open('xb') as f:f.write(raw)
    print(len(raw),sha256(raw).hexdigest())
if __name__=='__main__':
    main()
