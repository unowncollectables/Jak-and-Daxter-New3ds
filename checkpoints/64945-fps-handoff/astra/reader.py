from pathlib import Path
import hashlib,struct,json
sha=lambda x:hashlib.sha256(x).hexdigest()
root=Path(__file__).resolve().parent.parent
b=(root/'jak-64938-fix/exact-replay-64945/user/sdmc/jak3ds/training-full-tfrag.j3dl').read_bytes()
assert sha(b)=='3cde1231a0bf87d92a341f5c5e9076ec31f4213380919aa034197616129f6043'
raw=(root/'jak-vis-witness/FRAME120-WITNESS-METADATA.json').read_bytes()
assert sha(raw)=='5969186a1718e6f4f7ea295a5b3c451f93ce0f8edc863a4de225be698587299e'
q=json.loads(raw)
ranges=q['ranges']
def take(fmt):
    global pos
    v=struct.unpack_from('<'+fmt,b,pos);pos+=struct.calcsize('<'+fmt);return v
pos=0
magic,ver,nt=take('4sII')
assert magic==b'J3DL' and ver==3
for _ in range(nt):
    *_,size=take('HHBBI');pos+=size
nc,=take('I')
assert nc==51
chunks=[]
for c in range(nc):
    nv,ni,nd=take('III')
    vb=b[pos:pos+32*nv];pos+=32*nv
    ix=b[pos:pos+2*ni];pos+=2*ni
    ds=[take('IIiI') for d in range(nd)]
    assert all(i<nv for i in memoryview(ix).cast('H'))
    chunks.append((vb,ix,ds))
assert pos==len(b)
changes=[]
for c,d,off,n,base,full,tex,flags,sp in ranges:
    a,k,t,f=chunks[c][2][d]
    assert (a,k,t)==(base,full,tex) and off+n<=k and n%3==off%3==0
    if f!=flags:
        assert f==0
        changes.append((c,d,flags))
assert changes==[(0,1,0x40000000),(0,2,0x40000000),(50,0,0x08000003)]
assert sum(r[3] for r in ranges)==950736

