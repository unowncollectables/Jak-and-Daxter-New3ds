"""Testing-only score startup recovery candidate on the exact QA witness parent."""
from pathlib import Path
from hashlib import sha256
from struct import pack_into,unpack_from
from sys import argv
src,shim,out=map(Path,argv[1:4])
a,b=map(lambda h:int(h,16),argv[4:])
def sh(q):return sha256(q).digest()
def get(q,p):return unpack_from('<I',q,p)[0]
def put(q,p,v):pack_into('<I',q,p,v)
n=bytearray(src.read_bytes()); new=shim.read_bytes()
assert sh(n).hex()=='654801e13eb20bc80857c862ffb407b18a83c996b5b009ae1145a3eb71b308ac'
assert n[0x100:0x104]==b'NCCH' and not n[0x20d]&1
exe=512*get(n,0x1a0)
assert n[exe:exe+8]==b'.code\0\0\0'
base=0x100000; code=exe+512+get(n,exe+8); end=get(n,0x218)
assert a==0 and 0<b<len(new) and len(new)%4==b%4==end%4==0 and not any(n[code+end:code+end+len(new)])
for site,offset,op in ((0x4b45c0,a,0xeb000000),(0x46d8b0,b,0xea000000)):
 d=base+end+offset-site-8
 assert d%4==0 and -(1<<25)<=d<(1<<25)
 put(n,code+site-base,op|((d//4)&0xffffff))
assert end+len(new)<=0x3fe000
n[code+end:code+end+len(new)]=new
put(n,0x218,end+len(new))
n[0x160:0x180]=sh(n[0x200:0x600])
n[exe+0x1e0:exe+0x200]=sh(n[code:code+get(n,exe+12)])
n[0x1c0:0x1e0]=sh(n[exe:exe+get(n,0x1a8)*512])
with out.open('xb') as f:f.write(n)
print('Private Azahar tester:',sh(n).hex())
