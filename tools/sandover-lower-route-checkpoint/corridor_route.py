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
    mark=send('0 100 0')
    print(f'COMPANION HUD earned Training capture={mark-1}',flush=True)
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
    send('0 460 0')
    end=read(game).rsplit('GAMEPLAY: enter training',1)[1]
    evidence=[x for x in end.splitlines() if 'warp-gate-switch' in x or 'target-warp-out' in x or 'GAMEPLAY: enter' in x]
    print('\n'.join(evidence[-24:]),flush=True)
    assert 'target-warp-out' in end,'No genuine native warp activation after loading the earned bank'
    assert 'GAMEPLAY: enter village1' in end,'Real warp requested but did not reach Sandover'

    pattern=r'LIVE target frame=(\d+) .*level=65e34 state=.*? x=([^ ]+) y=([^ ]+) z=([^ ]+)'
    stream=re.compile(r'^(?=.*(?:STRRPC|SPOOL|DGOOBJ|loader stall|cutscene|cinematic))(?=.*(?:sage-intro-sequence-e|SAISE)).*$',re.I|re.M)
    def cut_status(mark):
        g=read(game)
        rows=re.findall(pattern,g)
        requests=stream.findall(g)
        rpc=[x for x in requests if 'STRRPC' in x]
        st=[x for x in requests if 'loader stall' in x]
        eye=rows[-1] if rows else None
        print(f'SAGE SCENE frame={mark-1} stream_calls={len(rpc)} stalls={len(st)} last_native_target={eye}',flush=True)
        if rpc:
            for l in rpc[:3]+rpc[-3:]:print(l,flush=True)
        if st:print(st[-1],flush=True)
    mark=send('0 3276 0')
    cut_status(mark)
    assert len(set(re.findall(r'sage-intro-sequence-e file=SAISE.STR chunk=(\d+)',read(game))))==13
    before=re.findall(pattern,read(game))[-1]
    first=send('p 0 -22500 0 120 80')
    after=re.findall(pattern,read(game))[-1]
    assert before[1:]!=after[1:], 'Sandover movement did not start'
    print(f'After original Sage voice, normal control capture={first-1}',flush=True)
    def position():
        rows=re.findall(pattern,read(game))
        assert rows
        xyz=tuple(float(v)/4096.0 for v in rows[-1][1:])
        assert all(math.isfinite(q) for q in xyz)
        return xyz

    basis_pattern=re.compile(r'^QA VILLAGE BASIS frame=([0-9]+) eye=([0-9.,-]+) focus=([0-9.,-]+)$',re.M)
    def view_forward():
        old=len(basis_pattern.findall(read(log)))
        fd=os.open(fifo,os.O_WRONLY|os.O_NONBLOCK)
        try:os.write(fd,b't\n')
        finally:os.close(fd)
        for k in range(100):
            pts=basis_pattern.findall(read(log))
            if len(pts)==old+1:break
            time.sleep(.05)
        else:raise RuntimeError('No draw camera sample')
        _,eye,focus=pts[-1]
        x,y,z=tuple(map(float,eye.split(',')))
        tx,ty,tz=tuple(map(float,focus.split(',')))
        a,b=tx-x,tz-z
        n=math.hypot(a,b)
        assert 0.05<n<120,(eye,focus)
        return (a/n,b/n)

    def walk(label,wx,wz,r,tries):
        retain=None
        for step in range(tries):
            sx,sy,sz=position()
            dx,dz=(wx-sx,wz-sz)
            d=math.hypot(dx,dz)
            if d<=r:
                print(f'WEST ROUTE reached {label}: {position()} after {step} steps',flush=True)
                return retain
            fx,fz=view_forward()
            a=math.atan2(dx*(-fz)+dz*fx,dx*fx+dz*fz)
            u,v=round(math.sin(a)*22400),round(-math.cos(a)*22400)
            ticks=max(28,min(165,round(d*27)))
            f=send(f'p {u} {v} 0 {ticks} 28')-1
            tx,ty,tz=position()
            d2=math.hypot(wx-tx,wz-tz)
            print(f'SANDOVER ROUTE {label} frame={f} XYZ={(round(tx,5),round(ty,5),round(tz,5))} distance {d:.3f}->{d2:.3f}',flush=True)
            if retain is not None:
                (lane/'shots'/f'f{retain:06d}.ppm').unlink(missing_ok=True)
            retain=f
            passed_x=label in ('first balcony plank','balcony downward slope') and tx<=wx+0.7 and 205.5<=tz<=212.7 and 41<ty<47
            if d2<=r or passed_x:return retain
        raise AssertionError((label,position(),(wx,wz),r))

    original_goals=(
      ('hut center',-134.0,212.2,2.0,12),
      ('west side of hut',-139.3,212.3,1.5,8),
      ('original western doorway',-141.2,206.25,1.25,10),
      ('first balcony plank',-147.7,208.5,2.0,12),
      ('balcony downward slope',-157.0,209.05,1.6,12),
      ('far western walkway',-164.9,209.9,1.15,12),
    )
    for label,x,z,r,k in original_goals:
        frame=walk(label,x,z,r,k)
        print(f'WEST ROUTE checkpoint {label}: capture={frame} XYZ={position()}',flush=True)
    end=send('0 145 0')-1
    view_forward()
    x,y,z=position()
    assert x<-163.7 and y>40 and 208.4<z<212.6
    print(f'WEST ROUTE final settled capture={end} XYZ={position()}',flush=True)
    # The periodic native log is capped. Switch to the renderer's live
    # player focus rather than treating an old log row as a stuck player.
    # The stock Sandover render uses player root XYZ with +1.25 m guide height.
    old_pose=position
    def render_pose():
        view_forward()
        _,_,focus=basis_pattern.findall(read(log))[-1]
        x,y,z=map(float,focus.split(','))
        return x,y-1.25,z
    q,r=old_pose(),render_pose()
    assert math.dist(q,r)<0.35,(q,r)
    position=render_pose
    route=(
      ('west ramp crest',-168.2,208.1,1.6,12),
      ('west ramp lower landing',-172.1,206.0,1.9,13),
      ('village descent junction',-174.0,202.4,2.1,12),
      ('original lower west slope',-175.7,194.9,2.0,14),
      ('turn east downhill',-171.5,194.6,2.0,10),
      ('follow lower shelf east',-163.5,195.9,2.1,12),
      ('lower hill junction',-157.5,198.7,2.1,10),
      ('under the sage hut',-149.0,201.0,2.2,12),
      ('lower workshop terrace',-141.6,202.2,2.1,12),
      ('original assistant approach',-135.8,202.5,1.9,10),
    )
    for label,wx,wz,r,k in route:
        f=walk(label,wx,wz,r,k)
        print(f'LOWER VILLAGE checkpoint {label}: capture={f} XYZ={position()}',flush=True)
    before=read(game)
    for j in range(2):
        mark=send('1 28 205')-1
        e=read(game)[len(before):]
        print(f'LOWER VILLAGE normal talk button probe capture={mark} XYZ={position()}',flush=True)
        for ln in e.splitlines():
            if re.search(r'assistant|revcycle|talk|weld|cutscene',ln,re.I):print(ln,flush=True)
    d=math.dist(position(),(-134.47,34.23,202.41))
    assert d<2.8,(d,position())
    print(f'LOWER VILLAGE native workshop approach reached; {d:.3f}m from original actor position.',flush=True)

finally:
    try:
        fd=os.open(fifo,os.O_WRONLY|os.O_NONBLOCK)
        try:os.write(fd,b'q\n')
        finally:os.close(fd)
    except OSError:pass
