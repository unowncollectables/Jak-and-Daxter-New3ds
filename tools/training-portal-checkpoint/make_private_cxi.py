"""Private emulator-only checkpoint. Never creates a console installer."""
import argparse, hashlib, struct
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from read_program import analyze

BASE=0x100000
TEXT_END=0x4fd8a8
TAIL=0x4fe000
BSS_PAGE=0x93a000
INIT=0x446cd4
POST_LITERAL=0x447360

def sha(b): return hashlib.sha256(b).digest()
def align(a,b=0x200): return (a+b-1)//b*b
def u32(a,o): return struct.unpack_from('<I',a,o)[0]
def put(a,o,*words): struct.pack_into(f'<{len(words)}I',a,o,*words)

def build(cia, src, shim):
    assert sha(cia).hex()=='37f8245ddb63b8533656fca6e64bcecb9ad6f4b60a4b10477b378a981a974b14'
    assert sha(src).hex()=='0d4365666220efb2cb8d5c1e95f9a0b3fa959070080f03450b481ea114c7bbab'
    raw,segs=analyze(cia)
    assert sha(raw).hex()=='18e86318e39c7f3ad4c3ac0ac0ac3a348fabaf132f4805ed0e0478bce940aec0'
    raw=bytearray(raw)
    assert not any(raw[TEXT_END-BASE:TAIL-BASE])
    assert shim and 0<len(shim)<=TAIL-TEXT_END and len(shim)%4==0
    assert sha(raw[INIT-BASE:INIT-BASE+12]).hex()=='de3b3450b8014dc2e7caee5e03b3d4286c0983e293104d5a721b3daa797a3536'
    assert u32(raw,POST_LITERAL-BASE)==0x6138
    imm=POST_LITERAL-INIT-8
    assert 0<imm<4096
    # Only the original target-warp-out state gets the replacement post adapter.
    put(raw, INIT-BASE, 0xe59f2000|imm, 0xe042200a, 0xe1a00000)
    put(raw, POST_LITERAL-BASE, TEXT_END)
    raw[TEXT_END-BASE:TEXT_END-BASE+len(shim)]=shim
    n=bytearray(src)
    # Clear ExHeader compressed-code flag and extend initialized text inside existing pages.
    n[0x20d]&=~1
    put(n,0x218,TEXT_END-BASE+len(shim))
    old_bss=u32(n,0x23c)
    va,np,sz=segs[2]
    assert va+4096*np+align(old_bss,4096)==BSS_PAGE
    assert align(va+sz+old_bss,4096)==BSS_PAGE
    put(n,0x23c,old_bss+4096)
    n[0x160:0x180]=sha(n[0x200:0x600])
    ep=u32(n,0x1a0)*512
    old=src[ep:ep+u32(n,0x1a4)*512]
    assert old[:8]==b'.code\0\0\0' and old[16:24]==b'icon\0\0\0\0'
    off,sz=struct.unpack_from('<II',old,24)
    icon=old[512+off:512+off+sz]
    assert sha(icon)==old[0x1c0:0x1e0]
    head=bytearray(old[:512])
    put(head,8,0,len(raw))
    put(head,24,len(raw),len(icon))
    head[0x1e0:0x200]=sha(raw)
    exe=head+raw+icon
    exe.extend(bytearray(align(len(exe))-len(exe)))
    n=n[:ep]+exe
    put(n,0x104,len(n)//512)
    put(n,0x1a4,len(exe)//512)
    n[0x1c0:0x1e0]=sha(exe[:u32(n,0x1a8)*512])
    return n

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for n in ('cia','cxi','shim','out'):p.add_argument(n,type=Path)
    a=p.parse_args()
    b=build(a.cia.read_bytes(),a.cxi.read_bytes(),a.shim.read_bytes())
    with a.out.open('xb') as f:f.write(b)
    print(f'Private emulator image SHA-256: {sha(b).hex()}')
