#!/usr/bin/env python3
"""Use only the authored eye animation controls in the Sage movies."""
import argparse
from hashlib import sha256
from pathlib import Path
from struct import unpack_from
from export_scene_e_eyes import bake
from inspect_sage_animation import load_annotation,read_string,unpack,word
from importlib.util import module_from_spec, spec_from_file_location

def misty_helpers(path):
    spec = spec_from_file_location('misty_eye_sources', path)
    misty = module_from_spec(spec)
    spec.loader.exec_module(misty)
    return misty.texture, misty.view_text

IRIS='eichar/bam-iris-16x16'; PUPIL='common/autoeye-pupil'
SPECS={
 'eichar':(11,12,IRIS,'common/autoeye-lid'),
 'sidekick':(2,3,IRIS,'sidekick-lod0/sk-eye-lid'),
 'sage':(24,25,'village1-vis-pris/mentoreye','village1-vis-pris/mentoreyelid'),
 'assistant':(19,20,'village1-vis-pris/assis-iris-16x16','village1-vis-pris/assis-eyelid'),
}
PARTS={'d1':(2031,17,17),'d2':(2371,25,20),'e':(1531,7,13)}

def build(game,annotation,textures,out,misty_source):
    texture,view_text=misty_helpers(misty_source)
    maps={a:[texture(textures,n) for n in (spec[2],PUPIL,spec[3])] for a,spec in SPECS.items()}
    out.mkdir(exist_ok=False)
    for part,(frames_expected,cuts_expected,spans_expected) in PARTS.items():
        cam=(game/('sais'+part+'-camera.j3ca')).read_bytes()
        raw=(game/('SAIS'+part.upper()+'.STR')).read_bytes()
        h=unpack_from('<4s6I',cam)
        assert h==(b'J3CA',1,frames_expected,30,1024,cuts_expected,spans_expected)
        counts={}
        for j in range(spans_expected):
            first,span=unpack_from('<II',cam,40+8*(cuts_expected+j))
            off=unpack_from('<I',raw,j*4)[0]*2048
            n=unpack_from('<I',raw,256+j*4)[0]
            asm=annotation/(f'sage-intro-sequence-{part}+{j}-ag.asm')
            data,kinds,_=load_annotation(view_text(asm),raw[off:off+n])
            seen=set()
            for k,t in kinds.items():
                if t!='art-joint-anim':continue
                at=k+4;a=read_string(data,kinds,word(data,at+28))
                if a not in SPECS:continue
                q=word(data,at)
                if q in (0,0xffffffff):
                    print('missing original eye track',part,j,a,flush=True)
                    continue
                assert 0<q<=len(data)-24
                eye_n=1+unpack(data,q,'h')[0]
                assert 0<eye_n<=250 and q+8+16*eye_n<=len(data)
                assert first==unpack(data,at+20,'f')[0] and a not in seen
                seen.add(a)
                def source(f):
                    i=q+8+16*min(f,eye_n-1)
                    return data[i:i+16]
                track=[source(f) for f in range(span)]
                left,right,*_=SPECS[a]
                dataout=bake(track,maps[a],left,right,first=first)
                with (out/f'{a}-live-{part}-{j}.j3ey').open('xb') as w:w.write(dataout)
                counts[a]=counts.get(a,0)+1
        print(part,counts,sha256(raw).hexdigest(),flush=True)

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for n in ('game','annotations','textures','output','misty_source'):p.add_argument(n,type=Path)
    a=p.parse_args();build(a.game,a.annotations,a.textures,a.output,a.misty_source)
