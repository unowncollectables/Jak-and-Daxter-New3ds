import numpy as np
from struct import pack,unpack_from
from bake_face_geometry import emit

m=np.zeros((3,8),dtype=np.float32)
m[:,0]=(1,2,3)
v=np.zeros((2,3,3),dtype=np.float32)
v[1,0]=(0,.5,0)
cal=np.tile((0.,.5),(119,1))
w=np.full((3,2),64,dtype=np.uint8)
w[1,1]=128
w[2,1]=96
ref=m[0,:3]+cal@v[:,0]
d=pack("<4s5I",b"J3BF",1,356,119,3,1)+bytes(32)+pack("<I",0)+ref.astype("<f4").tobytes()
out,err,n=emit(m,m,v,w,d,cal)
assert err==0 and n==1
assert unpack_from("<4s5I",out)==(b"J3FM",1,3,3,2,1)
assert out[24:30]==bytes([64,64,64,128,64,96]) and out[30:32]==bytes(2)
assert unpack_from("<HH3f",out,32)==(0,1,1.,0.,0.)
assert unpack_from("<I3f",out,48)==(1,0.,.5,0.)
assert len(out)==64
print("J3FM: synthetic legacy calibration, scene-only weights, padding and sparse vertex record passed.")
