import json, math, sys
sys.path.insert(0,'/home/hatch/workspace/jak-3ds-port/phase1/population')
from analyze import parse_bundle
from anchors import quat_rot
from merc_models import parse_j3dm
tris=parse_bundle("/home/hatch/workspace/jak-3ds-port/phase1/shrub/village1-full-shrub-geo0.bin")
verts=list({p for tri in tris for p in tri})
actors={a['lump']['name']:a for a in json.load(open("/home/hatch/workspace/research_notes/jak-deep/downloads/jak-project/decompiler_out/jak1/entities/village1-actors.json"))}
models=parse_j3dm('/home/hatch/workspace/jak-3ds-port/phase1/merc/village1-merc.j3dm')
import collections
grid=collections.defaultdict(list)
for p in verts: grid[(int(p[0]//2),int(p[1]//2),int(p[2]//2))].append(p)
def mindist(p):
    best=1e9
    cx,cy,cz=int(p[0]//2),int(p[1]//2),int(p[2]//2)
    for dx in (-1,0,1):
        for dy in (-1,0,1):
            for dz in (-1,0,1):
                for q in grid.get((cx+dx,cy+dy,cz+dz),[]):
                    d=math.dist(q,p)
                    if d<best: best=d
    return best
for name in ('ropebridge-4','ropebridge-5'):
    a=actors[name]; t=a['trans']; q=a['quat']
    for label,qq in (('standard',q),('conjugate',(-q[0],-q[1],-q[2],q[3]))):
        mv=models['ropebridge-32-lod0']
        placed=[tuple(quat_rot(qq,p)[i]+t[i] for i in range(3)) for p in mv]
        ds=[mindist(p) for p in placed]
        ends=[mindist(p) for p,lp in zip(placed,mv) if lp[2]<3 or lp[2]>29]
        ds.sort(); ends.sort()
        print(f"{name} {label}: all-verts median dist {ds[len(ds)//2]:.2f} p25 {ds[len(ds)//4]:.2f}; endpoints median {ends[len(ends)//2]:.2f} min {ends[0]:.2f}")
