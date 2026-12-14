#!/usr/bin/env python3
"""Recover the original Training iris door model, materials and six pose keys."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
import runpy,re
from struct import unpack_from
from pack_village_sector import Background

def load_tools(cast_path,inspect_path):
    n=runpy.run_path(cast_path)
    p=Path(inspect_path)
    s=p.read_text()
    start="    offset=word(chunk,4)\n    assert unpack(chunk,0,'III')[::2]==(0xffffffff,2)"
    assert s.count(start)==1
    s=s.replace(start,"    version=word(chunk,8)\n    assert unpack(chunk,0,'III')[::2] in {(0xffffffff,2),(0xffffffff,4)}\n    offset=16 if version==4 else word(chunk,4)")
    a="    assert name==master+'-'+SCENE and speed==0.5 and step>0"
    assert s.count(a)==1
    s=s.replace(a,"    assert name=='jng-iris-door-idle' and master=='jng-iris-door' and abs(speed-.25)<.000001 and base==0 and step==4")
    m={'__name__':'verified_door_inspect','__file__':str(p)}
    exec(compile(s,str(p),'exec'),m)
    m['SCENE']='idle'
    return n,m

def extract(model,door_obj,annot,cast_path,inspect_path,out):
    cast,math=load_tools(cast_path,inspect_path)
    r=Background(model)
    name='jng-iris-door-lod0'
    rig=cast['read_rig'](r,name)
    dm,dl,nv,ni,nd=cast['read_model'](r,name)
    raw=door_obj.read_bytes()
    data,kinds,_=math['load_annotation'](annot.read_text(),raw)
    ptr,=(a+4 for a,b in kinds.items() if b=='art-joint-anim')
    clip=math['unpack_clip'](data,kinds,ptr)
    assert clip['nf']==6 and len(clip['joints'])==11 and clip['step']==4
    assert any(a!=b for a,b in zip(clip['data'][0],clip['data'][-1]))
    da=math['emit_j3da'](clip,rig)
    out.mkdir(exist_ok=False)
    for ext,payload in [('j3dm',dm),('j3dl',dl),('j3da',da)]:
        (out/(name+'.'+ext)).write_bytes(payload)
    print('Original iris geometry:',nv,ni//3,nd,'draws')
    print('Original eye door pose keys:',clip['nf'],'at original native spacing',clip['step'])
    print('Original door clip SHA:',sha256(da).hexdigest())
if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    for k in ('model','door_obj','annotation','cast_tools','inspect_tools','output'):p.add_argument(k,type=Path)
    a=p.parse_args()
    extract(a.model,a.door_obj,a.annotation,a.cast_tools,a.inspect_tools,a.output)
