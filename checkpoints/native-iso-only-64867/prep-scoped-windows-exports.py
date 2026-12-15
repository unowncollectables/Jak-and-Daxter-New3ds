#!/usr/bin/env python3
"""Stage verified old Jak assets and run only the matching local OpenGOAL export lanes."""
import argparse
import hashlib
import json
from pathlib import Path
import re
import subprocess
import sys
import zipfile

KEYS=("KERNEL.CGO","ENGINE.CGO","GAME.CGO","COMMON.CGO","ART.CGO","TIT.DGO","VI1.DGO","MIS.DGO","BEA.DGO",
      "NDINTRO.STR","LOINTRO.STR","LOI2.STR","LOLOOP.STR","saisa-camera.j3ca","sihis-c-camera.j3ca",
      "eichar-lod0.j3da","sidekick-lod0.j3da","village1-opening.j3dl","beach-original-ocean-mid.j3dl")
CORE=tuple("CGO/"+x for x in KEYS[:5])
PIN="2e97536849eabcc9cebe59ca862e329ffd8fa5cc3b0b0bf1734942113396de62"

def pinned_inputs(source, pins):
    """Accept either the old private ZIP or fresh 64864 recipe folders."""
    source=source.resolve(strict=True)
    if source.is_dir():
        direct=source/"disc"
        converted=source/"build-owned"/"converted"
        if any(not a.is_dir() or a.resolve() != a for a in (direct,converted)):
            raise ValueError("Expected the older ISO-only work tree: disc and build-owned/converted.")
        lanes=tuple(x for x in sorted(converted.iterdir()) if x.is_dir() and x.resolve()==x)
        for n in KEYS:
            f=pins[n]
            for lane in (direct, *lanes):
                candidate=lane/n
                if not candidate.is_file() or candidate.resolve()!=candidate or candidate.stat().st_size!=f["size"]:
                    continue
                blob=candidate.read_bytes()
                if len(blob)==f["size"] and hashlib.sha256(blob).hexdigest()==f["sha256"]:
                    yield n, blob
                    break
            else:
                raise ValueError(f"No exact recipe-produced file: {n}")
        return
    if source.suffix.casefold() != ".zip" or not source.is_file():
        raise ValueError("Use a verified legacy ZIP or the old ISO-only work tree.")
    with zipfile.ZipFile(source) as prior:
        existing=prior.namelist()
        for n in KEYS:
            f=pins[n]; name="jak3ds/"+n
            if existing.count(name)!=1:raise ValueError(f"Missing or ambiguous old ZIP member: {name}")
            if prior.getinfo(name).file_size!=f["size"]:raise ValueError(f"Unexpected ZIP size: {name}")
            data=prior.read(name)
            if hashlib.sha256(data).hexdigest()!=f["sha256"]:raise ValueError(f"Wrong original bytes: {name}")
            yield n,data

def run(a):
    if hashlib.sha256(a.old_checklist.read_bytes()).hexdigest()!=PIN:
        raise ValueError("The local 64864 manifest did not match its pinned copy.")
    pins={x["src"]:x for x in json.loads(a.old_checklist.read_text())["files"]}
    source=a.legacy_input.resolve(strict=True)
    if a.check_inputs_only:
        checked=sum(1 for _ in pinned_inputs(source,pins))
        print(f"{checked}/{len(KEYS)} exact local export inputs verified; no output written.")
        return
    project=a.project.resolve(strict=True)
    root=a.new_temp_work.parent.resolve(strict=True)/a.new_temp_work.name
    if (root.exists() or root.is_symlink() or project.is_relative_to(root) or root.is_relative_to(project)
        or root.is_relative_to(source) or source.is_relative_to(root)):
        raise ValueError("Choose a fresh separate working folder.")
    if not (project/"data/decompiler/config/jak1/jak1_config.jsonc").is_file():
        raise ValueError("Use the new, unmodified official Windows OpenGOAL distribution folder.")
    export_tree=project/"data/decompiler_out"
    if export_tree.exists():
        raise ValueError("The supplied extractor must have no existing export tree.")
    root.mkdir()
    flat=root/"original-inputs"; flat.mkdir()
    for n,data in pinned_inputs(source,pins):
        with flat.joinpath(n).open("xb") as out:out.write(data)
    repo=a.port_source.resolve(strict=True)
    startup=root/"disc-layout"
    subprocess.run([sys.executable,"-B",str(repo/"checkpoints/build-64865/prepare-original-startup.py"),
                    str(flat),str(a.old_checklist),"--new-workspace",str(startup)],check=True)
    for n in ("MIS.DGO","BEA.DGO"):
        (startup/"DGO"/n).write_bytes((flat/n).read_bytes())

    lanes=[
        ("title",(*CORE,"DGO/TIT.DGO","DGO/VI1.DGO"),("TIT.DGO","VI1.DGO"),True,()),
        ("misty",(*CORE,"DGO/MIS.DGO"),("MIS.DGO",),True,()),
        ("coast",(*CORE,"DGO/VI1.DGO","DGO/BEA.DGO"),("VI1.DGO","BEA.DGO"),True,()),
        ("startup",("DGO/BOOTCLIP.DGO",),(),False,()),
        ("hero",("CGO/GAME.CGO",),(),False,("eichar-ag","sidekick-ag")),
    ]
    versions=[]
    for name,dgos,levels,tex,objects in lanes:
        lane=root/name; lane.mkdir()
        params=lane/"inputs.json"
        params.write_text(json.dumps(dict(object_file_names=[],str_file_names=[],streamed_audio_file_names=[],
                                           dgo_names=dgos,levels_to_extract=levels)),encoding="utf-8")
        cfg=dict(inputs_file=params.as_posix(),game_version=1,process_game_text=False,process_game_count=False,
                 decompile_code=False,apply_patches=False,dump_objs=False,process_tpages=bool(levels),
                 levels_extract=bool(levels),rip_levels=bool(levels),save_texture_pngs=tex)
        if not levels:
            cfg["disassemble_data"]=True
        if name=="startup":
            cfg.update(obj_file_name_map_file="",find_functions=False)
        if objects:
            cfg["allowed_objects"]=objects
        with (lane/"extract.log").open("xb") as log:
            print(f"Exporting original {name} inputs on this PC.",flush=True)
            subprocess.run([str(project/"extractor.exe"),str(startup),"-f","-d","--game","jak1",
                           "--proj-path",str(project/"data"),"--decomp-config-override",
                           json.dumps(cfg,separators=(",",":")),"--disable-ansi"],
                           cwd=project,stdout=log,stderr=subprocess.STDOUT,timeout=900,check=True)
        out=export_tree/"jak1"
        if not out.is_dir():
            raise RuntimeError("Expected local OpenGOAL output folder is missing.")
        export_tree.rename(lane/"output")
        if not levels:
            assemblies=list((lane/"output").rglob("*-ag.asm"))
            if len(assemblies)!=(39 if name=="startup" else 2):
                raise ValueError(f"Unexpected original {name} annotation count: {len(assemblies)}.")
        versions.append(name)
    print("Local exports ready: "+", ".join(versions))

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for x in ("legacy_input","old_checklist","port_source","project","new_temp_work"):
        p.add_argument(x,type=Path)
    p.add_argument("--check-inputs-only",action="store_true")
    try:run(p.parse_args())
    except (ValueError,KeyError,OSError,RuntimeError,subprocess.CalledProcessError) as exc:
        p.exit(1,f"Jak local export: {exc}\n")
