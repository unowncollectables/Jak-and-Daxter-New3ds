"""Assemble the exact V3 emulator journal + private Scene E eye overlay."""
from hashlib import sha256
from pathlib import Path
from struct import unpack_from,pack_into
import argparse

BASE=0x100000
LIMITS={'release':(0x47bbc4,0x47bc48),'initialize':(0x47bda0,0x47be60),
        'bridge':(0x47c364,0x47c5b0),'eyes':(0x4c4254,0x4c457c),'metadata':(0x5a51d0,0x5a6000)}
OLD_SHA='56e85bf01c334f3b12d1a4012b77bccc5c39116cefa1111314af183fc100f59a'
def build(original,sections):
    assert sha256(original).hexdigest()==OLD_SHA
    b=bytearray(original)
    def at(n):return unpack_from('<I',original,n)[0]
    x=at(0x1a0)*512;c=x+512
    off=lambda n:c+n-BASE
    assert b[0x100:0x104]==b'NCCH' and b[x:x+8]==b'.code\0\0\0'
    assert at(off(0x4b6450))==0xeb003860 and at(off(0x4b4378))==0x0a000160
    assert b[off(0x991ec0):off(0x991f8c)]==bytes(204)
    assert at(off(0x4c4254))==0xe92d4ff0 and at(off(0x4c457c))==0xe590c000
    assert b[off(0x5a51d0):off(0x5a6000)]==bytes(0x5a6000-0x5a51d0)
    checks=[]
    for name,(start,end) in LIMITS.items():
        frag=sections[name];assert 0<len(frag)<=end-start
        off1=off(start)
        b[off1:off1+len(frag)]=frag
        checks.append((off1,len(frag)))
    call=off(0x4b6450);target=LIMITS['bridge'][0]
    pack_into('<I',b,call,0xeb000000|(((target-0x4b6450-8)//4)&0xffffff))
    b[x+0x1e0:x+0x200]=sha256(b[c:c+at(x+12)]).digest()
    b[0x1c0:0x1e0]=sha256(b[x:x+512*at(0x1a8)]).digest()
    back=bytearray(b)
    for o,n in checks+[(call,4),(x+0x1e0,32),(0x1c0,32)]:
        back[o:o+n]=original[o:o+n]
    assert back==original
    return b

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for n in ('original','build','output'):p.add_argument(n,type=Path)
    a=p.parse_args()
    patched=build(a.original.read_bytes(),{n:(a.build/(n+'.bin')).read_bytes() for n in LIMITS})
    with a.output.open('xb') as f:f.write(patched)
    print('Private runtime test image:',sha256(patched).hexdigest())
