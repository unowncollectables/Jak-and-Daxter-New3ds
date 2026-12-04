import struct, json, math, sys
sys.path.insert(0,'/home/hatch/workspace/jak-3ds-port/phase1/population')
from analyze import parse_bundle, build_grid, surfaces_at
from anchors import cluster, quat_rot
from merc_models import parse_j3dm
from collections import Counter

BUNDLE="/home/hatch/workspace/jak-3ds-port/phase1/shrub/village1-full-shrub-geo0.bin"
ACTORS="/home/hatch/workspace/research_notes/jak-deep/downloads/jak-project/decompiler_out/jak1/entities/village1-actors.json"
tris=parse_bundle(BUNDLE)
g,cell=build_grid(tris)
actors={a['lump']['name']:a for a in json.load(open(ACTORS))}
o=actors['oracle-1']
print("oracle bsphere:", o.get('bsphere'), "trans:", o['trans'])
ot=o['trans']
# nearest bundle verts to oracle trans
best=[]
for tri in tris:
    for p in tri:
        d=math.dist(p, ot[:3])
        best.append((d,p))
best.sort()
print("nearest bundle verts to oracle trans:", [(round(d,2), tuple(round(c,1) for c in p)) for d,p in best[:6]])
# verts within 6m of oracle trans: y histogram (the statue?)
near=[p for tri in tris for p in tri if abs(p[0]-ot[0])<6 and abs(p[2]-ot[2])<6]
ys=[p[1] for p in near]
print(f"verts within 6m xz of oracle: {len(near)}, y range {min(ys):.2f}..{max(ys):.2f}")
print("y histogram:", sorted(Counter(round(y) for y in ys).items()))
# support surfaces in r=2 disc around oracle
ss=[]
for dx in (-2,-1,0,1,2):
    for dz in (-2,-1,0,1,2):
        ss += surfaces_at(g,cell,ot[0]+dx*0.5,ot[2]+dz*0.5)
print("disc surfaces cluster:", [(round(c[0],2),c[1]) for c in cluster(ss,0.2)])
# sharkey surroundings
sh=actors['sharkey-12']['trans']
near2=[p for tri in tris for p in tri if abs(p[0]-sh[0])<20 and abs(p[2]-sh[2])<20]
print(f"verts within 20m xz of sharkey: {len(near2)}", ("y range %.2f..%.2f"%(min(p[1] for p in near2),max(p[1] for p in near2))) if near2 else "")
if near2:
    print("nearest sharkey vert dist:", round(min(math.dist(p,sh[:3]) for p in near2),2))
# ropebridge endpoints: local z<3 (start) and z>29 (end), standard vs conjugate quat
models=parse_j3dm('/home/hatch/workspace/jak-3ds-port/phase1/merc/village1-merc.j3dm')
vg={}
for tri in tris:
    for p in tri: vg.setdefault((round(p[0]),round(p[1]),round(p[2])),[]).append(p)
def near(p,r=0.75):
    for dx in (-1,0,1):
        for dy in (-1,0,1):
            for dz in (-1,0,1):
                for q in vg.get((round(p[0])+dx,round(p[1])+dy,round(p[2])+dz),[]):
                    if math.dist(q,p)<=r: return True
    return False
for name in ('ropebridge-4','ropebridge-5'):
    a=actors[name]; t=a['trans']; q=a['quat']
    for label,qq in (('standard',q),('conjugate',(-q[0],-q[1],-q[2],q[3]))):
        verts=models['ropebridge-32-lod0']
        ends=[p for p in verts if p[2]<3 or p[2]>29]
        placed=[tuple(quat_rot(qq,p)[i]+t[i] for i in range(3)) for p in ends]
        hits=sum(1 for p in placed if near(p))
        print(f"{name} {label}: endpoint verts {len(ends)}, within0.75m of bundle {hits} ({100*hits/len(ends):.0f}%)")
