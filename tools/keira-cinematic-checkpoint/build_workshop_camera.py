"""Pack the original private Assistant camera channels; no retail files included."""
import argparse
from hashlib import sha256
import json
import math
from pathlib import Path
from struct import pack,unpack_from
import numpy as np
from validate_hero_anim import parse_j3da, walk

# The scene's original camera cut commands, not time chosen from screenshots.
CUTS=((0,0),(128,1),(312,0),(492,1),(537,0),(743,1),(841,0),
      (944,1),(1051,0),(1137,1),(1216,0))
JAK_LENS_UNITS=1.10405


def pose(world,anchor):
    basis=world[:3,:3]
    sx=np.linalg.norm(basis,axis=1)
    if not np.isfinite(world).all() or np.any(sx<=0.005):
        raise ValueError("invalid original camera joint matrix")
    unit=basis/sx[:,None]
    forward=-unit[:,2]
    up=unit[:,1]
    if not np.isclose(np.linalg.norm(forward),1.,atol=.008) or not np.isclose(np.linalg.norm(up),1.,atol=.008):
        raise ValueError("invalid camera basis")
    return (*tuple(world[:3,3]+anchor),*tuple(forward),*tuple(up),2*math.atan(JAK_LENS_UNITS/sx[0]))


def collect(paths,spans,anchor):
    models=[parse_j3da(p) for p in paths]
    total=spans[-1][0]+spans[-1][1]
    j=[next(i+1 for i,b in enumerate(models[0]["joints"]) if b["name"]==n) for n in ("camera","cameraB")]
    all_rows=[]
    seg=0
    for f in range(total):
        if seg+1<len(spans) and f>=spans[seg+1][0]:
            seg+=1
        start,n=spans[seg]
        assert 0<=f-start<n
        asset=models[seg]
        anim=next(iter(asset["anims"].values()))
        world=walk(asset["joints"],anim,f-start,True)
        all_rows.extend(pose(world[i],anchor) for i in j)
    return all_rows


def check_sage(folder):
    p=(folder/"saise-camera.j3ca").read_bytes()
    magic,ver,frames,fps,scale,ncuts,nspans,*anchor=unpack_from("<4s6I3f",p)
    assert (magic,ver,fps,scale)==(b"J3CA",1,30,1024)
    start=40+8*ncuts
    spans=[unpack_from("<2I",p,start+8*i) for i in range(nspans)]
    # Check a spread of actual stock poses across both joints and all segments.
    data=collect([folder/f"sage-opening-e-{i}.j3da" for i in range(nspans)],spans,np.array(anchor))
    expect=np.array(unpack_from(f"<{frames*20}f",p,start+8*nspans)).reshape(-1,10)
    errors=np.abs(np.array(data)-expect)
    assert errors.shape==(frames*2,10)
    assert (errors.max(axis=0)<[.00005]*3+[.008]*6+[.00002]).all(),errors.max(axis=0)
    print("Sage stock cross-check: both authored channels across",frames,"frames, max world position delta",errors[:,:3].max())


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("clips",type=Path);p.add_argument("timeline",type=Path)
    p.add_argument("entities",type=Path);p.add_argument("stock_camera_fixture",type=Path)
    p.add_argument("output",type=Path)
    a=p.parse_args()
    check_sage(a.stock_camera_fixture)
    [actor]=[e for e in json.loads(a.entities.read_text()) if e.get("aid")==15731]
    anchor=np.array(actor["trans"][:3])
    assert np.linalg.norm(anchor-[-134.468,34.165,202.410])<.005
    original=json.loads(a.timeline.read_text())
    raw=[next(e for e in r["items"] if e.get("actor")=="assistant") for r in original]
    spans=[(int(e["artist_base"]),e["frames"]) for e in raw]
    assert len(spans)==11 and all(e["artist_step"]==1.0 for e in raw)
    frames=spans[-1][0]+spans[-1][1]
    assert frames==1293 and all(0<=f<frames for f,_ in CUTS)
    data=collect([a.clips/f"assistant-workshop-{i}.j3da" for i in range(11)],spans,anchor)
    blob=pack("<4s6I3f",b"J3CA",1,frames,30,1024,len(CUTS),len(spans),*anchor)
    blob+=b"".join(pack("<2I",*r) for r in (*CUTS,*spans))
    blob+=b"".join(pack("<10f",*r) for r in data)
    with a.output.open("xb") as f:
        f.write(blob)
    print("Original Keira camera:",frames,"frames,",len(CUTS)-1,"camera changes,",len(blob),"bytes",sha256(blob).hexdigest())


if __name__=="__main__":main()
