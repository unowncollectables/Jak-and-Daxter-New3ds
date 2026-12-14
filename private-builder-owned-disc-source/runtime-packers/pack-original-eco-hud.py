#!/usr/bin/env python3
"""Prepare the three original Eco HUD textures locally, from the owner's inputs."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack
from PIL import Image

SPRITES = (
    ("harddot", 32, "196edf35cb7ee1265212b3b98b6a88e7db7781d03bedbfd93f58fd0ed77404e8"),
    ("hud-pie", 32, "1d7b00526ff01608fe0abff83910a5e9a75d307988f2c47b2bf4e506e9fc9461"),
    ("hud-ecometer", 128, "81b03037f77f5092989f02db3423ea63e8bddccad017c79f427832fb8fc84c80"),
)

def tile_png(path, side, sha, alpha_gain):
    with Image.open(path) as im:
        if im.size != (side, side):
            raise ValueError("unexpected dimensions: " + path.name)
        raw = im.convert("RGBA").tobytes()
    if sha256(raw).hexdigest() != sha:
        raise ValueError("does not match the original decoded sprite: " + path.name)
    out = bytearray(len(raw))
    for y in range(side):
        for x in range(side):
            i = (y*side+x)*4
            r,g,b,a = raw[i:i+4]
            j = 4*(64*((y//8)*(side//8)+x//8)
                   +(x&1)+2*(y&1)+2*(x&2)+4*(y&2)+4*(x&4)+8*(y&4))
            out[j:j+4] = bytes((min(255,a*alpha_gain),b,g,r))
    return bytes(out)

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    p.add_argument("original_texture_directory",type=Path)
    p.add_argument("private_output",type=Path)
    a=p.parse_args()
    maps=tuple(tile_png(a.original_texture_directory/"effects"/(n+".png"),s,h,1 if i==0 else 2)
               for i,(n,s,h) in enumerate(SPRITES))
    out=pack("<4s4I",b"J3EH",1,32,32,128)+b"".join(maps)
    with a.private_output.open("xb") as f:f.write(out)
    print(len(out),sha256(out).hexdigest())
