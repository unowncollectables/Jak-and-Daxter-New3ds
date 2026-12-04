import struct, json, math
def parse_j3dm(path):
    data=open(path,'rb').read(); off=0
    magic,version,nmodels=struct.unpack_from('<4sII',data,off); off+=12
    models={}
    for mi in range(nmodels):
        (nl,)=struct.unpack_from('<H',data,off); off+=2
        name=data[off:off+nl].decode(); off+=nl
        max_bones,vc,ic,dc=struct.unpack_from('<IIII',data,off); off+=16
        verts=[]
        for i in range(vc):
            vals=struct.unpack_from('<3f3f2f4B3Bx3f',data,off); off+=52
            verts.append(vals[0:3])
        off+=ic*2+dc*20
        models[name]=verts
    return models
if __name__=='__main__':
    m=parse_j3dm('/home/hatch/workspace/jak-3ds-port/phase1/merc/village1-merc.j3dm')
    for name in ['sage-lod0','assistant-lod0','evilplant-lod0','explorer-lod0','farmer-lod0','oracle-lod0','sharkey-lod0','yakow-lod0','fishermans-boat-lod0','mayorgears-geo','windmill-sail-lod0','ropebridge-32-lod0','warpgate-lod0','sagesail-lod0']:
        v=m.get(name)
        if v is None: print(name,"MISSING"); continue
        xs=[p[0] for p in v]; ys=[p[1] for p in v]; zs=[p[2] for p in v]
        print(f"{name:24s} verts={len(v):5d} bbox x[{min(xs):8.3f},{max(xs):8.3f}] y[{min(ys):8.3f},{max(ys):8.3f}] z[{min(zs):8.3f},{max(zs):8.3f}]")
    # game merc (Jak/Daxter)
    g=parse_j3dm('/home/hatch/workspace/jak-3ds-port/phase1/merc/game-merc.j3dm')
    for name,verts in g.items():
        if 'eichar' in name or 'sidekick' in name:
            ys=[p[1] for p in verts]
            print(f"GAME {name:24s} verts={len(verts):5d} ymin={min(ys):.3f} ymax={max(ys):.3f}")
