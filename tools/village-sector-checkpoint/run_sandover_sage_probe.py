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
banks=[inspect(p) for p in sorted((game.parent/'saves3ds').glob('slot1.[ab]'))]
b,gen,_,tasks=max(banks,key=lambda entry:entry[1])
assert gen>=5 and all(tasks[k]&0x100 for k in (92,93,94,95)),(gen,tasks)
pos=0x450
while pos+16<=0x10400:
    _,n,w,k=unpack_from('<QIHH',b,pos)
    assert k and (w or n==0)
    if k==300:
        assert n>95 and w==16 and b[pos+16+95*w:pos+18+95*w]==b"\x07\x7f"
        break
    pos=(pos+16+n*w+15)&~15
else:raise AssertionError('No native task block')
print(f'Game-earned bank verified before boot: generation {gen}, all four original task flags and Fly mask 0x7f.',flush=True)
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
target=re.compile(r'LIVE target frame=(\d+) .*level=65404 state=.*?/target-stance x=([^ ]+) y=([^ ]+) z=([^ ]+)')
try:
    wait_initial()
    assert 'LIVE title presented' in read(game),'Original title did not settle'
    send('8 18 52')
    assert 'LIVE game progress menu active' in read(game),'Original main menu did not open'
    send('20 18 52') # Down to Load Game from New Game.
    send('100 28 120')
    send('100 32 500') # slot 1, the native earned bank.
    for _ in range(6):
        if target.search(read(game)):break
        send('0 4300 0')
    assert target.search(read(game)),'Native earned checkpoint did not return to Training'
    assert f'MC native load slot=1 result=1 generation={gen}' in read(game), 'Native load of the verified generation was not observed'
    # Native training-start is south of the synthetic game-start bank.
    # Steer from the measured live camera; don't reuse the old open-loop inputs.
    places=r'TRA controls frame=\d+ target=([^,]+),([^,]+),([^ ]+) cam=([^,]+),([^\n]+)'
    allowed='TRA GATE original pressable decision AID19015 verdict=allowed'
    def approach(label,tx,tz,tolerance,tries,done=None):
        for n in range(tries):
            if done and done in read(game): return True
            places_now=re.findall(places,read(game))
            assert places_now,'No native position log'
            x,y,z,cx,cz=map(float,places_now[-1])
            dx,dz=tx-x,tz-z
            d=math.hypot(dx,dz)
            print(f'{label} {n}: ({x:.3f},{z:.3f}) y={y:.3f}, {d:.3f} m away',flush=True)
            if d<tolerance:return not done or done in read(game)
            xf,zf=x-cx,z-cz
            mag=math.hypot(xf,zf)
            assert mag>0.1
            xf,zf=xf/mag,zf/mag
            a=(dx*(-zf)+dz*xf)/d
            b=-(dx*xf+dz*zf)/d
            ticks=max(11,min(94,int(d*32)))
            send(f'p {int(a*22100)} {int(b*22100)} 0 {ticks} 42')
        return bool(done and done in read(game))
    assert approach('Native switch approach',-1312.000,1063.823,0.25,16,allowed), 'Ordinary walking never reached an allowed stock switch'
    assert approach('Native ring approach',-1315.589,1068.562,0.93,14), 'Ordinary walking never reached the ring interaction point'
    for _ in range(3):
        send('1 24 100')
        e=read(game).rsplit('GAMEPLAY: enter training',1)[1]
        if 'GAMEPLAY: enter village1' in e:break
        if 'target-warp-out' in e:break
    send('0 2900 0')
    end=read(game).rsplit('GAMEPLAY: enter training',1)[1]
    evidence=[x for x in end.splitlines() if 'warp-gate-switch' in x or 'target-warp-out' in x or 'GAMEPLAY: enter' in x]
    print('\n'.join(evidence[-24:]),flush=True)
    assert 'target-warp-out' in end,'No genuine native warp activation after loading the earned bank'
    assert 'GAMEPLAY: enter village1' in end,'Real warp requested but did not reach Sandover'
    pattern=r'LIVE target frame=(\d+) .*level=65e34 state=.*? x=([^ ]+) y=([^ ]+) z=([^ ]+)'
    pos_before=re.findall(pattern,read(game))
    assert pos_before,'No native Village1 target'
    x0,z0=float(pos_before[-1][1]),float(pos_before[-1][3])
    send('p 0 -22500 0 120 20')
    pos_after=re.findall(pattern,read(game))
    assert len(pos_after)>len(pos_before)
    x1,z1=float(pos_after[-1][1]),float(pos_after[-1][3])
    meters=math.hypot(x1-x0,z1-z0)/4096
    assert meters>1,meters
    assert 'VI1 LIVE' in read(game)
    print(f'EARNED PORTAL PASS: native generation {gen}, ordinary portal control, visible Village1 and {meters:.2f} m native Sandover movement; QA warps used for Training pickups.',flush=True)

    # Actor coordinates come from the original Village1 entity export, not
    # a replacement spawn. Use only ordinary Circle Pad and talk input.
    sage=(-132.659,46.198,213.468)
    def pose_sage():
        a=re.findall(pattern,read(game))[-1]
        return int(a[0]), tuple(float(k)/4096 for k in a[1:])
    view=re.compile(r'TFRAG-LIVE frame=(\d+) eye=([^,]+),([^,]+),([^ ]+) gaze=([^,]+),([^,]+),([^ ]+) v=(\d+) tris=(\d+)')
    for n in range(10):
        frame,jak=pose_sage()
        d=math.hypot(sage[0]-jak[0],sage[2]-jak[2])
        assert math.isfinite(d) and abs(sage[1]-jak[1])<2.5,(jak,sage)
        views=[v for v in view.findall(read(game)) if int(v[-1])==45983]
        assert views,'No sampled live Village camera'
        _,cx,_,cz,*_=views[-1]
        print(f'SAGE APPROACH step={n} game_frame={frame} xyz={jak} horizontal={d:.3f}',flush=True)
        if d<=2.75:break
        fx,fz=jak[0]-float(cx),jak[2]-float(cz)
        norm=math.hypot(fx,fz)
        assert norm>0.1
        fx,fz=fx/norm,fz/norm
        x,z=(sage[0]-jak[0])/d,(sage[2]-jak[2])/d
        u,v=round((-fz*x+fx*z)*17700),round(-(fx*x+fz*z)*17700)
        # In the hut, the native control yaw is a quarter turn from the
        # renderer eye used in the first probe. Keep bounds and resample.
        u,v=-v,u
        stamp=send(f'p {u} {v} 0 {max(13,min(95,round((d-0.9)*34)))} 45')
        print(f'SAGE MOVEMENT capture={stamp-1}',flush=True)
    else: raise AssertionError('Normal inputs never got into original Sage interaction distance')
    prompt=send('0 180 0')
    print(f'SAGE PROMPT candidate screenshot frame={prompt-1}',flush=True)
    # 3DS B (libretro id 0) maps to stock Circle in this preview.
    # Confirmed by the original warp-gate interaction; mask 0x100 jumps.
    prior=len(read(game).splitlines())
    stamp=send('1 10 250')
    print(f'SAGE STOCK CIRCLE screenshot frame={stamp-1} latest_pose={pose_sage()}',flush=True)
    if not re.search(r'(STRRPC|SPOOL).*sage-intro', '\n'.join(read(game).splitlines()[prior:]), re.I):
        stamp=send('1 10 360')
        print(f'SAGE STOCK CIRCLE retry screenshot frame={stamp-1} latest_pose={pose_sage()}',flush=True)
    lines=read(game).splitlines()[prior:]
    events=[line for line in lines if re.search(r'sage|SPOOL|ARPC|STRRPC|target-(grab|anim)',line,re.I)]
    print('SAGE PROBE native post-input witnesses:',*(events or ['no matching native witness']),sep='\n',flush=True)
    if re.search(r'(STRRPC|SPOOL).*sage-intro','\n'.join(lines),re.I):
        print('SAGE START observed a native original Sage cinematic request; inspect completion separately.',flush=True)
    else:
        print('SAGE NOT CONFIRMED: no native original Sage cinematic request; inspect presence and native task state.',flush=True)

finally:
    try:
        f=os.open(fifo,os.O_WRONLY|os.O_NONBLOCK)
        try:os.write(f,b'q\n')
        finally:os.close(f)
    except OSError:pass
