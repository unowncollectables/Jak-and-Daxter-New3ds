"""Exact private playable image: reuse native original day-clock texture compositor."""
from hashlib import sha256
from pathlib import Path
from struct import pack_into,unpack_from,iter_unpack
import argparse
BASE='941fe697cb72a5064c3a2d5011d600a2e0f905fcc400c1f228b6e01b6a5e5815'
CURVE='63bbb4461716a283c77cb8b843032efc65bcfbb39a84a181319bcf839a550237'
TEX='15fb01489b4e8155ad54fe25f6a39effa5a107862bb09f4e480d3d2645631c8f'
ST,ED,HOOK,DATA=0x4ae6bc,0x4ae7a8,0x4b2c00,0xada000
def patch(b,c,curve,stage):
    assert [sha256(q).hexdigest() for q in (b,curve,stage)]==[BASE,CURVE,TEX]
    assert unpack_from('<4s5I',curve)==(b'J3SK',1,32,32,8,24)
    assert len(curve)==168+32768 and 4<=len(c)<=ED-ST and len(c)%4==0
    for i,(x,y,l,h) in enumerate(iter_unpack('<BBHH',curve[24:168])):
        assert x<8 and y<8,i
    ex=0x200
    w=lambda o:unpack_from('<I',b,o)[0]
    h=w(0x1a0)*512;base=h+512;n=w(h+12)
    off=lambda a:base+a-0x100000
    assert b[0x100:0x104]==b'NCCH' and b[h:h+8]==b'.code\0\0\0'
    assert sha256(b[ex:ex+0x400]).digest()==b[0x160:0x180]
    assert sha256(b[base:base+n]).digest()==b[h+0x1e0:h+0x200]
    assert sha256(b[h:h+512*w(0x1a8)]).digest()==b[0x1c0:0x1e0]
    dp,pages,sz,bss=unpack_from('<4I',b,ex+0x30)
    assert dp+pages*4096==DATA==0x100000+n and bss==w(0x1b0)==w(h+8)==0
    def branch(x,y):return 0xeb000000|(((y-x-8)//4)&0xffffff)
    assert w(off(HOOK))==branch(HOOK,0x4c457c)
    assert w(off(HOOK-4))==0xe2880c01 # native scene + 0x100, loaded only as Training cliffs
    for i,(v,) in enumerate(iter_unpack('<I',b[base:off(0x4fdfe8)])):
        p=0x100000+i*4
        if 0x4adfb4<=p<ED:
            continue # replacement diagnostics use only the independently linked used prefix
        assert not ST<=v<ED
        if v&0x0e000000==0x0a000000:
            q=p+8+(((v&0xffffff)^0x800000)-0x800000)*4
            assert not ST<=q<ED,(hex(p),hex(q))
    art=bytearray(512)
    pack_into('<I',art,0x12c,DATA+512)
    pack_into('<I',art,0x1c0,0xffffffff)
    art[0x130:0x1c0]=curve[24:168]
    art[0x1c5]=1 # suppress confusing stock Beach-specific diagnostic label
    art+=curve[168:]
    used=len(art)
    art+=bytes(-used%4096)
    delta=len(art);end=base+n
    m=bytearray(b[:end]+art+b[end:]);changes=[]
    def put(o,k):
        pack_into('<I',m,o,k);changes.append((o,4))
    def copy(o,d):
        m[o:o+len(d)]=d;changes.append((o,len(d)))
    copy(off(ST),c);put(off(HOOK),branch(HOOK,ST))
    put(ex+0x34,pages+delta//4096);put(ex+0x38,(DATA-dp)+used)
    put(h+12,n+delta);put(0x104,w(0x104)+delta//512)
    put(0x1a4,w(0x1a4)+delta//512)
    for i in range(1,10):
        q=h+i*16
        if b[q:q+8]!=bytes(8):
            assert w(q+8)>=n
            put(q+8,w(q+8)+delta)
    copy(h+0x1e0,sha256(m[base:base+n+delta]).digest())
    copy(0x1c0,sha256(m[h:h+512*w(0x1a8)]).digest())
    copy(0x160,sha256(m[ex:ex+0x400]).digest())
    proof=bytearray(m[:end]+m[end+delta:])
    for q,n in changes:proof[q:q+n]=b[q:q+n]
    assert proof==b
    return m
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for n in ('base','code','curve','stage','out'):p.add_argument(n,type=Path)
    a=p.parse_args()
    m=patch(*(p.read_bytes() for p in (a.base,a.code,a.curve,a.stage)))
    with a.out.open('xb') as f:f.write(m)
    print(sha256(m).hexdigest())
