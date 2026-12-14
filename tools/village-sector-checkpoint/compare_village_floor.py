"""Read-only floor-height cross-check against original exported collision triangles."""
from argparse import ArgumentParser
from pathlib import Path
import re
import numpy as np

def read_obj(path):
    vert=[];tri=[]
    for line in path.open():
        fields=line.split()
        if fields[:1]==['v']:
            vert.append(tuple(map(float,fields[1:4])))
        elif fields[:1]==['f']:
            assert len(fields)==4
            tri.append(tuple(int(x.partition('/')[0])-1 for x in fields[1:]))
    vert=np.array(vert); tri=np.array(tri)
    assert np.isfinite(vert).all() and tri.ndim==2
    assert tri.min()>=0 and tri.max()<len(vert)
    return vert[tri]

def ray(tri,x,y,z):
    a=tri[:,0,:]; b=tri[:,1,:]-a; c=tri[:,2,:]-a
    det=b[:,0]*c[:,2]-b[:,2]*c[:,0]
    good=np.abs(det)>1e-9
    a,b,c,det=a[good],b[good],c[good],det[good]
    u=((x-a[:,0])*c[:,2]-(z-a[:,2])*c[:,0])/det
    v=(b[:,0]*(z-a[:,2])-b[:,2]*(x-a[:,0]))/det
    keep=(u>=-1e-6)&(v>=-1e-6)&(u+v<=1.000001)
    height=a[keep,1]+u[keep]*b[keep,1]+v[keep]*c[keep,1]
    below=height[height<=y+.3]
    return sorted({round(float(n),4) for n in below},reverse=True)

def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument('obj',type=Path)
    p.add_argument('--route-log',type=Path)
    p.add_argument('--point',nargs=3,type=float,action='append',default=[])
    a=p.parse_args()
    m=read_obj(a.obj)
    pts=[('point',v) for v in a.point]
    if a.route_log:
        for l in a.route_log.read_text().splitlines():
            match=re.search(r'^SANDOVER ROUTE (.+) frame=\d+ XYZ=\(([^)]+)\)',l)
            if match: pts.append((match[1],list(map(float,match[2].split(',')))))
    print(f'Original collision triangles: {len(m)}')
    for label,(x,y,z) in pts:
        f=ray(m,x,y,z)
        print(f'{label}: X={x:.3f}, native Y={y:.3f}, Z={z:.3f}, nearest original floor candidates {f[:3]}, delta {y-f[0]:.3f} m' if f else
              f'{label}: X={x:.3f}, native Y={y:.3f}, Z={z:.3f}; no source collision floor below')
if __name__=='__main__': main()
