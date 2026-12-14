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
    for i in range(18):
        print(request('0 520 0',ready),flush=True)
        camera=request('z',r'^QA WORKSHOP PIC .+$')
        cast=request('y',r'^QA NATIVE CAST .+$')
        print(camera,flush=True)
        print(cast,flush=True)
        author=int(re.search(r'authored=(\d+)',camera)[1])
        if 'guard=1' in camera:
            selected=int(re.search(r'selected=(\d+)',camera)[1])
            assert author==selected,(author,selected)
            if 734<=author<945: passed_beach=True
            if author>=1200 and 'active=1' in cast:
                passed_final=True
        if passed_final and 'live=0' in cast:
            print('Original scene stopped; checking ordinary movement.',flush=True)
            print(request('a',r'^QA TETHER .+$'),flush=True)
            print(request('p 0 16000 0 52 20',ready),flush=True)
            print(request('a',r'^QA TETHER .+$'),flush=True)
            break
    assert passed_beach and passed_final,(passed_beach,passed_final)
finally:
    try:send('q')
    except OSError:pass
