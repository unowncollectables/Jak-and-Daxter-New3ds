"""Check the GPU queue fence and known private Beach entry in the exact port.

For a read-only diagnosis. It does not modify the executable or thread.
The Citro3D section should be obtained from the known local SDK archive.
"""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import iter_unpack,unpack_from

SHA="7b3bd52d1db3897b733042c2a67a8c654259a3db6b1503d4dd889736227c0661"
BASE=0x100000
BEGIN=0x4c99c8
SCENE=0x47c364
HOOK=0x4c4838

def mask(w):
    if w & 0x0e000000 == 0x0a000000: return w & 0xff000000
    if w & 0x0f7f0000 == 0x051f0000: return w & 0xffff0000
    return w

def branch(a,w):
    assert w&0x0e000000==0x0a000000
    return a+8+(((w&0xffffff)^0x800000)-0x800000)*4


def audit(binary,sdk):
    if sha256(binary).hexdigest()!=SHA:
        raise ValueError("expected exact qualified outer coast private CXI")
    xl=unpack_from("<I",binary,0x1a0)[0]*512
    t=binary[xl+512:xl+512+0x3fe000]
    text=[w for w, in iter_unpack("<I",t)]
    ref=tuple(mask(w) for w, in iter_unpack("<I",sdk[:0xcc]))
    assert len(ref)==51
    prefix=ref[:8]
    masked=list(map(mask,text))
    n=len(ref)
    cand=[BASE+i*4 for i,w in enumerate(masked[:-n]) if w==ref[0] and
          tuple(masked[i:i+8])==prefix and tuple(masked[i:i+n])==ref]
    assert cand==[BEGIN],cand
    word=lambda a:text[(a-BASE)//4]
    assert word(0x4b6358)==0xe3a00001  # SYNCDRAW, not NONBLOCK.
    assert branch(0x4b635c,word(0x4b635c))==BEGIN
    assert word(0x4b6360)==0xe3500000  # result checked
    assert word(0x4b6364)&0xff000000==0x0a000000  # failure route
    assert branch(0x4b6364,word(0x4b6364))==0x4b475c
    assert branch(0x4b6450,word(0x4b6450))==SCENE
    assert branch(0x47c3c0,word(0x47c3c0))==HOOK
    assert branch(0x4c41a8,word(0x4c41a8))==0x4d44f0  # loader's GSP flush
    expected={SCENE:[0x4b6450],HOOK:[0x47c3c0]}
    refs={key:[] for key in expected}
    for i,w in enumerate(text):
        a=BASE+4*i
        if w&0x0e000000==0x0a000000:
            b=branch(a,w)
            if b in refs:refs[b].append(a)
    assert refs==expected,refs
    print("Verified exact 51-word Citro3D FrameBegin, SYNCDRAW success branch,",
          "unique Scene E caller and loader GSP cache flush.")


if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    p.add_argument("cxi",type=Path)
    p.add_argument("frame_begin_section",type=Path)
    a=p.parse_args()
    audit(a.cxi.read_bytes(),a.frame_begin_section.read_bytes())
