"""Validate sector index, texture, draw and position bounds independently."""
from hashlib import sha256
from pathlib import Path
from struct import unpack_from
from sys import argv
import numpy as np
b=Path(argv[1]).read_bytes()
magic,v,t=unpack_from('<4sII',b)
assert (magic,v)==(b'J3DL',3) and 0<t<=64
o=12
for _ in range(t):
    w,h,f,l,n=unpack_from('<HHBBI',b,o);o+=10
    assert all(8<=k<=256 and k&(k-1)==0 for k in (w,h))
    assert f==4 and l==0 and n==4*w*h
    assert o+n<len(b);o+=n
assert o-12-10*t<=4*1024*1024
chunks,=unpack_from('<I',b,o);o+=4
assert chunks==1
total=0
for _ in range(chunks):
    v,i,d=unpack_from('<III',b,o);o+=12
    assert 0<v<60000 and 3<=i<=360000 and i%3==0 and 0<d<=128
    vs=np.frombuffer(b,dtype='<f4',count=8*v,offset=o).reshape(-1,8);o+=32*v
    assert np.isfinite(vs).all() and np.max(np.abs(vs[:,:3]))<100000
    ids=np.frombuffer(b,dtype='<u2',count=i,offset=o);o+=2*i
    assert int(ids.max())<v
    pos=0
    for _ in range(d):
        start,n,tid,f=unpack_from('<IIiI',b,o);o+=16
        assert start==pos and n>0 and n%3==0 and start+n<=i and -1<=tid<t
        assert f in (0,1<<16,2<<16,3<<16)
        pos+=n
    assert pos==i
    total+=i//3
assert o==len(b)
print('J3DL validated:',t,'textures,',chunks,'bounded chunks,',total,'triangles,',sha256(b).hexdigest())
