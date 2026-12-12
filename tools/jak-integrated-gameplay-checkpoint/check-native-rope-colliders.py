"""Classify read-only Azahar diagnostics from a stock Sandover continue.

Mesh admission is not the same as usable collision or a traversed bridge.
"""
from argparse import ArgumentParser
from math import isfinite
from pathlib import Path
from struct import pack,unpack
import re

TAG=0x113da0
FALSE=0x1000

def f32(n):
    return unpack('<f',pack('<I',n))[0]

def view(text):
    rows={}
    for j,tag,words in re.findall(r'^QA ROPE PRIM i=(\d+) tag=([0-9a-f]+) words ([^\r\n]+)',text,re.M):
        n=int(j)
        v={int(k,16):int(x,16) for k,x in re.findall(r'([0-9a-f]+):([0-9a-f]+)',words)}
        rows[n]=(int(tag,16),v)
    if not rows:return 'no-board-primitives'
    if sorted(rows)!=list(range(16)):return 'incomplete'
    meshes=set()
    bad=[]
    for n,(tag,v) in rows.items():
        if tag!=TAG or v[4]!=n or v[8]&255!=4+n or v[0x48]!=3:
            return 'not-authored-rope-layout'
        meshes.add(v[0x44])
        coords=[f32(v[k])/4096 for k in (12,16,20)]
        if any(not isfinite(x) for x in coords):bad.append(n)
    if len(meshes)!=1:return 'inconsistent-mesh-links'
    mesh=next(iter(meshes))
    if mesh in (0,FALSE):return 'mesh-unbound'
    if not 0x10000<mesh<0x3fff000:return 'unexpected-mesh-pointer'
    if bad:return f'mesh-bound-world-nonfinite-{len(bad)}'
    if any(not any(v[k] for k in (12,16,20)) for _,v in rows.values()):
        return 'mesh-bound-uninitialized-world-centers'
    return 'mesh-and-world-centers-present'

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    p.add_argument('log',type=Path)
    p.add_argument('--expect')
    a=p.parse_args()
    result=view(a.log.read_text(errors='replace'))
    print(result)
    if a.expect and a.expect!=result:raise SystemExit(1)
