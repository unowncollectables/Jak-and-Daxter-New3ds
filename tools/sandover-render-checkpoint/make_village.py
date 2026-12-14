"""Make an exact local Azahar-only authentic Sandover render experiment."""
from pathlib import Path
from hashlib import sha256
from struct import pack_into,unpack_from
from sys import argv
s,shim,out=map(Path,argv[1:4])
frame,level,witness=map(lambda v:int(v,16),argv[4:])
def sha(b): return sha256(b).digest()
def get(b,p): return unpack_from('<I',b,p)[0]
def put(b,p,v): pack_into('<I',b,p,v)
src=bytearray(s.read_bytes()); b=shim.read_bytes()
assert sha(src).hex()=='60b395d89014b745d5a6db294be0be17ec7490410e4f8df3672231e480f12a2b'
assert src[0x100:0x104]==b'NCCH' and not src[0x20d]&1
exe=get(src,0x1a0)*512
assert src[exe:exe+8]==b'.code\0\0\0'
base=0x100000
c=exe+512+get(src,exe+8)
end=get(src,0x218)
assert 0<len(b)<=0x3fe000-end and len(b)%4==0 and end%4==0
assert frame==0 and 0<level<witness<len(b) and level%4==witness%4==0
for site,entry,opcode in [(0x4b476c,frame,0xea000000),(0x4b28a4,level,0xea000000),(0x4fda44,witness,0xeb000000)]:
 d=base+end+entry-site-8
 assert d%4==0 and -(1<<25)<=d<(1<<25)
 if site==0x4fda44: assert get(src,c+site-base)==0xe12fff3c # exact own adapter
 put(src,c+site-base,opcode|((d//4)&0xffffff))
assert not any(src[c+end:c+end+len(b)])
src[c+end:c+end+len(b)]=b
put(src,0x218,end+len(b))
src[0x160:0x180]=sha(src[0x200:0x600])
src[exe+0x1e0:exe+0x200]=sha(src[c:c+get(src,exe+12)])
src[0x1c0:0x1e0]=sha(src[exe:exe+get(src,0x1a8)*512])
with out.open('xb') as f:f.write(src)
print('Private emulator-only Sandover test image:',sha(src).hex())
