"""Private bounded native roof study using original authored Training textures."""
from hashlib import sha256
from pathlib import Path
from struct import pack
import argparse
import numpy as np
from PIL import Image
import sys
p=argparse.ArgumentParser(description=__doc__)
for n in ('decoder_dir','baseline','native_roof','textures','output'):
 p.add_argument(n,type=Path)
a=p.parse_args()
sys.path.insert(0,str(a.decoder_dir))
from merge_village_daylight_roof import decode
expected={
 'vil1-sky-00.png':'94e85e442b049e4a334f3bced37e0188d14f79bec1994283d4b6cd36759d2319',
 'vil1-sky-01.png':'9a178c25411dbcc295768833da32bb768c23a5057d943d66660b41fdc0a7d0d0',
}
def exactly(p,h):
 b=p.read_bytes();assert sha256(b).hexdigest()==h,p.name
 return b
base=exactly(a.baseline,'392ae983d84e361b8b90f58b48a87396110929de730fce35beec05c1349dcf1a')
roof=exactly(a.native_roof,'568d1cbf567df428e75d9e392a59153849a045267843cb47c6f4cc2c29f69123')
for n,digest in expected.items():exactly(a.textures/n,digest)
tx,v,i,draw=decode(base)
_,rv,ri,rd=decode(roof)
assert rv.shape==(12,8) and len(ri)==12 and len(rd)==1
p0,p1=[np.array(Image.open(a.textures/n).convert('RGBA'),dtype=np.uint16) for n in expected]
assert p0.shape==p1.shape==(32,32,4)
assert (p0[:,:,3]==128).all() and (p1[:,:,3]==128).all()
# Original 07:24:04, default time-of-day table hour 7: snapshots 0/1,
# morph-start 0.0 to morph-end 0.5, and native GS 7-bit mix strengths.
hour=7+(24*60+4)/3600
m=(hour-7)*.5
q1=int(.5+128*m);q0=int(.5+128*(1-m))
p2=np.empty((32,32,4),dtype=np.uint8)
p2[:,:,:3]=np.minimum(((p0[:,:,:3]*q0)>>7)+((p1[:,:,:3]*q1)>>7),255)
p2[:,:,3]=255
y,x=np.indices((32,32)); sw=((x>>3)+(y>>3)*4)*64
for j in range(3):
 sw+=((x>>j)&1)<<(2*j)
 sw+=((y>>j)&1)<<(2*j+1)
swapped=np.empty((1024,4),dtype=np.uint8);swapped[sw.ravel()]=p2[:,:,::-1].reshape(-1,4)
t=pack('<HHBBI',32,32,4,0,4096)+swapped.tobytes()
# Original vertex directions, mapping and shading. Finite test anchor only;
# does not claim infinite camera tracking or animated clouds.
new=rv.copy()
new[:,:3]=new[:,:3]*6.0+np.array((-1305.,-12.,1044.),dtype=np.float32)
new[rv[:,1]==0.0,1]-=50.0 # lower only the distant rim; keep the same apex
assert len(v)+len(new)<60000
out=pack('<4sII',b'J3DL',3,len(tx)+1)+b''.join(tx)+t
out+=pack('<4I',1,len(v)+len(new),len(i)+len(ri),len(draw)+1)
out+=new.tobytes()+v.tobytes()+ri.tobytes()+(i+len(new)).astype('<u2').tobytes()
out+=pack('<IIiI',0,len(ri),len(tx),rd[0][3])
out+=b''.join(pack('<IIiI',k+len(ri),n,t,f) for k,n,t,f in draw)
check=decode(out)
assert check[0][:-1]==tx and np.array_equal(check[1][len(new):],v)
assert np.array_equal(check[2][len(ri):]-len(new),i)
assert [(k-len(ri),n,t,f) for k,n,t,f in check[3][1:]]==draw
with a.output.open('xb') as f:f.write(out)
print('Original source mix',q0,q1,'day sample bytes',len(out),sha256(out).hexdigest())
