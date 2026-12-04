import struct, json, math, sys
sys.path.insert(0,'/home/hatch/workspace/jak-3ds-port/phase1/population')
from analyze import parse_bundle, build_grid, surfaces_at
from merc_models import parse_j3dm
from collections import Counter

BUNDLE="/home/hatch/workspace/jak-3ds-port/phase1/shrub/village1-full-shrub-geo0.bin"
ACTORS="/home/hatch/workspace/research_notes/jak-deep/downloads/jak-project/decompiler_out/jak1/entities/village1-actors.json"

def cluster(vals, tol=0.15):
    vals=sorted(vals); out=[]
    for v in vals:
        if out and v-out[-1][-1]<=tol: out[-1].append(v)
        else: out.append([v])
    return [(sum(c)/len(c), len(c)) for c in out]

def quat_rot(q, p):
    x,y,z,w=q
    # standard right-handed rotation matrix from quat
    R=[[1-2*(y*y+z*z), 2*(x*y-z*w), 2*(x*z+y*w)],
       [2*(x*y+z*w), 1-2*(x*x+z*z), 2*(y*z-x*w)],
       [2*(x*z-y*w), 2*(y*z+x*w), 1-2*(x*x+y*y)]]
    return tuple(sum(R[i][j]*p[j] for j in range(3)) for i in range(3))

def yaw_of(q):
    f=quat_rot(q,(0,0,1))
    return math.atan2(f[0],f[2]), f

if __name__=='__main__':
    tris=parse_bundle(BUNDLE)
    g,cell=build_grid(tris)
    actors={a['lump']['name']:a for a in json.load(open(ACTORS))}
    targets=['sage-23','assistant-11','evilplant-2','explorer-4','farmer-3','oracle-1','sharkey-12',
             'yakow-8','yakow-9','yakow-10','yakow-11','yakow-12','warpgate-2','windmill-sail-4',
             'mayorgears-10','mayorgears-11','mayorgears-12','ropebridge-4','ropebridge-5','sagesail-6','fishermans-boat-2']
    for name in targets:
        a=actors[name]; t=a['trans']; q=a['quat']
        ss=surfaces_at(g,cell,t[0],t[2])
        cl=cluster(ss)
        sup=[c for c in cl if c[0]<=t[1]+0.05]
        support=max(sup, key=lambda c:c[0]) if sup else None
        yaw,f=yaw_of(q)
        print(f"{name:18s} trans=({t[0]:8.2f},{t[1]:6.2f},{t[2]:8.2f}) yaw={yaw:+.4f} fwd=({f[0]:+.3f},{f[1]:+.3f},{f[2]:+.3f})")
        print(f"   surfaces@{len(ss)}: {[(round(c[0],2),c[1]) for c in cl]}")
        if support: print(f"   SUPPORT={support[0]:.3f} (n={support[1]}) err trans_y-support={t[1]-support[0]:+.3f}")
        else: print("   SUPPORT=NONE below trans_y")
    # ---- prop model overlap with bundle verts
    # bundle vert grid
    vg={}
    for tri in tris:
        for p in tri:
            key=(round(p[0]),round(p[1]),round(p[2]))
            vg.setdefault(key,[]).append(p)
    def near_bundle(p, r=0.6):
        import itertools
        for dx in (-1,0,1):
            for dy in (-1,0,1):
                for dz in (-1,0,1):
                    for q in vg.get((round(p[0])+dx,round(p[1])+dy,round(p[2])+dz),[]):
                        if (q[0]-p[0])**2+(q[1]-p[1])**2+(q[2]-p[2])**2 <= r*r: return True
        return False
    models=parse_j3dm('/home/hatch/workspace/jak-3ds-port/phase1/merc/village1-merc.j3dm')
    propmap={'fishermans-boat-2':'fishermans-boat-lod0','mayorgears-10':'mayorgears-geo','mayorgears-11':'mayorgears-geo','mayorgears-12':'mayorgears-geo',
             'windmill-sail-4':'windmill-sail-lod0','ropebridge-4':'ropebridge-32-lod0','ropebridge-5':'ropebridge-32-lod0','sagesail-6':'sagesail-lod0'}
    for an,mn in propmap.items():
        a=actors[an]; t=a['trans']; q=a['quat']
        verts=models[mn]
        step=max(1,len(verts)//800)
        sample=verts[::step]
        placed=[tuple(quat_rot(q,p)[i]+t[i] for i in range(3)) for p in sample]
        hits=sum(1 for p in placed if near_bundle(p))
        xs=[p[0] for p in placed]; ys=[p[1] for p in placed]; zs=[p[2] for p in placed]
        print(f"PROP {an:18s} model={mn:22s} sampled={len(sample)} within0.6m_of_bundle={hits} ({100*hits/len(sample):.0f}%) placed bbox x[{min(xs):.1f},{max(xs):.1f}] y[{min(ys):.1f},{max(ys):.1f}] z[{min(zs):.1f},{max(zs):.1f}]")
