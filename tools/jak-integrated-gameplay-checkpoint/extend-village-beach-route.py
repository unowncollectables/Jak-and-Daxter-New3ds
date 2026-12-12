"""Private normal approach candidate using only original, indexed terrain."""
from argparse import ArgumentParser
from collections import defaultdict
from hashlib import sha256
from pathlib import Path
from struct import pack
import numpy as np
from pack_village_sector import Background, meshes
from live_ocean_archive import decode

BASE="e9418b450e06e9e5aa900acb5e92b51ceb3c1b14bb7705ca3e7e388a03a1479a"
BACKGROUND="dd32a0d20a689267ebb31095e2fed624adb0b4004f84a05e4f146480bf6ea958"
LIMITS=((-146,-4,-33),(-75,49,166))
PRESERVE_DRAW_COUNT=9

def triangle(a,b,c):
    if a<=b and a<=c:
        return a,b,c
    if b<=a and b<=c:
        return b,c,a
    return c,a,b

def pack_approach(original, background, limits=LIMITS):
    if sha256(original).hexdigest()!=BASE:
        raise ValueError("Expected the qualified original village pack")
    textures,vertices,indices,draws=decode(original)
    assert (len(textures),len(vertices),len(indices),len(draws))==(60,57968,145551,112)
    material_bytes=list(dict.fromkeys(textures))
    def mat(texture):
        if texture is None: return -1
        if texture not in material_bytes: material_bytes.append(texture)
        return material_bytes.index(texture)
    groups, source_counts=meshes(background,("tfrag-normal","tfrag-dirt"),np.asarray(limits,dtype="f4"))
    groups=[((idx,mode,fl),v0,idx0) for (idx,mode,fl),runs in groups.items() for v0,idx0 in runs]
    uv=np.ascontiguousarray(np.vstack([vertices]+[g[1] for g in groups]),dtype="<f4")
    unique, inverse=np.unique(uv.view("V32").ravel(),return_inverse=True)
    v=unique.view("<f4").reshape(-1,8)
    assert np.array_equal(v[inverse].view("V32"),uv.view("V32"))
    primary, appended, seen, attach=[], [], defaultdict(set), {}
    old_i=inverse[:len(vertices)][indices].astype("<u2").astype(np.uint32)
    for at, (off,n,m,fl) in enumerate(draws):
        tex=None if m<0 else textures[m]
        key=(mat(tex),fl)
        work=old_i[off:off+n].reshape(-1,3)
        primary.append((key,work))
        seen[key].update(triangle(*map(int,t)) for t in work)
        # Never merge new terrain into the separately ordered sky and water
        # passes. Existing translucent material submission order is retained.
        if at>=PRESERVE_DRAW_COUNT and fl & 0xffff == 0:
            attach[key]=at
    added, appended_mask, skipped=defaultdict(list), defaultdict(list), 0
    first=len(vertices)
    tex_cache={}
    for (tex_id,mode,fl), vv, ids in groups:
        if tex_id>=0 and tex_id not in tex_cache:
            tex_cache[tex_id]=background.texture(tex_id,128)
        tex=tex_cache.get(tex_id)
        key=(mat(tex),fl)
        work=inverse[first:first+len(vv)][ids].reshape(-1,3)
        first+=len(vv)
        keep=[]
        for x,y,z in work:
            index_words=(int(x),int(y),int(z))
            tag=triangle(*index_words)
            if tag in seen[key]:
                skipped+=1
                continue
            seen[key].add(tag)
            keep.append(index_words)
        if not keep:
            continue
        w=np.asarray(keep,dtype="<u2")
        if mode!="BLEND" and key in attach: added[attach[key]].append(w)
        elif mode!="BLEND": appended_mask[key].append(w)
        else:
            if appended and appended[-1][:2]==(key,mode): appended[-1][2].append(w)
            else: appended.append((key,mode,[w]))
    assert first==len(uv)
    vi,di,at=[],[],0
    for n,(key,arr) in enumerate(primary):
        aa=np.concatenate([arr]+added[n],axis=0).astype("<u2")
        vi.append(aa); di.append((at,aa.size,*key)); at+=aa.size
    for key,mode,runs in [(k,"MASK",a) for k,a in appended_mask.items()]+appended:
        aa=np.concatenate(runs).astype("<u2")
        vi.append(aa); di.append((at,aa.size,*key)); at+=aa.size
    i=np.concatenate(vi)
    print("staging", len(v), i.size, len(di), len(material_bytes), "new groups",[(key,mode,len(runs),sum(a.size for a in runs)) for key,mode,runs in appended])
    assert 0<len(v)<=60000 and 0<i.size<=360000 and 0<len(di)<=128
    assert 0<len(material_bytes)<=64 and sum(len(t)-10 for t in material_bytes)<=4*1024*1024
    # Match every original selected triangle and its original texture, flag,
    # winding and order, even though vertex IDs and material slots change.
    for (o,n,m,f),(oo,nn,mm,ff) in zip(draws,di):
        assert f==ff and n<=nn and np.array_equal(v[i.ravel()[oo:oo+n]].view("V32"),vertices[indices[o:o+n]].view("V32"))
        assert (m<0 and mm<0) or material_bytes[mm]==textures[m]
    b=pack("<4sII",b"J3DL",3,len(material_bytes))+b"".join(material_bytes)+pack("<4I",1,len(v),i.size,len(di))+v.tobytes()+i.tobytes()+b"".join(pack("<IIiI",*d) for d in di)
    print("vertices",len(vertices),"->",len(v),"triangles",len(indices)//3,"->",i.size//3,
          "draws",len(draws),"->",len(di),"materials",len(textures),"->",len(material_bytes),
          "duplicates skipped",skipped,"source",dict(source_counts))
    return b

if __name__=="__main__":
    a=ArgumentParser(description=__doc__)
    for k in ("baseline", "village_background", "out"):
        a.add_argument(k,type=Path)
    a.add_argument("--z-high",type=int,choices=(151,166),default=166)
    args=a.parse_args()
    if sha256(args.village_background.read_bytes()).hexdigest()!=BACKGROUND:
        raise ValueError("Expected the matching authorized village source")
    b=pack_approach(args.baseline.read_bytes(),Background(args.village_background),(LIMITS[0],(LIMITS[1][0],LIMITS[1][1],args.z_high)))
    with args.out.open("xb") as f:f.write(b)
    print(len(b),sha256(b).hexdigest())
