#!/usr/bin/env python3
"""Measure the original standing mesh's ground anchor without changing any assets."""
from argparse import ArgumentParser
from pathlib import Path
import runpy
import numpy as np
p=ArgumentParser(description=__doc__)
p.add_argument("anim_validator",type=Path)
p.add_argument("original_j3da",type=Path)
p.add_argument("original_j3dm",type=Path)
a=p.parse_args()
h=runpy.run_path(str(a.anim_validator))
pose=h['parse_j3da'](a.original_j3da)
verts, mats, weights, _=h['load_j3dm_model'](a.original_j3dm,'eichar-lod0')
stance=pose['anims']['eichar-stance-loop']
assert pose['jg_name']=='eichar-lod0' and len(pose['joints'])==83
assert stance['num_frames']==11
t=stance['tq'][0,0].astype(float)
m=np.eye(4)
m[:3,:3]=h['quat_matrix'](t[3:7])*t[7:10,None]
m[:3,3]=t[:3]
old=np.linalg.inv(m)
observations=[]
for i in range(stance['num_frames']*4):
    world=h['walk'](pose['joints'],stance,i*.25,True)
    observations.append([h['skin_verts'](pose['joints'],world,verts,mats,weights,c)[:,1].min()
                         for c in (None,old)])
b=np.array(observations)
for j,k in enumerate(('current native ground anchor','old extra cinema inverse')):
    print(f"{k}: sole Y {b[:,j].min():+.6f}..{b[:,j].max():+.6f} m relative to root")
assert b.min(axis=0)[0]>-.015 and b.max(axis=0)[0]<0
assert b.max(axis=0)[1]<-.90
print('PASS original stance placement; a grounded root now has the model soles at its base. Does not prove every slope, air pose, or obstacle.')
