#!/usr/bin/env python3
"""Restore the original title coast's water material, preserving all land."""
import argparse, hashlib, importlib.util
from pathlib import Path
import struct
import numpy as np
from PIL import Image

BASE="4aec28bdba5d7c9c21eb15b789333b33fb31e1fd99d9482f92f3c7747ef5bfbf"
ENV="5d8ecec0a6cfc538fc62efe1d43926c0c7bf77756a4f12257932e24f65f2bb31"
MASK="806ced4541e520d5937eaf5d68f8c50b042f165c9352fd2153c6c7c2d14cf7eb"
HORIZON=0x20000000
RGB_X2=0x04000000

def reader():
    here=Path(__file__).resolve().parents[2]/"source-authored-misty-cinematics/pack-original-c-closing-map.py"
    spec=importlib.util.spec_from_file_location("port_j3dl",here)
    mod=importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod.read_pack

def image_pixels(path,pin):
    if hashlib.sha256(path.read_bytes()).hexdigest()!=pin:
        raise ValueError("unexpected original ocean texture")
    with Image.open(path) as im:
        a=np.asarray(im.convert("RGBA"),dtype=np.uint16)
    if a.shape!=(64,64,4):
        raise ValueError("unexpected original ocean dimensions")
    return a

def water_tex(env_path,mask_path):
    env=image_pixels(env_path,ENV)
    alpha=image_pixels(mask_path,MASK)[:,:,3]
    # Single-pass 3DS preview of the original mid-water reflection overlay.
    # 128 is neutral with the port's double-RGB TEV; the original reflection
    # image and authored alpha map contribute only on the ocean material.
    prod=env[:,:,:3]*alpha[:,:,None]
    rgb=(128+(prod+160)//320).astype(np.uint8)
    dst=np.zeros((4096,4),dtype=np.uint8)
    for y in range(64):
        for x in range(64):
            tile=((y>>3)*8+(x>>3))*64
            morton=sum(((x>>i)&1)<<(2*i)|((y>>i)&1)<<(2*i+1) for i in range(3))
            R,G,B=rgb[y,x]
            dst[tile+morton]=(255,B,G,R)
    return struct.pack("<HHBBI",64,64,4,0,dst.nbytes)+dst.tobytes()

def build(raw,env,alpha):
    if hashlib.sha256(raw).hexdigest()!=BASE:
        raise ValueError("expected the exact owner-local Build 64864 Sandover pack")
    read=reader()
    textures, chunks=read(raw)
    v,ix,draws=chunks[0]
    if draws[0]!=(0,12,58,0x30000) or draws[92]!=(113208,12012,59,0):
        raise ValueError("original horizon/ocean layouts differ")
    if textures[59][10:]!=bytes([255])*256:
        raise ValueError("expected the old neutral water material")
    old=np.unique(ix[113208:125220])
    unrelated=np.unique(np.concatenate((ix[:113208],ix[125220:])))
    if len(old)!=2133 or np.intersect1d(old,unrelated).size or not (v[old,1]==0).all() or v[old,3:5].any():
        raise ValueError("original ocean vertices unexpectedly overlap other scenery")
    new=v.copy()
    # Stock mid mesh is on the 96 m grid. Each 8-cell original tile uses
    # the preview reflection field once; positions/collision are untouched.
    new[old,3:5]=new[old][:,[0,2]]/(8.*96.)
    if not np.array_equal(new[:,:3],v[:,:3]) or not np.array_equal(new[unrelated],v[unrelated]):
        raise ValueError("unrelated background vertices were altered")
    new_draws=list(draws)
    new_draws[0]=(*draws[0][:3],draws[0][3]|HORIZON)
    new_draws[92]=(*draws[92][:2],len(textures),RGB_X2)
    resources=textures+[water_tex(env,alpha)]
    packets=[(new,ix,new_draws),*chunks[1:]]
    out=(struct.pack("<4sII",b"J3DL",3,len(resources))+b"".join(resources)+struct.pack("<I",len(packets))+
         b"".join(struct.pack("<III",len(vert),len(idx),len(ds))+vert.tobytes()+idx.tobytes()+
                  b"".join(struct.pack("<IIiI",*d) for d in ds) for vert,idx,ds in packets))
    tx,c=read(out)
    assert tx[:-1]==textures and len(tx)==len(textures)+1 and len(c)==len(chunks)
    for i,(ov,oi,od) in enumerate(chunks):
        nv,ni,nd=c[i]
        assert np.array_equal(oi,ni)
        if i: assert np.array_equal(ov,nv) and od==nd
        else: assert all(a==b for j,(a,b) in enumerate(zip(od,nd)) if j not in (0,92))
    return out

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for name in ("owner_original_sandover","owner_ocean_environment","owner_ocean_alpha","new_private_stage"):
        p.add_argument(name,type=Path)
    a=p.parse_args()
    out=build(a.owner_original_sandover.read_bytes(),a.owner_ocean_environment,a.owner_ocean_alpha)
    with a.new_private_stage.open("xb") as f:f.write(out)
    print(f"{len(out)} bytes; original terrain unchanged; 2,133 original sea vertices; SHA-256 {hashlib.sha256(out).hexdigest()}")
