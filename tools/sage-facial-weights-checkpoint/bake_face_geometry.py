"""Map original sparse morph targets to exact native vertices.

The older native D2 geometry is used only to identify the correct base vertex
and morph scale for seam duplicates. Scene E motion comes exclusively from
its own original linked stream, never from the D2 animation.
"""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack,unpack_from
from collections import defaultdict
import json
import numpy as np
from inspect_face_tracks import COUNTS,inspect,unpack,word
def native_model(path,name):
 d=path.read_bytes(); _,v,count=unpack_from('<4sII',d); p=12
 for k in range(count):
    n=unpack_from('<H',d,p)[0];p+=2
    label=d[p:p+n].decode();p+=n
    _,nv,ni,nd=unpack_from('<4I',d,p);p+=16
    if label==name:
        return np.ndarray((nv,8),buffer=d,dtype='<f4',offset=p,strides=(52,4))
    p+=52*nv+2*ni+20*nd
 raise ValueError(name)

def glb(path):
 b=path.read_bytes();n=unpack_from('<I',b,12)[0];d=json.loads(b[20:20+n]); base=28+n
 def get(i):
    a=d['accessors'][i];v=d['bufferViews'][a['bufferView']]
    t={5126:'<f4',5125:'<u4',5123:'<u2'}[a['componentType']]
    k={'SCALAR':1,'VEC2':2,'VEC3':3,'VEC4':4}[a['type']]
    assert 'byteStride' not in v
    return np.frombuffer(b,dtype=t,count=a['count']*k,offset=base+v.get('byteOffset',0)+a.get('byteOffset',0)).reshape(-1,k)
 prim=d['meshes'][0]['primitives']; m=prim[0]
 assert all(p.get('targets')==m.get('targets') and p['attributes']==m['attributes'] for p in prim)
 a=m['attributes']; p=get(a['POSITION']);n=get(a['NORMAL']);uv=get(a['TEXCOORD_0'])
 ix=np.unique(np.concatenate([get(x['indices']).ravel() for x in prim]))
 dp=np.stack([get(x['POSITION'])[ix] for x in m['targets']])
 return np.concatenate([p,n,uv],axis=1)[ix],dp


def k(p):return tuple(np.rint(p*100000).astype(np.int64))
def norm(row):
    a=row.copy();l=np.linalg.norm(a[3:6])
    if l:a[3:6]/=l
    return a
D2_SHA="b627b74251cd029b97f40bae1ec908a4a7dbe1e3a1cfe4a1b5268bde428f02b6"
MESH={
    "game-merc.j3dm":"966bae78f804320480cb651eec2aadea91ba2f8419f89c5d147864efcdbbffae",
    "sage-intro.j3dm":"76a66a62215df14cf26c7f09ecfbd0d23c9a21d7cc5684c1c33c97397a9655d1",
}
D2_WITNESS={
    "sidekick":"2d80579c361d76937931d22be06b7703bb6a7f5314da0fe7d076fa8d1c455b98",
    "sage":"750709d23846c86687a910c8cee3b8980407c547138b611a44e393a7c139d6d4",
    "eichar":"f621aab6ba8a75258f83b57300a61f7662491d00adc2304eb5ababf72667a669",
}

def d2_weights(raw):
    assert sha256(raw).hexdigest()==D2_SHA
    sec=raw[2048*word(raw,12):2048*word(raw,16)]
    data=sec[word(sec,4):]
    for i in range(word(data,12)):
        p=word(data,32+4*i); n=word(data,p+4)
        k=data[n+4:n+4+word(data,n)].decode().split("-")[0]
        if k not in COUNTS:continue
        q=word(data,p+36)
        if q==0xffffffff:
            yield k,np.zeros((119,COUNTS[k]),float)
        else:
            w=np.frombuffer(data,"u1",offset=q,count=119*COUNTS[k])
            yield k,(w.reshape(119,-1).astype(float)-64)/128

