"""Bake exact original two-eye animation for the Blue Eco Switch sequence."""
from collections import defaultdict
from hashlib import sha256
from pathlib import Path
from struct import unpack_from
import sys
from export_scene_e_eyes import bake, maps_for
import export_scene_e_eyes as sequence_e
from inspect_sage_animation import load_annotation, read_string, unpack, word

SCENE="assistant-introduction-blue-eco-switch"
STARTS=(0,118,235,353,470,588,705,823,940,1058,1175,1293)
EYES={
 "assistant": (19,20,"village1-vis-pris/assis-iris-16x16","village1-vis-pris/assis-eyelid"),
 "eichar": (11,12,"eichar/bam-iris-16x16","common/autoeye-lid"),
 "sidekick": (2,3,"eichar/bam-iris-16x16","sidekick-lod0/sk-eye-lid"),
}
sequence_e.EYES=EYES
stream,asm,textures,out=map(Path,sys.argv[1:])
raw=stream.read_bytes()
assert sha256(raw).hexdigest()=="9cd972f8d3c4baa3257e7f80082d5030bd54cfd7dceaa5031626b75261a14525"
ix=unpack_from("<128I",raw)
tracks=defaultdict(list)
for i in range(11):
    a=ix[i]*2048;n=ix[64+i]
    chunk=raw[a:a+n]; dat,kinds,_=load_annotation((asm/f"{SCENE}+{i}-ag.asm").read_text(),chunk)
    if kinds.get(0)!="art-group" or word(dat,12)!=3:raise ValueError("unexpected cast object")
    span=STARTS[i+1]-STARTS[i]
    found=set()
    for p in unpack(dat,32,"3I"):
        name=read_string(dat,kinds,word(dat,p+28))
        if name not in EYES or name in found:raise ValueError("unrecognized eye palette")
        q=word(dat,p)
        if kinds.get(p-4)!="art-joint-anim" or q%4 or q+8>len(dat):raise ValueError("invalid eye block")
        n=1+unpack(dat,q,"h")[0]
        if not 0<n<=128 or q+8+16*n>len(dat):raise ValueError("eye track out of range")
        tracks[name].extend(dat[q+8+16*min(f,n-1):q+24+16*min(f,n-1)] for f in range(span))
        found.add(name)
    assert found==set(EYES)
out.mkdir(parents=True)
for name,frames in sorted(tracks.items()):
    assert len(frames)==1293
    left,right,*_=EYES[name]
    result=bake(frames,maps_for(textures,name),left,right)
    with (out/f"{name}-workshop.j3ey").open("xb") as f:f.write(result)
    _,_,_,count,tiles,*_=unpack_from("<4s5I2H",result)
    print(name,count,"frames;",tiles,"original composed tile variants",sha256(result).hexdigest())
