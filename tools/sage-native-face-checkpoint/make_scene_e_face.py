"""Exact private Scene E candidate, with authored code and private face assets."""
from argparse import ArgumentParser
from hashlib import sha256
from math import isfinite
from pathlib import Path
from struct import iter_unpack,pack,pack_into,unpack_from
from collections import defaultdict

BASE=0x100000
OLD_SHA="c7bba102a61df8c711cfaf67da3954f667cfbdea41c4535c3f018ec640c87a16"
BAND=(0x4c457c,0x4c4894)
BRIDGE=(0x47c364,0x47c5b0)
DATA_OLD_END=0x992000
VENEERS={
    0x4c457c:"draw_static",0x4c45d8:"draw_scene",0x4c4634:"draw_scene_eyes",
    0x4c4694:"draw_no_depth",0x4c46ec:"draw_reset",0x4c4754:"draw_tinted",
    0x4c47dc:"draw_tinted_extra",
}
# From the exact qualified eyes variant, only outside the replaced bridge:
EDGES={
    0x4c457c:[0x4b2bd8,0x4b2c00,0x4b2c4c,0x4b2ca8],
    0x4c45d8:[0x4b6c10,0x4b6c48,0x4b6c7c],
    0x4c4634:[0x4b17dc,0x4b1874,0x4b693c,0x4b6a60],
    0x4c4694:[0x4b6d54,0x4b6df4,0x4b6e88],
    0x4c46ec:[0x4b2d28,0x4b2db8,0x4b2f64,0x4b300c,0x4b3094,0x4b3820,0x4b3d14,0x4b3ff4],
    0x4c4754:[0x4b2eac],0x4c47dc:[0x4b3aec],
}
ORIGINAL=(
 (4153,30,317,"sage","71622e2747f9574d6e08b285911e6a58eb829426f4098435ebeff911770e54f3"),
 (3328,14,431,"eichar","cb2164789b2f71fb000e74a968c1efdcb5737c601b016df2c4a7d296fbf1a8fb"),
 (1311,30,270,"sidekick","df2c97fe143e803729834a208982cac4c558f0e92923f54eabe127d4694d0bf0"),
)
def read(b,o):return unpack_from("<I",b,o)[0]
def img_offset(b):
    x=read(b,0x1a0)*512
    assert b[0x100:0x104]==b"NCCH" and b[x:x+8]==b".code\0\0\0"
    return lambda addr: x+512+addr-BASE
def symbols(p):
    return {name:int(a,16) for a,attr,name in (s.split() for s in p.read_text().splitlines())}

def validate(b,id):
    nv,nt,n,_,digest=ORIGINAL[id]
    assert sha256(b).hexdigest()==digest
    assert unpack_from("<4s5I",b)==(b"J3FM",1,nv,1531,nt,n)
    offset=24+((1531*nt+3)&~3)
    prior=-1
    for _ in range(n):
        i,nd,*base=unpack_from("<HH3f",b,offset);offset+=16
        assert prior<i<nv and 0<nd<=nt and all(map(isfinite,base))
        prior=i
        last=-1
        for _ in range(nd):
            t,*xyz=unpack_from("<I3f",b,offset);offset+=16
            assert last<t<nt and all(map(isfinite,xyz))
            last=t
    assert offset==len(b)
    return b

MODELS={
    "game-merc.j3dm":"966bae78f804320480cb651eec2aadea91ba2f8419f89c5d147864efcdbbffae",
    "sage-intro.j3dm":"76a66a62215df14cf26c7f09ecfbd0d23c9a21d7cc5684c1c33c97397a9655d1",
}
def partition_ids(model, name):
    # Native mesh load groups vertices stably by number of nonzero weights:
    # 1, then 2, then other. Its remap array is runtime-index -> file-index.
    assert unpack_from("<4sI",model)==(b"J3DM",1)
    at=12
    for _ in range(read(model,8)):
        n=unpack_from("<H",model,at)[0]; at+=2
        key=model[at:at+n].decode("ascii");at+=n
        _,nv,ni,nd=unpack_from("<4I",model,at); at+=16
        if key==name:
            bins=[[],[],[]]
            for i in range(nv):
                w=unpack_from("<3f",model,at+52*i+40)
                assert all(map(isfinite,w))
                k=sum(x!=0 for x in w)
                bins[0 if k==1 else 1 if k==2 else 2].append(i)
            inv=[None]*nv
            for packed,j in enumerate(sum(bins,[])):inv[j]=packed
            assert sorted(inv)==list(range(nv))
            return inv
        at+=52*nv+2*ni+20*nd
    raise ValueError(name)

def remap_sparse(b,inv,nv,n):
    assert len(inv)==nv
    result=bytearray(b)
    at=24+((read(b,12)*read(b,16)+3)&~3)
    for _ in range(n):
        i,nd=unpack_from("<HH",b,at)
        pack_into("<H",result,at,inv[i])
        at+=16+16*nd
    assert at==len(b)
    return result

