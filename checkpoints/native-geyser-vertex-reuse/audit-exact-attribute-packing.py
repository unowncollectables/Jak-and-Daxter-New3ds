from pathlib import Path
import struct,sys
import numpy as np
blob=Path(sys.argv[1]).read_bytes()
def u(fmt,at): return struct.unpack_from('<'+fmt,blob,at)
sig,ver,ntex=u('4sII',0)
assert (sig,ver)==(b'J3DL',3)
at=12
for _ in range(ntex): at+=10+u('I',at+6)[0]
chunks,=u('I',at);at+=4
for cols, name in [(slice(0,3),'position'),(slice(3,5),'uv'),(slice(5,8),'color')]:
    pos=at; canon=badhalf=0
    best_i16=(0,0,0)
    exact_i16_v=exact_i16_i=global4096_v=global4096_i=global4096_c=0
    best_u8=(0,0,0)
    exact_chunks=0
    scales=(127,128,255,256,510,1020,4096,8192,16384)
    scale_hits={k:[0,0] for k in scales}
    for _ in range(chunks):
        nv,ni,nd=u('III',pos);pos+=12
        v=np.frombuffer(blob,dtype='<f4',count=nv*8,offset=pos).reshape(-1,8)[:,cols].copy()
        pos+=nv*32+ni*2+nd*16
        assert np.isfinite(v).all()
        canon+=len(v)
        bits=v.view(np.uint32)
        badhalf+=np.count_nonzero(np.any(v.astype(np.float16).astype(np.float32).view(np.uint32)!=bits,axis=1))
        for k in scales:
            n=np.rint(v*np.float32(k))
            direct=(n/np.float32(k)).view(np.uint32)==bits
            inv=(n*np.float32(1/k)).view(np.uint32)==bits
            lim=255 if name=='color' else 32767
            good=(n>=-1-lim)&(n<=lim)
            scale_hits[k][0]+=np.count_nonzero(np.all(direct&good,axis=1))
            scale_hits[k][1]+=np.count_nonzero(np.all(inv&good,axis=1))
        n=np.rint(v*np.float32(4096))
        if np.all(((n/np.float32(4096)).view(np.uint32)==bits)&(n>=-32768)&(n<=32767)):
            global4096_v+=nv
            global4096_i+=ni
            global4096_c+=1
        i16=u8=0
        for s in 2.0**np.arange(-8,18,dtype=np.float32):
            n=np.rint(v*s)
            exact=(n/s).view(np.uint32)==bits
            i16=max(i16,np.count_nonzero(np.all(exact&(n>=-32768)&(n<=32767),axis=1)))
            u8=max(u8,np.count_nonzero(np.all(exact&(n>=0)&(n<=255),axis=1)))
        if i16==nv:
            exact_i16_v+=nv
            exact_i16_i+=ni
        best_i16=(best_i16[0]+i16,best_i16[1]+(i16==nv),0)
        best_u8=(best_u8[0]+u8,best_u8[1]+(u8==nv),0)
    print(name,'vertices',canon,'exact half',canon-badhalf,'best case per-chunk i16',best_i16[:2],'u8',best_u8[:2])
    print(name,"fixed-scaling matches division/multiply",scale_hits)
    print(name,"fully exact vertices/indices per-chunk",exact_i16_v,exact_i16_i,"with global 4096 scale",global4096_v,global4096_i,global4096_c)
