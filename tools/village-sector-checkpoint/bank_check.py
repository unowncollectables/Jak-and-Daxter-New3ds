"""Read-only verification of a disposable native training bank."""
from struct import iter_unpack, unpack_from

def checksum(w):
    r=0
    for (v,) in iter_unpack('<I',w):r=((r<<1)^(-1 if r&0x80000000 else 0)^v^0x12345678)&0xffffffff
    return r^0xedd1e666
def inspect(p):
    b=bytearray(p.read_bytes())
    assert len(b)==0x10800 and b[:0x400]==b[-0x400:]
    gen,chk,m=unpack_from('<III',b)
    assert gen>0 and m==0x12345678 and chk==checksum(b[0x400:0x10400])
    out={}
    pos=0x450
    while pos+16<=0x10400:
        _,n,w,k=unpack_from('<QIHH',b,pos)
        if not k:break
        assert k not in out and n*w<=0x10000 and (w or n==0)
        out[k]=(pos+16,n,w)
        pos=(pos+16+n*w+15)&~15
    x,n,w=out[300]
    assert w==16 and n>95
    flags={i:unpack_from('<H',b,x+i*w+8)[0] for i in range(92,96)}
    y,n,w=out[200]
    assert w==1 and n<80
    return b,gen,(y,n),flags
