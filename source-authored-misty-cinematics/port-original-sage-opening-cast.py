#!/usr/bin/env python3
"""Prepare the original D1, D2, and E skeletal assets, privately."""
from argparse import ArgumentParser
from collections import Counter
from hashlib import sha256
from importlib.util import spec_from_file_location,module_from_spec
from pathlib import Path
from struct import unpack_from
import gzip
from pack_village_sector import Background

here=Path(__file__).parent
spec=spec_from_file_location("opening_asset_front",here/'port-original-opening-cast.py')
mod=module_from_spec(spec);spec.loader.exec_module(mod)
CAST={
    'd1':('eichar','fishermans-boat','sage','sidekick'),
    'd2':('assistant','eichar','fishermans-boat','sage','sidekick'),
    'e':('eichar','fishermans-boat','sage','sidekick'),
}

def make(game,annotations,boat,out):
    out.mkdir(exist_ok=False)
    rig={x:(game/(path+'.j3da')).read_bytes() for x,path in
         [('eichar','eichar-lod0'),('sidekick','sidekick-lod0'),
          ('assistant','assistant-workshop-0'),('sage','sage-intro-a-chunk0')]}
    g=Background(boat); name='fishermans-boat-lod0'
    rig['fishermans-boat']=mod.read_rig(g,name)
    mesh,tex,*sizes=mod.read_model(g,name)
    (out/'fishermans-boat-opening.j3dm').write_bytes(mesh)
    (out/'fishermans-boat-opening.j3dl').write_bytes(tex)
    print('Original animated boat',sizes,sha256(mesh).hexdigest(),flush=True)
    for stage,n in (('d1',17),('d2',20),('e',13)):
        mod.raw.SCENE='sage-intro-sequence-'+stage
        src=(game/f'SAIS{stage.upper()}.STR').read_bytes()
        cam=(game/f'sais{stage}-camera.j3ca').read_bytes()
        magic,v,total,fps,ticks,cuts,parts=unpack_from('<4s6I',cam)
        assert (magic,v,fps,ticks,parts)==(b'J3CA',1,30,1024,n)
        count=Counter()
        for j in range(n):
            file=annotations/(f'{mod.raw.SCENE}+{j}-ag.asm')
            text=file.read_text() if file.exists() else gzip.decompress(Path(str(file)+'.gz').read_bytes()).decode()
            a,size=unpack_from('<I',src,4*j)[0]*2048,unpack_from('<I',src,256+4*j)[0]
            data,kinds,_=mod.raw.load_annotation(text,src[a:a+size])
            start,frames=unpack_from('<II',cam,40+(cuts+j)*8)
            seen=set()
            for p,k in kinds.items():
                if k!='art-joint-anim':continue
                label=mod.raw.read_string(data,kinds,mod.raw.word(data,p+32))
                if label not in CAST[stage]:continue
                assert label not in seen
                clip=mod.raw.unpack_clip(data,kinds,p+4)
                assert clip['nf']==frames and clip['base']==start and clip['step']==1.0
                output=out/f'{label}-live-{stage}-{j}.j3da'
                output.write_bytes(mod.raw.emit_j3da(clip,rig[label]))
                seen.add(label)
                count[label]+=1
            assert seen==set(CAST[stage]),(stage,j,seen)
        print('Original D/E clip coverage',stage,total,dict(count),flush=True)

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    for name in ('game','annotations','original_boat_glb','private_output'):
        p.add_argument(name,type=Path)
    a=p.parse_args()
    make(a.game,a.annotations,a.original_boat_glb,a.private_output)
