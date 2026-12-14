#!/usr/bin/env python3
"""Asset-free row, Morton tile and ownership regression."""
from pathlib import Path
from struct import pack
import numpy as np
import runpy

m=runpy.run_path(str(Path(__file__).with_name("repair-original-training-shrub-origin.py")))
flip, replace=m["vertical_flip_rgba8_tiles"],m["flip_matching"]
def entry(rows: int,cols: int):
    rgba=np.zeros((rows,cols,4),dtype=np.uint8)
    for y in range(rows):
        for x in range(cols):
            ix=((x//8)+(y//8)*(cols//8))*64
            ix+=sum((((x>>bit)&1)<<(2*bit))+(((y>>bit)&1)<<(2*bit+1)) for bit in range(3))
            rgba.reshape(-1,4)[ix]=[y+1,x+1,(x+y)%255,255]
    return pack("<HHBBI",cols,rows,4,0,4*cols*rows)+rgba.tobytes()
def read(t: bytes, cols: int, row: int,x: int):
    y=row
    i=((x//8)+(y//8)*(cols//8))*64
    i+=sum((((x>>k)&1)<<(2*k))+(((y>>k)&1)<<(2*k+1)) for k in range(3))
    return t[10+4*i:14+4*i]
old=entry(16,8); other=entry(8,16)
new=flip(old)
for y in range(16):
    for x in range(8):
        assert read(new,8,y,x)==read(old,8,15-y,x)
assert flip(new)==old
header=pack("<4sII",b"J3DL",3,2)
tail=b"unchanged original geometry"
assert replace(header+other+old+tail,old)==(header+other+new+tail,1)
for b in (header+other+other+tail,header+old+old+tail,header+old):
    try:replace(b,old)
    except ValueError:pass
    else:raise AssertionError("expected unmatched, duplicate or malformed texture rejection")
print("PASS: exact row reversal across PICA tiles and unchanged non-target asset data")
