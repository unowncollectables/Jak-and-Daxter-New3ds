from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack,unpack_from,iter_unpack

EXACT='b7695db49924f143ae423121065ab81d620e955a19091a3671a25480b409d964'
BASE=0x100000
START,END=0x4872cc,0x487444
HOOK,OLD_LOG=0x4886f4,0x487b00

def patch(b,code):
    assert sha256(b).hexdigest()==EXACT and 0<len(code)<=END-START and len(code)%4==0
    w=lambda i:unpack_from('<I',b,i)[0]
    x=w(0x1a0)*512;c=x+512
    off=lambda a:c+a-BASE
    assert b[0x100:0x104]==b'NCCH' and b[x:x+8]==b'.code\0\0\0'
    assert sha256(b[c:c+w(x+12)]).digest()==b[x+0x1e0:x+0x200]
    assert w(off(HOOK))==0xebf1df43 and w(off(OLD_LOG))==0xebfffdf1
    assert w(off(0x487b04))==0xeaffffa6 and w(off(END))==0xe92d4070
    assert w(off(0x100408))==0xe92d4ff0 and w(off(0x480c30))==0xe92d4ff0
    refs=[]
    for i,(v,) in enumerate(iter_unpack('<I',b[c:off(0x4fdfe8)])):
        p=BASE+4*i
        if START<=p<END:continue
        assert not START<=v<END
        if v&0x0e000000==0x0a000000:
            d=p+8+(((v&0xffffff)^0x800000)-0x800000)*4
            if START<=d<END:refs.append((p,d))
    assert refs==[(OLD_LOG,START)],refs
    m=bytearray(b)
    writes={off(START):code,off(OLD_LOG):pack('<I',0xe1a00000),
            off(HOOK):pack('<I',0xeb000000|(((START-HOOK-8)//4)&0xffffff))}
    for a,v in writes.items():m[a:a+len(v)]=v
    m[x+0x1e0:x+0x200]=sha256(m[c:c+w(x+12)]).digest()
    m[0x1c0:0x1e0]=sha256(m[x:x+512*w(0x1a8)]).digest()
    t=bytearray(m)
    for a,n in [(k,len(v)) for k,v in writes.items()]+[(x+0x1e0,32),(0x1c0,32)]:
        t[a:a+n]=b[a:a+n]
    assert t==b
    return m

if __name__=='__main__':
    p=ArgumentParser(description='Exact private Training Orb contact relay')
    for k in ('baseline','credit','output'):p.add_argument(k,type=Path)
    a=p.parse_args()
    data=patch(a.baseline.read_bytes(),a.credit.read_bytes())
    with a.output.open('xb') as f:f.write(data)
    print('Private isolated Orb test CXI',sha256(data).hexdigest())
