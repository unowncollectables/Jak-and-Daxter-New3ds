#!/usr/bin/env python3
"""Launch the trusted headless runner only for the preflighted exact CXI."""
import argparse
from hashlib import file_digest
import json
import os
from pathlib import Path
import re
import subprocess
import shutil

def run(a):
    pre=a.receipt.resolve(strict=True)
    root=a.run.resolve(strict=True)
    if pre.parent!=root or any((root/name).exists() for name in ("host.log","exit")):
        raise ValueError("expected new match between preflight record and run directory")
    data=json.loads(pre.read_text())
    nonce=data["nonce"]
    expected=data["identity"]["cxi_sha256"]
    if not (re.fullmatch(r"[0-9a-f]{32}",nonce) and re.fullmatch(r"[0-9a-f]{64}",expected)):
        raise ValueError("invalid preflight identity")
    layout=data.get("layout","xdg")
    if layout not in ("xdg","windows"):
        raise ValueError("unknown clean profile layout")
    cxi=a.cxi.resolve(strict=True)
    capture_base=root/("user" if layout=="windows" else "home")
    if capture_base.is_symlink() or not capture_base.is_dir():
        raise ValueError("missing isolated emulator profile")
    # The nonce is not enough: repeat the assets-only check right
    # before running, so a prior save, config or stale state fails.
    relative="sdmc" if layout=="windows" else "share/azahar-emu/sdmc"
    found={}
    for path in capture_base.rglob("*"):
        if path.is_symlink() or (hasattr(path,"is_junction") and path.is_junction()):
            raise ValueError("linked entry in replay profile")
        if path.is_file():
            with path.open("rb") as f:
                found[path.relative_to(capture_base).as_posix()]=file_digest(f,"sha256").hexdigest()
    if found!={relative+"/"+name:digest for name,digest in data["identity"]["sd"].items()}:
        raise ValueError("replay does not contain only the exact cold-profile ZIP assets")
    def digest():
        with cxi.open("rb") as f:
            return file_digest(f,"sha256").hexdigest()
    if digest()!=expected:
        raise ValueError("actual launch path differs from preflight")
    h=root/"home"
    env={**os.environ, "HOME":str(h), "XDG_DATA_HOME":str(h/"share"),
        "XDG_CONFIG_HOME":str(h/"config"),"XDG_CACHE_HOME":str(h/"cache"),
        "QA_EXEC_NONCE":nonce,"QA_EXEC_CXI_SHA256":expected,
        "QA_AUTOCLOSE":"1","QA_QUIET":"1"}
    for key in ("QA_STALL_LOG","QA_GL"):
        env.pop(key,None)
    if a.gl:
        env["QA_GL"]="1"
    runner=a.runner.resolve(strict=True)
    if layout=="windows":
        if os.name!="nt":
            raise ValueError("Windows profile requires the Windows runner")
        # Azahar uses the 'user' directory next to the launcher.
        portable=root/"qa-replay.exe"
        with runner.open("rb") as origin,portable.open("xb") as copy:
            shutil.copyfileobj(origin,copy)
        runner=portable
    with (root/"host.log").open("xb") as log:
        try:
            run=subprocess.run([str(runner),str(a.core.resolve(strict=True)),
                 str(cxi),str(root),str(a.frames), str(a.keys.resolve(strict=True)),
                 str(a.capture_interval)],cwd=root,env=env,stdout=log,
                 stderr=subprocess.STDOUT,timeout=a.timeout)
            code=run.returncode
        except subprocess.TimeoutExpired:
            code=124
    if digest()!=expected:
        code=79
    with (root/"exit").open("x") as f:
        f.write(f"{code}\n")
    return code

def main():
    p=argparse.ArgumentParser(description=__doc__)
    for arg in ("receipt","run","runner","core","cxi","keys"):
        p.add_argument("--"+arg,type=Path,required=True)
    p.add_argument("--frames",type=int,required=True)
    p.add_argument("--timeout",type=int,default=500)
    p.add_argument("--capture-interval",type=int,default=999999)
    p.add_argument("--gl",action="store_true",help="Use the optional accelerated emulator renderer, not a hardware FPS test")
    a=p.parse_args()
    if a.frames<=0 or a.timeout<=0 or a.capture_interval<=0:
        p.error("nonpositive launch bound")
    try:
        return run(a)
    except (OSError, ValueError, KeyError) as exc:
        p.error(str(exc))

if __name__=="__main__":
    raise SystemExit(main())
