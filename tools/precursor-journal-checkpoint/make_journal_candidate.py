"""Private exact-image bridge for the authored journal. No save or SD edits."""
import argparse
from hashlib import sha256
from pathlib import Path
from struct import unpack_from,pack_into

BASE=0x100000
OLD_END=0x6cb000
ART=0x93b000
ART_LEN=355970
EXPECTED='94986c15c823245e04c0f1aed9293b1b2805ea5c8d5aac7b5c0cd3e0e800bf35'
SECTIONS={
 'old_init': (0x47bbac,0x47bc48),
 'old_status': (0x47bd08,0x47bd6c),
 'old_load': (0x47bd6c,0x47be60),
 'old_select': (0x47be60,0x47bee8),
 'old_present': (0x47bee8,0x47c5b0),
}

def verify_exefs(image,offset):
    rd=lambda o:unpack_from('<I',image,o)[0]
    for i in range(10):
        o=offset+i*16
        name=image[o:o+8].rstrip(b'\0')
        if not name: continue
        start=offset+512+rd(o+8)
        end=start+rd(o+12)
        where=offset+0x1e0-i*0x20
        assert sha256(image[start:end]).digest()==image[where:where+32],name

def make(src,patch,art):
    assert sha256(src).hexdigest()==EXPECTED
    assert len(art)==ART_LEN
    rd=lambda o:unpack_from('<I',src,o)[0]
    ex=0x200
    x=rd(0x1a0)*512
    c=x+512
    old_code=rd(x+12)
    data=rd(ex+0x30)
    pages=rd(ex+0x34)
    size=rd(ex+0x38)
    bss=rd(ex+0x3c)
    assert src[0x100:0x104]==b'NCCH' and not src[0x20d]&1 and src[0x18f]==7
    assert src[x:x+8]==b'.code\0\0\0' and rd(x+8)==0 and rd(0x1b0)==0
    assert BASE+old_code==data+pages*4096==OLD_END
    assert data<=data+size<=OLD_END and ((OLD_END+bss+4095)&~4095)==ART
    assert sha256(src[ex:ex+0x400]).digest()==src[0x160:0x180]
    verify_exefs(src,x)
    mapped_extra=bytes(ART-OLD_END)+art
    mapped_extra+=bytes((-len(mapped_extra))%4096)
    delta=len(mapped_extra)
    after_code=c+old_code
    img=bytearray(src[:after_code]+mapped_extra+src[after_code:])
    def put(o,n):pack_into('<I',img,o,n)
    for name,(a,z) in SECTIONS.items():
        frag=patch[name];assert 4<=len(frag)<=z-a
        off=c+a-BASE
        img[off:off+len(frag)]=frag
    # Same native address for every pre-existing static object. Expand the
    # initialized .data pages over exact zero-filled prior BSS and append art.
    put(ex+0x34,pages+delta//4096)
    put(ex+0x38,(ART-data)+len(art))
    put(ex+0x3c,0)
    put(x+12,old_code+delta)
    for i in range(1,10):
        o=x+i*16
        if src[o:o+8]!=bytes(8):
            assert rd(o+8)>=old_code
            put(o+8,rd(o+8)+delta)
    put(0x104,rd(0x104)+delta//512)
    put(0x1a4,rd(0x1a4)+delta//512)
    assert len(img)==rd(0x104)*512+delta
    img[x+0x1e0:x+0x200]=sha256(img[c:c+old_code+delta]).digest()
    img[0x1c0:0x1e0]=sha256(img[x:x+512*rd(0x1a8)]).digest()
    img[0x160:0x180]=sha256(img[ex:ex+0x400]).digest()
    assert img[c+0x4b4378-BASE:c+0x4b437c-BASE]==src[c+0x4b4378-BASE:c+0x4b437c-BASE]
    assert unpack_from('<I',img,c+0x4b43a0-BASE)[0]==0xe1a00000
    verify_exefs(img,x)
    # Prove only these exact original sections and fields changed.
    check=bytearray(img[:after_code]+img[after_code+delta:])
    for i in range(1,10):
        o=x+i*16
        if src[o:o+8]!=bytes(8):check[o+8:o+12]=src[o+8:o+12]
    for off,n in [(ex+0x34,12),(x+12,4),(0x104,4),(0x1a4,4),
                  (x+0x1e0,32),(0x1c0,32),(0x160,32)]+[
        (c+a-BASE,len(patch[name])) for name,(a,z) in SECTIONS.items()]:
        check[off:off+n]=src[off:off+n]
    assert check==src
    return img

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for n in ('base','work','out'):p.add_argument(n,type=Path)
    a=p.parse_args()
    fragments={k:(a.work/(k+'.bin')).read_bytes() for k in SECTIONS}
    out=make(a.base.read_bytes(),fragments,(a.work/'journal_art.raw').read_bytes())
    with a.out.open('xb') as f:f.write(out)
    print('Private Azahar test image SHA-256:',sha256(out).hexdigest())
