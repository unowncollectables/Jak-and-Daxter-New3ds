#!/usr/bin/env python3
"""Port original OpenGOAL exported rigs, authored joints and original B/C motion."""
import argparse
from collections import defaultdict
import gzip
from hashlib import sha256
from pathlib import Path
from struct import pack, unpack_from

import numpy as np
from pack_village_sector import Background, DIM
import inspect_sage_animation as raw

DIM['MAT4']=16
RGB_X2=0x04000000
CAST={
    'b':('bonelurker','eichar','evilbro','evilsis','sidekick-human'),
    'c':('bonelurker','darkecocan','eichar','sidekick','sidekick-human'),
}
VERTEX=np.dtype([
    ('p','<f4',3),('n','<f4',3),('uv','<f4',2),('rgba','u1',4),
    ('joints','u1',3),('padding','u1'),('weights','<f4',3)
])


def read_rig(glb,name):
    skin,=glb.g['skins']
    ids=skin['joints']
    n=len(ids)
    if not 1<n<255: raise ValueError('unsupported palette length')
    is_joint={k:i+1 for i,k in enumerate(ids)}
    nodes=glb.g['nodes']
    parents={kid:par for par,node in enumerate(nodes) for kid in node.get('children',[]) if kid in is_joint}
    matrices=glb.array(skin['inverseBindMatrices']).copy()
    if matrices.shape!=(n,16) or not np.isfinite(matrices).all():
        raise ValueError('invalid authored inverse-bind transforms')
    matrices[:,12:15]*=4096.  # GLB meters, J3DA GOAL-unit translations
    bones=[]
    for i,k in enumerate(ids,1):
        p=is_joint.get(parents.get(k),0)
        if p>=i: raise ValueError('unexpected original joint ordering')
        bones.append(raw.j3da_string(nodes[k]['name'])+pack('<i',p)+matrices[i-1].tobytes())
    return pack('<4sIII',b'J3DA',1,n,0)+raw.j3da_string(name)+raw.j3da_string(name)+raw.j3da_string('original')+b''.join(bones)


def read_model(glb,name):
    root=[q for q in glb.g['nodes'] if q.get('skin')==0 and 'mesh' in q]
    if len(root)!=1:raise ValueError('expected exactly one authored primary mesh')
    primitives=glb.g['meshes'][root[0]['mesh']]['primitives']
    n=len(glb.g['skins'][0]['joints'])
    verts,idx,draws,textures=[],[],[],{}
    nv,ni,maxbone=0,0,0
    for prim in primitives:
        if prim['mode']!=4:raise ValueError('unsupported original mesh topology')
        ii=glb.array(prim['indices']).ravel()
        used,inv=np.unique(ii,return_inverse=True)
        a=prim['attributes']; v=np.zeros(len(used),VERTEX)
        v['p']=glb.array(a['POSITION'])[used]
        v['n']=glb.array(a['NORMAL'])[used]
        v['uv']=glb.array(a['TEXCOORD_0'])[used]
        color=glb.array(a['COLOR_0'])[used]; weights=glb.array(a['WEIGHTS_0'])[used,:]
        joint=glb.array(a['JOINTS_0'])[used,:].astype(np.int32)
        if (not np.isfinite(color).all() or not np.isfinite(weights).all() or
            (weights[:,3]>1e-6).any() or (joint[weights>1e-6]>=n).any()):
            raise ValueError(f'{name}: weights unavailable for device matrix palette')
        v['weights']=weights[:,:3]
        v['joints']=np.where(weights[:,:3]>0,joint[:,:3]+1,0)
        maxbone=max(maxbone,int(v['joints'].max()))
        texture,mode,flags=glb.material(prim['material'])
        mat=glb.g['materials'][prim['material']]
        factor=np.asarray(mat['pbrMetallicRoughness'].get('baseColorFactor',[1.,1.,1.,1.]),np.float32)
        scale=255. if np.all(factor[:3]==2.) else 255.*factor[:3]
        v['rgba'][:,:3]=np.clip(np.rint(color[:,:3]*scale),0,255)
        v['rgba'][:,3]=np.clip(np.rint(color[:,3]*128.),0,255)
        if np.all(factor[:3]==2.):flags |= RGB_X2
        if mode=='MASK':
            lim=round(255*mat.get('alphaCutoff',.5))
            if lim>0:flags |= 4 | ((lim-1)<<8)
        if mode=='BLEND':flags |= 3
        if texture<0:raise ValueError(f'{name}: missing original textured material')
        if texture not in textures:textures[texture]=len(textures)
        draws.append((ni,len(inv),textures[texture],flags))
        verts.append(v);idx.append((inv.ravel()+nv).astype('<u2'))
        nv+=len(used);ni+=len(inv)
    if nv>60000 or ni>300000 or len(draws)>128:raise ValueError('cast does not fit local palette')
    name=name.encode()
    v=np.concatenate(verts)
    packed_idx=b''.join(a.tobytes() for a in idx)
    meshes=(pack('<4sIIH',b'J3DM',1,1,len(name))+name+
            pack('<4I',maxbone,nv,ni,len(draws))+v.tobytes()+packed_idx+
            b''.join(pack('<IIiIi',*d,-1) for d in draws))
    vg=np.concatenate((v['p'],v['uv'],v['rgba'][:,:3].astype(np.float32)/255.),axis=1).astype('<f4')
    tex=b''.join(glb.texture(i,1024) for i in textures)
    sidecar=(pack('<4sII',b'J3DL',3,len(textures))+tex+pack('<4I',1,nv,ni,len(draws))+
            vg.tobytes()+packed_idx+b''.join(pack('<IIiI',*d) for d in draws))
    return meshes,sidecar,nv,ni,len(draws)


