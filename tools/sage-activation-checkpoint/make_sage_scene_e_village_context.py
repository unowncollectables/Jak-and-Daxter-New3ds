"""Scoped visual A/B: use the stock Village backdrop if already loaded.

It does not change the camera track, scene index, audio or story state.
Keep unchanged candidates until actual frames have qualified the experiment.
"""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack_into,unpack_from

HOOK=0x4b6eb8
KEEP=0x4b475c
VISUAL=0x4b6308

def armbranch(pc,dst,cond):
    rel=dst-pc-8
    assert rel%4==0 and -(1<<25)<=rel<(1<<25)
    return (cond<<28)|0x0a000000|((rel//4)&0x00ffffff)

def prepare(data):
    assert sha256(data).hexdigest()=='7e53618c736ee0937de37ba5c2bf70ee110d768b4d93e6ba3f3eae5a9732b597'
    b=bytearray(data)
    get=lambda a:unpack_from('<I',b,a)[0]
    def put(a,v):pack_into('<I',b,a,v)
    base=0x100000
    x=512*get(0x1a0)
    c=x+512+get(x+8)
    assert b[0x100:0x104]==b'NCCH' and b[x:x+8]==b'.code\0\0\0' and not b[0x20d]&1
    start=get(0x218)
    assert start==0x3fdfdc and not any(b[c+start:c+start+12])
    site=c+HOOK-base
    assert get(site)==0x1afff627 and get(site-8)==0xe3570005
    assert get(site+4)==0xe28dac0b
    assert get(c+VISUAL-base)==0xe3a03000
    assert get(c+VISUAL-base+8)==0xe519320c
    va=base+start
    # Use existing Village background context only if the native slot is six.
    # Do not use the different movie's twenty-segment Beach/SAISA branch.
    put(site,armbranch(HOOK,va,1))
    put(c+start,0xe3570006)
    put(c+start+4,armbranch(va+4,KEEP,1))
    put(c+start+8,armbranch(va+8,VISUAL,14))
    put(0x218,start+12)
    b[0x160:0x180]=sha256(b[0x200:0x600]).digest()
    b[x+0x1e0:x+0x200]=sha256(b[c:c+get(x+12)]).digest()
    b[0x1c0:0x1e0]=sha256(b[x:x+512*get(0x1a8)]).digest()
    allowed=[(site,4),(c+start,12),(0x218,4),(0x160,32),(x+0x1e0,32),(0x1c0,32)]
    assert all(a==z or any(p<=i<p+n for p,n in allowed) for i,(a,z) in enumerate(zip(data,b)))
    return b

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    p.add_argument('baseline',type=Path)
    p.add_argument('output',type=Path)
    a=p.parse_args()
    d=prepare(a.baseline.read_bytes())
    with a.output.open('xb') as f:f.write(d)
    print('Private original camera scene E draw test:',sha256(d).hexdigest())
