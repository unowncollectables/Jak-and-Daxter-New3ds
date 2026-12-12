#!/usr/bin/env python3
"""Build one private Geyser Rock scene from the port's authenticated original layers."""
from argparse import ArgumentParser
import json
from hashlib import sha256
from pathlib import Path
from struct import pack
import numpy as np
from live_ocean_archive import decode

def select(v,i,d,old_start=0):
    out=[]
    for off,count,tex,flags in d[old_start:]:
        if count%3:raise ValueError('bad original draw width')
        out.append((v,i[off:off+count].reshape(-1,3),tex,flags))
    return out

def make(sky,terrain,scenery,walls,lake,actors):
    table=[]
    baked=[]
    # Use originally separate sky and cloud groups; no alternate terrain
    # from the old preview overlaps the canonical gameplay TFrag.
    tt,sv,si,sdraw=decode(sky)
    if len(sdraw)<4 or [d[1] for d in sdraw[:3]]!=[12,54,54]:
        raise ValueError('expected original sky fan and two cloud layers')
    all_layers=[(tt,select(sv,si,sdraw[:3]))]
    for data in (terrain,scenery,*walls):
        tex,v,i,d=decode(data)
        all_layers.append((tex,select(v,i,d)))
    authored=[a for a in actors if a.get("etype")=="training-water"]
    if len(authored)!=1 or authored[0].get("aid")!=20816:
        raise ValueError("expected the authored Geyser Rock lake actor")
    o=authored[0]
    xyz=np.asarray(o["trans"][:3],dtype="<f4")
    if o["quat"]!=[0.,0.,0.,1.] or float(xyz[1])*4096!=o["lump"]["water-height"][0]:
        raise ValueError("lake's original authored placement is not supported")
    lake_textures,lv,li,ld=decode(lake)
    if len(ld)!=1 or ld[0][1]!=4560 or not np.all(lv[:,1]==0):
        raise ValueError("expected the exact original lake surface")
    shifted=lv.copy()
    shifted[:,:3]+=xyz
    all_layers.append((lake_textures,select(shifted,li,ld)))
    for texs,runs in all_layers:
        vlist,ilist,draws=[],[],[]
        nv=ni=0
        for v,tri,t,flags in runs:
            if not len(tri) or t>=len(texs) or t<-1:
                raise ValueError('invalid authored draw reference')
            if t>=0:
                raw=texs[t]
                if raw in table: t=table.index(raw)
                else:t=len(table);table.append(raw)
            ui,inv=np.unique(tri,return_inverse=True)
            if nv+len(ui)>60000 or ni+len(tri)*3>360000:
                raise ValueError('a source layer would exceed the GPU chunk budget')
            block=v[ui].astype('<f4',copy=False)
            idx=(inv.ravel()+nv).astype('<u2')
            if not np.all(block[idx-nv]==v[tri.ravel()]):
                raise ValueError('original indexed coordinates or material coordinates were modified')
            vlist.append(block.tobytes())
            ilist.append(idx.tobytes())
            draws.append(pack('<IIiI',ni,len(idx),t,flags))
            nv+=len(block);ni+=len(idx)
        baked.append(pack('<III',nv,ni,len(draws))+b''.join(vlist+ilist+draws))
        print('Original layer',len(baked),':',nv,'vertices,',ni//3,'faces,',len(draws),'draws')
    if len(baked)!=7 or not 0<len(table)<=128 or sum(len(t)-10 for t in table)>8*1024**2:
        raise ValueError('invalid Geyser Rock layer or texture budget')
    print('Original texture slots',len(table))
    return pack('<4sII',b'J3DL',3,len(table))+b''.join(table)+pack('<I',len(baked))+b''.join(baked)

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    for k in ('sky','terrain','scenery','wall0','wall1','wall2','lake','actors','output'):p.add_argument(k,type=Path)
    a=p.parse_args()
    data=make(a.sky.read_bytes(),a.terrain.read_bytes(),a.scenery.read_bytes(),
              [x.read_bytes() for x in (a.wall0,a.wall1,a.wall2)],
              a.lake.read_bytes(),json.loads(a.actors.read_text()))
    with a.output.open('xb') as f:f.write(data)
    print(len(data),sha256(data).hexdigest())
