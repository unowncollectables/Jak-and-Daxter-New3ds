"""Inspect independent, bounded original facial-weight tracks in Scene E."""
from argparse import ArgumentParser
from collections import defaultdict
from pathlib import Path
from hashlib import sha256
import numpy as np
import sys
HERE=Path(__file__).resolve().parent
for location in (HERE.parent/"eyes",HERE.parent/"sage-native-eye-overlay",HERE.parent/"sage-native-eye-overlay-checkpoint"):
    if (location/"export_scene_e_eyes.py").is_file():
        sys.path.insert(0,str(location))
        break
from export_scene_e_eyes import STARTS, SCENE, chunks, load_annotation, read_string, unpack, word
# Verified against the original model-target counts in the matching GLBs.
COUNTS={"eichar":14,"sage":30,"sidekick":30}

def inspect(stream,annotations):
    tracks=defaultdict(list)
    for i,chunk in enumerate(chunks(stream)):
        data,kinds,_=load_annotation((annotations/f"{SCENE}+{i}-ag.asm").read_text(),chunk)
        group=unpack(data,32,"4I")
        assert word(data,12)==len(group)
        for p in group:
            name=read_string(data,kinds,word(data,p+28))
            if name not in COUNTS:continue
            assert kinds.get(p-4)=="art-joint-anim"
            nf=word(data,word(data,p+40)); n=COUNTS[name]
            q=word(data,p+36)
            if q==0xffffffff:
                assert name=="sage" and i==0
                w=np.full((nf,n),64,dtype=np.uint8)
            else:
                assert 0<q and q%4==0 and q+nf*n<=len(data),(i,name,hex(q),nf,n,len(data))
                w=np.frombuffer(data,dtype=np.uint8,count=nf*n,offset=q).reshape(nf,n)
            m=STARTS[i+1]-STARTS[i]
            assert nf in (m,m+1),(i,name,nf,m)
            tracks[name].append(w[:m])
    assert set(tracks)==COUNTS.keys() and all(len(s)==13 for s in tracks.values())
    return {k:np.concatenate(v,axis=0) for k,v in tracks.items()}

if __name__=="__main__":
    c=ArgumentParser(description=__doc__)
    for a in ("stream","annotations"):c.add_argument(a,type=Path)
    v=c.parse_args()
    for name,w in inspect(v.stream.read_bytes(),v.annotations).items():
        print(name,w.shape,"active:",np.count_nonzero(np.any(w!=64,axis=0)),
              "different rows:",len(np.unique(w,axis=0)),"range:",int(w.min()),int(w.max()),
              "sha256:",sha256(w.tobytes()).hexdigest())
