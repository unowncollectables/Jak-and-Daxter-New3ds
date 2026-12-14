"""Read and sample original 64-key PS2 wave heights; no data is embedded.

This is the original time interpolation and height scale, not a 3DS ocean
renderer. A near/medium patch still needs the correct world grid, material,
camera mapping, and lighting before it is shown as a visual fix.
"""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack
import re
import numpy as np

NFRAMES=64
SIDE=32
TICKS_PER_FRAME=32
MODULO=NFRAMES*TICKS_PER_FRAME

def packed_source(text):
    # Read only the named array. Fail closed on truncated or changed input.
    match=re.search(r"\(define\s+\*ocean-wave-frames\*\s*\(new\s+'static\s+'array\s+uint32\s+16384\s+([\s\S]*?)\)\)",text)
    if not match:raise ValueError("exact 64x1024 source array was not found")
    words=re.findall(r"#x([a-fA-F0-9]{1,8})\b",match.group(1))
    if len(words)!=16384 or re.sub(r"#x[a-fA-F0-9]{1,8}\b","",match.group(1)).strip():
        raise ValueError("unexpected syntax or incomplete authored wave table")
    return pack("<16384I",*(int(w,16) for w in words))

def grid(packed,clock):
    if len(packed)!=NFRAMES*SIDE*SIDE or not isinstance(clock,int) or clock<0:
        raise ValueError("bad authored wave table or phase")
    a=np.frombuffer(packed,np.int8).reshape(NFRAMES,SIDE,SIDE)
    idx,t=divmod(clock%MODULO,TICKS_PER_FRAME)
    f=np.float32(t/TICKS_PER_FRAME)
    # PS2 sign extension happens through placement in a signed 32-bit lane
    # before conversion. VITOF15 then gives sample*512 in local game units.
    scale=np.float32(.333)
    x=a[idx].astype(np.float32)*np.float32(512)
    y=a[(idx+1)%NFRAMES].astype(np.float32)*np.float32(512)
    return (x*((np.float32(1)-f)*scale)+y*(f*scale))*np.float32(1/4096)

def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument("wave_source",type=Path)
    p.add_argument("--private-packed-out",type=Path)
    a=p.parse_args()
    b=packed_source(a.wave_source.read_text())
    series=np.stack([grid(b,k*TICKS_PER_FRAME) for k in range(NFRAMES)])
    print("Original keys:",series.shape,"LE PCM-like height byte SHA:",sha256(b).hexdigest())
    print("Height envelope in world metres:",float(series.min()),float(series.max()))
    print("Periodic closure:",np.array_equal(grid(b,0),grid(b,MODULO)))
    if a.private_packed_out:
        with a.private_packed_out.open("xb") as fd:fd.write(b)
if __name__=="__main__":main()
