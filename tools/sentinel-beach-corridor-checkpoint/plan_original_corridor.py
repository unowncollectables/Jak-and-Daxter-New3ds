"""Plan original TFrag terrain waypoints for native QA without writing runtime position."""
from pathlib import Path
import sys,heapq,numpy as np
from pack_village_sector import Background,meshes
xs=np.arange(-148,-94,1.);zs=np.arange(-205,-46,1.)
heights=np.full((len(zs),len(xs)),np.nan)
bounds=np.array([[xs[0],-15,zs[0]],[xs[-1],29,zs[-1]]])
for p,roots in ((sys.argv[1],{'tfrag-normal','tfrag-dirt'}),(sys.argv[2],{'beach-tfrag-normal'})):
    g,_=meshes(Background(Path(p)),roots,bounds)
    for group in g.values():
        for v,i in group:
            for a,b,c in v[i.reshape(-1,3),:3]:
                ix=np.where((xs>=min(a[0],b[0],c[0]))&(xs<=max(a[0],b[0],c[0])))[0]
                iz=np.where((zs>=min(a[2],b[2],c[2]))&(zs<=max(a[2],b[2],c[2])))[0]
                det=(b[0]-a[0])*(c[2]-a[2])-(b[2]-a[2])*(c[0]-a[0])
                if not len(ix) or not len(iz) or abs(det)<1e-8:continue
                dx=xs[ix][None,:]-a[0]; dz=zs[iz][:,None]-a[2]
                u=(dx*(c[2]-a[2])-dz*(c[0]-a[0]))/det
                w=(dz*(b[0]-a[0])-dx*(b[2]-a[2]))/det
                ok=(u>=-1e-6)&(w>=-1e-6)&(u+w<=1+1e-6)
                h=np.where(ok,a[1]+u*(b[1]-a[1])+w*(c[1]-a[1]),np.nan)
                heights[np.ix_(iz,ix)]=np.fmax(heights[np.ix_(iz,ix)],h)
start=(int(-55-zs[0]),int(-123-xs[0])); goal=(int(-200-zs[0]),int(-111-xs[0]))
moves=[(i,j) for i in [-1,0,1] for j in [-1,0,1] if i or j]
best={start:0.}; previous={}; work=[(0.,start)]
while work:
    cost,s=heapq.heappop(work)
    if s==goal:break
    if cost!=best[s]:continue
    for i,j in moves:
        t=s[0]+i,s[1]+j
        if not (0<=t[0]<len(zs) and 0<=t[1]<len(xs)):continue
        h=heights[t]; old=heights[s]
        slope=abs(h-old)/np.hypot(i,j)
        if not 0.35<h<26 or not slope<.87:continue
        margin=sum(np.isfinite(heights[u]) and .25<heights[u] and abs(heights[u]-h)<1.4
                   for k,l in moves if (u:=(t[0]+k,t[1]+l)) and 0<=u[0]<len(zs) and 0<=u[1]<len(xs))
        cc=cost+np.hypot(i,j)*(1+1.1*slope+.14*(8-margin))
        if cc<best.get(t,float('inf')):
            best[t]=cc;previous[t]=s;heapq.heappush(work,(cc,t))
path=[]
if goal in best:
    n=goal
else:
    n=min(best,key=lambda n: np.hypot(n[0]-goal[0],n[1]-goal[1]))
    print('No route to exact goal. Using nearest connected stable terrain cell.',file=sys.stderr)
while n!=start:
    path.append(n);n=previous[n]
path=list(reversed(path))
for i,(z,x) in enumerate(path):
    if (i+1)%5==0 or i==len(path)-1:print(f'{xs[x]:.2f} {zs[z]:.2f} # floor y={heights[z,x]:.2f}')
