"""Pack both original Training eco-platform rigs from the user's local extraction."""
import argparse
from hashlib import sha256
from pathlib import Path
import runpy, sys
import numpy as np
from pack_village_sector import Background, DIM

PINS = {
    "plat-eco-lod0": ("37e8ae015213bdd36842d6d95a1a9cdc2acc090bfd7f00f2fccfce27f751b564",
                     "79ecb0be8855d45b2bde9d9b0a79f46aed0c48d8cfad66c58feb7e031792782b",
                     "95c2a4d966a884fb4897ab9e3ae159158f294330943aa125a069e8a899d8d7a2"),
    "plat-eco-lit-lod0": ("55082b12eabadd97f728a97c61739a5b6c32d2701ca7aa0c10bc4a1a4fea8b5d",
                         "3b3c61fd79d96ddd61405b6ba4a5ae54832e20918177feb46306918bb07daee7",
                         "0189f8aedecdd10c60b37d2201981ba1b5dbb6d7021148d0d745ce87aff51b37"),
}

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("training_glbs",type=Path)
    p.add_argument("cast_packer",type=Path)
    p.add_argument("output",type=Path)
    a=p.parse_args()
    if a.output.exists():p.error("Use a new private output directory")
    sys.path.insert(0,str(a.cast_packer.parent))
    cast=runpy.run_path(str(a.cast_packer))
    DIM["MAT4"]=16
    out=[]
    for name,(orig,dm_hash,dl_hash) in PINS.items():
        f=a.training_glbs/(name+".glb")
        assert sha256(f.read_bytes()).hexdigest()==orig,(name,"unrecognized original extraction")
        g=Background(f); skin,=g.g["skins"]
        assert [g.g["nodes"][node]["name"] for node in skin["joints"]]==["align","prejoint","main"]
        assert np.array_equal(g.array(skin["inverseBindMatrices"]),np.tile(np.identity(4).ravel(),(3,1)))
        clips=g.g.get("animations",[])
        if name=="plat-eco-lod0":
            clip,=clips
            assert clip["name"]=="plat-eco-idle"
            for ch in clip["channels"]:
                sampler=clip["samplers"][ch["sampler"]]; attr=ch["target"]["path"]
                frames=g.array(sampler["output"])
                expected={"translation":[0,0,0],"rotation":[0,0,0,1],"scale":[1,1,1]}[attr]
                assert frames.shape[0]==1 and np.allclose(frames[0],expected,atol=0.00005)
        else:assert not clips
        dm,dl,v,i,d=cast["read_model"](g,name)
        assert (v,i,d)==(262,456,5)
        assert (sha256(dm).hexdigest(),sha256(dl).hexdigest())==(dm_hash,dl_hash)
        out += [(name+".j3dm",dm),(name+".j3dl",dl)]
    a.output.mkdir()
    for name,data in out:(a.output/name).write_bytes(data)
    print("Packed both verified original lift appearances for the local test only.")

if __name__=="__main__":main()
