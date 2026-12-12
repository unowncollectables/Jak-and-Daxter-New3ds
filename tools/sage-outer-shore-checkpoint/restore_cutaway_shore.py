"""Restore omitted original solid Beach geometry at the late cutaway.

Select exact original triangles supported by genuine camera/depth samples
plus connected neighbors, without editing existing terrain or the image.
Private asset inputs must match the qualified combined baseline.
"""
from argparse import ArgumentParser
from collections import defaultdict
from hashlib import sha256
from pathlib import Path
from struct import pack
import heapq,sys

import numpy as np

from audit_stage import Background,Ray,camera,decode,triangles,uncovered,stage_triangles
HERE=Path(__file__).resolve().parent
for p in (HERE.parent/"coast-mood",HERE.parent/"sage-beach-mood",
          HERE.parent/"sage-beach-mood-checkpoint"):
    if (p/"read_fr3_mood.py").is_file():
        sys.path.insert(0,str(p));break
from read_fr3_mood import load_fr3
STAGE="84465c2fc130c89c156a12488f535e09392006ea57d91affb24f189a8aa20a0d"
GLB="d9d3dc97304301c0001e762b38edfbd3174e718800382f61b76bcf4a2ceae242"
FR3="3e6020daf5e3fd392c8a2617f2edd2fd483eaf5d03ebaf3e8e35057956455aa7"
CAM="82f6bba93497b76ba526343870f00f4f471e1af827f0e52669da6142efe73954"
SELECT=range(1174,1311,12)
VALIDATE=(1183,1205,1225,1245,1265,1285,1305)
EARLY=(940,950,978,1004,1035,1072,1106,1148,1159)
BASE=64
TARGET=("wall","cliff","boulder","lil-bigrock","groundonlyrock","groundsmall","sand-rocks")


def solid(m):
    if m.root=="beach-tfrag-normal":
        return m.node in ("bch-beach-01","bch-beachrock","bch-leafyground","bch-leafyground-hang-2x1")
    return m.node.lower().startswith(TARGET)


def key(tri):
    return tuple(sorted(map(tuple,np.rint(tri*64).astype(np.int32))))


def source_colors(asset,meta,terrain,ties):
    c0=meta.layer["attributes"]["COLOR_0"]
    original=asset.array(c0)
    pal=terrain[0][0][1] if meta.root=="beach-tfrag-normal" else ties[0][0]
    pal.bind_color(original)
    return pal.rgb(4).astype("<f4")/np.float32(255)


def outside_early(tri, camera_data):
    """Conservative: only add a triangle outside every early camera frustum.

    Also conservatively exclude partially clipped/occluded triangles. A small
    expansion absorbs frame interpolation or float error instead of risking
    visible isolated rocks in the previously verified collector shot.
    """
    exclude=np.zeros(len(tri),bool)
    for f in range(937,1160):
        left=np.flatnonzero(~exclude)
        if not len(left):
            break
        eye,forward,up,right,k=camera(camera_data,f)
        coords=tri[left].astype(np.float64)-eye
        xx=coords@right
        yy=coords@up
        zz=coords@forward
        h=k*5/3
        m=.25
        disjoint = ((zz < .35-m).all(axis=1) | (zz > 450+m).all(axis=1) |
                    (xx > zz*h+m).all(axis=1) | (xx < -zz*h-m).all(axis=1) |
                    (yy > zz*k+m).all(axis=1) | (yy < -zz*k-m).all(axis=1))
        exclude[left[~disjoint]]=True
    return ~exclude


