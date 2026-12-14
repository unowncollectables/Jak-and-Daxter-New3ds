#!/usr/bin/env python3
"""Make six checked Training assets from an owner's existing PS2 extraction."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from tempfile import TemporaryDirectory
import json,os,shutil,subprocess,sys

S=Path(__file__).resolve().parent
WANT=frozenset(('eichar-swim-lod0.j3da','warp-gate-switch.j3dl','plat-eco-lod0.j3dm',
                'plat-eco-lod0.j3dl','plat-eco-lit-lod0.j3dl','plat-eco-lit-lod0.j3dm'))
INDEX="2e97536849eabcc9cebe59ca862e329ffd8fa5cc3b0b0bf1734942113396de62"

def digest(p):
    with p.open('rb') as f:
        return sha256(f.read()).hexdigest()

def check(a):
    index=a.checklist.read_bytes()
    if sha256(index).hexdigest()!=INDEX:
        raise ValueError("The asset checklist does not belong to this training candidate.")
    pin={}
    for r in json.loads(index)['files']:
        if r['src'] in WANT:
            if r['src'] in pin:raise ValueError("Duplicated training asset in the checklist.")
            pin[r['src']]=(r['size'],r['sha256'])
    if pin.keys()!=WANT:
        raise ValueError("The checklist is missing training overlay assets.")
    if a.output is not None:
        parent=a.output.parent.resolve(strict=True)
        output=parent/a.output.name
        if not a.output.name or output.exists() or output.is_symlink():
            raise ValueError("Choose a new output folder outside your original game files.")
        if any(output.is_relative_to(root.resolve()) for root in (
                a.training_models,a.eichar_glb.parent,a.game_cgo.parent,a.source_checkpoint)):
            raise ValueError("Keep the new output outside the original files and source checkout.")
    else:
        output=None
    packers=a.source_checkpoint/"source-authored-geyser-background"
    cast=a.source_checkpoint/"source-authored-misty-cinematics"/"port-original-opening-cast.py"
    env=os.environ.copy()
    env.update(PYTHONDONTWRITEBYTECODE="1",OMP_NUM_THREADS="1",OPENBLAS_NUM_THREADS="1")
    env["PYTHONPATH"]=os.pathsep.join((str(packers),env.get("PYTHONPATH",""))).rstrip(os.pathsep)
    with TemporaryDirectory(prefix="jak-private-training-overlays-",
                            dir=output.parent if output else None) as t:
        t=Path(t)
        for cmd in [
            ("rebuild-jak-original-swim-tracks.py",a.game_cgo,a.eichar_annotation,
             a.eichar_glb,a.source_checkpoint,t/"eichar-swim-lod0.j3da"),
            ("pack-owned-training-eco-lift.py",a.training_models,cast,t/"lift"),
            ("rebuild-original-warp-switch.py",a.training_models/"warp-gate-switch-lod0.glb",
             packers,t/"warp-gate-switch.j3dl"),
        ]:
            subprocess.run([sys.executable,str(S/cmd[0]),*map(str,cmd[1:])],env=env,check=True)
        files={p.name:p for p in t.rglob("*") if p.is_file()}
        if files.keys()!=WANT or any((p.stat().st_size,digest(p))!=pin[n] for n,p in files.items()):
            raise ValueError("The locally regenerated training overlays did not all match their expected bytes.")
        if output is not None:
            output.mkdir(mode=0o700,exist_ok=False)
            try:
                for n,p in files.items():
                    with p.open("rb") as i,(output/n).open("xb") as o:shutil.copyfileobj(i,o)
                if any(digest(output/n)!=pin[n][1] for n in files):
                    raise ValueError("The output copies did not match the verified files.")
            except BaseException:
                shutil.rmtree(output)
                raise
        print(json.dumps({"files_verified":len(files),"output":str(output) if output else None,
                          "game_data_distributed":False},indent=2))
def main():
    p=ArgumentParser(description=__doc__)
    for n in ("game-cgo","eichar-annotation","eichar-glb","training-models","source-checkpoint","checklist"):
        p.add_argument("--"+n,type=Path,required=True)
    p.add_argument("--output",type=Path,help="Omit to verify without keeping converted files.")
    a=p.parse_args()
    try:check(a)
    except (ValueError,OSError,subprocess.CalledProcessError) as exc:
        print(f"Jak asset conversion: {exc}",file=sys.stderr)
        return 1
    return 0
if __name__=="__main__":
    raise SystemExit(main())
