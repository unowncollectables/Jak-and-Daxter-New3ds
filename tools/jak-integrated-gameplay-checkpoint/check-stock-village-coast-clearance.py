"""Offline static clearance at the original support post between two bridges.

This is a route QA aid, not replacement collision or proof of traversal.
"""
from argparse import ArgumentParser
from pathlib import Path
import numpy as np
from compare_village_floor import read_obj,ray


def clip_y(poly,y,keep_plus):
    w=[]
    for a,b in zip(poly,poly[1:]+poly[:1]):
        ok=(a[1]>=y)==keep_plus
        nxt=(b[1]>=y)==keep_plus
        if ok:w.append(a)
        if ok!=nxt:w.append(a+(b-a)*((y-a[1])/(b[1]-a[1])))
    return w


def near_side(x,z,floor,tri,r):
    poly=clip_y(clip_y(list(tri),floor+.18,True),floor+1.75,False)
    if len(poly)<2:return False
    q=np.array([x,z])
    for a,b in zip(poly,poly[1:]+poly[:1]):
        a=a[[0,2]];b=b[[0,2]];d=b-a
        n=d@d
        p=a+np.clip((d@(q-a))/n,0,1)*d if n>1e-15 else a
        if np.linalg.norm(p-q)<r:return True
    return False


def clearance(tris,route,r,floor_range=(16.5,18.2),top=19,previous_surface=None):
    lo=np.min(route,axis=0)-[2,2];hi=np.max(route,axis=0)+[2,2]
    t=tris[(tris[:,:,0].max(axis=1)>lo[0])&(tris[:,:,0].min(axis=1)<hi[0])&
           (tris[:,:,2].max(axis=1)>lo[1])&(tris[:,:,2].min(axis=1)<hi[1])]
    normals=np.cross(t[:,1]-t[:,0],t[:,2]-t[:,0])
    walls=t[np.abs(normals[:,1])<.55*np.linalg.norm(normals,axis=1)]
    blocked=[];floors=[]
    for a,b in zip(route,route[1:]):
        for x,z in np.linspace(a,b, max(2,1+int(np.hypot(*(np.asarray(b)-a))/.08))):
            y=ray(t,float(x),top,float(z))
            y=[j for j in y if floor_range[0]<j<floor_range[1]]
            if not y:continue
            floor=min(y,key=lambda u:abs(u-previous_surface)) if previous_surface is not None else y[0];floors.append(floor)
            if any(near_side(x,z,floor,row,r) for row in walls):
                blocked.append((float(x),floor,float(z)))
    return blocked,floors

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    p.add_argument('original_collision',type=Path)
    a=p.parse_args()
    t=read_obj(a.original_collision)
    direct=[(-97.48,53.22),(-97.50,45.00)]
    detour=[(-97.50,53.50),(-93.00,54.50),(-88.75,53.00),(-88.75,47.50),
            (-88.75,41.50),(-89.50,36.50),(-94.00,31.00),(-98.00,29.00)]
    d,df=clearance(t,direct,.65,(8.7,10.4),12.0,9.35)
    e,ef=clearance(t,detour,.65,(8.7,10.4),12.0,9.35)
    assert len(df)>10 and len(ef)>380
    assert len(d)>10 and len(e)<=6 and all(z>=53.50 for _,_,z in e)
    print('Original coastal bend:',len(d),'direct blocked body samples,',
          len(ef)-len(e),'clear detour samples,',len(e),'near initial turn. Ground',round(min(ef),2),'to',round(max(ef),2),'m.')
