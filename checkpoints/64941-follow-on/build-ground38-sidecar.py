from pathlib import Path
from struct import unpack_from,iter_unpack,pack
import hashlib,sys
sha=lambda b:hashlib.sha256(b).hexdigest()
if len(sys.argv)!=4:raise SystemExit('usage: build-ground38-sidecar.py DRAW38_OWNER_RAW EXACT_RESIDENT_J3DL NEW_OUTPUT_J3DL')
raw,owner,out=map(Path,sys.argv[1:])
base=owner.read_bytes()
assert sha(base)=='f24f4530200a4b6ab812c5379e3b242b39edde694c6b6a5c05a49cc4396c4cd8'
off=12
assert unpack_from('<4sII',base)==(b'J3DL',3,127)
for i in range(127):
 n=unpack_from('<I',base,off+6)[0]
 if i==35:T=base[off:off+10+n]
 off+=10+n
assert unpack_from('<I',base,off)==(9,)
r=raw.read_bytes()
nv,ni,na,flags=unpack_from('<4I',r);assert (nv,ni,na,flags)==(1292,3012,13106,0x2605)
V=b''.join(pack('<8f',*v[:5],*(r/255 for r in v[5:8])) for v in iter_unpack('<5f24B',r[16:16+44*nv]))
off=16+44*nv; I=r[off:off+ni*2]; off+=ni*2+na*44
assert all(x<nv for (x,) in iter_unpack('<H',I))
R=r[off:];assert len(R)==128*128*4 and set(R[3::4])=={128}
M=lambda x,y:(x&1)+((y&1)<<1)+((x&2)<<1)+((y&2)<<2)+((x&4)<<2)+((y&4)<<3)
tex=bytearray(len(R))
for y in range(128):
 for x in range(128):
  a=(y*128+x)*4
  z=(((y//8)*16+x//8)*64+M(x%8,y%8))*4
  rr,gg,bb,_=R[a:a+4]
  tex[z:z+4]=bytes((255,bb,gg,rr))
assert T==(pack('<HHBBI',128,128,4,0,len(tex))+tex)
file=pack('<4sIII',b'J3DL',3,0,1)+pack('<III',nv,ni,1)+V+I+pack('<IIiI',0,ni,35,flags)
digest=sha(file)
assert digest=='f67c9fa6bbafdb311faeef912e9f5973081e8df3b47e61e07f070c91e18d2e93'
with out.open('xb') as f:f.write(file)
print(digest,'bytes',len(file),'no new texture')
