#!/usr/bin/env python3
"""Cross-check the original Sage E world anchor against real Azahar camera samples."""
from argparse import ArgumentParser
import json
from pathlib import Path
import re
import numpy as np
from validate_hero_anim import parse_j3da, walk

OBSERVED=re.compile(r'VI1-OPEN authentic camera artist=(\d+) channel=(\d+) eye=\(([^)]+)\)')
def compare(clips,report,log,actor_lookup):
    original=np.array(actor_lookup,dtype=float)
    assert original.shape==(3,) and np.isfinite(original).all()
    chunks=json.loads(report.read_text())
    starts=[]
    for x in chunks:
        z=next(a for a in x['actors'] if a['actor']=='sage')
        starts.append((z['artist_base'],z['frames']))
    got={}
    for f,j,p in OBSERVED.findall(log.read_text(errors='replace')):
        ix,channel=int(f),int(j)
        assert channel in (0,1)
        got[ix,channel]=np.array([float(x) for x in p.split(',')])
    assert len(got)>=7 and {c for _,c in got}=={0,1}
    assert any(f<937 for f,_ in got) and any(937<=f<1313 for f,_ in got) and any(f>=1313 for f,_ in got)
    errors=[]
    loaded={}
    for (f,channel),eye in sorted(got.items()):
        i=max(i for i,(lo,n) in enumerate(starts) if lo<=f<lo+n)
        if i not in loaded:loaded[i]=parse_j3da(clips/f'sage-opening-e-{i}.j3da')
        c=loaded[i]
        joint=('camera','cameraB')[channel]
        j=next(k for k,z in enumerate(c['joints']) if z['name']==joint)+1
        animation=next(iter(c['anims'].values()))
        stage=walk(c['joints'],animation,f-starts[i][0],True)[j,:3,3]
        error=np.linalg.norm(stage+original-eye)
        errors.append(error)
        assert error<.012,(f,channel,error,stage,eye)
    print(f'PASS: original stage anchor matches {len(errors)} native camera samples. Max offset {max(errors)*1000:.3f} mm (logged eye is rounded).')
if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    p.add_argument('clips',type=Path)
    p.add_argument('report',type=Path)
    p.add_argument('log',type=Path)
    p.add_argument('--actor-anchor',type=float,nargs=3,required=True)
    args=p.parse_args()
    compare(args.clips,args.report,args.log,args.actor_anchor)
