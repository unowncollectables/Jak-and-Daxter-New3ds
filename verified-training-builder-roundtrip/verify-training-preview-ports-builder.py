#!/usr/bin/env python3
"""Test a locally-generated, game-data-free Jak Preview through Ports Builder."""
from __future__ import annotations
import argparse
import hashlib
import json
from pathlib import Path
import struct
import tempfile

from pb import cia

TITLE = 0x0004000004A4D000
PARTS = {"ncch_header.bin","exheader.bin","logo.bin","code.bin","icon.bin",
         "certs.bin","ticket.bin","tmd.bin","meta.bin"}

def hashed(b):
    return hashlib.sha256(b).hexdigest()

def finish(a):
    original=a.cia.read_bytes()
    assert hashed(original)==a.sha256, "Unverified source preview"
    parsed=cia.parse_cia(original)
    assert parsed['tmd_title_id']==parsed['ticket_title_id']==TITLE
    assert parsed['tmd_hash_ok'] and parsed['content_info_hash_ok']
    assert all(e['hash_ok'] for e in parsed['exefs_files'])
    certs,ticket,tmd,ncch,meta,_=cia._cia_sections(original)
    assert ncch[0x100:0x104]==b"NCCH"
    assert struct.unpack_from("<2I",ncch,0x1B0)==(0,0), "Reject RomFS/data-bearing packages"
    exefs_off,exefs_units=struct.unpack_from("<2I",ncch,0x1A0)
    assert exefs_off==0x15, "Unexpected code-only NCCH layout"
    exefs=ncch[512*exefs_off:512*(exefs_off+exefs_units)]
    files={}
    for r in cia.parse_exefs_header(exefs):
        at=512+r['offset'];files[r['name']]=exefs[at:at+r['size']]
    assert set(files)=={'.code','icon'}, "Unexpected game payload entries"
    parts={'certs.bin':certs,'ticket.bin':ticket,'tmd.bin':tmd,'meta.bin':meta,
           'ncch_header.bin':ncch[:512],'exheader.bin':ncch[0x200:0xA00],
           'logo.bin':ncch[0xA00:0x2A00],'code.bin':files['.code'],'icon.bin':files['icon']}
    assert set(parts)==PARTS
    mf={'game':'jak','build_label':'Private training assembly smoke test',
        'engine_version':'preview-assembly-only','title_id':hex(TITLE),
        'title_version_raw':parsed['tmd_version_raw'],'out_name':'jak-training-private.cia',
        'content_id':parsed['chunk']['id'],'content_type':parsed['chunk']['type'],
        'product_code':parsed['product_code'],'include_banner':False,
        'origin':{'cia_file':a.cia.name,'cia_size':len(original),'cia_sha256':hashed(original)},
        'parts':{name:{'size':len(item),'sha256':hashed(item)} for name,item in sorted(parts.items())}}
    a.output.mkdir(exist_ok=False)
    for name,item in parts.items():(a.output/name).write_bytes(item)
    (a.output/'manifest.json').write_text(json.dumps(mf,indent=2,sort_keys=True)+'\n')
    assert cia.assemble_cia(str(a.output))==original, "Ports Builder assembly is not bit identical"
    with tempfile.TemporaryDirectory(prefix="jak-invalid-test-") as invalid:
        bad=Path(invalid)
        for name,data in parts.items():(bad/name).write_bytes(data)
        (bad/'manifest.json').write_text(json.dumps(mf))
        value=parts['code.bin']
        (bad/'code.bin').write_bytes(bytes((value[0]^1,))+value[1:])
        try:cia.assemble_cia(str(bad))
        except cia.CiaError as err:assert 'checksum' in str(err).lower(),str(err)
        else:raise AssertionError("Ports Builder accepted an altered executable")
    return dict(title=hex(TITLE),sha256=hashed(original),cia_bytes=len(original),
                exact_round_trip=True,tamper_rejected=True,romfs=False)

if not __debug__:
    raise SystemExit("Do not run the verification scripts with Python optimizations enabled.")

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("cia",type=Path);p.add_argument("output",type=Path)
    p.add_argument("--sha256",required=True)
    print(json.dumps(finish(p.parse_args()),indent=2))