def patched(original,build,assets,models):
    assert sha256(original).hexdigest()==OLD_SHA
    assert len(assets)==3
    off=img_offset(original)
    x=read(original,0x1a0)*512
    c=off(BASE)
    assert read(original,0x210)==BASE and read(original,0x220)==0x4fe000
    assert original[off(0x991f90):off(0x991f96)]==bytes(6)
    data,pg,sz,bs=unpack_from("<4I",original,0x230)
    assert bs==0 and data+pg*4096==BASE+read(original,x+12)==DATA_OLD_END
    assert sha256(original[0x200:0x600]).digest()==original[0x160:0x180]
    assert sha256(original[c:off(DATA_OLD_END)]).digest()==original[x+0x1e0:x+0x200]
    # Two changed sections. All eye/read-only/initializer bytes must match.
    for entry,addr in (("eyes",0x4c4254),("metadata",0x5a51d0),("release",0x47bbc4),("initialize",0x47bda0)):
        exact=(build/(entry+".bin")).read_bytes()
        assert exact==original[off(addr):off(addr)+len(exact)],entry
    assert all(sha256(models[k]).hexdigest()==d for k,d in MODELS.items())
    faces=bytearray(12)
    for i,a in enumerate(assets):
        pack_into("<I",faces,4*i,DATA_OLD_END+len(faces))
        a=validate(a,i)
        nv,_,n,name,_=ORIGINAL[i]
        m=models["sage-intro.j3dm" if i==0 else "game-merc.j3dm"]
        faces.extend(remap_sparse(a,partition_ids(m,name+"-lod0"),nv,n))
    used=len(faces)
    faces.extend(bytes(-len(faces)%4096))
    extra=len(faces)
    image=bytearray(original[:off(DATA_OLD_END)]+faces+original[off(DATA_OLD_END):])
    modified=[]
    def put(addr,bytes_):
        image[addr:addr+len(bytes_)]=bytes_
        modified.append((addr,len(bytes_)))
    def n(addr,v):put(addr,pack("<I",v))
    labels=symbols(build/"symbols.txt")
    for name,(a,z) in (("bridge",BRIDGE),("drawband",BAND)):
        frag=(build/(name+".bin")).read_bytes()
        assert 0<len(frag)<=z-a
        put(off(a),frag)
    inbound=defaultdict(list)
    for i,(w,) in enumerate(iter_unpack("<I",original[c:off(0x4fe000)])):
        a=BASE+i*4
        if BRIDGE[0]<=a<BRIDGE[1] or BAND[0]<=a<BAND[1]:
            continue
        assert not BAND[0]<=w<BAND[1],("unexpected immediate native pointer",hex(a),hex(w))
        if w&0x0e000000!=0x0a000000:continue
        delta=(((w&0xffffff)^0x800000)-0x800000)*4
        t=a+8+delta
        if BAND[0]<=t<BAND[1]:
            inbound[t].append(a)
            to=labels[VENEERS[t]]
            assert BAND[0]<=to<BAND[1]
            n(off(a),(w&0xff000000)|(((to-a-8)//4)&0xffffff))
    assert dict(inbound)==EDGES,inbound
    n(0x234,pg+extra//4096)
    n(0x238,DATA_OLD_END-data+used)
    n(x+12,read(original,x+12)+extra)
    for i in range(1,10):
        o=x+i*16
        if original[o:o+8]!=bytes(8):
            assert read(original,o+8)>=read(original,x+12)
            n(o+8,read(original,o+8)+extra)
    n(0x104,read(original,0x104)+extra//512)
    n(0x1a4,read(original,0x1a4)+extra//512)
    put(x+0x1e0,sha256(image[c:off(DATA_OLD_END)+extra]).digest())
    put(0x1c0,sha256(image[x:x+512*read(original,0x1a8)]).digest())
    put(0x160,sha256(image[0x200:0x600]).digest())
    assert len(image)==read(image,0x104)*512
    undo=bytearray(image[:off(DATA_OLD_END)]+image[off(DATA_OLD_END)+extra:])
    for p,s in modified:undo[p:p+s]=original[p:p+s]
    assert undo==original
    return image

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    for name in ("base","build","private_assets","private_models","output"):p.add_argument(name,type=Path)
    a=p.parse_args()
    img=patched(a.base.read_bytes(),a.build,[(a.private_assets/f"{n}-e.j3fm").read_bytes()
                                            for _,_,_,n,_ in ORIGINAL],{k:(a.private_models/k).read_bytes() for k in MODELS})
    with a.output.open("xb") as f:f.write(img)
    print("Private Scene E face CXI:",sha256(img).hexdigest())
