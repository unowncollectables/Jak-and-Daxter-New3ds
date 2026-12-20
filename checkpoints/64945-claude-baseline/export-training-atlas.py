"""Emit only dimensions/formats and draw counts, never texture or mesh bytes."""
import argparse
from collections import Counter
import csv, hashlib, json, struct, sys
from pathlib import Path

def run(asset, witness, out):
    data=Path(asset).read_bytes()
    assert hashlib.sha256(data).hexdigest()=='3cde1231a0bf87d92a341f5c5e9076ec31f4213380919aa034197616129f6043'
    raw=Path(witness).read_bytes()
    assert hashlib.sha256(raw).hexdigest()=='5969186a1718e6f4f7ea295a5b3c451f93ce0f8edc863a4de225be698587299e'
    p=0
    def take(fmt):
        nonlocal p
        v=struct.unpack_from('<'+fmt,data,p); p+=struct.calcsize('<'+fmt); return v
    assert take('4sII')==(b'J3DL',3,69)
    meta=[]
    for i in range(69):
        w,h,fmt,mip,n=take('HHBBI')
        assert fmt==4 and not mip and n==w*h*4 and p+n<=len(data)
        rgb8=data[p:p+n:4].count(255)==w*h
        meta.append((i,w,h,'RGBA8','RGB8' if rgb8 else 'RGBA8',mip))
        p+=n
    assert sum(m[4]=='RGB8' for m in meta)==33
    assert sum(m[1]*m[2] for m in meta if m[4]=='RGB8')==313344
    assert take('I')==(51,)
    authored=Counter()
    census={}
    for c in range(51):
        nv,ni,nd=take('III')
        p+=32*nv+2*ni
        for d in range(nd):
            base,n,tex,flags=take('IIiI')
            assert base+n<=ni and n%3==0 and 0<=tex<69
            authored[tex]+=1
            census[c,d]=(base,n,tex)
    assert p==len(data) and authored.total()==702
    submitted=Counter()
    for c,d,start,n,base,length,tex,flags,sparse in json.loads(raw)['ranges']:
        assert census[c,d]==(base,length,tex) and n+start<=length
        submitted[tex]+=1
    assert submitted.total()==512
    wr=csv.writer(out,lineterminator='\n')
    wr.writerow(('atlas_slot','width','height','file_format','expected_resident_format_64945','mip_levels_beyond_base','authored_draws','f120_submitted_draws'))
    for i,*fields in meta: wr.writerow((i,*fields,authored[i],submitted[i]))

if __name__=='__main__':
    ap=argparse.ArgumentParser()
    ap.add_argument('asset',help='owner-local Training scene J3DL')
    ap.add_argument('witness',help='owner-local frozen f120 range metadata')
    q=ap.parse_args()
    run(q.asset,q.witness,sys.stdout)
