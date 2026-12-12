"""Change only the already-qualified emulator prototype's two draw hooks/text."""
from hashlib import sha256
from pathlib import Path
from struct import unpack_from, pack_into
from argparse import ArgumentParser
EXPECTED='7c8586c85b012f5d97a285bd51e2402ca0f537242d4200cf558828609a6ae7e1'
ST=0x5a5480
def patch(b,code,draw,tail=None):
    assert sha256(b).hexdigest()==EXPECTED and len(code)%4==0
    assert draw%4==0 and ST+4<=draw<ST+len(code)<=0x5a6000
    w=lambda i:unpack_from('<I',b,i)[0]
    h=w(0x1a0)*512;c=h+512;n=w(h+12)
    va=lambda a:c+a-0x100000
    assert sha256(b[c:c+n]).digest()==b[h+0x1e0:h+0x200]
    assert sha256(b[h:h+w(0x1a8)*512]).digest()==b[0x1c0:0x1e0]
    branch=lambda a,z:0xeb000000|(((z-a-8)//4)&0xffffff)
    assert w(va(0x4b2c00))==branch(0x4b2c00,ST)
    assert w(va(0x4c3a44))==branch(0x4c3a44,0x5a56ac)
    m=bytearray(b);changes=[]
    def write(p,d):
        if isinstance(d,int):d=d.to_bytes(4,'little')
        m[p:p+len(d)]=d;changes.append((p,len(d)))
    write(va(ST),code);write(va(0x4c3a44),branch(0x4c3a44,draw))
    if tail is not None:
        assert len(tail)==12*84 and w(0x230)==0x5a6000
        assert sha256(tail).hexdigest()=='1770f4193c22d5e0f6a7cadbe3f8d6a7176ae54656285ec37470306195f25c23'
        addr=0xada000+0x8440
        assert b[va(addr):va(addr+len(tail))]==bytes(len(tail))
        write(va(addr),tail)
        write(0x238,max(w(0x238),addr+len(tail)-w(0x230)))
        write(0x160,sha256(m[0x200:0x600]).digest())
    write(h+0x1e0,sha256(m[c:c+n]).digest())
    write(0x1c0,sha256(m[h:h+w(0x1a8)*512]).digest())
    proof=bytearray(m)
    for p,k in changes:proof[p:p+k]=b[p:p+k]
    assert proof==b
    return m
if __name__=='__main__':
    parser=ArgumentParser(description=__doc__)
    for n in ('base','code','out'):parser.add_argument(n,type=Path)
    parser.add_argument('--draw',type=lambda s:int(s,16),required=True)
    parser.add_argument('--positions',type=Path)
    a=parser.parse_args()
    out=patch(a.base.read_bytes(),a.code.read_bytes(),a.draw,a.positions.read_bytes() if a.positions else None)
    with a.out.open('xb') as f:f.write(out)
    print(sha256(out).hexdigest())
