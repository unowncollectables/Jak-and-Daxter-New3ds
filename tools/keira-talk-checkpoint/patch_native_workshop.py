"""Make an isolated exact-image QA candidate; produce no assets or saves."""
from sys import argv
from hashlib import sha256
from pathlib import Path
from struct import unpack_from, pack_into
inp,program,out=map(Path,argv[1:4])
gate=int(argv[4],16)
base=inp.read_bytes(); code=program.read_bytes()
assert sha256(base).hexdigest()=='1b8adbf834496f9dc99de0bdf4ec3b3020b47353a29594c1772867f57f9d2eca'
assert len(code)%4==0 and 0x5a5c00<gate<0x5a5c00+len(code)<=0x5a6000
m=bytearray(base)
def u(o):return unpack_from('<I',base,o)[0]
head=u(0x1a0)*512; p=head+512
assert base[0x100:0x104]==b'NCCH' and base[head:head+8]==b'.code\0\0\0'
off=lambda a:p+a-0x100000
assert u(off(0x4b2bd8))==0xeb03cb48 and u(off(0x21d234))==0xea0b834d
assert not any(base[off(0x5a5c00):off(0x5a5c00)+len(code)])
edits=[]
def put(at,v):
    m[at:at+len(v)]=v;edits.append((at,len(v)))
def wr(at,v):put(at,v.to_bytes(4,'little'))
def arm(pc,dst,opcode):
    d=dst-pc-8
    assert d%4==0 and -(1<<25)<=d<(1<<25)
    return opcode|((d//4)&0xffffff)
put(off(0x5a5c00),code)
wr(off(0x4b2bd8),arm(0x4b2bd8,0x5a5c00,0xeb000000))
wr(off(0x21d234),arm(0x21d234,gate,0xea000000))
assert u(0x230)==0x5a6000 and 0xae290c<=u(0x230)+u(0x234)*4096
wr(0x238,max(u(0x238),0xae290c-u(0x230)))
put(0x160,sha256(m[0x200:0x600]).digest())
put(head+0x1e0,sha256(m[p:p+u(head+12)]).digest())
put(0x1c0,sha256(m[head:head+u(0x1a8)*512]).digest())
clean=bytearray(m)
for a,n in edits:clean[a:a+n]=base[a:a+n]
assert clean==base
with out.open('xb') as f:f.write(m)
print(sha256(m).hexdigest())
