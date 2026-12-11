"""Relocate the bounded Training diagnostic observer in the exact test image."""
import argparse,hashlib,struct
from pathlib import Path

def sha(b):return hashlib.sha256(b).digest()
def w32(b,p,v):struct.pack_into('<I',b,p,v)
def u32(b,p):return struct.unpack_from('<I',b,p)[0]

SITES=(0x48bcf8,0x48bd04,0x48bdf4,0x48be04,0x48c3bc,0x48c3c8)
STRIDE=20;BASE=0x100000
CLEAR_SIZE=0x48b8c4;CLEAR_ADDRESS=0x48bf08;ARRAY=0x93a080

def build(src,shim):
    assert sha(src).hex()=='8c8d408493d72db9a1896ceda283d066bc8171bb605af0d50057ad2611bdf195'
    n=bytearray(src)
    assert n[0x100:0x104]==b'NCCH' and not n[0x20d]&1
    exe=u32(n,0x1a0)*512
    assert n[exe:exe+8]==b'.code\0\0\0'
    code=exe+512+u32(n,exe+8)
    start=BASE+u32(n,0x218)
    # The hash-pinned portal candidate already allocated the zeroed page.
    assert 0x93a000<=ARRAY<=0x93b000-200 and ARRAY>=0x93a010
    assert start%4==0 and len(shim)%4==0 and STRIDE*len(SITES)<len(shim)<=0x4fe000-start
    for i,a in enumerate(SITES):
        d=start+i*STRIDE-a-8
        assert d%4==0 and -(1<<25)<=d<(1<<25)
        w32(n,code+a-BASE,0xea000000|((d//4)&0xffffff))
    # This literal is used only by the observer's reset on a new native actor set.
    w32(n,code+CLEAR_SIZE-BASE,0xe3a020c8) # mov r2,#200; leave zero fill value unchanged
    w32(n,code+CLEAR_ADDRESS-BASE,ARRAY)
    p=code+start-BASE
    assert not any(n[p:p+len(shim)])
    n[p:p+len(shim)]=shim
    w32(n,0x218,start+len(shim)-BASE)
    n[0x160:0x180]=sha(n[0x200:0x600])
    n[exe+0x1e0:exe+0x200]=sha(n[code:code+u32(n,exe+12)])
    n[0x1c0:0x1e0]=sha(n[exe:exe+u32(n,0x1a8)*512])
    return n

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for n in ('score_cxi','shim','out'):p.add_argument(n,type=Path)
    a=p.parse_args()
    b=build(a.score_cxi.read_bytes(),a.shim.read_bytes())
    with a.out.open('xb') as f:f.write(b)
    print(f'Private emulator image SHA-256: {sha(b).hex()}')
