#!/usr/bin/env python3
"""Validate original V4 GAME art groups and pack the stock Geyser reward rigs.

Keep all inputs and emitted game-data artifacts local. The script itself is
asset-free. Authored shared crate animation comes from crate-ag, not a false
idle pose or the per-model exporters that omit the shared clip.
"""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack, unpack_from
import math
import runpy
import sys

MODELS = {
    "crate-wood-lod0": ("crate", "crate-idle",
        "6f3190b7b8894cdd833fb9b675e5d42adddb1d8c431ed4427dd858952b9d7b9b", 3, 8),
    "crate-iron-lod0": ("crate", "crate-idle",
        "274b72c856e19e0156cf30f60244a8cf317290071fae7cd12171856eb1b8a014", 3, 6),
    "buzzer-lod0": ("buzzer", "buzzer-idle",
        "89b1dfb7d4b39c8e9455e44ee079bc1d79e4920e6e11255faab2bc31d1d33f9c", 15, 4),
    "fuel-cell-lod0": ("fuel-cell", "fuel-cell-idle",
        "0ca5643eb9d28231cb45d3d6342b9d8a04ab3146c9e5bae915449d93cf941dde", 10, 2),
}
STOCK = {
    "crate": ("fdbaae674cdeaa2b76ded35cf4ee2c5e53a7330b05f554868ec14ae54ed522f0",
              "crate-idle", 3, 1),
    "buzzer": ("df06a60f2ed2be7c72a8b76e24eb17e94b9483b77a547a20f7c2b145a97abad7",
               "buzzer-idle",15, 18),
    "fuel-cell": ("822b4caa34260e139c9dd40346358bfe71503670c2817b3dded4a10b64bf50c3",
                  "fuel-cell-idle", 10, 31),
}


def pack_group(path, key, animation_reader, reader_source):
    sha, name, nj, frames = STOCK[key]
    raw=(path/"raw_obj"/(key+"-ag.go")).read_bytes()
    if sha256(raw).hexdigest()!=sha:
        raise ValueError(("GAME art group revision mismatch",key))
    sentinel, links, version, size = unpack_from("<4I",raw)
    if sentinel!=0xffffffff or version!=4 or size%16 or links%16 or 16+size+links!=len(raw):
        raise ValueError(("bad original V4 art span",key))
    # The bounded data segment is identical to the original V4 main segment.
    # Present that span to the shared verifier's V2-style envelope so it can
    # independently compare every printed label, symbol and literal word.
    checked=pack("<4I",0xffffffff,16,2,0)+raw[16:16+size]
    data, kinds, _ = animation_reader.load_annotation((path/(key+"-ag.asm")).read_text(), checked)
    assert data==raw[16:16+size] and kinds.get(0)=="art-group"

    # Reuse the original animation decoding rules; vary only the cinematic
    # identity assumption, since these are common GAME rather than STR clips.
    exactly="    assert name==master+'-'+scene and speed==expected_speed and step>0"
    py=reader_source.read_text()
    assert py.count(exactly)==1
    globals_={"__name__":"gear_shared_reader","__file__":str(reader_source)}
    exec(compile(py.replace(exactly,
         "    assert name==scene and math.isfinite(speed) and speed>0 and step>0"),
         str(reader_source),"exec"),globals_)
    globals_["SCENE"]=name
    candidates=[]
    for offset, kind in kinds.items():
        if kind!="art-joint-anim":continue
        s=animation_reader.read_string(data,kinds,animation_reader.word(data,offset+8))
        if s==name:
            candidates.append(globals_["unpack_clip"](data,kinds,offset+4))
    if len(candidates)!=1:
        raise ValueError(("ambiguous common authored motion",key,len(candidates)))
    c,=candidates
    assert c["nf"]==frames and len(c["joints"])==nj and not c["eye"] and not c["blerc"]
    assert math.isfinite(c["base"])
    return c, globals_["emit_j3da"]


def run(art_root, mesh_root, cast_tool, output):
    output.mkdir(exist_ok=False)
    cast=runpy.run_path(str(cast_tool))
    reader=cast["raw"]
    reader_source=Path(reader.__file__)
    groups={name:pack_group(art_root,name,reader,reader_source) for name in STOCK}
    for model,(family,anim,raw_hash,nj,draws) in MODELS.items():
        src=mesh_root/(model+".glb")
        if sha256(src.read_bytes()).hexdigest()!=raw_hash:
            raise ValueError(("original GLB revision mismatch",model))
        parsed=cast["Background"](src)
        model_blob, atlas,v,i,d=cast["read_model"](parsed,model)
        rig=cast["read_rig"](parsed,model)
        clip, emit=groups[family]
        assert clip["name"]==anim and d==draws and len(parsed.g["skins"][0]["joints"])==nj
        motion=emit(clip,rig)
        assert motion.startswith(pack("<4sIII",b"J3DA",1,nj,1))
        for ext, data in (("j3dm",model_blob),("j3dl",atlas),("j3da",motion)):
            (output/(model+"."+ext)).write_bytes(data)
        print(model, f"{i//3} original faces, {v} compact vertices, {d} materials, {nj} original joints, {clip['nf']} original frames",
              f"stock-rate={clip['speed']:.9g} stock-step={clip['step']:.9g}",flush=True)


if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    for arg in ("art_root","mesh_root","cast_tool","output"):p.add_argument(arg,type=Path)
    a=p.parse_args()
    run(a.art_root,a.mesh_root,a.cast_tool,a.output)