def restore(stage,asset,camera_data,fr3):
    name, terrain, ties = load_fr3(fr3)
    assert name=="beach"
    tx,v,ix,d=decode(stage)
    assert len(d)==74
    full,meta=triangles(asset)
    st=stage_triangles(stage,BASE)
    used=set(map(key,st))
    first=d[BASE][0]
    rendered=np.zeros(len(full),dtype="i4")
    ray=Ray()
    try:
        # Denser, shifted samples for selection; validation uses other art frames
        # and a different sample grid to avoid measuring just our chosen rays.
        for f in SELECT:
            cam=camera(camera_data,f)
            z,idx=ray.trace(full,cam,112,68)
            y,j=ray.trace(st,cam,112,68)
            missing=uncovered(y,z,idx)
            np.add.at(rendered,idx[missing],np.where(j[missing]<0,4,1))
        picks=[]
        for m in meta:
            if not solid(m):
                continue
            votes=rendered[m.start:m.end]
            k=np.flatnonzero(votes)
            if not len(k):
                continue
            q=m.indices
            # Expand the selected faces through connected original shared
            # indices. The complete triangles preserve winding & authored UVs.
            one=np.unique(q[k].ravel())
            halo=np.flatnonzero(np.isin(q,one).sum(axis=1)>=2)
            prim=m.layer
            attr=prim["attributes"]
            mat,_,fl=asset.material(prim["material"])
            tex=asset.texture(mat,128)
            col=source_colors(asset,m,terrain,ties)
            rows=np.concatenate((m.pos,asset.array(attr["TEXCOORD_0"]),col),axis=1).astype("<f4")
            tag=(tex,fl)
            for n in set(k)|set(halo):
                r=m.start+n
                tri=q[n]
                picks.append((-int(votes[n]),r,key(rows[tri,:3]),tag,rows[tri]))
        # Spend new geometry first on original faces which cover more actual
        # holes, then reserve the remaining budget for the adjacent faces.
        picks.sort(key=lambda p:(p[0],p[1]))
        allowed=outside_early(full[[r for _,r,*_ in picks]],camera_data)
        picks=[p for i,p in enumerate(picks) if allowed[i]]
        vertices={}
        out_rows=[]
        groups=defaultdict(list)
        index_limit=60000-len(v)
        texnums={t:i for i,t in enumerate(tx)}
        texsize=sum(len(t)-10 for t in tx)
        keep=[]
        for _,idx,k,tag,rows in picks:
            if k in used:
                continue
            b=[r.tobytes() for r in rows]
            if len(vertices)+len(set(b)-vertices.keys())>index_limit:
                continue
            tex,flags=tag
            new_tex=tex not in texnums
            if new_tex and (len(tx)>=64 or texsize+len(tex)-10>=4*2**20):
                continue
            texid=texnums[tex] if not new_tex else len(tx)
            if (texid,flags) not in groups and len(groups)+len(d)>=128:
                continue
            if new_tex:
                texnums[tex]=texid
                tx.append(tex)
                texsize+=len(tex)-10
            for raw,r in zip(b,rows):
                if raw not in vertices:
                    vertices[raw]=len(v)+len(out_rows)
                    out_rows.append(r)
                groups[(texid,flags)].append(vertices[raw])
            used.add(k)
            keep.append(idx)
        nv=len(v)+len(out_rows)
        additional=np.asarray(out_rows,dtype="<f4")
        assert additional.shape[1:]==(8,) and 128<=len(keep)<=10000 and nv<=60000
        assert len(ix)+len(keep)*3<=360000
        index=[ix[:first].tobytes()]
        draw=d[:BASE]
        o=first
        for (tex,flags),values in sorted(groups.items()):
            index.append(np.array(values,dtype="<u2").tobytes())
            draw.append((o,len(values),tex,flags))
            o+=len(values)
        index.append(ix[first:].tobytes())
        draw.extend((a+o-first,n,t,f) for a,n,t,f in d[BASE:])
        out=pack("<4sII",b"J3DL",3,len(tx))+b"".join(tx)+pack("<4I",1,nv,len(ix)+o-first,len(draw))
        out+=v.tobytes()+additional.tobytes()+b"".join(index)+b"".join(pack("<IIiI",*a) for a in draw)
        _,vo,io,do=decode(out)
        assert d[:BASE]==do[:BASE] and io[:first].tobytes()==ix[:first].tobytes()
        assert io[o:].tobytes()==ix[first:].tobytes() and vo[:len(v)].tobytes()==v.tobytes()
        assert len(draw)-10==BASE+len(groups)
        ss=stage_triangles(out,len(draw)-10)
        for f in EARLY:
            cam=camera(camera_data,f)
            q,_=ray.trace(st,cam)
            r,_=ray.trace(ss,cam)
            if not np.array_equal(q,r):
                raise ValueError(f"early collector camera changed at art {f}: {(q!=r).sum()} rays")
        print("Early collector stage unchanged on", len(EARLY), "held-out camera poses")
        totals=np.zeros(4,dtype=int)
        for f in VALIDATE:
            cam=camera(camera_data,f)
            z,idx=ray.trace(full,cam)
            q,old=ray.trace(st,cam)
            r,new=ray.trace(ss,cam)
            a,b=uncovered(q,z,idx),uncovered(r,z,idx)
            result=np.array((a.sum(),b.sum(),(a&(old<0)).sum(),(b&(new<0)).sum()))
            totals+=result
            if (b&~a).any():raise ValueError("addition hides existing qualified coast coverage")
            print("Held-out art",f,"depth gaps",*result[:2],"sky holes",*result[2:])
        if not (totals[1] < totals[0]*.46 and totals[3] < totals[2]*.72):
            raise ValueError(f"not enough original coverage restored: {totals.tolist()}")
        print("Total held-out depth gaps / sky holes",*totals)
        print("Private coastal stage",len(keep),"triangles,",len(out_rows),"vertices,",
              len(draw)-10,len(draw),"base/total draws;",sha256(out).hexdigest())
        return out
    finally:
        ray.close()


def main():
    p=ArgumentParser(description=__doc__)
    for k in ("stage","glb","camera","fr3","output"):p.add_argument(k,type=Path)
    a=p.parse_args()
    for path,h in ((a.stage,STAGE),(a.glb,GLB),(a.camera,CAM),(a.fr3,FR3)):
        if sha256(path.read_bytes()).hexdigest()!=h:raise ValueError(f"wrong verified input {path.name}")
    out=restore(a.stage.read_bytes(),Background(a.glb),a.camera.read_bytes(),a.fr3)
    with a.output.open("xb") as f:f.write(out)


if __name__=="__main__":
    main()
