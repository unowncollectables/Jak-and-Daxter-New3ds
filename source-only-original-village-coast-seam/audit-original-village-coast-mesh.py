"""Compare locally extracted retail geometry with the exact packed geometry, without modifying either."""
from pathlib import Path
from struct import unpack_from
import sys
import numpy as np
from pack_village_sector import Background,meshes

def exact_render_triangles(path):
 raw=path.read_bytes(); magic,ver,nt=unpack_from("<4sII",raw)
 assert magic==b'J3DL' and ver==3 and 0<nt<=250
 pos=12
 for _ in range(nt):
  w,h,fmt,mip,n=unpack_from("<HHBBI",raw,pos)
  assert 8<=w<=1024 and 8<=h<=1024 and 0<n<=4*w*h
  pos+=10+n
 count,=unpack_from("<I",raw,pos);pos+=4
 assert 1<=count<=32
 for c in range(count):
  nv,ni,nd=unpack_from("<III",raw,pos);pos+=12
  vertices=np.frombuffer(raw,dtype="<f4",offset=pos,count=nv*8).reshape(nv,8)[:,:3].copy()
  pos+=nv*32
  idx=np.frombuffer(raw,dtype="<u2",offset=pos,count=ni)
  pos+=ni*2
  for _ in range(nd):
   first,n,m,flags=unpack_from("<IIiI",raw,pos);pos+=16
   assert n%3==0 and first+n<=ni
   yield vertices[idx[first:first+n].reshape(-1,3)]
 assert pos==len(raw)

def key(t,n=2000):
 return tuple(sorted(map(tuple,np.rint(t*n).astype(np.int64))))

def relevant(t,lo,hi):
 a=(t.max(axis=1)>=lo)&(t.min(axis=1)<=hi)
 return t[np.all(a,axis=1)]

b=Background(Path(sys.argv[1]))
ports=[np.vstack(list(exact_render_triangles(Path(p)))) for p in sys.argv[2:]]
zones={
 'last Village coast bend':((-109,5,-8),(-94,15,15)),
 'shared Beach connector':((-121,5,-32),(-96,23,-6)),
 'reported far connector rock':((-132,-1,-112),(-119,10,-100)),
}
for name,(lo,hi) in zones.items():
 lo,hi=np.array(lo),np.array(hi)
 actual=[{key(t) for t in relevant(p,lo,hi)} for p in ports]
 print(name,'visible pack unique candidates',list(map(len,actual)),flush=True)
 for layer in ('tfrag-normal','tfrag-dirt','tie-0'):
  groups,counts=meshes(b,[layer],np.array([lo,hi],dtype=np.float32))
  ref={key(t) for runs in groups.values() for v,inds in runs for t in v[inds.reshape(-1,3),:3]}
  print(layer,'retail',len(ref),'in Village and Beach',[len(ref & p) for p in actual],
        'under both absent',len(ref-set.union(*actual)),flush=True)
