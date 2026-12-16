#!/usr/bin/env python3
"""Use Ports Builder to make one owner-local, not-yet-qualified Jak ZIP."""
import argparse
from hashlib import file_digest
import json
from pathlib import Path, PurePosixPath
import re
import runpy
import sys
from tempfile import TemporaryDirectory

BASE_SHA = "c44f53afaed8086ff84ed4c81981ca2bb418141ef28f09ae3837e0b74be7a79b"
ROOTS = {"STR", "VAG", "TEXT", "SBK", "journal"}

def filehash(path):
    with path.open("rb") as f:
        return file_digest(f,"sha256").hexdigest()

def spec(base, required, approved_sha=BASE_SHA):
    if filehash(base)!=approved_sha:
        raise ValueError("baseline Builder asset inventory was changed")
    data=json.loads(base.read_text())
    if data["dest_root"]!="jak3ds" or set(data["anchor_files"])!={"TRA.DGO","VI1.DGO"}:
        raise ValueError("unexpected baseline game")
    seen={}
    for item in data["files"]:
        src=item["src"]
        parts=PurePosixPath(src).parts
        if (len(parts) not in (1,2) or src!=PurePosixPath(src).as_posix() or
            (len(parts)==2 and parts[0] not in ROOTS) or
            any(not re.fullmatch(r"[-A-Za-z0-9_][-A-Za-z0-9_.]{0,89}",v) or ".." in v for v in parts)):
            raise ValueError("invalid approved asset path: "+src)
        if src.casefold() in seen:
            raise ValueError("duplicate approved asset path")
        seen[src.casefold()]=item
    for name,(size,h) in required.items():
        src=name.removeprefix("jak3ds/")
        if src.casefold() in seen:
            row=seen[src.casefold()]
            if row["src"]!=src or (row["size"],row["sha256"])!=(size,h):
                raise ValueError("pinned opening/Orb/Journal file disagrees with baseline: "+src)
            continue
        if not (src.startswith("journal/") or re.fullmatch(r"money-lod0\.j3d[alm]",src)):
            raise ValueError("baseline misses required stock data: "+src)
        data["files"].append({"src":src,"size":size,"sha256":h})
    return data

def run(a):
    from pb import cia, output, validate
    gate=runpy.run_path(str(Path(__file__).with_name("check-cumulative-zip.py")))
    base=a.baseline.resolve(strict=True)
    wanted=spec(base,gate["FILES"],a.baseline_sha256)
    assets=a.assets.resolve(strict=True)
    f=a.cia.resolve(strict=True)
    if filehash(f)!=a.cia_sha256:
        raise ValueError("compiled installer hash differs from expected")
    info=cia.parse_cia(f.read_bytes())
    if (info["tmd_version_raw"]!=a.build or info["tmd_title_id"]!=0x0004000004A4D000
        or not info["tmd_hash_ok"] or not info["content_info_hash_ok"]
        or not all(z["hash_ok"] for z in info["exefs_files"])):
        raise ValueError("wrong installer identity")
    expected={row["src"]:row["sha256"] for row in wanted["files"]}
    if not assets.is_dir():
        raise ValueError("expected a private owner-local SD staging directory")
    actual=set()
    for p in assets.rglob("*"):
        if p.is_symlink() or (hasattr(p,"is_junction") and p.is_junction()):
            raise ValueError("linked asset input")
        if p.is_file():
            actual.add(p.relative_to(assets).as_posix())
    if set(expected)!=actual:
        raise ValueError("SD staging has missing or extra files: "+", ".join(sorted(set(expected)^actual)[:16]))
    validated=validate.validate_part(wanted,str(assets))
    if not validated["ok"]:
        raise ValueError("Ports Builder did not validate the complete asset inventory")
    out=a.zip.absolute()
    parent=out.parent.resolve(strict=True)
    if out.exists() or out.is_symlink() or out.suffix.lower()!=".zip" or parent.is_relative_to(assets):
        raise ValueError("use a new ZIP outside the SD source folder")
    member=f"cias/Jak-and-Daxter-{a.build}.cia"
    pairs=output.plan_copies([(wanted,str(assets))],[],(str(f),member))
    if (len(pairs)!=len(expected)+1 or
        {dst for _,dst in pairs}!={f"jak3ds/{src}" for src in expected}|{member}):
        raise ValueError("Ports Builder made an unexpected copy plan")
    with TemporaryDirectory(prefix="jak-builder-verify-",dir=parent) as sand:
        temp=Path(sand)
        staged=temp/"sd-layout";staged.mkdir()
        output.assemble(pairs,str(staged))
        if output.verify_tree(pairs,str(staged)):
            raise ValueError("Ports Builder's staged bytes failed verification")
        tmpzip=temp/"bundle.zip"
        output.make_zip(str(staged),str(tmpzip))
        pre=gate["check"](tmpzip,a.cia_sha256)
        if pre["cia_path"]!=member or any(pre["files"]["jak3ds/"+n]["sha256"]!=h for n,h in expected.items()):
            raise ValueError("ZIP bytes do not match the validated Builder plan")
        with out.open("xb") as target,tmpzip.open("rb") as src:
            while chunk:=src.read(1<<20):
                target.write(chunk)
    if filehash(out)!=pre["zip_sha256"]:
        raise ValueError("written ZIP hash changed; do not hand off")
    return {"local_zip":str(out),"zip_sha256":pre["zip_sha256"],"build":a.build,
            "files":len(pre["files"]),"scope":"Builder package only; cold gameplay replay still required"}

def main():
    p=argparse.ArgumentParser(description=__doc__)
    for k in ("baseline","assets","cia","zip","builder"):
        p.add_argument("--"+k,type=Path,required=True)
    p.add_argument("--baseline-sha256",default=BASE_SHA)
    p.add_argument("--build",type=int,required=True)
    p.add_argument("--cia-sha256",required=True)
    a=p.parse_args();sys.path.insert(0,str(a.builder.resolve(strict=True)))
    try: print(json.dumps(run(a)))
    except (OSError,ValueError,KeyError,RuntimeError) as exc:
        p.exit(1,f"Build failed: {exc}\n")
if __name__=="__main__": main()
