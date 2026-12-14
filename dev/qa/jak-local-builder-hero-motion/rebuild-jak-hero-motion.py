#!/usr/bin/env python3
"""Rebuild the checked Jak/Daxter gameplay pose bundles from local originals."""
from argparse import ArgumentParser
from hashlib import sha256
from importlib.util import module_from_spec, spec_from_file_location
import json
from pathlib import Path
import re
from struct import pack, unpack_from
import sys

HEROES={'eichar':(83,203131),'sidekick':(49,120135)}
CLIPS=('jump-loop','run','stance-loop','walk')
HERE=Path(__file__).resolve().parent

def file_name(hero):
    return hero+'-lod0.j3da'

def module(label,path):
    spec=spec_from_file_location(label,path)
    m=module_from_spec(spec)
    spec.loader.exec_module(m)
    return m

def original_art_objects(data):
    if len(data)<64 or data[4:64].split(b'\0',1)[0].upper().split(b'.')[0]!=b'GAME':
        raise ValueError('expected the original local GAME.CGO container')
    count,=unpack_from('<I',data)
    if not 0<count<4096:
        raise ValueError('unexpected original member count')
    at=64; out={}
    for _ in range(count):
        if at+64>len(data):
            raise ValueError('truncated original object container')
        n,=unpack_from('<I',data,at)
        name=data[at+4:at+64].split(b'\0',1)[0].decode('ascii')
        begin=at+64; at=begin+((n+15)&~15)
        if at>len(data):
            raise ValueError('truncated original member record')
        if name not in HEROES or n<16:
            continue
        kind,link_length,version,size=unpack_from('<4I',data,begin)
        if kind!=0xffffffff or version!=4:
            continue
        if name in out or not 0<size<n-16 or size+link_length+16>n:
            raise ValueError('mismatched original linked hero object')
        out[name]=data[begin+16:begin+16+size]
    if at!=len(data) or set(out)!=set(HEROES):
        raise ValueError('missing original hero animation member')
    return out

def hero_tracks(data, text, hero, decode):
    # Adapt the link framing expected by the read-only annotation decoder;
    # the original joint payload bytes themselves remain unchanged.
    linked,kinds,_=decode.load_annotation(text,pack('<4I',0xffffffff,16,2,0)+data)
    wanted={hero+'-'+s for s in CLIPS}
    found={}
    for at,tag in kinds.items():
        if tag!='art-joint-anim':
            continue
        addr=at+4
        name=decode.read_string(linked,kinds,decode.word(linked,addr+4))
        if name not in wanted:
            continue
        if name in found or decode.word(linked,addr+36)!=0xffffffff:
            raise ValueError('unexpected duplicate or facial data in original locomotion clip')
        b=decode.unpack_hero_clip(linked,kinds,addr)
        if b['master']!=hero or b['name']!=name:
            raise ValueError('original animation master did not match')
        found[name]=b
    if set(found)!=wanted:
        raise ValueError('missing original locomotion tracks')
    return found

def encode(hero,rig,clips,decode):
    j=decode.j3da_string
    title,joints,body=decode.get_joints(rig)
    n=len(joints)
    if n!=HEROES[hero][0] or title!=hero+'-lod0':
        raise ValueError('mismatched original hero skeleton')
    data=[pack('<4sIII',b'J3DA',1,n,len(clips)),j(title),j(hero),j('GAME.CGO'),body]
    for name,b in sorted(clips.items()):
        if joints!=b['joints']:
            raise ValueError('source joint ordering differs from original clip')
        data.extend([j(name),pack('<f5I',b['speed'],b['nf'],b['fq'],b['aq'],b['k'],b['m']),pack('<14I',*b['codes'])])
        for segment in (b['fixed'],*b['streams']):
            for s in segment:
                data.extend([pack('<Q',len(s)),s])
        data.append(pack('<3I',0,b['k'],b['nf']))
        data.extend(pack('<10f',*q) for frame in b['data'] for q in frame)
    return b''.join(data)

def checked_index(path, expected):
    raw=path.read_bytes()
    if sha256(raw).hexdigest()!=expected:
        raise ValueError('builder checklist checksum mismatch')
    wanted={file_name(h):cfg[1] for h,cfg in HEROES.items()}
    pins={}
    for row in json.loads(raw)['files']:
        name=row['src']
        if name not in wanted:
            continue
        if name in pins or row['size']!=wanted[name] or not re.fullmatch(r'[a-f0-9]{64}',row['sha256']):
            raise ValueError('invalid original hero output pin')
        pins[name]=row['size'],row['sha256']
    if set(pins)!=set(wanted):
        raise ValueError('builder checklist missing original hero output pin')
    return pins

def main():
    p=ArgumentParser(description=__doc__)
    for n in ('original_game_cgo','annotations','original_models','source_checkpoint','private_asset_index','output'):
        p.add_argument(n,type=Path)
    p.add_argument('--index-sha256',required=True)
    p.add_argument('--check-only',action='store_true')
    a=p.parse_args()
    pins=checked_index(a.private_asset_index,a.index_sha256)
    if not a.check_only and (a.output.exists() or a.output.is_symlink()):
        p.error('pick a new output directory')
    model_source=a.source_checkpoint/'source-authored-misty-cinematics'
    sys.path.extend((str(model_source),str(a.source_checkpoint/'source-authored-geyser-background')))
    rig_source=module('hero_original_cast',model_source/'port-original-opening-cast.py')
    from pack_village_sector import Background
    native=module('hero_original_joint_data',HERE/'decode-original-hero-joint-data.py')
    outputs={}
    for hero,original in original_art_objects(a.original_game_cgo.read_bytes()).items():
        glb=a.original_models/(hero+'-lod0.glb')
        clips=hero_tracks(original,(a.annotations/(hero+'-ag.asm')).read_text(),hero,native)
        body=encode(hero,rig_source.read_rig(Background(glb),hero+'-lod0'),clips,native)
        path=file_name(hero)
        if (len(body),sha256(body).hexdigest())!=pins[path]:
            p.error(f'original locomotion output did not match the approved {path} bytes')
        outputs[path]=body
        print(path,len(body),sha256(body).hexdigest())
    if not a.check_only:
        a.output.mkdir()
        try:
            for path,body in outputs.items():
                with (a.output/path).open('xb') as fp:
                    fp.write(body)
        except BaseException:
            for path in outputs:
                (a.output/path).unlink(missing_ok=True)
            a.output.rmdir()
            raise
    print(json.dumps({'locomotion_files_reproduced':len(outputs),'wrote_original_game_data':not a.check_only}))

if __name__=='__main__':
    if not __debug__:
        sys.exit('Run without Python optimization: checked source invariants require assertions.')
    main()
