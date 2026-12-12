"""Repair handling of the native progress enum's zero-extended invalid sentinel."""
import argparse
from hashlib import sha256
from pathlib import Path
from struct import unpack_from, pack_into
BASE='bb470e9084d863c15f5c0aed58c4166ebf49c11ab6e574df9bbba63f72a29296'
# CMN r3,#1; sign only the invalid low word; subtract actual zero.
# Both halves of valid next-screen values still take the unmodified 64-bit path.
WORDS={
    0x3f2c60:(0xe59dc098,0xe3730001),
    0x3f2c64:(0xe1a0efc2,0x01a0cfc3),
    0x3f2c6c:(0xe0dcc00e,0xe0dcc002),
}
def patch(b):
    assert sha256(b).hexdigest()==BASE
    w=lambda n:unpack_from('<I',b,n)[0]
    x=w(0x1a0)*512;c=x+512;n=w(x+12)
    off=lambda a:c+a-0x100000
    assert b[0x100:0x104]==b'NCCH' and b[x:x+8]==b'.code\0\0\0'
    assert w(off(0x3f2c50))==0xe59c3084  # real next display-state low
    assert w(off(0x3f2c54))==0xe59dc094 and w(off(0x3f2c5c))==0xe3a02000
    assert w(off(0x3f2c68))==0xe1530002 and w(off(0x3f2c70))==0xba00000e
    assert w(off(0x3f2c94))==0xe59c30d0 and w(off(0x3f2cbc))==0xe59c30c8
    assert sha256(b[c:c+n]).digest()==b[x+0x1e0:x+0x200]
    assert sha256(b[x:x+512*w(0x1a8)]).digest()==b[0x1c0:0x1e0]
    m=bytearray(b)
    changes=[]
    for a,(old,new) in WORDS.items():
        p=off(a);assert w(p)==old
        pack_into('<I',m,p,new);changes.append((p,4))
    m[x+0x1e0:x+0x200]=sha256(m[c:c+n]).digest()
    m[0x1c0:0x1e0]=sha256(m[x:x+512*w(0x1a8)]).digest()
    changes.extend(((x+0x1e0,32),(0x1c0,32)))
    restore=bytearray(m)
    for a,n in changes:restore[a:a+n]=b[a:a+n]
    assert restore==b
    return m
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('base',type=Path);p.add_argument('out',type=Path)
    a=p.parse_args()
    m=patch(a.base.read_bytes())
    with a.out.open('xb') as f:f.write(m)
    print(sha256(m).hexdigest())
