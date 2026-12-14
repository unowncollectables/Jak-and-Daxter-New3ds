"""Private emulator candidate only. Handheld builds need normally linked code."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import unpack_from
HASHES=('810616514bad594c3a391cd2e2973adff6205c7e9d68062b0bc2242ac4b72928',
        'de2e5654485e7203eb3c57504d0ac6db8990f3f059c95a8264be712f81e84f5d',
        'd7d30e3a9d2ddedc05a21e262b2acd1cfce97bb682c1fd844260970673638ba6')

def patch(b,code,stage,uv,draw_addr):
    assert tuple(sha256(q).hexdigest() for q in (b,stage,uv))==HASHES
    st=0x5a5480
    assert len(code)%4==0 and st+4<=draw_addr<st+len(code)<=0x5a6000
    ex=0x200
    w=lambda o:unpack_from('<I',b,o)[0]
    h=w(0x1a0)*512;c=h+512;n=w(h+12)
    off=lambda a:c+a-0x100000
    assert (w(ex+0x10),w(ex+0x14),w(ex+0x18))==(0x100000,0x3fe,0x3fdfe8)
    assert (w(ex+0x20),w(ex+0x24),w(ex+0x28))==(0x4fe000,0xa8,0xa71d0)
    assert w(ex+0x30)==0x5a6000
    assert sha256(b[ex:ex+1024]).digest()==b[0x160:0x180]
    assert sha256(b[c:c+n]).digest()==b[h+0x1e0:h+0x200]
    assert sha256(b[h:h+512*w(0x1a8)]).digest()==b[0x1c0:0x1e0]
    assert b[off(st):off(0x5a6000)]==bytes(0x5a6000-st)
    tab=0xada200+32768
    assert b[off(tab):off(tab+len(uv))]==bytes(len(uv))
    branch=lambda a,z:0xeb000000|(((z-a-8)//4)&0xffffff)
    assert w(off(0x4b2c00))==branch(0x4b2c00,0x4ae6bc)
    assert w(off(0x4c3a44))==branch(0x4c3a44,0x4c8c5c)
    # This exact isolated emulator lane folds RO into the text mapping without
    # relocating or changing any preexisting RO byte. Do not package it.
    m=bytearray(b);edits=[]
    def wr(o,a):
        if isinstance(a,int): a=a.to_bytes(4,'little')
        m[o:o+len(a)]=a;edits.append((o,len(a)))
    wr(ex+0x14,0x4a6);wr(ex+0x18,0x4a6000)
    wr(ex+0x20,0x5a6000);wr(ex+0x24,0);wr(ex+0x28,0)
    wr(ex+0x38,max(w(ex+0x38),tab+len(uv)-w(ex+0x30)))
    wr(off(st),code);wr(off(tab),uv)
    wr(off(0x4b2c00),branch(0x4b2c00,st));wr(off(0x4c3a44),branch(0x4c3a44,draw_addr))
    wr(h+0x1e0,sha256(m[c:c+n]).digest())
    wr(0x1c0,sha256(m[h:h+512*w(0x1a8)]).digest())
    wr(0x160,sha256(m[ex:ex+1024]).digest())
    proof=bytearray(m)
    for o,l in edits:proof[o:o+l]=b[o:o+l]
    assert proof==b
    return m

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    for n in ('base','code','stage','uv','out'):p.add_argument(n,type=Path)
    p.add_argument('--draw',type=lambda x:int(x,16),required=True)
    a=p.parse_args();out=patch(*(p.read_bytes() for p in (a.base,a.code,a.stage,a.uv)),a.draw)
    with a.out.open('xb') as f:f.write(out)
    print(sha256(out).hexdigest())
