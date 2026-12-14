"""Export private original Assistant transforms from a matched disc and rigs."""
from hashlib import sha256
from pathlib import Path
from struct import unpack_from
import math
import sys
import inspect_sage_animation as format_reader

SCENE="assistant-introduction-blue-eco-switch"
EXPECTED={"assistant":96,"eichar":83,"sidekick":49}
RIGS={"assistant":"assistant-opening-d2-3.j3da","eichar":"eichar-lod0.j3da","sidekick":"sidekick-lod0.j3da"}
format_reader.SCENE=SCENE
data, asm, rigs, out=map(Path,sys.argv[1:])
p=data.read_bytes()
assert sha256(p).hexdigest()=="9cd972f8d3c4baa3257e7f80082d5030bd54cfd7dceaa5031626b75261a14525"
idx=unpack_from("<128I",p)
assert [i for i,x in enumerate(idx[64:]) if x]==list(range(11))
out.mkdir(parents=True)
seen={}
for i in range(11):
    o,n=idx[i]*2048,idx[64+i]
    a,k,_=format_reader.load_annotation((asm/f"{SCENE}+{i}-ag.asm").read_text(),p[o:o+n])
    assert k.get(0)=="art-group" and format_reader.word(a,12)==3
    found=set()
    for ptr in format_reader.unpack(a,32,"3I"):
        c=format_reader.unpack_clip(a,k,ptr)
        name=c["master"]
        assert name in EXPECTED and name not in found and len(c["joints"])==EXPECTED[name]
        found.add(name)
        if name in seen:
            old=seen[name]
            assert c["base"]==old["base"]+old["step"]*(old["nf"]-1)
            largest_pos=largest_scale=largest_angle=0
            for u,v in zip(old["data"][-1],c["data"][0]):
                largest_pos=max(largest_pos,math.dist(u[:3],v[:3]))
                largest_scale=max(largest_scale,math.dist(u[7:],v[7:]))
                d=abs(sum(x*y for x,y in zip(u[3:7],v[3:7])))/(math.hypot(*u[3:7])*math.hypot(*v[3:7]))
                largest_angle=max(largest_angle,2*math.degrees(math.acos(min(1,d))))
            assert largest_pos<0.055 and largest_scale<0.06 and largest_angle<6,(i,name,largest_pos,largest_scale,largest_angle)
        if name=="assistant":
            assert c["joints"].index("camera")==30 and c["joints"].index("cameraB")==31
        seen[name]=c
        b=format_reader.emit_j3da(c,(rigs/RIGS[name]).read_bytes())
        with (out/(f"{name}-workshop-{i}.j3da")).open("xb") as f:
            f.write(b)
    assert found==set(EXPECTED)
print("PASS: 33 original clips, all exact rig names and chunk seams; Keira camera joints 30 and 31.")
print("Last original artist frame",seen['assistant']['base']+(seen['assistant']['nf']-1)*seen['assistant']['step'])
