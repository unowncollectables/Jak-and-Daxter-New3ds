"""Audit the original ropebridge collision model from a locally supplied VI1.DGO."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import unpack_from
from math import isfinite
import json

def read(f,n):
    b=f.read(n)
    if len(b)!=n:raise ValueError("Truncated archive")
    return b

def words(b,o,n):
    return unpack_from(f'<{n}I',b,o)

def bounded_archive_object(path, wanted):
    with path.open('rb') as f:
        objects,=words(read(f,64),0,1)
        if not 1<=objects<=2048:raise ValueError("Bad archive count")
        selected=None
        for _ in range(objects):
            h=read(f,64); size,=words(h,0,1)
            name=h[4:].split(b'\0',1)[0].decode('ascii')
            if size>64*1024*1024:raise ValueError("Invalid object size")
            if name==wanted:
                if selected is not None or size>256*1024:raise ValueError("Invalid bridge object")
                selected=read(f,size)
                f.seek((-size)%16,1)
            else:f.seek((size+15)&~15,1)
        if selected is None:raise ValueError("No original bridge object")
        return selected

def link_metadata(raw):
    tag,span,ver,size=words(raw,0,4)
    if (tag,ver)!=(0xffffffff,4) or size+span+16!=len(raw):
        raise ValueError("Wrong object framing")
    d=raw[16:16+size]; l=raw[16+size:]
    if words(l,0,3)!=(0xffffffff,span,2):raise ValueError("Wrong embedded link layout")
    p=12; offset=0; fixing=False; fixups=set()
    if l[p]:
        while True:
            while True:
                n=l[p];p+=1
                for _ in range(n):
                    if offset+4>size:raise ValueError("Invalid pointer run")
                    if fixing:
                        target,=words(d,offset,1)
                        if offset in fixups or target>=size:raise ValueError("Invalid link target")
                        fixups.add(offset)
                    offset+=4
                if n!=255:break
                if not l[p]:p+=1;fixing=not fixing
            fixing=not fixing
            if not l[p]:break
    p+=1
    names={}
    while l[p]:
        flag=l[p]; p+=1
        if 9<flag<128:p-=1
        end=l.index(0,p); name=l[p:end].decode('ascii');p=end+1
        off=0
        while True:
            control=l[p]&3
            n={0:1,1:2,2:3,3:4}[control]
            off+=int.from_bytes(l[p:p+n],'little')&~3
            if off+4>size or off in names or words(d,off,1)!=(0xffffffff,):
                raise ValueError("Invalid symbol or type link")
            names[off]=(bool(flag&128),name)
            p+=n
            if not l[p]:p+=1;break
    return d,names,fixups

def read_colliders(path):
    raw=bounded_archive_object(path,'ropebridge-32')
    data,names,fixups=link_metadata(raw)
    if names.get(0)!=(True,"art-group"):raise ValueError("Wrong original art group")
    arrays=[p for p,k in names.items() if k==(True,"array")]
    candidates=[]
    for a in arrays:
        size,allocated,element=words(data,a+4,3)
        if not 1<=size<=allocated<=256:continue
        points=words(data,a+16,size)
        if all(a+16+i*4 in fixups and names.get(t-4)==(True,"collide-mesh")
               for i,t in enumerate(points)):
            candidates.append((a,points))
    if len(candidates)!=1:raise ValueError("Expected one relocated collision mesh group")
    meshes=[]
    for p in candidates[0][1]:
        addr=p-4
        joint,nt,nv,vertices=words(data,p,4)
        if p+12 not in fixups or nv>256 or not nv or not nt or nt>2048 or vertices+16*nv>len(data):
            raise ValueError(("Invalid original mesh bounds",hex(addr),joint,nt,nv,hex(vertices),p+12 in fixups))
        if any(not isfinite(x) for x in unpack_from(f'<{4*nv}f',data,vertices)):
            raise ValueError("Nonfinite original collision vertex")
        tri=p+28
        triangles=[]
        for j in range(nt):
            a,b,c,z,pat=unpack_from('<BBBBI',data,tri+j*8)
            if z or max(a,b,c)>=nv or len({a,b,c})!=3:
                raise ValueError("Invalid original triangle index")
            triangles.append((a,b,c,pat))
        vert=[unpack_from('<4f',data,vertices+16*i) for i in range(nv)]
        if any(v[3]!=1 for v in vert):raise ValueError("Expected point vectors")
        meshes.append((addr,joint if joint<2**31 else joint-2**32,vert,triangles))
    return sha256(raw).hexdigest(),meshes

def audit(path):
    digest,meshes=read_colliders(path)
    if len(meshes)!=5 or len(meshes[3][3])!=24:
        raise ValueError("Original board mesh signature disagrees")
    print(json.dumps({"object_sha256":digest, "mesh_group_slots":[
        {"mesh_index":i,"joint_mode":j,"vertices":len(v),"triangles":len(t),
         "surface_values":sorted({q[3] for q in t})}
        for i,(_,j,v,t) in enumerate(meshes)]},indent=2))

if __name__=='__main__':
    a=ArgumentParser(description=__doc__)
    a.add_argument('archive',type=Path)
    v=a.parse_args()
    audit(v.archive)
