"""Build an exact-image Azahar variant with a read-only native pause overlay."""
import argparse
from hashlib import sha256
from pathlib import Path
from struct import iter_unpack,unpack_from,pack_into
SHA='c78fce4cecabcecaffa5a50e7a7a715293324c433c62ae256bdea6dac1f72dc1'
TEXT,LOG,END,HOOK=0x100000,0x4adfb4,0x4ae7a8,0x4b4814
PANEL=0x9c4000
BYTES=326*222*3+12*282*31*3+46*258*17*3

def patch(b,code,art,entry):
    assert sha256(b).hexdigest()==SHA and len(art)==BYTES
    assert len(code)<=END-LOG and LOG+4<=entry<LOG+len(code) and entry%4==0
    w=lambda o:unpack_from('<I',b,o)[0]
    ex=0x200;x=w(0x1a0)*512;c=x+512;ce=w(x+12)
    off=lambda a:c+a-TEXT
    dp,mapped,used,bss=unpack_from('<4I',b,ex+0x30)
    assert b[0x100:0x104]==b'NCCH' and b[x:x+8]==b'.code\0\0\0'
    assert w(x+8)==0 and not w(0x1b0) and not bss
    assert dp+mapped*4096==PANEL==TEXT+ce
    assert used<=mapped*4096 and ce%4096==0
    assert sha256(b[ex:ex+0x400]).digest()==b[0x160:0x180]
    assert sha256(b[c:c+ce]).digest()==b[x+0x1e0:x+0x200]
    assert sha256(b[x:x+512*w(0x1a8)]).digest()==b[0x1c0:0x1e0]
    def branch(src,dst):return 0xeb000000|(((dst-src-8)//4)&0xffffff)
    assert w(off(HOOK))==branch(HOOK,0x4cbfac) and w(off(0x4b5c18))==branch(0x4b5c18,LOG)
    refs=[]
    for i,(v,) in enumerate(iter_unpack('<I',b[c:off(0x4fdfe8)])):
        p=TEXT+4*i
        if LOG<=p<END:continue
        assert not LOG<=v<END
        if v&0x0e000000==0x0a000000:
            d=p+8+(((v&0xffffff)^0x800000)-0x800000)*4
            if LOG<=d<END:refs.append((p,d))
    assert refs==[(0x4b5c18,LOG)],refs
    ext=art+bytes(-len(art)%4096)
    delta=len(ext);ae=c+ce
    m=bytearray(b[:ae]+ext+b[ae:])
    changes=[]
    def put(o,n):
        pack_into('<I',m,o,n);changes.append((o,4))
    def copy(o,content):
        m[o:o+len(content)]=content;changes.append((o,len(content)))
    copy(off(LOG),code);put(off(HOOK),branch(HOOK,entry))
    put(ex+0x34,mapped+delta//4096);put(ex+0x38,(PANEL-dp)+len(art))
    put(x+12,ce+delta)
    for i in range(1,10):
        o=x+i*16
        if b[o:o+8]!=bytes(8):
            assert w(o+8)>=ce
            put(o+8,w(o+8)+delta)
    put(0x104,w(0x104)+delta//512);put(0x1a4,w(0x1a4)+delta//512)
    copy(x+0x1e0,sha256(m[c:c+ce+delta]).digest())
    copy(0x1c0,sha256(m[x:x+512*w(0x1a8)]).digest())
    copy(0x160,sha256(m[ex:ex+0x400]).digest())
    assert len(m)==len(b)+delta
    proof=bytearray(m[:ae]+m[ae+delta:])
    for o,n in changes:proof[o:o+n]=b[o:o+n]
    assert proof==b
    return m
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for key in ('base','code','art','out'):p.add_argument(key,type=Path)
    p.add_argument('--entry',required=True,type=lambda a:int(a,16))
    a=p.parse_args();m=patch(a.base.read_bytes(),a.code.read_bytes(),a.art.read_bytes(),a.entry)
    with a.out.open('xb') as f:f.write(m)
    print(sha256(m).hexdigest())
