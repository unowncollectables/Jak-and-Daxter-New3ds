#!/usr/bin/env python3
"""Add exact model sidecars from the owner's prior package, never from the installed SD."""
import argparse, hashlib, json, shutil
from pathlib import Path
from zipfile import ZipFile

CORE=("game-merc.j3dm","eichar-lod0.j3da","sidekick-lod0.j3da","eichar.j3dl","sidekick.j3dl")
PROPS=tuple(f"{n}.j3d{e}" for n in ("buzzer-lod0","fuel-cell-lod0","jng-iris-door-lod0","pontoonfive-lod0") for e in "mal")
NAMES=CORE+PROPS

def digest(p):
    with p.open("rb") as f:
        return hashlib.file_digest(f,"sha256").hexdigest()

def stage(baseline, staged, previous, source, destination, manifest):
    if digest(baseline)!="c44f53afaed8086ff84ed4c81981ca2bb418141ef28f09ae3837e0b74be7a79b":
        raise ValueError("old inventory changed")
    data=json.loads(baseline.read_text())
    if data["dest_root"]!="jak3ds" or set(data["anchor_files"])!={"TRA.DGO","VI1.DGO"}:
        raise ValueError("old inventory is not Jak")
    old={r["src"]:r for r in data["files"]}
    if set(NAMES)&old.keys():
        raise ValueError("refusing to overwrite a pinned input")
    for q in staged.rglob("*"):
        if q.is_symlink() or (hasattr(q,"is_junction") and q.is_junction()):
            raise ValueError("unexpected link in staging")
    with ZipFile(source) as z:
        if z.namelist().count("jak3ds/TRA.DGO")!=1:
            raise ValueError("prior package lacks original Training anchor")
        original=z.read("jak3ds/TRA.DGO")
        if hashlib.sha256(original).hexdigest()!=old["TRA.DGO"]["sha256"]:
            raise ValueError("prior package is a different asset version")
        collected={}
        for name in NAMES:
            item="jak3ds/"+name
            if z.namelist().count(item)!=1:
                raise ValueError("missing or duplicate exact prior member: "+item)
            info=z.getinfo(item)
            if not 32<=info.file_size<=16*1024*1024:
                raise ValueError("unexpected model length: "+item)
            body=z.read(item)
            if len(body)!=info.file_size or body[:4].lower()!=name[-4:].encode():
                raise ValueError("wrong asset header: "+item)
            collected[name]=body
    if destination.exists() or manifest.exists() or destination.is_relative_to(staged):
        raise ValueError("use a new private staging directory and inventory")
    shutil.copytree(staged,destination)
    for name,body in collected.items():
        with (destination/name).open("xb") as f:
            f.write(body)
        data["files"].append({"src":name,"size":len(body),"sha256":hashlib.sha256(body).hexdigest()})
    with manifest.open("x",encoding="utf8") as f:
        json.dump(data,f,sort_keys=True,indent=2)
    return {"source_archive_sha256":digest(source),"baseline_sha256":digest(manifest),
            "restored":list(collected),"old_package":previous}

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--previous",default="64864")
    for x in ("baseline","staged","source","destination","manifest"):
        p.add_argument("--"+x,type=Path,required=True)
    a=p.parse_args()
    print(json.dumps(stage(a.baseline.resolve(),a.staged.resolve(),a.previous,a.source.resolve(),
                           a.destination.resolve(),a.manifest.resolve())))
