#!/usr/bin/env python3
"""Create a disposable Azahar profile from only one validated Builder ZIP."""
import argparse
from hashlib import file_digest, sha256
import json
import os
from pathlib import Path, PurePosixPath
import re
import runpy
from shutil import copyfileobj
import sys
import tempfile
from zipfile import ZipFile

TOOLS = Path(__file__).resolve().parent
LAYOUTS = {"windows": "user/sdmc", "xdg": "home/share/azahar-emu/sdmc"}

def hash_open(f):
    return file_digest(f, "sha256").hexdigest()

def check_path(out, parent):
    root = parent.resolve(strict=True)
    if out.parent.resolve(strict=True) != root or out.exists() or out.is_symlink():
        raise ValueError("choose a new replay directory directly under the disposable parent")
    if not re.fullmatch(r"jak-[A-Za-z0-9-]+", out.name):
        raise ValueError("expected a new jak-* replay directory")
    return root / out.name

def stage(zip_path, out, parent, platform, number, expected_cia, pb):
    check_zip = runpy.run_path(str(TOOLS / "check-cumulative-zip.py"))["check"]
    pre = check_zip(zip_path, expected_cia)
    out = check_path(out, parent)
    member = pre["cia_path"]
    asset_rows = {n:m for n,m in pre["files"].items() if n.startswith("jak3ds/")}
    if not asset_rows or platform not in LAYOUTS:
        raise ValueError("missing package assets or an unknown emulator profile layout")
    # Reopen only after preflight and confirm the bytes while this very
    # handle is open. Archive entry names are never passed to extractall.
    with zip_path.open("rb") as raw:
        if hash_open(raw) != pre["zip_sha256"]:
            raise ValueError("ZIP changed after preflight")
        raw.seek(0)
        with ZipFile(raw) as z:
            cia = z.read(member)
            if sha256(cia).hexdigest() != expected_cia:
                raise ValueError("CIA changed after preflight")
            parsed = pb.parse_cia(cia)
            if (parsed["tmd_version_raw"] != number or
                parsed["tmd_title_id"] != 0x0004000004A4D000 or
                not parsed["tmd_hash_ok"] or not parsed["content_info_hash_ok"] or
                not parsed["exefs_files"] or not all(x["hash_ok"] for x in parsed["exefs_files"])):
                raise ValueError("CIA title, build, or integrity mismatch")
            program = pb._cia_sections(cia)[3]
            digest = sha256(program).hexdigest()
            if digest != parsed["content_sha256"]:
                raise ValueError("CXI content mismatch")
            out.mkdir(exist_ok=False)
            cold = out / LAYOUTS[platform]
            for name, row in sorted(asset_rows.items()):
                prefix, *rel = PurePosixPath(name).parts
                if prefix != "jak3ds" or not rel:
                    raise ValueError("unexpected SD path")
                dest = cold.joinpath(prefix, *rel)
                dest.parent.mkdir(parents=True, exist_ok=True)
                with z.open(name) as src, dest.open("xb") as f:
                    copyfileobj(src, f, 1 << 20)
                with dest.open("rb") as f:
                    if hash_open(f) != row["sha256"] or f.tell() != row["bytes"]:
                        raise ValueError("staged SD bytes did not match: " + name)
            cxi = out / "exact-packaged-program.cxi"
            with cxi.open("xb") as f:
                f.write(program)
    if sha256(cxi.read_bytes()).hexdigest() != digest:
        raise ValueError("staged CXI did not match")
    verify=runpy.run_path(str(TOOLS / "check-stock-orb-route.py"))
    identity={"build":number,"zip_sha256":pre["zip_sha256"],"cia_member":member,
              "cia_sha256":expected_cia,"cxi_sha256":digest,
              "sd":{n:m["sha256"] for n,m in asset_rows.items()}}
    verify["preflight"](out,cxi,identity,platform)
    launch_nonce=json.loads((out/verify["PRE"]).read_text())["nonce"]
    with (out / "package-replay-preflight.json").open("x", encoding="utf-8") as f:
        json.dump({"nonce":launch_nonce, "cxi_sha256":digest, "layout":platform,
                   "build":number, "package":pre}, f, sort_keys=True, indent=2)
    return {"build":number, "asset_count":len(asset_rows), "cxi_sha256":digest,
            "zip_sha256":pre["zip_sha256"], "profile":str(out)}

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--zip", type=Path, required=True)
    p.add_argument("--profile", type=Path, required=True)
    p.add_argument("--temp-parent", type=Path, default=Path(tempfile.gettempdir()))
    p.add_argument("--builder", type=Path, required=True)
    p.add_argument("--layout", choices=LAYOUTS, default="windows" if os.name=="nt" else "xdg")
    p.add_argument("--build", type=int, required=True)
    p.add_argument("--cia-sha256", required=True)
    a=p.parse_args()
    try:
        sys.path.insert(0,str(a.builder.resolve(strict=True)))
        from pb import cia
        result=stage(a.zip.resolve(strict=True),a.profile,a.temp_parent,a.layout,a.build,a.cia_sha256,cia)
    except (OSError,ValueError,KeyError,RuntimeError) as exc:
        p.exit(1,f"Replay staging failed: {exc}\n")
    print(json.dumps(result))
if __name__=="__main__":
    main()
