"""One private, pinned Village camera, actor and original-score test image."""
from hashlib import sha256
from pathlib import Path
from struct import pack_into,unpack_from
from sys import argv
parent,selector,cam,ring,reprime,out=map(Path,argv[1:7])
level,witness=(int(x,16) for x in argv[7:])
p=bytearray(parent.read_bytes())
assert sha256(p).hexdigest()=='60b395d89014b745d5a6db294be0be17ec7490410e4f8df3672231e480f12a2b'
u=lambda o:unpack_from('<I',p,o)[0]
x=512*u(0x1a0); c=x+512+u(x+8)
assert p[x:x+8]==b'.code\0\0\0' and p[0x100:0x104]==b'NCCH' and not p[0x20d]&1
start=u(0x218)
bits=[a.read_bytes() for a in (selector,cam,ring,reprime)]
sizes=[len(a) for a in bits]
assert all(n and n%4==0 for n in sizes)
assert 0<level<witness<sizes[0] and level%4==witness%4==0
end=start+sum(sizes)
assert start%4==0 and end<=0x3fe000 and p[c+start:c+end]==bytes(end-start)
base=0x100000
v0=base+start
cv=v0+sizes[0]
audio0=cv+sizes[1]
audio1=audio0+sizes[2]
def put(k,v):pack_into('<I',p,k,v)
def patch(pc,before,after):
    k=c+pc-base
    assert u(k)==before,(hex(pc),hex(u(k)),hex(before))
    put(k,after)
def jump(pc,dst,before,op):
    d=dst-pc-8
    assert d%4==0 and -(1<<25)<=d<(1<<25)
    patch(pc,before,op|((d//4)&0xffffff))
jump(0x4b476c,v0,0x1a000005,0xea000000)
jump(0x4b28a4,v0+level,0xe3510003,0xea000000)
jump(0x4fda44,v0+witness,0xe12fff3c,0xeb000000)
jump(0x4b2aec,cv,0x8affff10,0x8a000000)
for pc,word in [(0x46e1c8,0xe3a00c2d),(0x46e0c4,0xe3750c2d),(0x46e0d4,0xe3a0cc2d)]:
    patch(pc,word,(word&~0xfff)|0xc5a)
patch(0x46d6c8,0xe294100a,0xe2941016)
jump(0x46d6f4,audio0,0xe59f0238,0xea000000)
jump(0x46d8b0,audio1,0xe59a3050,0xea000000)
p[c+start:c+end]=b''.join(bits)
put(0x218,end)
p[0x160:0x180]=sha256(p[0x200:0x600]).digest()
p[x+0x1e0:x+0x200]=sha256(p[c:c+u(x+12)]).digest()
p[0x1c0:0x1e0]=sha256(p[x:x+512*u(0x1a8)]).digest()
with out.open('xb') as f:f.write(p)
print('Coherent private emulator candidate:',sha256(p).hexdigest(),'remains',0x3fe000-end)
