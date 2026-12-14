"""Use the audited original rendering mesh to nominate normal QA waypoints.
This plans floor candidates only; the live port collision is the authority."""
from pathlib import Path
from collections import defaultdict
from heapq import heappop, heappush
from math import hypot
import sys
import numpy as np
from live_ocean_archive import decode

STEP=1.5
LX,HX,LZ,HZ=-185,-72,-15,205

def layers(tris):
    tri_min=np.min(tris,axis=1)
    tri_max=np.max(tris,axis=1)
    valid=(tri_min[:,0]<=HX)&(tri_max[:,0]>=LX)&(tri_min[:,2]<=HZ)&(tri_max[:,2]>=LZ)
    # Ignore broad environmental sky/sea planes and near vertical triangles.
    valid&=(tri_max[:,0]-tri_min[:,0]<55)&(tri_max[:,2]-tri_min[:,2]<55)
    a=tris[:,0]; b=tris[:,1]-a; c=tris[:,2]-a
    norms=np.cross(b,c); normal2=np.sum(norms**2,axis=1)
    valid&=(norms[:,1]**2>=normal2*.45)&(normal2>1e-5)
    grid=defaultdict(set)
    for i in np.flatnonzero(valid):
        ax,ay,az=a[i]; bx,by,bz=b[i]; cx,cy,cz=c[i]
        den=bx*cz-bz*cx
        if abs(den)<1e-6:continue
        x0=max(LX,tri_min[i,0]); x1=min(HX,tri_max[i,0])
        z0=max(LZ,tri_min[i,2]); z1=min(HZ,tri_max[i,2])
        for ix in range(int(np.ceil(x0/STEP)),int(np.floor(x1/STEP))+1):
            x=ix*STEP-ax
            for iz in range(int(np.ceil(z0/STEP)),int(np.floor(z1/STEP))+1):
                z=iz*STEP-az
                u=(x*cz-z*cx)/den; v=(bx*z-bz*x)/den
                if u>=0 and v>=0 and u+v<=1:
                    y=ay+u*by+v*cy
                    if 2.0<=y<=50:
                        grid[ix,iz].add(round(y*4)/4)
    return grid

def find(grid,start,end):
    def snap(p):
        x,y,z=p; ix,iz=round(x/STEP),round(z/STEP)
        options=[(i,j,q) for i in range(ix-2,ix+3) for j in range(iz-2,iz+3) for q in grid.get((i,j),())]
        return min(options,key=lambda p:(p[0]*STEP-x)**2+(p[1]*STEP-z)**2+3*(p[2]-y)**2)
    start,end=snap(start),snap(end)
    def toward(p):return STEP*hypot(p[0]-end[0],p[1]-end[1])
    heap=[(toward(start),0,start)]
    parent={}; dist={start:0}
    while heap:
        _,g,p=heappop(heap)
        if dist[p]!=g:continue
        if p==end:
            route=[p]
            while route[-1]!=start:route.append(parent[route[-1]])
            return route[::-1]
        x,z,y=p
        for dx,dz in ((1,0),(-1,0),(0,1),(0,-1),(1,1),(1,-1),(-1,1),(-1,-1)):
            tx,tz=x+dx,z+dz
            if dx and dz and ((x+dx,z) not in grid or (x,z+dz) not in grid):continue
            for ty in grid.get((tx,tz),()):
                rise=ty-y
                if rise>1.1 or rise<-2.4:continue
                nn=(tx,tz,ty)
                slope=abs(rise)/STEP
                c=g+STEP*hypot(dx,dz)*(1.0+1.4*slope*slope)
                if c<dist.get(nn,float("inf")):
                    parent[nn]=p;dist[nn]=c
                    heappush(heap,(c+toward(nn),c,nn))
    nearest=min(dist,key=toward)
    print("Nearest map progress",nearest,"goal",end,"visited",len(dist))
    if nearest==start:return [start]
    partial=[nearest]
    while partial[-1]!=start:partial.append(parent[partial[-1]])
    return partial[::-1]

if __name__=="__main__":
    path,out=map(Path,sys.argv[1:])
    t,v,i,d=decode(path.read_bytes())
    grid=layers(v[i.reshape(-1,3)][:,:,:3])
    route=find(grid,(-155.9717,33.8353,187.986),(-109.,9.5469,-7.))
    with out.open("x") as f:
        last_step=None
        for n,(x,z,y) in enumerate(route):
            direction=None if n==0 else (x-route[n-1][0],z-route[n-1][1])
            next_direction=None if n+1==len(route) else (route[n+1][0]-x,route[n+1][1]-z)
            if n==0 or n+1==len(route) or direction!=next_direction or n%5==0:
                f.write(f"{x*STEP:.2f} {z*STEP:.2f} # floor {y:.2f}\n")
    first,last=route[0],route[-1]
    print(len(grid),"XY cells",len(route),"steps",first,last)
