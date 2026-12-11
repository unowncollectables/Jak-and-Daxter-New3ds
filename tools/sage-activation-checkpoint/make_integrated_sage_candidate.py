"""Pack the linked authored visual/audio/Sage hooks into the exact private base."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack_into,unpack_from

SITE_MAP={
    0x4b476c: ('village_frame_gate',0x1a000005,0xea000000),
    0x4b28a4: ('village_level_gate',0xe3510003,0xea000000),
    0x4fda44: ('village_warp_witness',0xe12fff3c,0xeb000000),
    0x4b2aec: ('village_far_camera',0x8affff10,0x8a000000),
    0x46d6f4: ('slot24',0xe59f0238,0xea000000),
    0x46d8b0: ('ring_reprime',0xe59a3050,0xea000000),
    0x21d234: ('sage_native_birth_probe',0xe1a0200b,0xea000000),
}

def make(data,blob,syms):
    assert sha256(data).hexdigest()=='60b395d89014b745d5a6db294be0be17ec7490410e4f8df3672231e480f12a2b'
    b=bytearray(data)
    get=lambda a:unpack_from('<I',b,a)[0]
    base=0x100000
    x=512*get(0x1a0)
    c=x+512+get(x+8)
    assert b[0x100:0x104]==b'NCCH' and b[x:x+8]==b'.code\0\0\0' and not b[0x20d]&1
    start=get(0x218)
    end=start+len(blob)
    assert start==0x3fdb6c and start<end<=0x3fe000 and len(blob)%4==0
    assert not any(b[c+start:c+end])
    changed=[(c+start,len(blob)),(0x218,4),(0x160,32),(x+0x1e0,32),(0x1c0,32)]
    def put(a,v):pack_into('<I',b,a,v)
    def patch(site,want,new):
        off=c+site-base
        assert get(off)==want
        put(off,new)
        changed.append((off,4))
    for site,(sym,prior,opcode) in SITE_MAP.items():
        dst=syms[sym]
        assert base+start<=dst<base+end and dst%4==0
        d=dst-site-8
        assert -(1<<25)<=d<(1<<25)
        patch(site,prior,opcode|((d//4)&0xffffff))
    for pc,word in [(0x46e1c8,0xe3a00c2d),(0x46e0c4,0xe3750c2d),(0x46e0d4,0xe3a0cc2d)]:
        patch(pc,word,(word&~0xfff)|0xc5a)
    patch(0x46d6c8,0xe294100a,0xe2941016)
    b[c+start:c+end]=blob
    put(0x218,end)
    b[0x160:0x180]=sha256(b[0x200:0x600]).digest()
    b[x+0x1e0:x+0x200]=sha256(b[c:c+get(x+12)]).digest()
    b[0x1c0:0x1e0]=sha256(b[x:x+512*get(0x1a8)]).digest()
    assert all(q==r or any(a<=i<a+n for a,n in changed) for i,(q,r) in enumerate(zip(data,b)))
    return b

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    for n in ('parent','blob','symbols','out'):p.add_argument(n,type=Path)
    a=p.parse_args()
    syms={name:int(addr,16) for addr,_,name in [l.split() for l in a.symbols.read_text().splitlines() if len(l.split())==3]}
    pkg=make(a.parent.read_bytes(),a.blob.read_bytes(),syms)
    with a.out.open('xb') as f:f.write(pkg)
    print('Coherent Sage/terrain/audio/camera private diagnostic:',sha256(pkg).hexdigest())
