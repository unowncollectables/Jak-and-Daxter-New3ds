"""Plan normal-input QA waypoints using authored render terrain, not physics proof."""
from collections import defaultdict
from heapq import heappop,heappush
from itertools import count
import argparse,json,math
from pathlib import Path
import numpy as np
from inspect_rendered_training_floor import read_v3,CAMERA_SOLID,CULLABLE

def route(file,start,goal,spacing=1.0):
    x0,x1=sorted((start[0],goal[0]))
    z0,z1=sorted((start[2],goal[2]))
    margin=33.
    i0,i1=math.floor((x0-margin)/spacing),math.ceil((x1+margin)/spacing)
    k0,k1=math.floor((z0-margin)/spacing),math.ceil((z1+margin)/spacing)
    columns=defaultdict(set)
    for chunk,draw,_,flags,tri in read_v3(file):
        # Authored grass-cap steps are not camera occluders, but the exact
        # first live landing on chunk 19 draw 3 checks the 11.529 m floor.
        if not flags&CULLABLE or (not flags&CAMERA_SOLID and (chunk,draw)!=(19,3)):continue
        low,high=tri.min(axis=1),tri.max(axis=1)
        curves=(low[:,0]<=i1*spacing)&(high[:,0]>=i0*spacing)&(low[:,2]<=k1*spacing)&(high[:,2]>=k0*spacing)
        a,b,c=np.moveaxis(tri[curves].astype(np.float64),1,0)
        u,v=b-a,c-a
        normals=np.cross(u,v)
        nabs=np.linalg.norm(normals,axis=1)
        good=(nabs>0)&(abs(normals[:,1])>=nabs*.68)
        for ar,ur,vr in zip(a[good],u[good],v[good]):
            dd=ur[0]*vr[2]-ur[2]*vr[0]
            tx=(ar[0],ar[0]+ur[0],ar[0]+vr[0]);tz=(ar[2],ar[2]+ur[2],ar[2]+vr[2])
            for i in range(max(i0,math.ceil(min(tx)/spacing-1e-6)),min(i1,math.floor(max(tx)/spacing+1e-6))+1):
                x=i*spacing-ar[0]
                for k in range(max(k0,math.ceil(min(tz)/spacing-1e-6)),min(k1,math.floor(max(tz)/spacing+1e-6))+1):
                    z=k*spacing-ar[2]
                    b0=(x*vr[2]-z*vr[0])/dd;c0=(ur[0]*z-ur[2]*x)/dd
                    if b0>=-1e-6 and c0>=-1e-6 and b0+c0<=1.000001:
                        columns[i,k].add(round(ar[1]+ur[1]*b0+vr[1]*c0,1))
    src_candidates=sorted((math.dist((i*spacing,y,k*spacing),start),(i,k,y))
               for (i,k),ys in columns.items() if abs(i*spacing-start[0])<4. and abs(k*spacing-start[2])<4.
               for y in ys if abs(y-start[1])<3.0)[:8]
    if not src_candidates:return {"route":"no start floor candidates","terrain_points":len(columns)}
    def metric(p):
        i,k,y=p
        return math.hypot(i*spacing-goal[0],k*spacing-goal[2]),abs(y-goal[1])
    def goal_ok(p):
        h,v=metric(p)
        return h<=2.3 and v<=3.2 and p[2]<=goal[1]+0.6
    def neighbors(p):
        i,k,y=p
        for di,dk in ((1,0),(-1,0),(0,1),(0,-1),(1,1),(1,-1),(-1,1),(-1,-1)):
            d=math.hypot(di,dk); key=i+di,k+dk
            for yy in columns.get(key,()):
                if abs(yy-y)>.32*spacing*d:continue
                if di and dk:
                    if not any(abs(y-s)<1.05 and abs(yy-s)<1.05 for s in columns.get((i+di,k),())):continue
                    if not any(abs(y-s)<1.05 and abs(yy-s)<1.05 for s in columns.get((i,k+dk),())):continue
                yield (key[0],key[1],yy),spacing*d+.9*abs(y-yy),"walk"
        for di in range(-5,6):
            for dk in range(-5,6):
                d=math.hypot(di,dk)
                if not (1.0<=d<=5.1):continue
                key=(i+di,k+dk)
                for yy in columns.get(key,()):
                    if not -2.8<yy-y<=2.55:continue
                    # Don't offer a jump for an adjacent ordinary walk.
                    if max(abs(di),abs(dk))==1 and abs(yy-y)<=.32*spacing*d:continue
                    if d>4.0 and yy-y>1.85:continue
                    # A real landing must have a neighboring reachable top.
                    if not any(abs(h-yy)<.43 for ni,nk in ((1,0),(-1,0),(0,1),(0,-1)) for h in columns.get((key[0]+ni,key[1]+nk),())):
                        continue
                    # Cheap rejection of a clearly too-tall intervening floor.
                    if any(min(columns[k0])>y+2.62 for k0 in
                           ((i+round(di*f),k+round(dk*f)) for f in (.33,.66)) if columns.get(k0)):
                        continue
                    # The upper lip in the observed failed route rises ~3.7 m.
                    # Require different terrain somewhere else rather than repeatedly
                    # proposing the same geometry under an optimistic motion model.
                    if -1284.5<=key[0]*spacing<=-1277.0 and 999.5<=key[1]*spacing<=1002.1 and yy>11.7:continue
                    yield (key[0],key[1],yy),15.+spacing*d+2.*max(0.,yy-y),"jump"
    serial=count()
    todo=[];g={};prev={};movement={}
    for d,p in src_candidates:
        g[p]=d;heappush(todo,(d+metric(p)[0],d,next(serial),p));prev[p]=None;movement[p]="walk"
    visited=set();best=min(g,key=metric)
    goal_valid=False
    while todo:
        _,base,_,p=heappop(todo)
        if p in visited:continue
        visited.add(p)
        if metric(p)<metric(best):best=p
        if goal_ok(p):best=p;goal_valid=True;break
        for dest,dist,mode in neighbors(p):
            b=base+dist
            if b<g.get(dest,math.inf):
                g[dest]=b;prev[dest]=p;movement[dest]=mode
                heappush(todo,(b+metric(dest)[0],b,next(serial),dest))
    points=[];at=best
    while at is not None:
        i,k,y=at;points.append([i*spacing,y,k*spacing,movement[at]]);at=prev[at]
    points.reverse()
    compact=points[:1]
    for n in range(1,len(points)-1):
        a,b,c=points[n-1:n+2]
        if (a[0]-b[0],a[2]-b[2])!=(b[0]-c[0],b[2]-c[2]) or b[3]=="jump" or c[3]=="jump" or math.dist(compact[-1][:3],b[:3])>7.:
            compact.append(b)
    if len(points)>1:compact.append(points[-1])
    return dict(route="authored-render-footprint proposal",within_goal_bounds=goal_valid,
              terrain_points=len(columns),visited=len(visited),loss=metric(best),waypoints=compact)

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("mesh",type=Path)
    p.add_argument("actors",type=Path)
    p.add_argument("--from-position",nargs=3,type=float,required=True)
    p.add_argument("--aid",type=int,required=True)
    o=p.parse_args()
    a,=(a for a in json.loads(o.actors.read_text()) if a["aid"]==o.aid and a["etype"] in ("fuel-cell","crate"))
    print(json.dumps(route(o.mesh,o.from_position,a["trans"][:3]),indent=2))
