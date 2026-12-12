"""Exercise distinct stock continue entries using one unchanged private game executable."""
from pathlib import Path
import os,re,sys,time,math
from bank_check import inspect
lane=Path(sys.argv[1])
scene,mname=sys.argv[2:]
e=lane/'emulator.log';g=lane/'home/share/azahar-emu/sdmc/jak3ds/jakp0-s2-log.txt'
b,_,(o,n),f=inspect(g.parent/'saves3ds/slot1.a')
assert b[o:o+n].split(b'\0')[0].decode()==mname
def read(f):return f.read_text(errors='replace') if f.exists() else ''
def ask(s,rex,wait=100):
    before=len(re.findall(rex,read(e),re.M))
    fd=os.open(lane/'control',os.O_WRONLY|os.O_NONBLOCK)
    try:os.write(fd,(s+'\n').encode())
    finally:os.close(fd)
    deadline=time.monotonic()+wait
    while time.monotonic()<deadline:
        r=re.findall(rex,read(e),re.M)
        if len(r)>before:return r[-1]
        if 'QA END' in read(e):break
        time.sleep(.1)
    raise RuntimeError(s)
def frame(c):return ask(c,r'^QA READY frame (\d+)$')
def sample():
    a=ask('b',r'^QA BEACH .+$')
    print(a,flush=True)
    return re.search(r' name=([0-9a-f]+) xyz=([-0-9.,]+) draw=(\d+)',a)
try:
    deadline=time.monotonic()+135
    while 'QA READY' not in read(e):
        assert time.monotonic()<deadline
        time.sleep(.3)
    assert 'LIVE title presented' in read(g)
    for c in ('8 18 52','20 18 52','100 28 120','100 32 500'):frame(c)
    for _ in range(4):
        if f'GAMEPLAY: enter {scene}' in read(g):break
        frame('0 900 0')
    assert 'MC native load slot=1 result=1' in read(g)
    assert f'GAMEPLAY: enter {scene}' in read(g)
    before=sample()
    frame('p 0 -23000 0 130 35');    after=sample()
    scene_sym={'training':'2af8','village1':'2d98','beach':'2dc0'}[scene]
    assert before and after and before[1]==after[1]==scene_sym,(before,after)
    if scene in {'village1','beach'}:
        assert int(after[3])>0 and 'VI1 LIVE' in read(g),'No visibly loaded gameplay bank'
    moved=math.dist(tuple(map(float,before[2].split(','))),tuple(map(float,after[2].split(','))))
    assert moved>.4,moved
    print(ask('j',r'^QA CAPTURE frame \d+$'),flush=True)
    print(f'Exact executable cold test: {scene} accepted ordinary movement ({moved:.3f}m).',flush=True)
finally:
    try:
        fd=os.open(lane/'control',os.O_WRONLY|os.O_NONBLOCK)
        try:os.write(fd,b'q\n')
        finally:os.close(fd)
    except OSError: pass
