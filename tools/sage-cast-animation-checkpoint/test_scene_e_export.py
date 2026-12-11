#!/usr/bin/env python3
"""Cross-check the exact private skeletal export with the older J3DA reader.

Use the project's existing validate_hero_anim.py on PYTHONPATH. No retail
content is provided by this test. Private inputs are created by the inspector.
"""
import argparse
import json
from pathlib import Path
import numpy as np
from validate_hero_anim import parse_j3da, walk, load_j3dm_model, skin_verts
from inspect_sage_animation import NAMES

def check(root,report,models):
    chunks=json.loads(report.read_text())
    assert len(chunks)==13
    timeline=[]
    known=set(NAMES)-{'fishermans-boat'}
    last={}
    moved={a:0. for a in known}
    main_gap={a:0. for a in known}
    metrics=[]
    for chunk in chunks:
        i=chunk['chunk']
        assert 0<=i<13 and len(chunk['actors'])==4
        a_bases={a['artist_base'] for a in chunk['actors']}
        a_counts={a['frames'] for a in chunk['actors']}
        steps={a['artist_step'] for a in chunk['actors']}
        assert len(a_bases)==len(a_counts)==1 and steps=={1.0}
        begin,frames=next(iter(a_bases)),next(iter(a_counts))
        if timeline:assert begin==timeline[-1][0]+timeline[-1][1]-1
        timeline.append((begin,frames))
        for a in chunk['actors']:
            n=a['actor']
            if n not in known:
                assert n=='fishermans-boat' and a['joints']==5 and a['animated']==0
                continue
            c=parse_j3da(root/f'{n}-opening-e-{i}.j3da')
            clip,anim=next(iter(c['anims'].items()))
            assert clip==n+'-sage-intro-sequence-e' and anim['num_frames']==frames
            assert len(c['joints'])==a['joints'] and anim['speed']==.5
            j=next(k for k,b in enumerate(c['joints']) if b['name']=='main')+1
            assert np.isfinite(anim['tq']).all()
            actual=[walk(c['joints'],anim,f,True) for f in (0,frames//2,frames-1)]
            assert all(np.isfinite(v).all() for v in actual)
            main=[v[j,0:3,3] for v in actual]
            moved[n]=max(moved[n],*(np.linalg.norm(x-main[0]) for x in main[1:]))
            if n in last:main_gap[n]=max(main_gap[n],np.linalg.norm(main[0]-last[n]))
            last[n]=main[-1]
            if models is not None and n=='sage':
                model=load_j3dm_model(models,'sage-lod0')
                assert model is not None
                v,b,w,_=model
                w=w/np.maximum(1e-12,w.sum(axis=1,keepdims=True))
                sk=[skin_verts(c['joints'],p,v,b,w) for p in actual]
                assert all(np.isfinite(p).all() and 0.35<np.ptp(p[:,1])<6.0 for p in sk)
                metrics.append(max(np.linalg.norm(p-sk[0],axis=1).max() for p in sk[1:]))
    assert timeline[0]==(0,119) and timeline[-1]==(1413,118)
    for n in sorted(known):
        print(n,'max own main displacement m',round(moved[n],6),'worst duplicated boundary main gap m',round(main_gap[n],6))
        assert main_gap[n]<.005 and moved[n]>.08
    if models is not None:
        assert len(metrics)==13 and max(metrics)>.10
        print('Sage mesh extra motion proof, maximum vertex displacement m:',round(max(metrics),6))
    print('PASS: independent reader, 39 bone clips, 1531 artists, continuity and original rig alignment.')
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('export',type=Path)
    p.add_argument('report',type=Path)
    p.add_argument('--sage-model',type=Path)
    x=p.parse_args()
    check(x.export,x.report,x.sage_model)
