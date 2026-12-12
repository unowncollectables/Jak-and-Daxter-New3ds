"""Replace only the audited port-owned Beach draw cue in the exact candidate."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import unpack_from

EXACT="7b3bd52d1db3897b733042c2a67a8c654259a3db6b1503d4dd889736227c0661"
BASE,START,END,HOOK=0x100000,0x4c4838,0x4c4894,0x47c3c0

def patch(b,code):
    assert sha256(b).hexdigest()==EXACT and len(code)==END-START
    word=lambda p:unpack_from("<I",b,p)[0]
    x=word(0x1a0)*512;c=x+512
    off=lambda at:c+at-BASE
    assert b[0x100:0x104]==b"NCCH" and b[x:x+8]==b".code\0\0\0"
    assert sha256(b[c:c+word(x+12)]).digest()==b[x+0x1e0:x+0x200]
    assert word(off(HOOK))==0xeb01211c and word(off(0x4c4584))==0xe3a0c001
    assert (off(HOOK)+8+((word(off(HOOK))&0xffffff)<<2))==off(START)
    p=bytearray(b)
    p[off(START):off(END)]=code
    p[x+0x1e0:x+0x200]=sha256(p[c:c+word(x+12)]).digest()
    p[0x1c0:0x1e0]=sha256(p[x:x+512*word(0x1a8)]).digest()
    for a,z in ((off(START),off(END)),(x+0x1e0,x+0x200),(0x1c0,0x1e0)):
        assert p[a:z]!=b[a:z]
        p[a:z]=b[a:z]
    assert p==b
    p[off(START):off(END)]=code
    p[x+0x1e0:x+0x200]=sha256(p[c:c+word(x+12)]).digest()
    p[0x1c0:0x1e0]=sha256(p[x:x+512*word(0x1a8)]).digest()
    return bytes(p)

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    for v in ("baseline","cue","output"):p.add_argument(v,type=Path)
    a=p.parse_args()
    data=patch(a.baseline.read_bytes(),a.cue.read_bytes())
    with a.output.open("xb") as out:out.write(data)
    print("Exact isolated CXI",sha256(data).hexdigest())
