import struct, json, math, sys
from collections import Counter

BUNDLE="/home/hatch/workspace/jak-3ds-port/phase1/shrub/village1-full-shrub-geo0.bin"
ACTORS="/home/hatch/workspace/research_notes/jak-deep/downloads/jak-project/decompiler_out/jak1/entities/village1-actors.json"

def parse_bundle(path):
    d=open(path,'rb').read()
    assert d[:4]==b'J3DL'
    ver,ntex=struct.unpack_from('<II',d,4)
    off=12
    for t in range(ntex):
        tb,=struct.unpack_from('<I',d,off+6); off+=10+tb
    nch,=struct.unpack_from('<I',d,off); off+=4
    tris=[]  # (ax,ay,az,bx,by,bz,cx,cy,cz)
    for c in range(nch):
        nv,ni,nd=struct.unpack_from('<III',d,off); off+=12
        v=struct.unpack_from('<%df'%(nv*8),d,off); off+=nv*32
        idx=struct.unpack_from('<%dH'%ni,d,off); off+=ni*2+nd*16
        P=[(v[i*8],v[i*8+1],v[i*8+2]) for i in range(nv)]
        for i in range(0,ni-2,3):
            tris.append((P[idx[i]],P[idx[i+1]],P[idx[i+2]]))
    return tris

def surf_y_at(tri, x, z):
    (ax,ay,az),(bx,by,bz),(cx,cy,cz)=tri
    d=(bz-cz)*(ax-cx)+(cx-bx)*(az-cz)
    if abs(d)<1e-12: return None
    w1=((bz-cz)*(x-cx)+(cx-bx)*(z-cz))/d
    w2=((cz-az)*(x-cx)+(ax-cx)*(z-cz))/d
    w3=1-w1-w2
    if w1<-1e-6 or w2<-1e-6 or w3<-1e-6: return None
    return w1*ay+w2*by+w3*cy

def build_grid(tris, cell=4.0):
    g={}
    for t in tris:
        xs=[p[0] for p in t]; zs=[p[2] for p in t]
        for gx in range(int(math.floor(min(xs)/cell)), int(math.floor(max(xs)/cell))+1):
            for gz in range(int(math.floor(min(zs)/cell)), int(math.floor(max(zs)/cell))+1):
                g.setdefault((gx,gz),[]).append(t)
    return g,cell

def surfaces_at(g, cell, x, z, horiz=0.7):
    out=[]
    for gx in range(int(math.floor((x-1)/cell)), int(math.floor((x+1)/cell))+1):
        for gz in range(int(math.floor((z-1)/cell)), int(math.floor((z+1)/cell))+1):
            for t in g.get((gx,gz),[]):
                (ax,ay,az),(bx,by,bz),(cx,cy,cz)=t
                ux,uy,uz=bx-ax,by-ay,bz-az; vx,vy,vz=cx-ax,cy-ay,cz-az
                nx,ny,nz=uy*vz-uz*vy, uz*vx-ux*vz, ux*vy-uy*vx
                L=math.sqrt(nx*nx+ny*ny+nz*nz)
                if L==0: continue
                if abs(ny)/L < horiz: continue
                y=surf_y_at(t,x,z)
                if y is not None: out.append(y)
    return out

def ground_probe(g, cell, x, z):
    """Lane B method: 9x9 grid over r=0.5 disc, dominant cluster (hist peak +-0.1)."""
    ys=[]
    for i in range(9):
        for j in range(9):
            px=x+(i-4)*0.125; pz=z+(j-4)*0.125
            if (px-x)**2+(pz-z)**2>0.25+1e-9: continue
            ss=surfaces_at(g,cell,px,pz)
            if ss: ys.append(max(ss))  # topmost horizontal surface at sample
    if not ys: return None,0,0
    hist=Counter(round(y*10) for y in ys)
    peak=hist.most_common(1)[0][0]/10.0
    cl=[y for y in ys if abs(y-peak)<=0.1]
    return sum(cl)/len(cl), (max(cl)-min(cl)) if cl else 0, len(cl)

if __name__=='__main__':
    tris=parse_bundle(BUNDLE)
    print("bundle tris:",len(tris))
    g,cell=build_grid(tris)
    actors=json.load(open(ACTORS))
    print("actors:",len(actors))
    # density map of actors
    xs=[a['trans'][0] for a in actors]; zs=[a['trans'][2] for a in actors]
    print("actor x range",min(xs),max(xs),"z range",min(zs),max(zs))
    for a in actors:
        t=a['trans']
        gy,spread,n=ground_probe(g,cell,t[0],t[2])
        print(f"{a['lump']['name']:28s} etype={a['etype']:20s} trans=({t[0]:8.2f},{t[1]:7.2f},{t[2]:8.2f}) ground={gy if gy is None else round(gy,3)} spread={spread:.3f} n={n} dy={(t[1]-gy) if gy is not None else None}")
