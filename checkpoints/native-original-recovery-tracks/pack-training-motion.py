#!/usr/bin/env python3
"""Convert verified local original first-area action tracks. No assets bundled."""
from hashlib import sha256
from pathlib import Path
from struct import pack
from sys import argv
import runpy

MOTION=('stance-loop','walk','run','jump-loop','jump','jump-land','jump-forward','jump-short-land',
        'stance-to-duck','duck-stance','duck-high-jump','flop-down','flop-down-loop','flop-down-land',
        'attack-from-stance','attack-punch','attack-punch-end','swim-stance','swim-walk','swim-down',
        'swim-up','swim-jump','run-to-stance','run-to-stance-loop','run-squash','run-squash-weak','attack-punch-alt-end')
EXPECTED={'eichar': (1676703, '63ee09885f568fadf15dbfc5b962d8e17064b660f4157c34cf6742b0f26e94a1'), 'sidekick': (963753, 'd13b684d0b1873b939dff59b014e987ce25ef5e3f1336f523fc4c189a5e536dd')}
def make(game, annotations, rigfiles, owner_tools, out):
    build=runpy.run_path(str(owner_tools/'rebuild-jak-hero-motion.py'))
    decode=build['module']('hero_original_joint_data',owner_tools/'decode-original-hero-joint-data.py')
    generated={}
    for hero, blob in build['original_art_objects'](game.read_bytes()).items():
        asm=(annotations/(hero+'-ag.asm')).read_text()
        data,kinds,_=decode.load_annotation(asm,pack('<4I',0xffffffff,16,2,0)+blob)
        needed={f'{hero}-{x}' for x in MOTION}
        rig=(rigfiles/(hero+'-lod0.j3da')).read_bytes()
        title,joints,_=decode.get_joints(rig)
        if title!=hero+'-lod0':raise ValueError('original rig name mismatch')
        outclips={}
        for p,k in kinds.items():
            if k!='art-joint-anim':continue
            who=decode.read_string(data,kinds,decode.word(data,p+8))
            if who not in needed:continue
            if who in outclips:
                raise ValueError('duplicate animation '+who)
            if decode.word(data,p+40)!=0xffffffff:
                raise ValueError('face strip requires its own converter: '+who)
            a=decode.unpack_hero_clip(data,kinds,p+4)
            if a['master']!=hero or a['name']!=who or a['joints']!=joints:
                raise ValueError('owner rig/order mismatch '+who)
            outclips[who]=a
        if set(outclips)!=needed:
            raise ValueError('Missing '+str(needed-set(outclips)))
        # Rebuild the original four-clip bytes as an independent input and
        # encoder check before using that authenticated skeleton in the addon.
        base={f'{hero}-{k}':outclips[f'{hero}-{k}'] for k in build['CLIPS']}
        if build['encode'](hero,rig,base,decode)!=rig:
            raise ValueError('local stock four-track baseline mismatch '+hero)
        payload=build['encode'](hero,rig,outclips,decode)
        if (len(payload),sha256(payload).hexdigest())!=EXPECTED[hero]:
            raise ValueError('extended owner asset did not match SHA-256: '+hero)
        generated[hero]=(payload,[(a['name'],a['nf']) for a in outclips.values()])
    if out is not None:out.mkdir()
    for hero,(p,rows) in generated.items():
        if out is not None:
            with (out/(hero+'-training.j3da')).open('xb') as f:f.write(p)
        print(hero,len(rows),len(p),sha256(p).hexdigest(),dict(rows))
if __name__=='__main__':
    if len(argv)!=6 or not __debug__:raise SystemExit('GAME.CGO ANNOTATIONS OWNER_RIG_FILES SOURCE_OWNER_TOOLS NEW_OUTPUT|--check-only')
    make(*map(Path,argv[1:5]),None if argv[5]=='--check-only' else Path(argv[5]))
