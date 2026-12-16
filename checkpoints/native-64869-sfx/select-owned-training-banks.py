#!/usr/bin/env python3
"""Extract exactly two original gameplay banks from a verified owned ISO."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import unpack_from
import json

ANCHORS={b'TRA.DGO':'8aaf9dc070ecab420bfb2fc6e9c45a54a38985c261eec236f6ce328e8d1ced87',
         b'VI1.DGO':'14c2a62d2fd4eed903347b9802388cfe095232869075d604e3c3876d45774d49'}
BANKS={b'COMMON.SBK':0xcaf80,b'TRAINING.SBK':0x1cd00}
INDEX_SHA='c13cae11bc693e372fd498c8addf3cefe35274d4f3ecbd27e7dfe58c0f313871'

def select(iso,index,out):
    helper_src=index.read_bytes()
    if sha256(helper_src).hexdigest()!=INDEX_SHA:
        raise ValueError('expected the checked ISO index source')
    helper=dict(__name__='_bank_iso_index',__file__=str(index))
    exec(compile(helper_src,str(index),'exec'),helper)
    length=iso.stat().st_size
    if length!=helper['EXPECTED_ISO_SIZE']:
        raise ValueError('expected USA Rev 1 ISO')
    with iso.open('rb') as f:
        records=helper['locate_entries'](f,length,set(ANCHORS)|set(BANKS))
        for name,expected in ANCHORS.items():
            offset,left=records[name]
            if not 0<left<=16*1024*1024 or not 0<=offset<=length-left:
                raise ValueError('invalid level anchor extent')
            digest=sha256()
            while left:
                stride=min(left,1024*1024)
                digest.update(helper['read_at'](f,offset,stride,length))
                offset+=stride
                left-=stride
            if digest.hexdigest()!=expected:
                raise ValueError('level revision anchors differ')
        chosen={}
        for name,want in BANKS.items():
            offset,size=records[name]
            if size!=want: raise ValueError('original bank size differs')
            data=helper['read_at'](f,offset,size,length)
            count=unpack_from('<I',data,20)[0]
            if not 0<count<=2048 or not any(data[i+24:i+28]==b'SBlk' for i in range(2048,size-56,2048)):
                raise ValueError('original bank structure differs')
            chosen[name.decode()]=data
    out.mkdir(exist_ok=False)
    new=[]
    try:
        for name,data in chosen.items():
            dst=out/name
            with dst.open('xb') as f:
                new.append(dst)
                f.write(data)
    except BaseException:
        for dst in reversed(new): dst.unlink()
        out.rmdir()
        raise
    return {name:dict(size=len(data),sha256=sha256(data).hexdigest()) for name,data in chosen.items()}

if __name__=='__main__':
    arg=ArgumentParser(description=__doc__)
    arg.add_argument('iso',type=Path)
    arg.add_argument('checked_index',type=Path)
    arg.add_argument('new_sbk_folder',type=Path)
    a=arg.parse_args()
    print(json.dumps(select(a.iso,a.checked_index,a.new_sbk_folder),indent=2))
