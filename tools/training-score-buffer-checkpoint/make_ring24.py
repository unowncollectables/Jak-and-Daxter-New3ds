"""Exact private emulator experiment: wider ring, same original rate/score."""
from hashlib import sha256
from struct import unpack_from,pack_into
from sys import argv
from pathlib import Path
src,shim,out=map(Path,argv[1:])
n=bytearray(src.read_bytes()); b=shim.read_bytes()
def sha(q):return sha256(q).digest()
def g(q,p):return unpack_from('<I',q,p)[0]
def w(q,p,v):pack_into('<I',q,p,v)
assert sha(n).hex()=='654801e13eb20bc80857c862ffb407b18a83c996b5b009ae1145a3eb71b308ac'
assert n[0x100:0x104]==b'NCCH' and not n[0x20d]&1
e=512*g(n,0x1a0)
assert n[e:e+8]==b'.code\0\0\0'
base=0x100000; c=e+512+g(n,e+8); t=g(n,0x218)
assert 0<len(b)<=0x3fe000-t and t%4==len(b)%4==0
assert not any(n[c+t:c+t+len(b)])
def imm8(v):
    for r in range(16):
        a=((v<<(2*r)) | (v>>(32-2*r)))&0xffffffff
        if a<256:return (r<<8)|a
    raise ValueError('not an ARM rotated immediate',v)
def update(pc,v):
    word=g(n,c+pc-base)
    assert word & (1<<25)
    w(n,c+pc-base,(word&~0xfff)|imm8(v))
# 960 bytes of downmixed PCM per slot: same rate/format, twice the runway.
# Change allocation, prefill loop, audio loop-byte count and lag together.
for pc in (0x46e1c8,0x46e0c4,0x46e0d4):
    update(pc,24*960)
update(0x46d6c8,22)
site=0x46d6f4; d=base+t-site-8
assert d%4==0 and -(1<<25)<=d<(1<<25)
w(n,c+site-base,0xea000000|((d//4)&0xffffff))
n[c+t:c+t+len(b)]=b
w(n,0x218,t+len(b))
n[0x160:0x180]=sha(n[0x200:0x600])
n[e+0x1e0:e+0x200]=sha(n[c:c+g(n,e+12)])
n[0x1c0:0x1e0]=sha(n[e:e+g(n,0x1a8)*512])
with out.open('xb') as f:f.write(n)
print('Testing-only wider original PCM ring:',sha(n).hex())
