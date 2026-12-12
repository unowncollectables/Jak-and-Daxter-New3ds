#!/usr/bin/env python3
"""Build conservative original Misty stage cells for the original intro cameras."""
from argparse import ArgumentParser
from collections import defaultdict,Counter
from hashlib import sha256
from pathlib import Path
from struct import pack, unpack_from
import numpy as np
from pack_village_sector import Background

SECTOR=64
BASE=np.array((-320.,640.))
SPATIAL,ORIGINAL_X2=0x20000000,0x04000000
MAXV,MAXI,MAXD=60000,300000,128

def scene(bg, shots=None):
    g=bg.g
    cells=defaultdict(lambda:defaultdict(list))
    counts=Counter()
    for ri in g['scenes'][g.get('scene',0)]['nodes']:
        root=g['nodes'][ri]
        name=root['name']
        if not name.startswith('misty-'): raise ValueError('expected original Misty root')
        for ni in root.get('children',[]):
            node=g['nodes'][ni]
            if 'mesh' not in node:raise ValueError('unexpected unflattened original node')
            if any(field in node for field in ('translation','rotation','scale','children')):
                raise ValueError('unsupported original transform layout')
            mat=np.asarray(node.get('matrix',np.eye(4).ravel()),np.float32).reshape(4,4).T
            if not np.allclose(mat[3],(0,0,0,1)):raise ValueError('unexpected original affine transform')
            for prim in g['meshes'][node['mesh']]['primitives']:
                if prim['mode']!=4:raise ValueError('unsupported original geometry topology')
                aa=prim['attributes']
                ind=bg.array(prim['indices']).reshape(-1,3)
                ids,re=np.unique(ind,return_inverse=True)
                p=bg.array(aa['POSITION'])[ids] @mat[:3,:3].T+mat[:3,3]
                re=re.reshape(-1,3)
                tri=p[re]
                # Original B/C shots include the stone platform and surrounding
                # island; keep full triangles intersecting this fixed stage.
                # Large far terrain forms distant context instead of a custom sky.
                lo,hi=tri.min(axis=1),tri.max(axis=1)
                keep=np.all((hi>=(-320,-45,690))&(lo<=(220,115,1315)),axis=1)
                far=(name=='misty-tfrag-lowres') | (name=='misty-tie-1' and not np.any(keep))
                if far:keep=np.ones(len(re),dtype=bool)
                elif shots is not None and (name.startswith('misty-tie-') or name=='misty-shrub-0'):
                    matched=np.zeros(len(lo),dtype=bool)
                    # Mesh pieces are original; only omit distant optional
                    # props that never enter the allowed shot envelope.
                    # Keep the complete original TFrag, including the
                    # dunes and long-distance original world silhouettes.
                    for centre,radius in shots:
                        mn=centre-radius;mx=centre+radius
                        matched |= np.all((hi[:,[0,2]]>=mn)&(lo[:,[0,2]]<=mx),axis=1)
                    keep &= matched
                re=re[keep]
                if not len(re):continue
                tex,mode,flags=bg.material(prim['material'])
                m=g['materials'][prim['material']]
                fac=np.asarray(m['pbrMetallicRoughness'].get('baseColorFactor',[1.,1.,1.,1.]),np.float32)
                rgb=bg.array(aa['COLOR_0'])[ids,:3]
                if np.all(fac[:3]==2.):flags|=ORIGINAL_X2
                else:rgb=rgb*fac[:3]
                if mode=='MASK':
                    cut=round(255*m.get('alphaCutoff',.5))
                    if cut>0:flags|=4|((cut-1)<<8)
                if mode=='BLEND':flags|=3
                flags|=SPATIAL
                xyz=p[re].mean(axis=1)[:,[0,2]]
                txy=np.floor((xyz-BASE)/SECTOR).astype(np.int32)
                txy[np.any((txy<0)|(txy>11),axis=1)]=(-1,-1)
                uv=bg.array(aa['TEXCOORD_0'])[ids]
                vv=np.concatenate((p,uv,np.clip(rgb,0,1)),axis=1).astype('<f4')
                if not np.isfinite(vv).all():raise ValueError('bad original drawing data')
                for tx,tz in np.unique(txy,axis=0):
                    z=re[np.all(txy==(tx,tz),axis=1)]
                    take,inv=np.unique(z,return_inverse=True)
                    cells[(bool(flags&1),int(tx),int(tz))][tex,flags].append((vv[take],inv.ravel()))
                    counts[name]+=len(z)
    return cells,counts

