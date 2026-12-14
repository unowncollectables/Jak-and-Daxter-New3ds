#!/usr/bin/env python3
"""Regenerate an opening camera locally from existing original STR-derived pose files."""
import argparse
import hashlib
import json
import math
import re
import struct
from pathlib import Path

import numpy as np

MISTY = 'levels/misty/sidekick-human.gc'
SAGE = 'levels/village1/sage.gc'
FLOWS = {
    'a': ('saisa', 'sage-intro-sequence-a', 'levels/village1/sequence-a-village1.gc',
          'village1', 15730, 'sage', 'sage-live-a-', 22, 2579),
    'b': ('sihis-b', 'sidekick-human-intro-sequence-b', MISTY,
          'misty', 22137, 'sequenceB', 'sidekick-human-live-b-', 11, 1286),
    'c': ('sihis-c', 'sidekick-human-intro-sequence-c', MISTY,
          'misty', 22138, 'sequenceC', 'sidekick-human-live-c-', 22, 2601),
    'd1': ('saisd1', 'sage-intro-sequence-d1', SAGE,
           'village1', 15730, 'sage', 'sage-live-d1-', 17, 2031),
    'd2': ('saisd2', 'sage-intro-sequence-d2', SAGE,
           'village1', 15730, 'sage', 'sage-live-d2-', 20, 2371),
    'e': ('saise', 'sage-intro-sequence-e', SAGE,
          'village1', 15730, 'sage', 'sage-live-e-', 13, 1531),
}
HEADER = struct.Struct('<4s6I3f')
CUT = re.compile(r'\(\s*(\d+)\s+joint\s+"(cameraB?)"\s*\)')
# Layout compatibility with the tested assets. The Misty tracks use the
# earlier lens conversion; these chunks preserve the corresponding signs
# of exact zero only. Neither rule changes any nonzero orientation value.
LENS_CALIBRATION = 1.1040500248
LEGACY_ZERO_SIGN_CHUNKS = {'b': frozenset({2}), 'c': frozenset({19,20})}

TOKEN = re.compile(r'"(?:[^"\\]|\\.)*"|;[^\n]*|[()]|[^\s();"\']+')

def cuts_from_goal(source, sequence, expected, frames):
    pattern = ':name "' + sequence + '"'
    if source.count(pattern) != 1:
        raise ValueError(f'expected a unique {sequence} in the local GOAL source')
    declared = re.match(r'\s*:index\s+\d+\s*:parts\s+(\d+)\s*:command-list\s*\x27\s*',
                        source.split(pattern, 1)[1])
    if not declared or int(declared[1]) != expected:
        raise ValueError(f'unexpected sequence definition: {sequence}')
    start = source.index(pattern) + len(pattern) + declared.end()
    if source[start] != '(':
        raise ValueError(f'missing command list for {sequence}')
    depth = 0
    for t in TOKEN.finditer(source, start):
        if t[0] == '(':
            depth += 1
        elif t[0] == ')':
            depth -= 1
            if not depth:
                break
    else:
        raise ValueError(f'unclosed command list for {sequence}')
    body = re.sub(r';[^\n]*', '', source[start:t.end()])
    got = [(int(f),int(c.endswith('B'))) for f,c in CUT.findall(body)]
    if not got or got[0][0] != 0:
        got.insert(0,(0,0))
    if any(u[0] >= v[0] for u,v in zip(got,got[1:])) or got[-1][0] >= frames:
        raise ValueError(f'invalid camera edits: {sequence}')
    return got

def location(entities, world, aid, kind):
    rows = json.loads((entities / (world+'-actors.json')).read_bytes())
    [obj] = [o for o in rows if o.get('aid') == aid and o.get('etype') == kind]
    a = np.asarray(obj['trans'][:3],dtype=np.float64)
    if a.shape != (3,) or not np.isfinite(a).all():
        raise ValueError(f'invalid original anchor for {world}:{aid}')
    return a

def locate_clip(roots, prefix, index):
    n = f'{prefix}{index}.j3da'
    options = [p/n for p in roots if (p/n).is_file()]
    if not options and prefix == 'sage-live-a-':
        options = [p/f'sage-intro-a-chunk{index}.j3da' for p in roots
                   if (p/f'sage-intro-a-chunk{index}.j3da').is_file()]
    if len(options) != 1:
        raise ValueError(f'missing or ambiguous original clip {n}')
    return options[0]