def rig_for(root,game,actor,output):
    name=actor+'-lod0'
    if actor in ('eichar','sidekick'):
        return (game/(name+'.j3da')).read_bytes()
    pp=list(root.rglob(name+'.glb'))
    if len(pp)!=1:raise ValueError(('unverified mesh source path',actor,len(pp)))
    g=Background(pp[0])
    rig=read_rig(g,name)
    mesh,tex,*sizes=read_model(g,name)
    (output/(actor+'-opening-bc.j3dm')).write_bytes(mesh)
    (output/(actor+'-opening-bc.j3dl')).write_bytes(tex)
    print('Original mesh',actor,sizes,'sha256',sha256(mesh).hexdigest(),flush=True)
    return rig


def extract(game,annotations,root,output):
    output.mkdir(exist_ok=False)
    actors={a for v in CAST.values() for a in v}
    rigs={a:rig_for(root,game,a,output) for a in sorted(actors)}
    for scene,actors in CAST.items():
        raw.SCENE='sidekick-human-intro-sequence-'+scene
        a=(game/('SIHIS'+scene.upper()+'.STR')).read_bytes()
        cam=(game/('sihis-'+scene+'-camera.j3ca')).read_bytes()
        _,n,frames,fps,ticks,cuts,spans=unpack_from('<4s6I',cam)
        assert (n,fps,ticks,spans)==(1,30,1024,11 if scene=='b' else 22)
        phase=[]
        for j in range(spans):
            base,count=unpack_from('<2I',cam,40+8*(cuts+j))
            pn=annotations/(f'{raw.SCENE}+{j}-ag.asm')
            text=(pn.read_text() if pn.exists() else
                  gzip.decompress(Path(str(pn)+'.gz').read_bytes()).decode())
            o,l=unpack_from('<I',a,4*j)[0]*2048,unpack_from('<I',a,256+4*j)[0]
            data,kinds,_=raw.load_annotation(text,a[o:o+l])
            records={}
            for off,kind in kinds.items():
                if kind!='art-joint-anim':continue
                actor=raw.read_string(data,kinds,raw.word(data,off+32))
                if actor not in actors:continue
                assert actor not in records
                info=raw.unpack_clip(data,kinds,off+4)
                assert info['base']==base and info['nf']==count and info['step']==1.0
                records[actor]=raw.emit_j3da(info,rigs[actor])
            assert set(records)==set(actors)
            for actor,blob in records.items():
                (output/(f'{actor}-live-{scene}-{j}.j3da')).write_bytes(blob)
            phase.append((base,count))
        print('Original complete skeletal clip set',scene,len(phase),len(actors),frames,flush=True)


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for n in ('game','annotations','original_models','private_output'):p.add_argument(n,type=Path)
    a=p.parse_args()
    extract(a.game,a.annotations,a.original_models,a.private_output)
