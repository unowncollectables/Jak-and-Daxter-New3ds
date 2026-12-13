#!/usr/bin/env python3
"""Convert privately extracted North American Jak 1 training pontoon assets."""
import argparse
from hashlib import sha256
from pathlib import Path
import runpy
from pack_village_sector import Background

MODEL='pontoonfive-lod0'
MODEL_SHA='8b6ef01f5d4236110ae20e20e46bdb2a1a2e721a5ff6d06037db4ebf32377303'
ART_SHA='de3fd2758af0cc88f8a531d2706cb68e21a9fc784ad41d92ddef644d3d7b2786'

def extract(model,art,annotation,cast_tools,inspect_tools,output):
    if sha256(model.read_bytes()).hexdigest()!=MODEL_SHA:
        raise ValueError('Unexpected original pontoon GLB revision')
    raw=art.read_bytes()
    if sha256(raw).hexdigest()!=ART_SHA:
        raise ValueError('Unexpected original pontoon art-group revision')
    cast=runpy.run_path(cast_tools)
    old_header="    offset=word(chunk,4)\n    assert unpack(chunk,0,'III')[::2]==(0xffffffff,2)"
    new_header="""    version=word(chunk,8)
    assert unpack(chunk,0,'III')[::2] in {(0xffffffff,2),(0xffffffff,4)}
    offset=16 if version==4 else word(chunk,4)"""
    old_anim="    assert name==master+'-'+SCENE and speed==0.5 and step>0"
    new_anim="    assert name=='pontoonfive-idle' and master=='pontoonfive' and base==0 and speed==1 and step==1"
    glue=inspect_tools.read_text()
    if glue.count(old_header)!=1 or glue.count(old_anim)!=1:
        raise ValueError('Animation verifier revision does not match')
    glue=glue.replace(old_header,new_header).replace(old_anim,new_anim)
    inspect={'__name__':'original_pontoon_inspect','__file__':str(inspect_tools)}
    exec(compile(glue,str(inspect_tools),'exec'),inspect)
    inspect['SCENE']='idle'
    data,kinds,_=inspect['load_annotation'](annotation.read_text(),raw)
    address,=(addr+4 for addr,kind in kinds.items() if kind=='art-joint-anim')
    clip=inspect['unpack_clip'](data,kinds,address)
    if clip['nf']!=1 or len(clip['joints'])!=3:
        raise ValueError('Unexpected original animation span')
    bg=Background(model)
    dm,dl,verts,indices,draws=cast['read_model'](bg,MODEL)
    if (verts,indices,draws)!=(620,1116,4):
        raise ValueError('Unexpected original mesh shape')
    da=inspect['emit_j3da'](clip,cast['read_rig'](bg,MODEL))
    output.mkdir(exist_ok=False)
    for ext,blob in [('j3dm',dm),('j3dl',dl),('j3da',da)]:
        path=output/(MODEL+'.'+ext)
        path.write_bytes(blob)
        print(ext,len(blob),sha256(blob).hexdigest())

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    for name in ('model','art','annotation','cast_tools','inspect_tools','output'):
        parser.add_argument(name,type=Path)
    extract(**vars(parser.parse_args()))
