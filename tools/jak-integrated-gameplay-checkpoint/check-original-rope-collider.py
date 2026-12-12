"""Check original board collisions through the authored pose chain, offline.

Not evidence of game-side collision. No use of render-mesh triangles.
"""
from argparse import ArgumentParser
import importlib.util
import json
from pathlib import Path
import re
import numpy as np

HERE=Path(__file__).resolve().parent

def sibling(name):
    s=importlib.util.spec_from_file_location(name,HERE/f'{name}.py')
    m=importlib.util.module_from_spec(s)
    s.loader.exec_module(m)
    return m

def board_mesh_ids(s):
    p=s.split('(define *ropebridge-tunings*',1)[1]
    p=p.split(':col-mesh-indexes',1)[1].split(':view-frustum-radius',1)[0]
    numbers=[int(x,16) for x in re.findall(r'#x([a-f0-9]+)\b',p)]
    if len(numbers)!=16 or len(set(numbers))!=1:raise ValueError("Expected original common board mesh")
    return numbers

def hits(tris,p):
    a=tris[:,0]; b=tris[:,1]-a; c=tris[:,2]-a
    det=b[:,0]*c[:,2]-b[:,2]*c[:,0]
    good=np.abs(det)>1e-10
    a,b,c,det=a[good],b[good],c[good],det[good]
    xy=p[:3]-a
    u=(xy[:,0]*c[:,2]-xy[:,2]*c[:,0])/det
    v=(b[:,0]*xy[:,2]-b[:,2]*xy[:,0])/det
    valid=(u>=-1e-6)&(v>=-1e-6)&(u+v<=1.000001)
    y=(a[:,1]+u*b[:,1]+v*c[:,1])[valid]
    return y

def check(dgo,actors,source):
    pose=sibling('bake-original-village-bridges')
    raw=sibling('inspect-original-rope-collider')
    digest,meshes=raw.read_colliders(dgo)
    board=board_mesh_ids(source)
    samples=pose.rest(source)
    chain=pose.joints(samples)[3:19]
    assert chain.shape==(16,4,4)
    placements=[a for a in actors if a.get("etype")=="ropebridge"
                and a["lump"].get("name") in pose.NAMES]
    assert len(placements)==2 and {a["lump"]["name"] for a in placements}==pose.NAMES
    for a in placements:
        r=pose.quaternion_matrix(a["quat"]); center=np.array(a["trans"][:3])
        assert a["lump"]["scale"]==[1,1,1,1] and not a["lump"].get("art-name")
        checks=[]
        for j,(mesh_idx,t) in enumerate(zip(board,chain)):
            _,joint,v,t0=meshes[mesh_idx]
            assert joint==-3 and len(t0)==24
            local=np.asarray(v)/4096
            local[:,3]=1
            off=np.array([0.,0.,16.])
            world=((local@t.T)[:,:3]-off)@r.T+center
            tri=world[np.asarray(t0)[:,:3]]
            middle=(t@np.array([0.,0.,1.,1.]))[:3]
            point=(middle-off) @ r.T+center
            side=(middle+np.array([5.,0.,0.])-off) @ r.T+center
            h=hits(tri,point)
            assert len(h)>=2 and abs(h.max()-point[1])<.6 and not len(hits(tri,side)),j
            checks.append(float(h.max()-point[1]))
        print(f'{a["lump"]["name"]}: {len(checks)} board centre floor checks, '
              f'{len(checks)} off-board negatives, '
              f'floor minus joint centre {min(checks):.4f} to {max(checks):.4f} m')
    print(f'{digest}: {len(board)*len(placements)*24} original transformed collision faces; offline only')

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    for k in ('archive','original_actors','ropebridge_source'):p.add_argument(k,type=Path)
    a=p.parse_args()
    check(a.archive,json.loads(a.original_actors.read_text()),a.ropebridge_source.read_text())
