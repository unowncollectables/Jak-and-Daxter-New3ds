"""Isolated Azahar test of a larger original cinema PCM buffer."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack_into, unpack_from
EXACT='6f6dab9430aa2b0ab5a6783908571d1e2ebf7ec750c22c28dc1b65320ba38491'
PATCH={
    0x4a03c4:(0xe2802060,0xe28020c0),
    0x4a0408:(0xe3540060,0xe35400c0),
    0x4a042c:(0xe1a08308,0xe1a08388),
    0x4a0718:(0xe3750060,0xe37500c0),
    0x4a073c:(0xe2959050,0xe29590a0),
    0x4a0760:(0xe1a0232e,0xe1a023ae),
    0x4a0768:(0xe0433282,0xe0433302),
    0x4a0d30:(0xe1a00400,0xe1a00480),
}
def patch(b):
    assert sha256(b).hexdigest()==EXACT
    w=lambda p:unpack_from('<I',b,p)[0]
    h=w(0x1a0)*512;c=h+512;n=w(h+12)
    assert b[0x100:0x104]==b'NCCH' and b[h:h+8]==b'.code\0\0\0'
    assert sha256(b[c:c+n]).digest()==b[h+0x1e0:h+0x200]
    assert sha256(b[h:h+w(0x1a8)*512]).digest()==b[0x1c0:0x1e0]
    out=bytearray(b)
    changes=[]
    for a,(u,v) in PATCH.items():
        p=c+a-0x100000
        assert w(p)==u
        pack_into('<I',out,p,v);changes.append((p,4))
    out[h+0x1e0:h+0x200]=sha256(out[c:c+n]).digest()
    out[0x1c0:0x1e0]=sha256(out[h:h+w(0x1a8)*512]).digest()
    proof=bytearray(out)
    for p,n in changes+[(h+0x1e0,32),(0x1c0,32)]:proof[p:p+n]=b[p:p+n]
    assert proof==b
    return out

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    p.add_argument('old',type=Path);p.add_argument('new',type=Path);a=p.parse_args()
    data=patch(a.old.read_bytes())
    with a.new.open('xb') as f:f.write(data)
    print(sha256(data).hexdigest())
