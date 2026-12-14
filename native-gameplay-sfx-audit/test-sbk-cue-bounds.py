#!/usr/bin/env python3
"""Asset-free tests of the original SBK cue/grain diagnostic."""
from pathlib import Path
from struct import pack_into
import runpy

inspect=runpy.run_path(str(Path(__file__).with_name("inspect-jak-sbk-cues.py")))["inspect"]

def bank():
    at=2048
    hdr=at+24
    t1,t2,hbytes=0x34,0x40,0x68
    sample_size=48
    w0=hbytes+24
    d=bytearray(at+w0+sample_size)
    d[:4]=b"test"
    pack_into("<I",d,20,1)
    d[24:32]=b"ordinary"
    pack_into("<6I",d,at,3,2,24,hbytes,w0,sample_size)
    d[hdr:hdr+4]=b"SBlk"
    pack_into("<I",d,hdr+4,1)
    pack_into("<HHH",d,hdr+22,1,1,1)
    pack_into("<II",d,hdr+28,t1,t2)
    d[hdr+t1]=0x53
    d[hdr+t1+4]=1
    pack_into("<II",d,hdr+t2,1,3)
    d[hdr+t2+9:hdr+t2+12]=bytes((0x72,0xc4,0))
    off=at+w0
    d[off+16:off+32]=b"\x23\x01"+b"\x23"*14
    return d

b=bank()
g,=inspect(bytes(b),["ordinary"])["ordinary"]
assert g.adpcm_block_count==2 and not g.uses_repeat
assert (g.delay_ticks,g.center_note,g.tone_gain,g.cue_gain)==(3,0xc4,0x72,0x53)

def rejects(d,name="ordinary"):
    try:
        inspect(bytes(d),[name])
    except ValueError:
        return
    raise AssertionError("accepted incomplete or wrong cue")

rejects(b,"other")
rejects(b[:-24])
b=bank(); b[2048+24+4]=2; rejects(b)
b=bank(); b[2048+24+0x34+4]=16; rejects(b)
b=bank(); pack_into("<I",b,2048+24+0x40+24,16**4); rejects(b)
b=bank(); pack_into("<I",b,2048+24+0x40,25); rejects(b)
b=bank(); b[-32]=0xff; rejects(b)
print("PASS: original cue and grain bounds, end marker, missing/invalid cue rejection")
