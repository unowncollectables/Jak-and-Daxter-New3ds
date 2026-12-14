#!/usr/bin/env python3
"""Pack the genuine Training pond surface from two verified local OpenGOAL exports."""
import argparse
import hashlib
import json
from pathlib import Path
import re
from struct import pack
import subprocess
import sys

import numpy as np

NAME='water-anim-training-lake'
TARGET_NAME=NAME+'.j3dl'

def expand_strip(source):
    # The 3DS asset uses a forward strip with alternation and no normal-based
    # winding guess. Read the restarts from the original FR3, not the GLB.
    out=[]
    run=[]
    for k in source:
        if k == -1:
            run.clear()
            continue
        if k < 0:
            raise ValueError('invalid original strip index')
        run.append(k)
        if len(run) >= 3:
            a,b,c = run[-3:]
            out.extend((a,c,b) if len(run)%2==0 else (a,b,c))
    return out

def sha256(path):
    with path.open('rb') as fp:
        return hashlib.file_digest(fp,'sha256').hexdigest()

def index_pin(index, digest):
    raw=index.read_bytes()
    if hashlib.sha256(raw).hexdigest()!=digest:
        raise ValueError('unexpected input checklist')
    [row]=[r for r in json.loads(raw)['files'] if r['src']==TARGET_NAME]
    if row['size']!=115382 or not re.fullmatch('[0-9a-f]{64}',row['sha256']):
        raise ValueError('invalid expected lake pin')
    return row['size'],row['sha256']

def lake_from_local(bg, strips):
    mesh,=bg.g['meshes']
    if mesh['name'] != NAME+'-lod0':
        raise ValueError('not the original Training lake mesh')
    p,=mesh['primitives']
    if p['mode']!=4 or len(strips)!=2272:
        raise ValueError('unexpected native pond mesh topology')
    a=p['attributes']
    tri=bg.array(p['indices']).ravel()
    if len(tri)!=4560:
        raise ValueError('unexpected original triangle count')
    ids=np.unique(tri)
    raw=expand_strip(strips)
    if (len(raw)!=4560 or len(ids)!=1271 or not np.array_equal(
            np.sort(tri.reshape(-1,3),axis=1),np.sort(np.asarray(raw).reshape(-1,3),axis=1))):
        raise ValueError('FR3 and GLB did not describe the same original triangles')
    native=np.searchsorted(ids,raw).astype('<u2')
    mesh=np.concatenate([bg.array(a[k])[ids,:n] for k,n in (
                    ('POSITION',3),('TEXCOORD_0',2),('COLOR_0',3))],axis=1).astype('<f4')
    if mesh.shape!=(1271,8) or not np.isfinite(mesh).all() or np.count_nonzero(mesh[:,1]):
        raise ValueError('unexpected Training pond geometry')
    mesh[:,5:]=np.rint(mesh[:,5:]*255.0)/np.float32(256)
    tid,mode,_=bg.material(p['material'])
    if mode!='BLEND' or bg.g['images'][tid]['name']!='cv-water':
        raise ValueError('unexpected original lake material')
    return (pack('<4sII',b'J3DL',3,1)+bg.texture(tid,128)+
            pack('<4I',1,len(mesh),len(native),1)+mesh.tobytes()+native.tobytes()+
            pack('<4I',0,len(native),0,0))

def main():
    p=argparse.ArgumentParser(description=__doc__)
    for name in ('training_fr3','lake_glb','topology_reader','source_checkpoint',
                 'private_asset_index','output'):
        p.add_argument(name,type=Path)
    for name in ('fr3','glb','index'):
        p.add_argument('--'+name+'-sha256',required=True)
    p.add_argument('--check-only',action='store_true')
    a=p.parse_args()
    for f,d in ((a.training_fr3,a.fr3_sha256),(a.lake_glb,a.glb_sha256)):
        if sha256(f)!=d:
            p.error('expected matching locally extracted files')
    expected=index_pin(a.private_asset_index,a.index_sha256)
    sys.path.insert(0,str(a.source_checkpoint/'source-authored-geyser-background'))
    from pack_village_sector import Background
    text=subprocess.check_output([str(a.topology_reader.resolve(strict=True)), str(a.training_fr3)],
                                 text=True,timeout=30)
    strips=[int(x) for x in text.split()]
    blob=lake_from_local(Background(a.lake_glb),strips)
    exact=(len(blob),hashlib.sha256(blob).hexdigest())
    if exact!=expected:
        p.error('the rebuilt camera-independent pond surface differed from its expected bytes')
    if not a.check_only:
        with a.output.open('xb') as fp:
            fp.write(blob)
    print(json.dumps({'private_file':TARGET_NAME,'size':exact[0],'sha256':exact[1],
                      'wrote_original_game_data':not a.check_only},indent=2))

if __name__=='__main__':
    main()
