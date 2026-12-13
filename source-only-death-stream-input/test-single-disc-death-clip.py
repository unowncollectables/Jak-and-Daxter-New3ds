"""Small asset-free ISO directory test; no original input or output needed."""
from io import BytesIO
from pathlib import Path
from runpy import run_path
import struct

m=run_path(str(Path(__file__).with_name("stage-single-disc-death-clip.py")))
block=2048

def dual(n):
    return struct.pack("<I",n)+struct.pack(">I",n)

def item(name,at,length,flags=0):
    buf=bytearray(34+len(name))
    buf[0]=len(buf)
    buf[2:10],buf[10:18]=dual(at),dual(length)
    buf[25],buf[32]=flags,len(name)
    buf[33:33+len(name)]=name
    return bytes(buf)

vol=bytearray(block*36)
pvd=memoryview(vol)[16*block:17*block]
pvd[:7]=b"\x01CD001\x01"
pvd[128:132]=b"\x00\x08\x08\x00"
root=item(b"\0",19,block,2)
pvd[156:156+len(root)]=root
rootitems=root+item(b"\1",19,block,2)+item(b"DATA",20,block,2)
vol[19*block:19*block+len(rootitems)]=rootitems
files=item(b"GAME.CGO;1",22,3)+item(b"TRA.DGO;1",23,3)+item(b"DE0181.STR;1",24,2*block)
vol[20*block:20*block+len(files)]=files
vol[22*block:22*block+3],vol[23*block:23*block+3]=b"AAA",b"BBB"
struct.pack_into("<I",vol,24*block,1)
struct.pack_into("<I",vol,24*block+64*4,8)
vol[25*block:25*block+8]=b"TinyMock"
reader,data=m["iso_files"](BytesIO(vol),len(vol),{"GAME.CGO","TRA.DGO","DE0181.STR"})
assert reader(*data["GAME.CGO"])==b"AAA" and reader(*data["TRA.DGO"])==b"BBB"
valid=reader(*data["DE0181.STR"])
assert valid[block:block+8]==b"TinyMock" and m["validate_stream"](valid)
assert not m["validate_stream"](valid[:-1])
corrupt=bytearray(vol)
corrupt[16*block+160]^=1
try:m["iso_files"](BytesIO(corrupt),len(corrupt),{"DE0181.STR"})
except ValueError:pass
else:raise AssertionError("incorrect extent metadata was not rejected")
try:m["iso_files"](BytesIO(vol),len(vol),{"DE0182.STR"})
except ValueError:pass
else:raise AssertionError("unavailable clip was not rejected")
print("PASS: sector directory, single original filename selection, stream header, malformed extent, missing clip")
