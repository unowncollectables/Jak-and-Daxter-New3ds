"""Verify original portal controls on all four native-earned rewards (warp-assisted pickup route)."""
import os,re,time,math
from pathlib import Path
import sys
from bank_check import inspect
from struct import unpack_from
lane=Path(sys.argv[1]).resolve(strict=True)
log=lane/'emulator.log'
game=lane/'home/share/azahar-emu/sdmc/jak3ds/jakp0-s2-log.txt'
fifo=lane/'control'
b,gen,(ofs,n),tasks=inspect(game.parent/'saves3ds/slot1.a')
assert b[ofs:ofs+n].split(b'\0')[0]==b'beach-start'
print('Disposable bank with stock beach-start checkpoint; no added collectibles.',flush=True)
def read(f): return f.read_text(errors='ignore') if f.exists() else ''
def ready():return [int(v) for v in re.findall(r'^QA READY frame (\d+)$',read(log),re.M)]
def send(s,wtime=135):
    a=ready(); before=a[-1]
    f=os.open(fifo,os.O_WRONLY|os.O_NONBLOCK)
    try:os.write(f,(s+'\n').encode())
    finally:os.close(f)
    deadline=time.monotonic()+wtime
    while time.monotonic()<deadline:
        a=ready()
        if a and a[-1]>before:return a[-1]
        if 'QA END' in read(log):break
        time.sleep(.25)
    raise SystemExit('Timed out waiting for: '+s)
def wait_initial():
    for _ in range(360):
        if ready():return
        time.sleep(.25)
    raise SystemExit('No ready from recovered image')
def target():
    before=len(re.findall(r'^QA BEACH .+$',read(log),re.M))
    f=os.open(fifo,os.O_WRONLY|os.O_NONBLOCK)
    try:os.write(f,b'b\n')
    finally:os.close(f)
    deadline=time.monotonic()+20
    while time.monotonic()<deadline:
        hits=re.findall(r'^QA BEACH .+$',read(log),re.M)
        if len(hits)>before:
            x=hits[-1]
            print(x,flush=True)
            return x
        time.sleep(.05)
    raise RuntimeError('No target sample')

try:
    wait_initial()
    assert 'LIVE title presented' in read(game),'Original title did not settle'
    send('8 18 52')
    send('20 18 52')
    send('100 28 120')
    send('100 32 500')
    for _ in range(5):
        if 'GAMEPLAY: enter beach' in read(game):break
        send('0 1100 0')
    x=target()
    info=[l for l in read(game).splitlines() if any(v in l for v in ("GAMEPLAY: enter","MC native load","BEA.DGO","beach-start","FATAL","DGO open"))]
    print("NATIVE:",'\n'.join(info[-24:]),flush=True)
    for payload in ('0 120 0','p 0 -25000 0 85 12','p 24000 0 0 65 10','100 24 54'):
        send(payload)
        target()
    assert 'GAMEPLAY: enter beach' in read(game), "No stock Beach entry logged"
finally:
    try:
        f=os.open(fifo,os.O_WRONLY|os.O_NONBLOCK)
        try:os.write(f,b'q\n')
        finally:os.close(f)
    except OSError:pass
