#!/usr/bin/env python3
"""Build owner-local original title rigs and clips from verified STR records.

Use source-linked labels to validate exact STR bytes before decoding. Nothing
in this tool downloads the game, writes a real SD, or includes retail data.
"""
import argparse
import importlib.util
import json
import math
from pathlib import Path
from struct import unpack_from
import sys

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[1]
sys.path.insert(0, str(REPO / "source-authored-misty-cinematics"))
sys.path.insert(0, str(REPO / "tools/village-sector-checkpoint"))
from inspect_sage_animation import load_annotation, read_string, unpack_clip, emit_j3da, word
from pack_village_sector import export, meshes
import numpy as np

def read_cast_helpers():
    spec=importlib.util.spec_from_file_location("original_cast",REPO/"source-authored-misty-cinematics/port-original-opening-cast.py")
    mod=importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod.read_model,mod.read_rig,mod.Background

read_model,read_rig,Background=read_cast_helpers()

def load_preparation():
    spec=importlib.util.spec_from_file_location("original_startup_prep",HERE/"prepare-original-startup.py")
    mod=importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


CAST = {
    "ndi-intro": ("eichar","ndi","ndi-cam","ndi-volumes","sidekick"),
    "logo-intro": ("logo","logo-black","logo-cam","logo-volumes"),
    "logo-intro-2": ("logo","logo-cam"),
    "logo-loop": ("logo","logo-cam"),
}
RIGS = {
    "ndi":"ndi-lod0","ndi-cam":"ndi-cam-lod0","ndi-volumes":"ndi-volumes-lod0",
    "logo":"logo-english-lod0","logo-black":"logo-black-lod0",
    "logo-cam":"logo-cam-lod0","logo-volumes":"logo-volumes-english-lod0",
    "eichar":"eichar-lod0","sidekick":"sidekick-lod0",
}
SOURCE_CLOCK = {
    "ndi-intro": (0.5,1.0), "logo-intro": (0.49875450134277344,1.0025125741958618),
    "logo-intro-2": (0.250030517578125,2.0),"logo-loop": (0.250030517578125,2.0),
}
MODELS = ("ndi","ndi-volumes","logo","logo-black","logo-volumes","eichar","sidekick")

def original_actor_clip(data,kinds,p,scene):
    actor=read_string(data,kinds,word(data,p+28))
    speed,step=SOURCE_CLOCK[scene]
    if actor not in CAST[scene]:
        raise ValueError(f"unexpected original {scene} actor: {actor}")
    clip=unpack_clip(data,kinds,p,expected_scene=scene,expected_speed=speed)
    if clip["step"] != step or not math.isfinite(clip["base"]) or clip["base"]<0:
        raise ValueError(f"wrong original {scene} clip timing")
    return clip

def run(source,checklist,annotations,title,common,output):
    if output.exists() or output.is_symlink():
        raise FileExistsError("choose a fresh private output directory")
    prep=load_preparation()
    inputs=prep.read_owner_files(source,checklist)
    glbs={}
    rigs={}
    models={}
    for name,rig in RIGS.items():
        folder=common if name in ("eichar","sidekick") else title
        glbs[name]=Background(folder/(rig+".glb"))
        rigs[name]=read_rig(glbs[name],rig)
    for name in MODELS:
        mesh_payload,tex,verts,idx,draws=read_model(glbs[name],RIGS[name])
        models[name]=(mesh_payload,tex,verts,idx,draws)
    stage = Background(title / "title-background.glb")
    groups,counts=meshes(stage,{"title-tfrag-normal"},np.asarray([[-400,-100,-400],[400,300,400]]))
    if counts!={"title-tfrag-normal":2}:
        raise ValueError("Unexpected retail title room overlay geometry")
    files={"title-original-set.j3dl":export(stage,groups,128)}
    receipt={"sequences":{},"static_drawables":{},"parts":0,"clips":0}
    for filename,scene,count in prep.STREAMS:
        by_scene=receipt["sequences"][scene]=[]
        previous=None
        for index,(label,blob) in enumerate(prep.stream_parts(inputs[filename],scene,count)):
            asm=(annotations/(label+"-ag.asm")).read_text()
            data,kinds,_=load_annotation(asm,blob)
            n=word(data,12)
            if kinds.get(0)!="art-group" or n!=len(CAST[scene]):
                raise ValueError(f"wrong linked art-group roster: {label}")
            records={}
            for p in unpack_from("<"+"I"*n,data,32):
                b=original_actor_clip(data,kinds,p,scene)
                actor=b["master"]
                if actor in records:
                    raise ValueError(f"duplicate linked actor in {label}: {actor}")
                records[actor]=b
            if set(records)!=set(CAST[scene]):
                raise ValueError(f"incomplete linked art group: {label}")
            timing={(q["nf"],q["base"],q["step"],q["speed"]) for q in records.values()}
            if len(timing)!=1:
                raise ValueError(f"original camera and actors disagree: {label}")
            frames,base,step,speed=next(iter(timing))
            if previous is not None and (base<=previous[0] or abs(base-(previous[0]+(previous[1]-1)*step))>1.01*step):
                raise ValueError(f"gap or overlap in original clip sequence: {label}")
            previous=(base,frames)
            for actor,b in records.items():
                files[f"{actor}-live-{scene}-{index}.j3da"]=emit_j3da(b,rigs[actor],scene=scene)
            by_scene.append({"part":index,"first_artist_frame":base,"sample_count":frames,
                             "artist_step":step,"playback_speed":speed,"actors":sorted(records)})
            receipt["parts"]+=1
            receipt["clips"]+=len(records)
    for name,(mesh,tex,verts,idx,draws) in models.items():
        files[name+"-startup.j3dm"]=mesh
        files[name+"-startup.j3dl"]=tex
        receipt["static_drawables"][name]={"vertices":verts,"indices":idx,"draws":draws}
    output.mkdir(mode=0o700,exist_ok=False)
    for name,raw in files.items():
        with (output/name).open("xb") as f:
            f.write(raw)
    with (output/"receipt.json").open("x") as f:
        json.dump(receipt,f,indent=2)
        f.write("\n")
    print(f"Private owner-local title: {receipt['parts']} parts, {receipt['clips']} actor/camera clips, {len(models)} original drawables.")

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for name in ("owner_flat","checklist","linked_annotations","title_glbs","common_glbs","private_output"):
        p.add_argument(name,type=Path)
    a=p.parse_args()
    run(a.owner_flat,a.checklist,a.linked_annotations,a.title_glbs,a.common_glbs,a.private_output)
