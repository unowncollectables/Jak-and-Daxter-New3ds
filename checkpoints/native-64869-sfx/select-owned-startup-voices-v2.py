#!/usr/bin/env python3
"""Stage the two authored startup streams exclusively from verified owner media."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import unpack_from
import json
INDEX_SHA='c13cae11bc693e372fd498c8addf3cefe35274d4f3ecbd27e7dfe58c0f313871'
ANCHORS={b'TRA.DGO':'8aaf9dc070ecab420bfb2fc6e9c45a54a38985c261eec236f6ce328e8d1ced87',
         b'VI1.DGO':'14c2a62d2fd4eed903347b9802388cfe095232869075d604e3c3876d45774d49'}
VOICES={b'NDINTRO':43015,b'LOINTRO':42925}
CAP=2*1024*1024-48
def select(iso,index,out):
    src=index.read_bytes()
    if sha256(src).hexdigest()!=INDEX_SHA:
        raise ValueError('unexpected ISO index helper')
    h=dict(__name__='_startup_iso_index',__file__=str(index))
    exec(compile(src,str(index),'exec'),h)
    length=iso.stat().st_size
    if length!=h['EXPECTED_ISO_SIZE']:
        raise ValueError('unexpected disc revision')
    read=h['read_at']
    sector=h['SECTOR']
    with iso.open('rb') as f:
        loc=h['locate_entries'](f,length,set(ANCHORS)|{b'VAGDIR.AYB',b'VAGWAD.ENG'})
        for name,expected in ANCHORS.items():
            offset,size=loc[name]
            if not 0<size<=16*1024*1024 or not 0<=offset<=length-size:
                raise ValueError('invalid disc revision anchor extent')
            digest=sha256()
            for step in range(0,size,1024*1024):
                digest.update(read(f,offset+step,min(size-step,1024*1024),length))
            if digest.hexdigest()!=expected:
                raise ValueError('disc revision anchors differ')
        idx_offset,idx_len=loc[b'VAGDIR.AYB']
        wad,wad_len=loc[b'VAGWAD.ENG']
        if not 4<=idx_len<=64*1024:
            raise ValueError('invalid stream directory length')
        raw=read(f,idx_offset,idx_len,length)
        count=unpack_from('<I',raw)[0]
        if not 0<count<=868 or 4+count*12>len(raw):
            raise ValueError('invalid stream directory')
        ents=[unpack_from('<8sI',raw,4+i*12) for i in range(count)]
        blobs={}
        for name,expected in VOICES.items():
            hits=[pos for n,pos in ents if n.rstrip(b'\0 ')==name]
            if hits!=[expected]:
                raise ValueError('startup stream offset differs')
            start=expected*sector
            end=min(wad_len,min((pos*sector for _,pos in ents if pos>expected),default=wad_len))
            if start+48>end:
                raise ValueError('short startup extent')
            hdr=read(f,wad+start,48,length)
            payload,rate=unpack_from('>II',hdr,12)
            if hdr[:4]!=b'VAGp' or payload<=0 or payload%16 or payload>CAP or start+48+payload>end or not 8000<=rate<=48000:
                raise ValueError('invalid original startup audio '+name.decode())
            data=read(f,wad+start,48+payload,length)
            blobs[name.decode()+'.VAG']=(rate,data)
    out.mkdir(exist_ok=False)
    made=[]
    try:
        for n,(_,data) in blobs.items():
            p=out/n
            with p.open('xb') as f:
                made.append(p)
                f.write(data)
    except BaseException:
        for p in reversed(made): p.unlink()
        out.rmdir()
        raise
    return {n:dict(rate=r,size=len(data),sha256=sha256(data).hexdigest()) for n,(r,data) in blobs.items()}
if __name__=='__main__':
    a=ArgumentParser(description=__doc__)
    a.add_argument('iso',type=Path)
    a.add_argument('index',type=Path)
    a.add_argument('output_dir',type=Path)
    p=a.parse_args()
    print(json.dumps(select(p.iso,p.index,p.output_dir),indent=2))
