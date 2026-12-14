#!/usr/bin/env python3
"""Bake the original othercam poses and spool timing for the private 3DS port."""
import argparse
import json
import math
from pathlib import Path
import struct
import sys
import numpy as np

here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]/"phase1/artgroup"))
from validate_hero_anim import parse_j3da, walk

NAMES=("ndi-intro","logo-intro","logo-intro-2","logo-loop")
COUNTS=(4,3,15,17)
HEADER=struct.Struct("<4sII3f")
PART=struct.Struct("<I2fI")
POSE=struct.Struct("<10f")
COMPOSITION=14.941477/20.3

def angle(scale):
    if not math.isfinite(scale) or scale<.005:
        raise ValueError("Invalid original camera-joint X scale")
    return 2.0*math.atan(COMPOSITION/scale)

def build(clips,entities):
    # Both title-obs branches spawn their native logo process at logo-1's root.
    entities=json.loads(entities.read_text())
    [logo]=[o for o in entities if o["aid"]==22878 and o["etype"]=="logo"
            and o["lump"]["name"]=="logo-1"]
    anchor=np.asarray(logo["trans"][:3],dtype=np.float64)
    if anchor.shape!=(3,) or not np.isfinite(anchor).all():
        raise ValueError("Missing original title actor position")
    receipt=json.loads((clips/"receipt.json").read_text())
    for si,(scene,n) in enumerate(zip(NAMES,COUNTS)):
        rows=receipt["sequences"][scene]
        if len(rows)!=n:
            raise ValueError("Wrong number of original camera parts")
        track=bytearray(HEADER.pack(b"J3TC",1,n,*anchor))
        # ja-play-spooled-anim's native implementation starts at -17
        # IOP ticks, then walks each prefetch segment in stock STR order.
        start=-17.0
        joint=3 if si==0 else 4
        model="ndi-cam" if si==0 else "logo-cam"
        for i,row in enumerate(rows):
            if row["part"]!=i or model not in row["actors"]:
                raise ValueError("Unexpected original camera slot")
            source=parse_j3da(clips/f"{model}-live-{scene}-{i}.j3da")
            joints=source["joints"]
            if joints[joint-1]["name"]!="camera":
                raise ValueError("Original othercam joint did not match")
            anim,=source["anims"].values()
            frames=anim["num_frames"]
            if frames!=row["sample_count"] or frames<2 or frames>250:
                raise ValueError("Wrong sample count in the original source clip")
            speed=float(row["playback_speed"])
            per_tick=.05859375*speed
            track+=PART.pack(frames,start,per_tick,joint)
            for j in range(frames):
                mat=walk(joints,anim,j,True)[joint]
                scale=np.linalg.norm(mat[:3,:3],axis=1)
                if not np.isfinite(mat).all() or np.min(scale)<.005:
                    raise ValueError("Invalid original camera matrix")
                unit=mat[:3,:3]/scale[:,None]
                forward,up=-unit[:,2],unit[:,1]
                v=np.cross(forward,up)
                if not .9<np.linalg.norm(v)<1.1:
                    raise ValueError("Invalid original camera orientation")
                track+=POSE.pack(*(mat[:3,3]+anchor),*forward,*up,angle(scale[0]))
            start+=(frames-1)/per_tick
        yield scene+"-startup-camera.j3tc",bytes(track),start

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("private_converted_clips",type=Path)
    p.add_argument("private_title_entities",type=Path)
    p.add_argument("new_private_output",type=Path)
    a=p.parse_args()
    tracks=list(build(a.private_converted_clips,a.private_title_entities))
    a.new_private_output.mkdir(mode=0o700,exist_ok=False)
    for n,buf,last in tracks:
        with (a.new_private_output/n).open("xb") as f:
            f.write(buf)
        print(f"{n}: {len(buf)} local bytes, final original IOP tick {last:.2f}")
