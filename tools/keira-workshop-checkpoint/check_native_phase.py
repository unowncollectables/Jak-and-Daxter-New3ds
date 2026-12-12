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
    for m in os.getenv('JAK_QA_MODES','4').split():
        print(request('r '+m,r'^QA PROBE armed=\d+$'),flush=True)
        request('0 40 0',ready)
        print(request('o',probe),flush=True)
        k=request('k',keira)
        print(k,flush=True)
        if 'identity=1' in k:
            request('0 100 0',ready)
            print('Lifetime',request('k',keira),flush=True)
            request('1 26 150',ready)
            print('After Talk',request('k',keira),flush=True)
            break
finally:
    try:send('q')
    except OSError:pass