def make(bg,shots=None):
    cells,counts=scene(bg,shots)
    images=sorted({k[0] for d in cells.values() for k in d if k[0]>=0})
    texid={k:i for i,k in enumerate(images)}
    textures=[bg.texture(i,1024) for i in images]
    tex_size=sum(len(t)-10 for t in textures)
    if tex_size>10*1024**2:raise ValueError(('GSP texture budget',tex_size))
    chunks=[]
    nv_tot=ni_tot=0
    for loc in sorted(cells):
        vs,ii,ds=[],[],[]
        nv=ni=0
        def flush():
            nonlocal nv,ni,nv_tot,ni_tot
            if nv:
                assert nv<=MAXV and ni<=MAXI and len(ds)<=MAXD
                chunks.append(pack('<III',nv,ni,len(ds))+b''.join(vs+ii+ds))
                nv_tot+=nv;ni_tot+=ni
                nv=ni=0;vs.clear();ii.clear();ds.clear()
        for (tex,flags),data in sorted(cells[loc].items()):
            v=np.ascontiguousarray(np.concatenate([a for a,b in data]))
            sz=np.cumsum([len(a) for a,b in data]); i=np.concatenate([b+(sz[j-1] if j else 0) for j,(a,b) in enumerate(data)])
            uq,inv=np.unique(v.view('V32').ravel(),return_inverse=True);i=inv[i].ravel()
            if len(uq)>MAXV or len(i)>MAXI:raise ValueError(('cell capacity',loc,len(uq),len(i)))
            if nv+len(uq)>MAXV or ni+len(i)>MAXI or len(ds)==MAXD:flush()
            vs.append(uq.tobytes())
            ii.append((i+nv).astype('<u2').tobytes())
            ds.append(pack('<IIiI',ni,len(i),texid.get(tex,-1),flags))
            nv+=len(uq);ni+=len(i)
        flush()
    if not 1<len(chunks)<=128 or ni_tot!=sum(counts.values())*3:
        raise ValueError(('spatial stage bounds',len(chunks),ni_tot,counts))
    print(dict(counts),len(chunks),nv_tot,ni_tot//3,len(images),tex_size,flush=True)
    return pack('<4sII',b'J3DL',3,len(images))+b''.join(textures)+pack('<I',len(chunks))+b''.join(chunks)

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    p.add_argument('original',type=Path)
    p.add_argument('private_output',type=Path)
    p.add_argument('--camera',type=Path)
    p.add_argument('--radius',type=float,default=52.)
    a=p.parse_args()
    shots=None
    if a.camera:
        cam=a.camera.read_bytes()
        magic,version,count,fps,ticks,num_cut,num_spans=unpack_from('<4s6I',cam)
        assert (magic,version,fps,ticks)==(b'J3CA',1,30,1024)
        poses=np.frombuffer(cam[40+8*(num_cut+num_spans):],dtype='<f4').reshape(count,2,10)
        which=np.zeros(count,dtype='i4')
        edge=[]
        for i in range(num_cut):
            frame,chan=unpack_from('<2I',cam,40+8*i)
            which[frame:]=chan
            edge.extend([max(0,frame-1),frame])
        ii=np.asarray(sorted(set(edge+[count-1]+list(range(0,count,20)))),dtype='i4')
        points=poses[ii,which[ii],:3][:,[0,2]]
        # Neighboring source camera samples are less than a meter apart
        # within a shot; retain five metres of coverage margin.
        shots=[(c,a.radius+5.) for c in points if c[1]>687.]
    raw=make(Background(a.original),shots)
    with a.private_output.open('xb') as f:f.write(raw)
    print(len(raw),sha256(raw).hexdigest(),flush=True)
