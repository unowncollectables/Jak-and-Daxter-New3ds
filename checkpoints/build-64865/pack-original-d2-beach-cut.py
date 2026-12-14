#!/usr/bin/env python3
"""Select unchanged original Beach scenery for the missing Sequence D2 shot."""
from argparse import ArgumentParser
from collections import defaultdict
import hashlib
import importlib.util
from pathlib import Path
from struct import pack, unpack_from

import numpy as np

FIRST, END, FRAMES = 1246, 1369, 2371
ASPECT = 400 / 240
FAR = 1000.
RECOVERED_CUT_SHA256 = "c2ebd954c1efcf17ec3c1e8f6beee00bc38b6380cd7f9addf4e3058272c68ab3"
CAMERA_SHA256 = "192d5c8ee29f582ebc9224f9de7321eaa53b73174fb92965dcd705d7479e6a55"
OCEAN_SHA256 = "f3fc2a4e6d81be21e2d407ae37848bd8fde044bab74970029ce6a9d20abb4b7e"


def poses(raw):
    h=unpack_from("<4s6I3f",raw)
    if h[:7] != (b"J3CA",1,FRAMES,30,1024,25,20) or len(raw)!=40+8*45+80*FRAMES:
        raise ValueError("not the original D2 two-camera track")
    cuts=[unpack_from("<2I",raw,40+i*8) for i in range(25)]
    if cuts[0][0] != 0 or (FIRST,1) not in cuts or (END,0) not in cuts:
        raise ValueError("original Beach entry and exit camera cues are missing")
    if any(not 0 <= frame < FRAMES or channel not in {0,1}
           for frame,channel in cuts) or any(a[0]>=b[0] for a,b in zip(cuts,cuts[1:])):
        raise ValueError("unordered original artist-frame cues")
    if any(FIRST<frame<END and channel!=1 for frame,channel in cuts):
        raise ValueError("the full Beach span must use original cameraB")
    result=np.frombuffer(raw,"<f4",FRAMES*20,40+8*45).reshape(FRAMES,2,10)[FIRST:END,1]
    if not np.isfinite(result).all() or not np.all((.12<=result[:,9])&(result[:,9]<=2.7)):
        raise ValueError("invalid original lens or orientation")
    return result


def visible_faces(triangles, track):
    # Reject only when all three original vertices lie outside the same
    # expanded plane. Never clip, move or resample a retained triangle.
    keep=np.zeros(len(triangles),dtype=bool)
    for eye_forward_up_fov in track:
        eye=eye_forward_up_fov[:3].astype(np.float64)
        forward=eye_forward_up_fov[3:6].astype(np.float64)
        up=eye_forward_up_fov[6:9].astype(np.float64)
        norm=np.linalg.norm(forward)
        if norm < .1:
            raise ValueError("zero original forward axis")
        forward/=norm
        right=np.cross(forward,up)
        norm=np.linalg.norm(right)
        if norm < .1:
            raise ValueError("degenerate original camera basis")
        right/=norm
        up=np.cross(right,forward)
        remaining=np.flatnonzero(~keep)
        if not len(remaining):
            break
        relative=triangles[remaining]-eye
        z,y,x=relative@forward,relative@up,relative@right
        vertical=np.tan(float(eye_forward_up_fov[9])/2.)
        # Small margin keeps both original culling tiles and shoreline
        # transitions safe around the viewport and its near plane.
        margin=3.
        out=((z < .15-margin).all(1) | (z > FAR+margin).all(1)
             | (x > z*vertical*ASPECT+margin).all(1)
             | (-x > z*vertical*ASPECT+margin).all(1)
             | (y > z*vertical+margin).all(1)
             | (-y > z*vertical+margin).all(1))
        keep[remaining[~out]]=True
    return keep


def pack_stage(inputs, camera):
    textures, tex_map, packets = [], {}, []
    counts=defaultdict(int)
    for source_id,(source_tex,chunks) in inputs:
        for original,index,draws in chunks:
            vertices,indices,material=[],[],[]
            nv=ni=0
            for start,size,texture,flags in draws:
                tri=index[start:start+size].reshape(-1,3)
                chosen=tri[visible_faces(original[tri,:3],camera)]
                if not chosen.size:
                    continue
                used,remap=np.unique(chosen,return_inverse=True)
                if nv+len(used)>65535:
                    raise ValueError("original capture needs more than one vertex packet")
                v=original[used]
                if not np.array_equal(v[remap.reshape(-1,3)],original[chosen]):
                    raise ValueError("original vertex data altered by reindexing")
                bound=-1
                if texture>=0:
                    payload=source_tex[texture]
                    if payload not in tex_map:
                        tex_map[payload]=len(textures)
                        textures.append(payload)
                    bound=tex_map[payload]
                vertices.append(v.tobytes())
                indices.append((remap.ravel()+nv).astype("<u2").tobytes())
                material.append(pack("<IIiI",ni,chosen.size,bound,flags))
                nv+=len(used)
                ni+=chosen.size
                counts[source_id]+=len(chosen)
            if ni:
                packets.append(pack("<3I",nv,ni,len(material))+
                               b"".join(vertices+indices+material))
    if not (0<len(packets)<=64 and len(textures)<=256 and
            counts["terrain"]>0 and counts["ocean"]>0 and
            sum(len(x)-10 for x in textures)<=10*1024*1024):
        raise ValueError("authentic cutaway terrain/ocean missing or over budget")
    return (pack("<4sII",b"J3DL",3,len(textures))+b"".join(textures)+
            pack("<I",len(packets))+b"".join(packets)),dict(counts)


def main():
    cli=ArgumentParser(description=__doc__)
    cli.add_argument("original_d2_camera",type=Path)
    cli.add_argument("complete_original_beach_terrain",type=Path)
    cli.add_argument("original_mid_ocean",type=Path)
    cli.add_argument("new_private_stage",type=Path)
    cli.add_argument("--restore-verified-private-cut",action="store_true",
                     help="allow only the exact earlier owner-local Beach cinema pack")
    a=cli.parse_args()
    terrain=a.complete_original_beach_terrain.read_bytes()
    if a.restore_verified_private_cut:
        if hashlib.sha256(terrain).hexdigest()!=RECOVERED_CUT_SHA256:
            cli.error("the prior owner-local cut must match the exact recovered archive")
    elif a.complete_original_beach_terrain.name in {"sentinel-beach-live.j3dl","beach-original-cut.j3dl"}:
        cli.error("use the full owner-local original terrain or --restore-verified-private-cut")
    helper=Path(__file__).resolve().parents[2]/"source-authored-misty-cinematics/pack-original-c-closing-map.py"
    spec=importlib.util.spec_from_file_location("validated_j3dl_reader",helper)
    src=importlib.util.module_from_spec(spec)
    spec.loader.exec_module(src)
    raw=a.original_mid_ocean.read_bytes()
    cam=a.original_d2_camera.read_bytes()
    if hashlib.sha256(raw).hexdigest()!=OCEAN_SHA256 or hashlib.sha256(cam).hexdigest()!=CAMERA_SHA256:
        cli.error("the camera and ocean must be the exact verified original assets")
    result,counts=pack_stage([("ocean",src.read_pack(raw)),
                              ("terrain",src.read_pack(terrain))],poses(cam))
    src.read_pack(result)
    with a.new_private_stage.open("xb") as f:
        f.write(result)
    print("Original retained faces:",counts,"bytes:",len(result),"sha256:",hashlib.sha256(result).hexdigest())


if __name__=="__main__":
    main()
