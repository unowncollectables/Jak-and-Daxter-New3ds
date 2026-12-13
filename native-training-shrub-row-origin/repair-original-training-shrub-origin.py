#!/usr/bin/env python3
"""Correct the row origin of the original Training grass-clump atlas in J3DL.

Keep every original pixel and every geometry byte. Match the original atlas from
a caller-supplied extracted GLB before making a new private runtime asset.
"""
from argparse import ArgumentParser
from pathlib import Path
from struct import unpack_from

import numpy as np
from pack_village_sector import Background

TEX_NAME="vil1-grassclump-01"

def vertical_flip_rgba8_tiles(entry: bytes) -> bytes:
    w,h,fmt,mips,n=unpack_from("<HHBBI",entry)
    if fmt!=4 or mips or n!=4*w*h or len(entry)!=10+n or not 8<=w<=512 or not 8<=h<=512             or w & (w-1) or h & (h-1):
        raise ValueError("expected a level-zero PICA RGBA8 atlas")
    row,col=np.indices((h,w))
    index=((col//8)+(row//8)*(w//8))*64
    for bit in range(3):
        index+=(((col>>bit)&1)<<(2*bit))+(((row>>bit)&1)<<(2*bit+1))
    raw=np.frombuffer(entry[10:],dtype=np.uint8).reshape(-1,4)
    out=np.empty_like(raw)
    out[index]=raw[index[::-1]]
    return entry[:10]+out.tobytes()

def flip_matching(bundle: bytes, original_atlas: bytes) -> tuple[bytes,int]:
    tag,ver,entries=unpack_from("<4sII",bundle)
    if (tag,ver)!=(b"J3DL",3) or not 0<entries<=256:
        raise ValueError("wrong J3DL type")
    p=12; found=[]
    for texture in range(entries):
        if p+10>len(bundle): raise ValueError("short texture header")
        n,=unpack_from("<I",bundle,p+6)
        limit=p+10+n
        if limit>len(bundle): raise ValueError("short texture data")
        if bundle[p:limit]==original_atlas: found.append((p,limit,texture))
        p=limit
    if len(found)!=1:
        raise ValueError("no unique byte-identical original grass-clump atlas in this asset")
    b,e,i=found[0]
    replacement=vertical_flip_rgba8_tiles(original_atlas)
    assert replacement!=original_atlas and vertical_flip_rgba8_tiles(replacement)==original_atlas
    out=bundle[:b]+replacement+bundle[e:]
    assert len(out)==len(bundle) and out[p:]==bundle[p:]
    return out,i

if __name__=="__main__":
    a=ArgumentParser(description=__doc__)
    a.add_argument("original_background_glb",type=Path)
    a.add_argument("previous_j3dl",type=Path)
    a.add_argument("destination",type=Path)
    p=a.parse_args()
    glb=Background(p.original_background_glb)
    ids={glb.material(i)[0] for i,m in enumerate(glb.g["materials"]) if m.get("name")==TEX_NAME}
    if len(ids)!=1:
        raise ValueError("unexpected authored GLB grass-clump material")
    texture=glb.texture(ids.pop(),128)
    assert unpack_from("<HH",texture)==(64,128)
    out,idx=flip_matching(p.previous_j3dl.read_bytes(),texture)
    with p.destination.open("xb") as f: f.write(out)
    print("Changed only the row order of original atlas",idx,"; all other graphics bytes unchanged")
