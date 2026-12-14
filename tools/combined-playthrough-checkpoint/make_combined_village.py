"""One exact private emulator candidate: native Sandover + recovering score."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import unpack_from,pack_into

p=ArgumentParser(description=__doc__)
for label in ('sandover_cxi','ring24','reprime','out'):p.add_argument(label,type=Path)
p.add_argument('--witness',type=Path,help='Optional exact sparse native audio diagnostic.')
a=p.parse_args()
v=bytearray(a.sandover_cxi.read_bytes())
r=a.ring24.read_bytes(); s=a.reprime.read_bytes(); w=a.witness.read_bytes() if a.witness else b''
def sha(q):return sha256(q).digest()
parent=sha(v).hex()
assert parent in ('7a7bf5db5bda7a00a326f958824ab51ad6198a54698cd72b8d93853778cd2d9f',
                  '4ffa75bfe0754e1fb698e1ee20698ceb851498aab6c088ff99d5188d9af6145b')
if parent.startswith('4ffa75bf'):
    assert not w, 'The native Daxter candidate fits only the non-witness variant.'
def get(off): return unpack_from('<I',v,off)[0]
def put(off,q):pack_into('<I',v,off,q)
head=0x100000;exe=512*get(0x1a0);code=exe+512+get(exe+8);end=get(0x218)
assert v[0x100:0x104]==b'NCCH' and not v[0x20d]&1 and v[exe:exe+8]==b'.code\0\0\0'
assert len(r)>0 and len(s)>0 and all(len(x)%4==0 for x in (r,s,w))
payload=r+s+w
assert end%4==0 and len(payload)<=0x3fe000-end
assert not any(v[code+end:code+end+len(payload)])
def loc(pc):return code+pc-head
def patch_branch(pc,dst,link,old):
    d=dst-pc-8
    assert d%4==0 and -(1<<25)<=d<(1<<25)
    assert get(loc(pc))==old
    put(loc(pc),(0xeb000000 if link else 0xea000000)|((d//4)&0xffffff))
for addr,old in ((0x46e1c8,0xe3a00c2d),(0x46e0c4,0xe3750c2d),(0x46e0d4,0xe3a0cc2d)):
    assert get(loc(addr))==old
    put(loc(addr),(old&~0xfff)|0xc5a) # 23040 = 24*960; rotated immediate
assert get(loc(0x46d6c8))==0xe294100a
put(loc(0x46d6c8),0xe2941016) # native ring lag limit: 22 blocks
patch_branch(0x46d6f4,head+end,False,0xe59f0238)
patch_branch(0x46d8b0,head+end+len(r),False,0xe59a3050)
if w:patch_branch(0x4b45b4,head+end+len(r)+len(s),True,0xeb01253f)
v[code+end:code+end+len(payload)]=payload
put(0x218,end+len(payload))
v[0x160:0x180]=sha(v[0x200:0x600])
v[exe+0x1e0:exe+0x200]=sha(v[code:code+get(exe+12)])
v[0x1c0:0x1e0]=sha(v[exe:exe+get(0x1a8)*512])
with a.out.open('xb') as f:f.write(v)
print(f'Private combined emulator test (witness={bool(w)}), free text bytes {0x3fe000-end-len(payload)}:',sha(v).hex())
