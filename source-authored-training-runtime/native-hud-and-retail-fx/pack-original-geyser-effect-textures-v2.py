#!/usr/bin/env python3
"""Pack only the exact North American Jak 1 effects page textures used in Geyser Rock.

Input is the private extraction of the owner's GAME.CGO tpage-2 by OpenGOAL
v0.3.6. Output is generated game data. Do not commit it or distribute it.
"""
import argparse
import hashlib
import struct
from pathlib import Path
from PIL import Image

# Original effects page numeric IDs, dimensions, and decoded RGBA digests.
WANTED=(
    (0x20000,"bigpuff",64,64,"5c5739b33c0ef7a525d6e727336ea8d7a1062d09cb76187c1dd9d4816a215b12"),
    (0x20003,"harddot",32,32,"196edf35cb7ee1265212b3b98b6a88e7db7781d03bedbfd93f58fd0ed77404e8"),
    (0x20004,"middot",32,32,"74f6d6e033aae649e0e7f0a45f12b4a371f71da5ec8e857ce50ca68b6f4fd83f"),
    (0x20009,"lakedrop",32,32,"499c0a92a629383aabf2d9b68c4c5b958fa1ae949c8c80d248da0905bf3d22f5"),
    (0x2000f,"hotdot",32,32,"44b29116f7c44eba9b3fcdc92a9001278ba2bfead4c426eb74133dd5229e8597"),
    (0x20018,"falls-particle",64,64,"5ccf4db72e687ffdb6af94a7fbe50ee62c0d90addde13f262ab1e0e76653c6b2"),
    (0x20019,"falls-particle-02",64,64,"b816a3b692e446cdf2e75056dfaaf3ed70a70072e830f131f62bcdff2a254a1e"),
    (0x2001c,"hummingbird-wing",32,32,"5643dbfda124872f33d0141fc8ee975d8ae47d49d59012b16523c64a174bf416"),
    (0x2001e,"water-ring",64,64,"39ce1ba31c9dff1f183ed0f242d23a50eca2f8cdf049f3b1099d07b15b12a498"),
    (0x20022,"butterfly-wing",32,32,"8fc0f82208affab603435b67bb98f02eb7c6a15a8ff8a48afe94cb09ebe8af5b"),
)
MAGIC=struct.Struct("<4sHH")
RECORD=struct.Struct("<IHHII")

def verify(bundle):
    if len(bundle)<MAGIC.size+RECORD.size*len(WANTED):
        raise ValueError("truncated original effects index")
    if MAGIC.unpack_from(bundle)!=(b"J3FX",2,len(WANTED)):
        raise ValueError("wrong original effects version")
    expected_offset=MAGIC.size+RECORD.size*len(WANTED)
    for i,(tid,name,w,h,sha) in enumerate(WANTED):
        rec=RECORD.unpack_from(bundle,MAGIC.size+i*RECORD.size)
        size=w*h*4
        if rec!=(tid,w,h,expected_offset,size):
            raise ValueError(f"wrong image record for {name}")
        end=expected_offset+size
        if end>len(bundle) or hashlib.sha256(bundle[expected_offset:end]).hexdigest()!=sha:
            raise ValueError(f"wrong original image data for {name}")
        expected_offset=end
    if expected_offset!=len(bundle):
        raise ValueError("unexpected bytes after effects")

def pack(texture_dir):
    data=bytearray()
    index=bytearray(MAGIC.pack(b"J3FX",2,len(WANTED)))
    offset=len(index)+RECORD.size*len(WANTED)
    for tid,name,w,h,sha in WANTED:
        with Image.open(texture_dir/f"{name}.png") as im:
            if im.mode!="RGBA" or im.size!=(w,h):
                raise ValueError(f"wrong original PNG format for {name}")
            pixels=im.tobytes()
        if hashlib.sha256(pixels).hexdigest()!=sha:
            raise ValueError(f"wrong original PNG identity for {name}")
        index+=RECORD.pack(tid,w,h,offset+len(data),len(pixels))
        # Keep PS2 alpha bytes (0..128). The renderer must reproduce the
        # original per-draw GS alpha equation using A/128, not rebake here.
        data+=pixels
    packed=bytes(index+data)
    verify(packed)
    return packed

if __name__=="__main__":
    args=argparse.ArgumentParser(description=__doc__)
    args.add_argument("textures",type=Path)
    args.add_argument("output",type=Path)
    inp=args.parse_args()
    binary=pack(inp.textures)
    with inp.output.open("xb") as o:
        o.write(binary)
    print(f"{len(WANTED)} original effects textures: {len(binary)} bytes; SHA-256 {hashlib.sha256(binary).hexdigest()}")
