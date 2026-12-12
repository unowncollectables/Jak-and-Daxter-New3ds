"""Replace only the scoped first-bridge QA hooks with their two-bridge replay."""
from pathlib import Path
from hashlib import sha256
from struct import unpack_from
import argparse

IN='6ff44f0f78d61deae7e892170cb80710e0e5d60e999b5e2e2b54567d4f67d71a'
OUT='8dbe68eadc2345734ded3aaf9890f77957180d252b1f62e35ee791ea19ba2754'

def patch(image,prior,updated):
    if sha256(image).hexdigest()!=IN:raise ValueError('Incorrect original QA image')
    p=bytearray(image)
    w=lambda n:unpack_from('<I',p,n)[0]
    ex=w(0x1a0)*512;start=ex+512+w(ex+8);end=start+w(ex+12)
    for name,addr,cap in (('text',0x5a5830,208),('gate',0x5a5b60,160)):
        off=start+addr-0x100000
        old=prior[name];new=updated[name]
        if not 0<len(new)<=cap or not 0<len(old)<=cap or p[off:off+cap]!=old.ljust(cap,b'\0'):
            raise ValueError(f'Unexpected {name} or section overflow')
        p[off:off+cap]=new.ljust(cap,b'\0')
    p[ex+0x1e0:ex+0x200]=sha256(p[start:end]).digest()
    p[0x1c0:0x1e0]=sha256(p[ex:ex+w(0x1a8)*512]).digest()
    if sha256(p).hexdigest()!=OUT:raise ValueError('Incorrect exact witness output')
    return p

if __name__=='__main__':
    a=argparse.ArgumentParser(description=__doc__)
    for k in ('base','old_text','old_gate','new_text','new_gate','out'):
        a.add_argument(k,type=Path)
    v=a.parse_args()
    p=patch(v.base.read_bytes(),{'text':v.old_text.read_bytes(),'gate':v.old_gate.read_bytes()},
            {'text':v.new_text.read_bytes(),'gate':v.new_gate.read_bytes()})
    with v.out.open('xb') as f:f.write(p)
    print(sha256(p).hexdigest())
