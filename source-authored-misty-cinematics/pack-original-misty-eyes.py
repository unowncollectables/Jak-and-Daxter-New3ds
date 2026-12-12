#!/usr/bin/env python3
"""Keep the original per-segment eye texture animation in Misty B and C."""
import argparse,gzip
from hashlib import sha256
from pathlib import Path
from struct import unpack_from
import numpy as np
from PIL import Image
from export_scene_e_eyes import bake
from inspect_sage_animation import load_annotation,read_string,unpack,word

IRIS='eichar/bam-iris-16x16'
PUPIL='common/autoeye-pupil'
# Exact original MERC shader and original BSP remap results. These refer
# to original draw materials, not face meshes guessed by appearance.
ASSETS={
 'eichar':(11,12,IRIS,'common/autoeye-lid'),
 'sidekick':(2,3,IRIS,'sidekick-lod0/sk-eye-lid'),
 'sidekick-human':(11,12,IRIS,'misty-vis-pris/hudax-eyelid'),
 'evilbro':(13,12,'intro-vis-pris/eseye','intro-vis-pris/evilbro-eyelid'),
 'evilsis':(0,1,'intro-vis-pris/eseye','intro-vis-pris/es-eyelid'),
}
PARTS={'b':('eichar','sidekick-human','evilbro','evilsis'),
       'c':('eichar','sidekick','sidekick-human')}

def view_text(path):
    return path.read_text() if path.exists() else gzip.decompress(Path(str(path)+'.gz').read_bytes()).decode()

def texture(root,name):
    with Image.open(root/(name+'.png')) as img:
        if not all(1<=d<=32 for d in img.size):raise ValueError(('eye tex',name,img.size))
        return np.array(img.convert('RGBA'))

def build(game,annotation,textures,out):
    maps={a:[texture(textures,n) for n in (spec[2],PUPIL,spec[3])] for a,spec in ASSETS.items()}
    out.mkdir(exist_ok=False)
    for part,actors in PARTS.items():
        st=game/('SIHIS'+part.upper()+'.STR')
        cam=(game/('sihis-'+part+'-camera.j3ca')).read_bytes()
        original=st.read_bytes()
        magic,ver,count,fps,ticks,cuts,spans=unpack_from('<4s6I',cam)
        assert (magic,ver,count,fps,ticks,spans)==(b'J3CA',1,1286 if part=='b' else 2601,30,1024,11 if part=='b' else 22)
        counts={}
        for j in range(spans):
            base,frames=unpack_from('<II',cam,40+8*(cuts+j))
            off=unpack_from('<I',original,j*4)[0]*2048
            ln=unpack_from('<I',original,256+j*4)[0]
            anno=annotation/(f'sidekick-human-intro-sequence-{part}+{j}-ag.asm')
            data,kinds,_=load_annotation(view_text(anno),original[off:off+ln])
            by={}
            for k,t in kinds.items():
                if t!='art-joint-anim':continue
                p=k+4
                a=read_string(data,kinds,word(data,p+28))
                if a not in actors:continue
                q=word(data,p)
                if not 0<q<=len(data)-24:raise ValueError(('original eye block missing',part,j,a,q))
                n=1+unpack(data,q,'h')[0]
                if not 0<n<=250 or q+8+16*n>len(data):raise ValueError(('invalid eye block',a,q,n))
                track=[data[q+8+16*min(f,n-1):q+24+16*min(f,n-1)] for f in range(frames)]
                assert len(track)==frames and a not in by and base==unpack(data,p+20,'f')[0]
                l,r,*_=ASSETS[a]
                blob=bake(track,maps[a],l,r,first=base)
                ntiles=unpack_from('<I',blob,16)[0]
                (out/f'{a}-live-{part}-{j}.j3ey').write_bytes(blob)
                by[a]=ntiles
                counts.setdefault(a,[]).append(ntiles)
            assert set(by)==set(actors),(part,j,by)
        print(part,{a:(len(values),sum(values),max(values)) for a,values in counts.items()},sha256(original).hexdigest(),flush=True)

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for v in ('game','annotations','textures','output'):p.add_argument(v,type=Path)
    a=p.parse_args();build(a.game,a.annotations,a.textures,a.output)
