"""Make a private exact Scene E prop cue candidate, no game data bundled."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import iter_unpack,pack_into,unpack_from

BASE=0x100000
EXACT="b2ba17a3282baa87e1364b4dbb79b6fa8a454f4a9e85c767779a44c1fde02e91"
START,END=0x4c4838,0x4c4894
HOOK=0x47c3c0
VOICE=0x4a03c4

def build(b,code):
    assert sha256(b).hexdigest()==EXACT and 0<len(code)<=END-START and not len(code)%4
    word=lambda p:unpack_from("<I",b,p)[0]
    x=word(0x1a0)*512;c=x+512
    off=lambda at:c+at-BASE
    assert b[0x100:0x104]==b"NCCH" and b[x:x+8]==b".code\0\0\0"
    assert sha256(b[c:c+word(x+12)]).digest()==b[x+0x1e0:x+0x200]
    assert b[off(0x991f74):off(0x991f78)]==bytes(4)
    assert word(off(HOOK))==0xeb01206f and word(off(VOICE))==0xe2802060
    # Only an obsolete suffix of the previously compacted draw veneers.
    for i,(w,) in enumerate(iter_unpack("<I",b[c:off(0x4fe000)])):
        a=BASE+4*i
        if START<=a<END:continue
        assert not START<=w<END
        if w&0x0e000000==0x0a000000:
            t=a+8+(((w&0xffffff)^0x800000)-0x800000)*4
            assert not START<=t<END,(hex(a),hex(t))
    p=bytearray(b)
    p[off(START):off(START)+len(code)]=code
    pack_into("<I",p,off(HOOK),0xeb000000|(((START-HOOK-8)//4)&0xffffff))
    p[x+0x1e0:x+0x200]=sha256(p[c:c+word(x+12)]).digest()
    p[0x1c0:0x1e0]=sha256(p[x:x+512*word(0x1a8)]).digest()
    restored=bytearray(p)
    for a,n in ((off(START),len(code)),(off(HOOK),4),(x+0x1e0,32),(0x1c0,32)):
        restored[a:a+n]=b[a:a+n]
    assert restored==b
    return p

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    for name in ("baseline","code","output"):p.add_argument(name,type=Path)
    a=p.parse_args()
    b=build(a.baseline.read_bytes(),a.code.read_bytes())
    with a.output.open("xb") as f:f.write(b)
    print("Private Beach prop-cue CXI",sha256(b).hexdigest())
