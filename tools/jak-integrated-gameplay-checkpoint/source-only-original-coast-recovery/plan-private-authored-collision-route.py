"""Plan QA waypoints from the owner's actual Collision OBJ. Not game logic or proof."""
from collections import defaultdict
from heapq import heappush,heappop
from itertools import count
import argparse,json,math
from pathlib import Path
import numpy as np

def collision_layers(file,start,goal,spacing,margin):
    v=[]; faces=[]
    for line in Path(file).open():
        if line.startswith('v '):
            v.append(tuple(map(float,line.split()[1:4])))
        elif line.startswith('f '):
            q=[int(w.split('/')[0])-1 for w in line.split()[1:]]
            if len(q)!=3:raise ValueError('expected only original collision triangles')
            faces.append(q)
    coords=np.asarray(v,dtype=float)[faces]
    xlo,xhi=sorted((start[0],goal[0]));zlo,zhi=sorted((start[2],goal[2]))
    low=coords.min(1);high=coords.max(1)
    coords=coords[(low[:,0]<=xhi+margin)&(high[:,0]>=xlo-margin)&(low[:,2]<=zhi+margin)&(high[:,2]>=zlo-margin)]
    layers=defaultdict(set)
    xy_budget=(math.floor((xlo-margin)/spacing),math.ceil((xhi+margin)/spacing))
    yz_budget=(math.floor((zlo-margin)/spacing),math.ceil((zhi+margin)/spacing))
    for tri in coords:
        a,b,c=tri
        u=b-a;t=c-a
        n=np.cross(u,t)
        den=u[0]*t[2]-u[2]*t[0]
        if abs(den)<1e-5 or abs(n[1])<.57*np.linalg.norm(n):continue
        tx=np.min(tri[:,0]);Tx=np.max(tri[:,0]);ty=np.min(tri[:,2]);Ty=np.max(tri[:,2])
        for i in range(max(xy_budget[0],math.ceil(tx/spacing)),min(xy_budget[1],math.floor(Tx/spacing))+1):
            x=i*spacing-a[0]
            for k in range(max(yz_budget[0],math.ceil(ty/spacing)),min(yz_budget[1],math.floor(Ty/spacing))+1):
                z=k*spacing-a[2]
                l=(x*t[2]-z*t[0])/den
                m=(u[0]*z-u[2]*x)/den
                if l>=-1e-6 and m>=-1e-6 and l+m<=1.000001:
                    y=round(a[1]+l*u[1]+m*t[1],2)
                    if -4.0<y<90.0:layers[i,k].add(y)
    return layers

def route(layers,start,goal,S):
    ax=((-1,0),(0,-1),(1,0),(0,1))
    ds=ax+((-1,-1),(-1,1),(1,1),(1,-1))
    def pos(p):return (S*p[0],p[2],S*p[1])
    def metric(p):
        x,y,z=pos(p)
        return math.hypot(x-goal[0],z-goal[2]),abs(y-goal[1])
    def inside(p):
        d,h=metric(p)
        return d<1.45 and h<2.6 and p[2]<goal[1]+.3
    def clear(i,k,y,delta):
        return sum(any(abs(s-y)<delta for s in layers.get((i+di,k+dk),())) for di,dk in ax)
    def edges(p):
        i,k,y=p
        for di,dk in ds:
            j,w=i+di,k+dk
            d=math.hypot(di,dk)*S
            for h in layers.get((j,w),()):
                if abs(h-y)>.59*d: continue
                if di and dk and any(not any(abs(t-y)<.7 and abs(t-h)<.7 for t in layers.get(q,())) for q in ((j,k),(i,w))):continue
                wide=clear(j,w,h,.62)
                if wide>=2:
                    yield (j,w,h),d+abs(y-h)*1.5+.58*(4-wide),'walk'
        for di in range(-5,6):
            for dk in range(-5,6):
                j,w=i+di,k+dk
                d=math.hypot(di,dk)*S
                if not 1.5<=d<=4.4:continue
                for h in layers.get((j,w),()):
                    if max(abs(di),abs(dk))<=1 and abs(h-y)<.6:continue
                    if not -2.9<=h-y<=2.55 or (d>3.1 and h-y>1.7):continue
                    if clear(j,w,h,.51)<3:continue
                    crosses= any(
                       all(s>max(y,h)+1.4 for s in others) and any(s>max(y,h)+1.6 for s in others)
                       for f in (.3,.5,.7) if (others:=layers.get((i+round(di*f),k+round(dk*f)))) )
                    if not crosses:
                        yield (j,w,h),14+d+2.9*max(0,h-y),'jump'
    init=sorted((math.dist(pos((i,k,y)),start),(i,k,y))
       for (i,k),yy in layers.items() if abs(i*S-start[0])<=2 and abs(k*S-start[2])<=2
       for y in yy if abs(y-start[1])<1.0)[:8]
    assert init,'no original start collision floor'
    cnt=count();q=[];dist={};back={};kind={}
    for d,p in init:
        dist[p]=d;back[p]=None;kind[p]='walk';heappush(q,(d+metric(p)[0],d,next(cnt),p))
    seen=set();best=min(dist,key=metric);done=False
    while q:
        _,d,_,p=heappop(q)
        if p in seen:continue
        seen.add(p)
        if metric(p)<metric(best):best=p
        if inside(p):best=p;done=True;break
        for v,cost,how in edges(p):
            z=d+cost
            if z<dist.get(v,math.inf):
                dist[v]=z;back[v]=p;kind[v]=how;heappush(q,(z+metric(v)[0],z,next(cnt),v))
    items=[]
    at=best
    while at is not None:
        items.append([*pos(at),kind[at]])
        at=back[at]
    items.reverse()
    keep=items[:1]
    for idx,(a,b,c) in enumerate(zip(items,items[1:],items[2:])):
        if b[3]=='jump' or c[3]=='jump' or math.dist(b[:3],keep[-1][:3])>=5 or (a[0]-b[0],a[2]-b[2])!=(b[0]-c[0],b[2]-c[2]):
            keep.append(b)
    if len(items)>1:keep.append(items[-1])
    return {'within_goal_bounds':done,'plan':'original collision triangles; not play evidence',
            'loss':metric(best),'waypoints':keep,'columns':len(layers),'visited':len(seen)}

if __name__=='__main__':
    pp=argparse.ArgumentParser(description=__doc__)
    pp.add_argument('mesh',type=Path)
    pp.add_argument('--start',type=float,nargs=3,required=True)
    pp.add_argument('--goal',type=float,nargs=3,required=True)
    pp.add_argument('--aid',type=int,default=17618)
    pp.add_argument('--spacing',type=float,default=0.85)
    pp.add_argument('--margin',type=float,default=18)
    pp.add_argument('--out',type=Path,required=True)
    a=pp.parse_args()
    x=route(collision_layers(a.mesh,a.start,a.goal,a.spacing,a.margin),a.start,a.goal,a.spacing)
    x['aid']=a.aid
    a.out.write_text(json.dumps([x],indent=2)+'\n')
    print(x)
