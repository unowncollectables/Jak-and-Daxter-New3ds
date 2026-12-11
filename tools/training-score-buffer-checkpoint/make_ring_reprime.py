"""Add bounded, original-decoder re-prime to the exact private wider ring."""
from hashlib import sha256
from struct import unpack_from,pack_into
from sys import argv
from pathlib import Path
src,shim,out=map(Path,argv[1:])
n=bytearray(src.read_bytes()); b=shim.read_bytes()
def sha(q):return sha256(q).digest()
def g(q,p):return unpack_from('<I',q,p)[0]
def w(q,p,v):pack_into('<I',q,p,v)
assert sha(n).hex()=='dd354d34ba256e2250f13e53c7bd6584ef6db5a0da9787b12d4cfb9101e1eaaf'
assert n[0x100:0x104]==b'NCCH' and not n[0x20d]&1
e=512*g(n,0x1a0);assert n[e:e+8]==b'.code\0\0\0'
base=0x100000;c=e+512+g(n,e+8);t=g(n,0x218)
assert 0<len(b)<=0x3fe000-t and len(b)%4==t%4==0
assert not any(n[c+t:c+t+len(b)])
a=0x46d8b0;d=base+t-a-8
assert d%4==0 and -(1<<25)<=d<(1<<25)
assert g(n,c+a-base)==0xe59a3050
w(n,c+a-base,0xea000000|((d//4)&0xffffff))
n[c+t:c+t+len(b)]=b
w(n,0x218,t+len(b))
n[0x160:0x180]=sha(n[0x200:0x600])
n[e+0x1e0:e+0x200]=sha(n[c:c+g(n,e+12)])
n[0x1c0:0x1e0]=sha(n[e:e+g(n,0x1a8)*512])
with out.open('xb') as f:f.write(n)
print('Private native PCM re-prime test:',sha(n).hex())
