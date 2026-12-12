#!/usr/bin/env python3
"""Verify the private B/C camera paths against the original STR joint data."""
from argparse import ArgumentParser
from pathlib import Path
from struct import unpack_from
import numpy as np
from validate_hero_anim import parse_j3da, walk
from build_workshop_camera import pose

def verify(game,actors):
    for name,expected in (('b',(1286,11,11)),('c',(2601,31,22))):
        data=(game/f'sihis-{name}-camera.j3ca').read_bytes()
        magic,v,n,fps,ticks,cutnum,spans,*anchor=unpack_from('<4s6I3f',data)
        assert (magic,v,fps,ticks)==(b'J3CA',1,30,1024)
        assert (n,cutnum,spans)==expected
        table=np.frombuffer(data[40+(cutnum+spans)*8:],dtype='<f4').reshape(n,2,10)
        errors=[]
        for part in range(spans):
            first,count=unpack_from('<2I',data,40+8*(cutnum+part))
            k=parse_j3da(actors/f'sidekick-human-live-{name}-{part}.j3da')
            targets=[next(i+1 for i,b in enumerate(k['joints']) if b['name']==key)
                     for key in ('camera','cameraB')]
            anim,=k['anims'].values()
            for j in (0,count//2,count-2):
                if first+j>=n:continue
                m=walk(k['joints'],anim,j,True)
                for channel in range(2):
                    a=np.asarray(pose(m[targets[channel]],np.asarray(anchor)))
                    prior=table[first+j,channel].astype(np.float64)
                    # Legacy data used a different display projection constant.
                    # Correct focal scale without changing the authored pose.
                    prior[-1]=2*np.arctan(1.5*np.tan(prior[-1]/2))
                    errors.append(np.abs(a-prior))
        hi=np.max(errors,axis=0)
        assert (hi<np.array([.0002]*3+[.008]*6+[.00001])).all(),(name,hi)
        print(name.upper(),len(errors),'validated samples; max element errors:',hi)

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    p.add_argument('camera_dir',type=Path)
    p.add_argument('actor_dir',type=Path)
    a=p.parse_args()
    verify(a.camera_dir,a.actor_dir)