def build(scene, goal, entities, clips):
    # The existing checkpoint's reader is loaded by main(), not bundled twice.
    from validate_hero_anim import parse_j3da, walk
    output, name, src, world, aid, entity, prefix, parts, frames = FLOWS[scene]
    cuts = cuts_from_goal((goal/src).read_text(), name, parts, frames)
    anchor = location(entities,world,aid,entity)
    lens = LENS_CALIBRATION / 1.5 if scene in ('b','c') else LENS_CALIBRATION
    translation = anchor.copy()
    if scene == 'a':
        # Existing Sage A position writer used decimal precision before the
        # final binary32 conversion. This resolves midway rounding ties.
        translation[0] = round(float(translation[0]), 9)
    spans, rows, first = [], [], 0
    for k in range(parts):
        clip = parse_j3da(locate_clip(clips,prefix,k))
        joints = clip['joints']
        selected = [next(i+1 for i,b in enumerate(joints) if b['name']==joint)
                    for joint in ('camera','cameraB')]
        anim, = clip['anims'].values()
        count = anim['num_frames']
        if count < 2:
            raise ValueError(f'empty or malformed pose segment {k}')
        spans.append((first,count))
        for j in range(count if k+1==parts else count-1):
            matrices = walk(joints,anim,j,True)
            for bone in selected:
                mat = matrices[bone]
                s = np.linalg.norm(mat[:3,:3],axis=1)
                if not np.isfinite(mat).all() or (s <= .005).any():
                    raise ValueError(f'bad original camera pose: {k}:{j}')
                unit = mat[:3,:3] / s[:,None]
                forward, up = -unit[:,2], unit[:,1].copy()
                if k in LEGACY_ZERO_SIGN_CHUNKS.get(scene, ()):
                    if forward[1] == 0:
                        forward[1] = 0.
                    if up[0] == 0:
                        up[0] = -0.
                rows.extend((*tuple(mat[:3,3]+translation),*tuple(forward),
                             *tuple(up),2*math.atan(lens/s[0])))
        first += count - 1
    if first+1 != frames or len(rows) != frames*20:
        raise ValueError(f'wrong original frame count for {name}')
    return (output+'-camera.j3ca', HEADER.pack(b'J3CA',1,frames,30,1024,len(cuts),len(spans),*anchor) +
            b''.join(struct.pack('<2I',*r) for r in (*cuts,*spans)) +
            np.asarray(rows,dtype='<f4').tobytes())

def pinned_cameras(path, expected, requested):
    raw = path.read_bytes()
    if hashlib.sha256(raw).hexdigest() != expected:
        raise ValueError('camera index digest did not match')
    rows = json.loads(raw)['files']
    pins = {}
    for row in rows:
        n = row['src']
        if n not in requested:
            continue
        size, sha = row['size'], row['sha256']
        if (n in pins or type(size) is not int or not 40 < size < 1024*1024 or
                not re.fullmatch(r'[0-9a-f]{64}', sha)):
            raise ValueError(f'invalid pin for {n}')
        pins[n] = size, sha
    if set(pins) != requested:
        raise ValueError('camera index did not include every requested camera')
    return pins


def emit(output, contents):
    if output.exists() or output.is_symlink():
        raise FileExistsError('output folder must not exist')
    output.mkdir(exist_ok=False)
    try:
        for name, blob in contents:
            with (output/name).open('xb') as f:
                f.write(blob)
        for name, blob in contents:
            if (output/name).read_bytes() != blob:
                raise OSError(f'failed written camera verification: {name}')
    except BaseException:
        # The only possible files here were created in this invocation's new folder.
        for name, _ in contents:
            (output/name).unlink(missing_ok=True)
        output.rmdir()
        raise


def main():
    import sys
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('goal_src',type=Path); p.add_argument('entities',type=Path)
    p.add_argument('source_checkpoint',type=Path)
    p.add_argument('private_asset_index',type=Path); p.add_argument('output',type=Path)
    p.add_argument('--index-sha256',required=True)
    p.add_argument('--clips',type=Path,action='append',required=True)
    p.add_argument('--scene',choices=tuple(FLOWS),action='append')
    p.add_argument('--check-only',action='store_true')
    a=p.parse_args()
    if not (a.source_checkpoint/'phase1/artgroup/validate_hero_anim.py').is_file():
        p.error('missing camera pose reader in the source checkpoint')
    sys.path.insert(0,str(a.source_checkpoint/'phase1/artgroup'))
    selected=tuple(a.scene or FLOWS)
    if len(set(selected)) != len(selected):
        p.error('do not repeat a scene')
    requested={FLOWS[s][0]+'-camera.j3ca' for s in selected}
    pins=pinned_cameras(a.private_asset_index,a.index_sha256,requested)
    checked=[]
    for scene in selected:
        name,blob = build(scene,a.goal_src,a.entities,a.clips)
        size,sha = len(blob),hashlib.sha256(blob).hexdigest()
        if (size,sha)!=pins[name]:
            raise ValueError(f'{name} did not match the checked camera bytes: {sha}')
        checked.append((name,blob))
        print(name,size,sha,flush=True)
    if not a.check_only:
        emit(a.output,checked)
    print(json.dumps({'exact_original_camera_files':len(checked),
                      'original_game_data_written':not a.check_only,
                      'read_cached_camera_tables':False},indent=2))

if __name__=='__main__':
    main()
