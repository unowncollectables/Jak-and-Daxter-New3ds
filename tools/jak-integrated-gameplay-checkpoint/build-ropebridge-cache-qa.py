"""Assemble the exact first-bridge experimental cache adapter into a private base."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import unpack_from,pack_into

BASE='21df2af5af36454feac23f80cdc32445ae6a027ef5d782bfa873c7bcdc3fa443'
OUT='6ff44f0f78d61deae7e892170cb80710e0e5d60e999b5e2e2b54567d4f67d71a'
PARTS={'install':0x560700,'entry':0x56077c,'pose':0x5607f8,'header':0x560874,'faces':0x5608f0}

def make(base,parts):
    if sha256(base).hexdigest()!=BASE:raise ValueError('Wrong private base')
    p=bytearray(base)
    w=lambda n:unpack_from('<I',p,n)[0]
    ex=w(0x1a0)*512; start=ex+512+w(ex+8);end=start+w(ex+12)
    o=lambda a:start+a-0x100000
    for name,at in PARTS.items():
        q=parts[name]
        if not 0<len(q)<=112 or any(p[o(at):o(at)+112]):
            raise ValueError(f'Invalid private diagnostic region {name}')
        p[o(at):o(at)+len(q)]=q
    call=0x5a0688
    if w(o(call))!=0xe12fff3c:raise ValueError('Wrong rest initialization handoff')
    pack_into('<I',p,o(call),0xeb000000|(((PARTS['install']-call-8)//4)&0xffffff))
    p[ex+0x1e0:ex+0x200]=sha256(p[start:end]).digest()
    p[0x1c0:0x1e0]=sha256(p[ex:ex+w(0x1a8)*512]).digest()
    if sha256(p).hexdigest()!=OUT:raise ValueError('Wrong exact witness output')
    return p

if __name__=='__main__':
    a=ArgumentParser(description=__doc__)
    for name in ('base','sections','out'):a.add_argument(name,type=Path)
    v=a.parse_args()
    data=make(v.base.read_bytes(),{k:(v.sections/f'ropebridge-cache-{k}.raw').read_bytes() for k in PARTS})
    with v.out.open('xb') as f:f.write(data)
    print(sha256(data).hexdigest())
