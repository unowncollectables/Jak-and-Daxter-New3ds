"""Build the exact native admission diagnostic, not a release CXI.

Consumes a private base executable and locally assembled QA sections.
No cooked game data, backups, cheats, or saves are created by this script.
"""
from argparse import ArgumentParser
from pathlib import Path
from struct import unpack_from,pack_into
from hashlib import sha256

BASE='aebd56886e1a47cf55b4d1554db5d849f4df33c4c372d96ffd46e160772ed78f'
OUT='c91f8e7d59edb6d342f673c918ec69ace2f9d19500ef57ae49f6236ab674b9b6'

def patch(base,text,gate):
    if sha256(base).hexdigest()!=BASE:raise ValueError('Wrong exact base')
    p=bytearray(base)
    w=lambda x:unpack_from('<I',base,x)[0]
    ex=w(0x1a0)*512
    start=ex+512+w(ex+8)
    end=start+w(ex+12)
    if end>len(base):raise ValueError('Invalid executable extent')
    addr=lambda x:start+x-0x100000
    for raw,at,cap in ((text,0x5a5830,208),(gate,0x5a5b60,160)):
        off=addr(at)
        if not 0<len(raw)<=cap or any(base[off:off+cap]):
            raise ValueError('Invalid witness section')
        p[off:off+len(raw)]=raw
    for call,old,target in ((0x1ff6bc,0xe8bd8010,0x5a5830),(0x21d234,0xea0b834d,0x5a5b60)):
        if w(addr(call))!=old:raise ValueError('Wrong call site')
        pack_into('<I',p,addr(call),0xea000000|(((target-call-8)//4)&0xffffff))
    p[ex+0x1e0:ex+0x200]=sha256(p[start:end]).digest()
    p[0x1c0:0x1e0]=sha256(p[ex:ex+w(0x1a8)*512]).digest()
    if sha256(p).hexdigest()!=OUT:raise ValueError('Wrong diagnostic output')
    return p

if __name__=='__main__':
    a=ArgumentParser(description=__doc__)
    for x in ('base','text','gate','output'):a.add_argument(x,type=Path)
    v=a.parse_args()
    out=patch(v.base.read_bytes(),v.text.read_bytes(),v.gate.read_bytes())
    with v.output.open('xb') as f:f.write(out)
    print(sha256(out).hexdigest())
