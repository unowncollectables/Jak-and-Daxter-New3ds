"""Add the exact Build 250 score hook to a new private emulator test image."""
import argparse,hashlib,struct,sys
from pathlib import Path

def sha(b): return hashlib.sha256(b).digest()
def w32(b,p,v): struct.pack_into('<I',b,p,v)
def u32(b,p): return struct.unpack_from('<I',b,p)[0]

def build(src, shim):
    assert sha(src).hex()=='b88ee3d55916e985974ff62d744330bd8e1f17b20eeb5b4a4ead82ad791663ef'
    n=bytearray(src)
    assert n[0x100:0x104]==b'NCCH' and not n[0x20d]&1
    exe=u32(n,0x1a0)*512
    assert n[exe:exe+8]==b'.code\0\0\0'
    code=exe+512+u32(n,exe+8)
    last=0x100000+u32(n,0x218)
    assert last==0x4fdab8 and len(shim)%4==0 and 0<len(shim)<=0x4fe000-last
    # Preserve the original call's return address. The hook tail calls it.
    site,old=0x4b45b4,0x4942e0
    p=code+site-0x100000
    def link(dest):
        delta=dest-site-8
        assert delta%4==0 and -(1<<25)<=delta<(1<<25)
        return 0xeb000000|((delta//4)&0xffffff)
    assert u32(n,p)==link(old)
    w32(n,p,link(last))
    p=code+last-0x100000
    assert not any(n[p:p+len(shim)])
    n[p:p+len(shim)]=shim
    w32(n,0x218,last+len(shim)-0x100000)
    n[0x160:0x180]=sha(n[0x200:0x600])
    n[exe+0x1e0:exe+0x200]=sha(n[code:code+u32(n,exe+12)])
    n[0x1c0:0x1e0]=sha(n[exe:exe+u32(n,0x1a8)*512])
    return n

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for n in ('portal_cxi','shim','out'):p.add_argument(n,type=Path)
    a=p.parse_args()
    b=build(a.portal_cxi.read_bytes(),a.shim.read_bytes())
    with a.out.open('xb') as f:f.write(b)
    print(f'Private emulator image SHA-256: {sha(b).hex()}')