def emit(model, glbattrs, vectors, weights, raw, calibrate):
    ns,version,first,frames,nv,n=unpack_from("<4s5I",raw)
    assert (ns,version,first,frames,nv)==(b"J3BF",1,356,119,len(model))
    assert len(raw)==56+n*(4+119*12)
    idx=np.frombuffer(raw,dtype="<u4",offset=56,count=n)
    assert len(set(idx))==len(idx) and idx.max()<len(model)
    witness=np.frombuffer(raw,dtype="<f4",offset=56+4*n).reshape(119,n,3)
    where=defaultdict(list)
    for i,xyz in enumerate(glbattrs):where[k(xyz[:3])].append(i)
    active_target=np.any(weights!=64,axis=0)
    used=set(idx)
    max_error=0
    sparse=[]
    no_motion=0
    for j,a in enumerate(model):
        cand=where[k(a[:3])]
        near=norm(a)[3:]
        same=[y for y in cand if np.max(np.abs(glbattrs[y,3:]-near))<0.0002] or cand
        assert same
        if j not in used:
            assert not any(np.any(vectors[:,y]) for y in same)
            continue
        i=np.searchsorted(idx,j)
        if i>=len(idx) or idx[i]!=j:
            i=int(np.flatnonzero(idx==j)[0])
        valid=[]
        for y in same:
            delta=vectors[:,y]
            err=float(np.max(np.abs(a[:3]+calibrate@delta-witness[:,i,:])))
            if err<1e-6:valid.append((err,y))
        assert valid,(j,"calibration seam mismatch")
        error,y=min(valid)
        max_error=max(max_error,error)
        # Ignore other UV-equivalent seams only if their actual Scene E deltas
        # are equal; verification does not guess if calibration underdetermines it.
        assert all(np.array_equal(vectors[active_target,y],vectors[active_target,z]) for _,z in valid)
        active=np.flatnonzero(np.any(vectors[:,y],axis=1)&active_target)
        if len(active):
            body=pack("<HH3f",j,len(active),*a[:3])
            body+=b"".join(pack("<I3f",i,*vectors[i,y]) for i in active)
            sparse.append(body)
        else:no_motion+=1
    assert len(sparse)+no_motion==len(idx) and sparse
    return (pack("<4s5I",b"J3FM",1,len(model),len(weights),weights.shape[1],len(sparse))
            +weights.tobytes()+bytes((-weights.size)&3)+b"".join(sparse)),max_error,len(sparse)

def main():
    p=ArgumentParser(description=__doc__)
    for v in ("scene_e","annotations","model_fixture_dir","original_glb_levels","output"):
        p.add_argument(v,type=Path)
    args=p.parse_args()
    weights=inspect(args.scene_e.read_bytes(),args.annotations)
    fixture=args.model_fixture_dir
    args.output.mkdir(exist_ok=True,parents=True)
    for geom,digest in MESH.items():
        assert sha256((fixture/geom).read_bytes()).hexdigest()==digest
    for name,cal in d2_weights((fixture/"SAISD2.STR").read_bytes()):
        morph=(fixture/f"{name}-d2-3.j3bf").read_bytes()
        assert sha256(morph).hexdigest()==D2_WITNESS[name]
        label=name+"-lod0"
        model=native_model(fixture/("sage-intro.j3dm" if name=="sage" else "game-merc.j3dm"),label)
        picks=list(args.original_glb_levels.rglob(label+".glb"))
        assert len(picks)==1
        a,d=glb(picks[0])
        assert d.shape[0]==COUNTS[name]
        data,err,n=emit(model,a,d,weights[name],morph,cal)
        path=args.output/f"{name}-e.j3fm"
        with path.open("xb") as fd:fd.write(data)
        print(name,n,"animated native positions",len(data),"bytes","calibration max",err,sha256(data).hexdigest())
if __name__=="__main__":main()
