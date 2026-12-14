"""Patch only the exact original money handle decode, retaining stock accounting."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import iter_unpack,unpack_from
EXACT='ba6199e56b26ce5ad419a7618d65664453acd264420877df9171a2a659eb2c97'
BASE=0x100000
START,END=0x3c2d34,0x3c2dc8

def patch(b,code):
    assert sha256(b).hexdigest()==EXACT and len(code)==END-START
    w=lambda i:unpack_from('<I',b,i)[0]
    x=w(0x1a0)*512;c=x+512
    off=lambda a:c+a-BASE
    assert b[0x100:0x104]==b'NCCH' and b[x:x+8]==b'.code\0\0\0'
    assert sha256(b[c:c+w(x+12)]).digest()==b[x+0x1e0:x+0x200]
    assert w(off(START-4))==0xaa000092 and w(off(START))==0xe1a03007
    assert w(off(END))==0xe1a02003 and w(off(0x3c2f10))==0xed8c6a00
    for i,(v,) in enumerate(iter_unpack('<I',b[c:off(0x4fdfe8)])):
        p=BASE+4*i
        if START<=p<END:continue
        assert not START<=v<END
        if v&0x0e000000==0x0a000000:
            d=p+8+(((v&0xffffff)^0x800000)-0x800000)*4
            assert not START<=d<END,(hex(p),hex(d))
    m=bytearray(b);m[off(START):off(END)]=code
    m[x+0x1e0:x+0x200]=sha256(m[c:c+w(x+12)]).digest()
    m[0x1c0:0x1e0]=sha256(m[x:x+512*w(0x1a8)]).digest()
    t=bytearray(m)
    for a,n in ((off(START),len(code)),(x+0x1e0,32),(0x1c0,32)):
        t[a:a+n]=b[a:a+n]
    assert t==b
    return m

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    for k in ('baseline','handle_helper','output'):p.add_argument(k,type=Path)
    a=p.parse_args()
    out=patch(a.baseline.read_bytes(),a.handle_helper.read_bytes())
    with a.output.open('xb') as f:f.write(out)
    print('Private Orb stat validation CXI',sha256(out).hexdigest())
