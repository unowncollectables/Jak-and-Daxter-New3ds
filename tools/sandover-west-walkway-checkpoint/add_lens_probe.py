"""Private read-only stock Village camera probe on the measured combined image."""
from hashlib import sha256
from pathlib import Path
from struct import unpack_from
import sys

def patch(b,code):
    assert sha256(b).hexdigest()=='9a937b0159a642ae1f7627781e0761eedf7b45a6ba36fffda7220425086b1864'
    assert 0<len(code)<=256 and len(code)%4==0
    w=lambda a:unpack_from('<I',b,a)[0]
    h=w(0x1a0)*512;c=h+512;n=w(h+12)
    off=lambda a:c+a-0x100000
    start=0x5a5900;hook=0x4b2bd8;state=0xada000+0x88c0
    assert w(off(hook))==0xeb004667 and w(0x230)==0x5a6000
    assert b[off(start):off(start)+len(code)]==bytes(len(code))
    assert b[off(state):off(state)+24]==bytes(24)
    m=bytearray(b);edits=[]
    def wr(o,v):
        if isinstance(v,int):v=v.to_bytes(4,'little')
        m[o:o+len(v)]=v;edits.append((o,len(v)))
    wr(off(start),code)
    wr(off(hook),0xeb000000|(((start-hook-8)//4)&0xffffff))
    wr(0x238,max(w(0x238),state+24-w(0x230)))
    wr(0x160,sha256(m[0x200:0x600]).digest())
    wr(h+0x1e0,sha256(m[c:c+n]).digest())
    wr(0x1c0,sha256(m[h:h+w(0x1a8)*512]).digest())
    q=bytearray(m)
    for p,k in edits:q[p:p+k]=b[p:p+k]
    assert q==b
    return m

if __name__=='__main__':
    b,c,o=map(Path,sys.argv[1:])
    out=patch(b.read_bytes(),c.read_bytes())
    with o.open('xb') as f:f.write(out)
    print(sha256(out).hexdigest())
