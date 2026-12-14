"""Read only the native fields for the earned Orb from a disposable save."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import iter_unpack,pack,unpack,unpack_from

def check(data):
    if len(data)!=0x10800 or data[:0x400]!=data[-0x400:]:
        raise ValueError('Incomplete native bank')
    generation,expected,magic=unpack_from('<III',data)
    token=0
    for (w,) in iter_unpack('<I',data[0x400:0x10400]):
        token=((token<<1)^(-1 if token&0x80000000 else 0)^w^0x12345678)&0xffffffff
    if generation==0 or magic!=0x12345678 or token^0xedd1e666!=expected:
        raise ValueError('Bank header or checksum mismatch')
    p=0x450; values={}
    while p+16<=0x10400:
        scalar,n,size,key=unpack_from('<QIHH',data,p)
        if not key: break
        at=p+16;end=at+n*size
        if end>0x10400 or key in values or (not size and n):
            raise ValueError('Invalid bank record')
        if key in (202,203):
            if n or size or scalar>>32:
                raise ValueError('Invalid Orb scalar')
            values[key]=unpack('<f',pack('<I',scalar))[0]
        if key==204:
            if n!=32 or size!=1:
                raise ValueError('Invalid area array')
            values[key]=data[at]
        p=(end+15)&~15
    if values!={202:1.0,203:1.0,204:1}:
        raise ValueError(f'First Orb record is not exact: {values}')
    return generation,sha256(data).hexdigest()

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    p.add_argument('bank',type=Path)
    a=p.parse_args()
    gen,h=check(a.bank.read_bytes())
    print(f'Native bank generation {gen}, wallet/lifetime/Geyser = 1/1/1; SHA-256 {h}')
