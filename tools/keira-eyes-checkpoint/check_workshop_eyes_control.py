"""Exercise one original actor admission at a time, then press actual Talk."""
from pathlib import Path
from sys import argv
import os
import re
import time
L=Path(argv[1])
log=L/'emulator.log'
fifo=L/'control'
def text():return log.read_text(errors='replace')
def send(s):
    f=os.open(fifo,os.O_WRONLY|os.O_NONBLOCK)
    try:os.write(f,(s+'\n').encode())
    finally:os.close(f)
def waits(p,before=0,wtime=45):
    d=time.monotonic()+wtime
    while time.monotonic()<d:
        rows=re.findall(p,text(),re.M)
        if len(rows)>before:return rows[-1]
        time.sleep(.08)
    raise RuntimeError(p)
ready=r'^QA READY frame \d+$'
keira=r'^QA VILLAGE ENTITY AID=15731 .+$'
probe=r'^QA PROBE result .+$'
def request(command,pattern):
    n=len(re.findall(pattern,text(),re.M))
    send(command)
    return waits(pattern,n)
try:
    waits(r'^QA PROBE installed in disposable guest only$')
    waits(ready)
    print('Baseline',request('k',keira),flush=True)
    request('r 4',r'^QA PROBE armed=\d+$')
    request('0 100 0',ready)
    print(request('k',keira),flush=True)
    sf=r'^QA SPHERE read .+$'
    print('Initial',request('g',sf),flush=True)
    mode=os.getenv('JAK_QA_SPHERE','1')
    print(request('g '+mode,sf),flush=True)
    print(waits(r'^QA SPHERE applied disposable mode=\d+$'),flush=True)
    request('0 24 0',ready)
    print('After update',request('g',sf),flush=True)
    print(request('a',r'^QA TETHER .+$'),flush=True)
    print(waits(r'^QA CONTACT .+$'),flush=True)
    request('1 12 0',ready)
    print('Talk',request('k',keira),flush=True)
    passed_beach=False
    passed_final=False
    passed_movement=False
    eye_pairs=[set() for _ in range(3)]
    for i in range(18):
        print(request('0 520 0',ready),flush=True)
        camera=request('z',r'^QA WORKSHOP PIC .+$')
        cast=request('y',r'^QA NATIVE CAST .+$')
        print(camera,flush=True)
        print(cast,flush=True)
        author=int(re.search(r'authored=(\d+)',camera)[1])
        ey=request('e',r'^QA WORKSHOP EYES .+$')
        print(ey,flush=True)
        views=re.findall(r'eye\d+=([\da-f]+):([\da-f]+):([\da-f]+):([\da-f]+)',ey)
        assert len(views)==3
        for ii,(_,payload,slots,pair) in enumerate(views):
            if int(payload,16):
                eye_pairs[ii].add(pair)
        if 'guard=1' in camera:
            selected=int(re.search(r'selected=(\d+)',camera)[1])
            assert author==selected,(author,selected)
            if 734<=author<945: passed_beach=True
            if author>=1200 and 'active=1' in cast:
                passed_final=True
        if passed_final and 'live=0' in cast:
            print("Original scene stopped; testing input across the exit and possible reminder.",flush=True)
            control=r"^QA WORKSHOP CONTROL .+$"
            def state(label):
                row=request('l',control)
                print(label,row,flush=True)
                return [float(x) for x in re.search(r'xyz=([-0-9.,]+)',row)[1].split(',')]
            for gap in (0,180,360,720,1100):
                if gap:
                    request(f'0 {gap} 0',ready)
                prev=state(f'Before after waiting {gap} frames:')
                for payload in ('p 0 -25000 0 44 0','p 24000 0 0 38 0','p 0 24000 0 38 0','100 11 3'):
                    f=request(payload,ready)
                    print("Sent",payload,f,flush=True)
                    nxt=state("After:")
                    dist=sum((a-b)**2 for a,b in zip(prev,nxt))**0.5
                    if dist>0.09:
                        print("Measured translation from input:",round(dist,4),flush=True)
                        passed_movement=True
                        break
                    prev=nxt
                if passed_movement:
                    break
            print("POST_SCENE_MOVEMENT", "PASS" if passed_movement else "NO_MOVEMENT",flush=True)
            break
    assert passed_beach and passed_final,(passed_beach,passed_final)
    assert passed_movement,"Normal movement did not resume"
    assert all(eye_pairs) and len(eye_pairs[0])>2 and len(eye_pairs[2])>1,eye_pairs
    print("EYE_PAIR_COUNTS",tuple(map(len,eye_pairs)),flush=True)
finally:
    try:send('q')
    except OSError:pass
