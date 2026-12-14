#!/usr/bin/env python3
"""Rebuild the port's private authored swim render bank from the local PS2 disc."""
from pathlib import Path
from struct import pack
from hashlib import sha256
from importlib.util import module_from_spec, spec_from_file_location
from argparse import ArgumentParser
import sys

S=Path(__file__).resolve().parent
def module(name,p):
    spec=spec_from_file_location(name,p)
    obj=module_from_spec(spec)
    spec.loader.exec_module(obj)
    return obj

def build(game,annotations,rigfile,sources):
    common=module('jak_original_motion',S/'rebuild-jak-hero-motion.py')
    exact=module('jak_exact_joint_stream',S/'decode-original-hero-joint-data.py')
    src=sources/'source-authored-misty-cinematics'
    sys.path[:0]=[str(src),str(sources/'source-authored-geyser-background')]
    rig=module('jak_original_hero_rig',src/'port-original-opening-cast.py')
    from pack_village_sector import Background
    original=common.original_art_objects(game.read_bytes())['eichar']
    decoded,kinds,_=exact.load_annotation(annotations.read_text(),pack('<4I',0xffffffff,16,2,0)+original)
    expected={'eichar-swim-'+s for s in ('stance','walk','walk-to-down','down','down-to-up','up','up-to-stance','jump')}
    tracks={}
    for at,type_name in kinds.items():
        if type_name!='art-joint-anim':continue
        p=at+4
        name=exact.read_string(decoded,kinds,exact.word(decoded,p+4))
        if name in expected:
            if name in tracks:raise ValueError('duplicate original swim clip')
            tr=exact.unpack_hero_clip(decoded,kinds,p)
            if tr['master']!='eichar' or tr['name']!=name:raise ValueError('incorrect original art group')
            tracks[name]=tr
    if set(tracks)!=expected:raise ValueError('missing original swim clip')
    return common.encode('eichar',rig.read_rig(Background(rigfile),'eichar-lod0'),tracks,exact)

if __name__=='__main__':
    if not __debug__:sys.exit('Original decoder requires assertions; do not run Python with -O.')
    p=ArgumentParser(description=__doc__)
    for f in ('game_cgo','eichar_annotation','eichar_rig','source_checkpoint','output'):p.add_argument(f,type=Path)
    a=p.parse_args()
    blob=build(a.game_cgo,a.eichar_annotation,a.eichar_rig,a.source_checkpoint)
    with a.output.open('xb') as f:f.write(blob)
    print(len(blob),sha256(blob).hexdigest())
