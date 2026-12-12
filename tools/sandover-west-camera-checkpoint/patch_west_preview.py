"""Pack the normally compiled render-only camera math into the private preview test lane."""
from hashlib import sha256
from pathlib import Path
from struct import unpack_from
import sys

def patch(b,code):
    assert sha256(b).hexdigest()=='ed73b4ff66bc89ec30fa0dc995d727904c4aa0db2e64333e3b3f94a8cc7f0337'
    assert 0<len(code)<=0x700 and len(code)%4==0
    w=lambda a:unpack_from('<I',b,a)[0]
    h=w(0x1a0)*512;c=h+512;n=w(h+12)
    off=lambda a:c+a-0x100000
    start=0x5a5900;hook=0x4b2bd8;state=0xada000+0x88c0
    assert w(off(hook))==(0xeb000000|(((start-hook-8)//4)&0xffffff)) and w(0x230)==0x5a6000
    assert b[off(start)+72:off(start)+len(code)]==bytes(len(code)-72)
    assert b[off(state):off(state)+40]==bytes(40)
    m=bytearray(b);edits=[]
    def wr(o,v):
        if isinstance(v,int):v=v.to_bytes(4,'little')
        m[o:o+len(v)]=v;edits.append((o,len(v)))
    wr(off(start),code)
    wr(off(hook),0xeb000000|(((start-hook-8)//4)&0xffffff))
    wr(0x238,max(w(0x238),state+40-w(0x230)))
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
