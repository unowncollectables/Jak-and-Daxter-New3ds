"""Audit the original scene E at its native start, stream, end and captured frames."""
from pathlib import Path
import argparse
import json
import re
import numpy as np
from PIL import Image

def assess(lane):
    sd=lane/'home/share/azahar-emu/sdmc/jak3ds/jakp0-s2-log.txt'
    game=sd.read_text(errors='replace')
    route=(lane/'result.log').read_text(errors='replace')
    begin=re.search(r'PLAYSTR start id=\S+ name=sage-intro-sequence-e',game)
    end=re.search(r'PLAYSTR stop name=sage-intro-sequence-e',game[begin.end():]) if begin else None
    span=game[begin.end():begin.end()+end.start()] if end else (game[begin.end():] if begin else '')
    chunks={int(x) for x in re.findall(r'^STRRPC name=sage-intro-sequence-e file=SAISE\.STR chunk=(\d+) .* -> done len=[1-9]\d+',game,re.M)}
    cameras=re.findall(r'^VI1-OPEN authentic camera artist=(\d+) channel=(\d+) eye=([^\n]+)',span,re.M)
    starts_with_sound=bool(begin and 'PLAYSTR original audio=streaming' in game[max(0,begin.start()-200):begin.start()] and 'CINE AUDIO ring rate=' in game[max(0,begin.start()-450):begin.start()])
    native_windows=[]
    for frame,num in re.findall(r'^SAGE SCENE frame=(\d+) stream_calls=(\d+)',route,re.M):
        fn=lane/'shots'/f'f{int(frame):06d}.ppm'
        if not fn.is_file():continue
        with Image.open(fn) as im:
            assert im.size==(400,480)
            rgb=np.asarray(im.convert('RGB'))[:240].reshape(-1,3)
            native_windows.append({'frame':int(frame),'chunks_read':int(num),
                'nonblack_top':int(np.count_nonzero(np.any(rgb!=0,axis=1))),
                'distinct_top_colors':int(np.unique(rgb,axis=0).shape[0])})
    n=re.search(r'^SAGE after-stream normal movement .* before=\(\x27(\d+)\x27, \x27([^\x27]+)\x27, \x27([^\x27]+)\x27, \x27([^\x27]+)\x27\) after=\(\x27(\d+)\x27, \x27([^\x27]+)\x27, \x27([^\x27]+)\x27, \x27([^\x27]+)\x27\)',route,re.M)
    if n:
        before,after=tuple(float(n[i])/4096 for i in (2,3,4)),tuple(float(n[i])/4096 for i in (6,7,8))
        movement=float(np.linalg.norm(np.array(after)-before))
    else:movement=None
    return {'native_start':bool(begin),'native_stop':bool(end),'expected_chunks':list(range(13)),
            'actual_chunks':sorted(chunks),'art_camera_samples':len(cameras),
            'confirmed_original_voice_decoder':starts_with_sound,
            'voice_progress_witnesses':len(re.findall(r'CINE AUDIO progress sample-chunk=',span)),
            'voice_underrun_witnesses':len(re.findall(r'CINE AUDIO recovered underrun',span)),
            'top_screen_samples':native_windows,'movement_after_scene_meters':movement}

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('lane',type=Path)
    print(json.dumps(assess(p.parse_args().lane),indent=2))
