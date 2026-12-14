"""Disposable native QA: title to stock Beach, then Circle Pad route (no position writes)."""
import math, os, re, sys, time
from pathlib import Path
lane=Path(sys.argv[1]).resolve(strict=True)
log=lane/'emulator.log'
game=lane/'home/share/azahar-emu/sdmc/jak3ds/jakp0-s2-log.txt'
fifo=lane/'control'
waypoints=Path(sys.argv[2]).resolve()
def read(f):return f.read_text(errors='replace') if f.exists() else ''
def command(c,pattern,seconds=95):
    before=len(re.findall(pattern,read(log),re.M))
    f=os.open(fifo,os.O_WRONLY|os.O_NONBLOCK)
    try: os.write(f,(c+'\n').encode())
    finally: os.close(f)
    deadline=time.monotonic()+seconds
    while time.monotonic()<deadline:
        r=re.findall(pattern,read(log),re.M)
        if len(r)>before:return r[-1]
        if 'QA END' in read(log):break
        time.sleep(.12)
    raise RuntimeError(c)
def step(c):return command(c,r'^QA READY frame (\d+)$')
def pos():
    r=command('b',r'^QA BEACH .+$')
    m=re.search(r' name=([0-9a-f]+) xyz=([-0-9.,]+) draw=(\d+)',r)
    assert m,r
    q=tuple(map(float,m[2].split(',')))
    return q,m[1],int(m[3])
def drive(x,z):
    for j in range(22):
        (px,py,pz),stage,vertices=pos()
        dx,dz=x-px,z-pz
        dist=math.hypot(dx,dz)
        print(f'{x:.1f},{z:.1f} at {px:.2f},{py:.2f},{pz:.2f} d={dist:.2f} stage={stage} drawn={vertices}',flush=True)
        if dist<1.9:return
        assert stage=='2dc0' and vertices>0 and py>-14
        v=command('f',r'^QA BEACH CONTROL .+$')
        m=re.search(r' sm=([-0-9.,]+)',v)
        rx,rz,fx,fz,pw,qw=map(float,m[1].split(','))
        det=rx*fz-fx*rz
        print('basis',v,flush=True)
        assert abs(det)>.17 and abs(pw)<.001 and abs(qw)<.001, v
        ix=(dx*fz-dz*fx)/det; iy=(dz*rx-dx*rz)/det
        h=math.hypot(ix,iy)
        # Original GOAL uses negative hardware x, and inverse y, for stick x,z.
        step(f'p {int(-24400*ix/h)} {int(-24400*iy/h)} 0 {max(16,min(58,int(dist*18)))} 12')
    raise RuntimeError(f'Route obstructed near {x},{z}')
try:
    deadline=time.monotonic()+132
    while not re.search(r'^QA READY frame \d+$',read(log),re.M):
        if time.monotonic()>deadline:raise RuntimeError('cold boot timeout')
        time.sleep(.3)
    assert 'LIVE title presented' in read(game)
    for c in ('8 18 52','20 18 52','100 28 120','100 32 500'):step(c)
    for _ in range(5):
        if 'GAMEPLAY: enter beach' in read(game):break
        step('0 1100 0')
    ((x,y,z),stage,vertices)=pos()
    assert math.hypot(x+123.2813,z+54.5688)<.3 and stage=='2dc0' and vertices>0
    print(f'Original Load Game at stock checkpoint: {x,y,z}; {vertices} rendered vertices',flush=True)
    print(command('j',r'^QA CAPTURE frame \d+$'),flush=True)
    step('p 0 -16000 0 12 6')
    deadline=time.monotonic()+180
    while not waypoints.is_file():
        if time.monotonic()>deadline:raise RuntimeError('route planning timed out')
        time.sleep(.4)
    for q in waypoints.read_text().splitlines():
        xy=q.strip().split()
        if not xy or xy[0].startswith('#'):continue
        x_goal,z_goal=map(float,xy[:2])
        drive(x_goal,z_goal)
        if z_goal in (-70,-90):print(command('j',r'^QA CAPTURE frame \d+$'),flush=True)
    print(command('j',r'^QA CAPTURE frame \d+$'),flush=True)
    print('Native no-warp route complete:',pos(),flush=True)
    for _ in range(4):
        step('0 70 6');pos()
        print(command('j',r'^QA CAPTURE frame \d+$'),flush=True)
finally:
    try:
        f=os.open(fifo,os.O_WRONLY|os.O_NONBLOCK)
        try:os.write(f,b'q\n')
        finally:os.close(f)
    except OSError:pass
