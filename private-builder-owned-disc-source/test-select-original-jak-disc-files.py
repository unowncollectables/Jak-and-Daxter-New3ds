#!/usr/bin/env python3
"""Synthetic checks for the direct retail-media selector, without a game disc."""
from hashlib import sha256
from pathlib import Path
from runpy import run_path
from struct import pack_into
from tempfile import TemporaryDirectory
import sys

tool=run_path(str(Path(__file__).with_name("select-and-check-original-jak-disc-files.py")))
official_iso_index=tool['verified_index_source'](Path(sys.argv[1]))
def hexdigest(b):return sha256(b).hexdigest()
def dir_record(name,extent,n,flags=0):
    sz=33+len(name)+int(len(name)%2==0)
    data=bytearray(sz)
    data[0]=sz; data[25]=flags;data[32]=len(name);data[33:33+len(name)]=name
    pack_into("<I",data,2,extent);pack_into(">I",data,6,extent)
    pack_into("<I",data,10,n);pack_into(">I",data,14,n)
    return bytes(data)

sector=2048
iso=bytearray(30*sector)
pvd=bytearray(sector)
pvd[:7]=b"\x01CD001\x01"
pvd[156:190]=dir_record(b"\0",20,sector,2)
iso[16*sector:17*sector]=pvd
tra=b"original-training-fixture-not-game-data"
vi1=b"original-village-fixture-not-game-data"
voice=bytearray(64)
voice[:4]=b"VAGp"
pack_into(">II",voice,12,16,48000)
voice[48:]=b"stock-voice-test"
voice=bytes(voice)
music=b"original-score-binary-fixture"
sfx=b"original-sound-bank-binary-fixture"
index=bytearray(16)
pack_into("<I8sI",index,0,1,b"FUCV3",0)
l=[dir_record(b"\0",20,sector,2),dir_record(b"\1",20,sector,2),
   dir_record(b"GAME",21,sector,2),dir_record(b"SND",22,sector,2)]
r=b"".join(l)
iso[20*sector:20*sector+len(r)]=r
r=dir_record(b"TRA.DGO;1",23,len(tra))+dir_record(b"VI1.DGO;1",24,len(vi1))
iso[21*sector:21*sector+len(r)]=r
r=dir_record(b"VAGWAD.ENG;1",25,len(voice))+dir_record(b"VAGDIR.AYB;1",26,len(index))+dir_record(b"MUS",27,sector,2)+dir_record(b"SBK",28,sector,2)
iso[22*sector:22*sector+len(r)]=r
for sn, name, n, b in ((27,b"VILLAGE1.MUS;1",29,music),(28,b"TRAINING.SBK;1",19,sfx)):
    record=dir_record(name,n,len(b))
    iso[sn*sector:sn*sector+len(record)]=record
for n,data in ((23,tra),(24,vi1),(25,voice),(26,index),(29,music),(19,sfx)):
    iso[n*sector:n*sector+len(data)]=data
expected={"TRA.DGO":tra,"VI1.DGO":vi1,"FUCV3.VAG":voice,"VILLAGE1.MUS":music,"TRAINING.SBK":sfx}
manifest={"game":"jak","dest_root":"jak3ds","files":[{"src":k,"size":len(v),"sha256":hexdigest(v)} for k,v in expected.items()]}
stock=tool["stock_selection"](manifest)
assert stock=={k:(len(v),hexdigest(v)) for k,v in expected.items()}
helper={"EXPECTED_ISO_SIZE":len(iso),"locate_entries":official_iso_index["locate_entries"]}
with TemporaryDirectory(prefix="jak-synthetic-media-") as d:
    d=Path(d); disc=d/"original-fixture.iso"; output=d/"only-expected-stock"
    substitute=d/"other-index-source.py"
    substitute.write_text("raise RuntimeError('Unexpected executed file')\n")
    try:tool["verified_index_source"](substitute)
    except ValueError as exc:assert "Unexpected original ISO index source" in str(exc)
    else:raise ValueError("Unverified extraction code was accepted")
    disc.write_bytes(iso)
    assert tool["select"](disc,stock,helper,None)["verified_files"]==5
    assert tool["select"](disc,stock,helper,output)["verified_files"]==5
    assert {p.name:p.read_bytes() for p in output.iterdir()}==expected
    disc_hash=hexdigest(disc.read_bytes())
    assert disc_hash==hexdigest(iso)
    try: tool["select"](disc,stock,helper,output)
    except ValueError as exc: assert "new output folder" in str(exc)
    else: raise ValueError("Allowed overlay onto an existing directory")
    broken=bytearray(iso); broken[24*sector]^=1; disc.write_bytes(broken)
    missing=d/"mismatched-disc-output"
    try: tool["select"](disc,stock,helper,missing)
    except ValueError as exc: assert "SHA-256" in str(exc)
    else: raise ValueError("Allowed wrong original content")
    assert not missing.exists()
    assert list(d.glob(".jak-verified-retail-*"))==[]
    assert hexdigest(disc.read_bytes())==hexdigest(broken)
print("PASS read-only ISO, expected English voice, direct .SBK/.MUS, exact copied bytes, no overwrite or output on wrong hash")
