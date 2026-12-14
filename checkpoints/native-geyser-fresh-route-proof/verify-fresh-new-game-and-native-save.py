from pathlib import Path
import json,math,os,re,sys,time
p=Path(sys.argv[1]); e=p/'emulator.log'
g=p/'home/share/azahar-emu/sdmc/jak3ds/jakp0-s2-log.txt'
def read(f):return f.read_text(errors='replace') if f.exists() else ''
def hits(r):
    s=read(e)
    return re.findall(r,s[:s.rfind('\n')+1],re.M)
def cmd(c,r):
    before=len(hits(r))
    fd=os.open(p/'control',os.O_WRONLY|os.O_NONBLOCK)
    try:os.write(fd,(c+'\n').encode())
    finally:os.close(fd)
    end=time.monotonic()+92
    while time.monotonic()<end:
        try1=hits(r)
        if len(try1)>before:return try1[-1]
        if 'QA END' in read(e) or 'Exception Type:' in read(e):break
        time.sleep(.12)
    raise RuntimeError(c)
def step(c):return cmd(c,r'^QA READY frame \d+$')
def sample(label):
    print(label,cmd('y',r'^QA SOURCE PROGRESS .+$'),flush=True)
    print(label,cmd('z',r'^QA OPENING .+$'),flush=True)
    print(label,cmd('b',r'^QA BEACH .+$'),flush=True)
    print(label,cmd('i',r'^QA ORIGINAL INTRO LINKS .+$'),flush=True)
try:
    end=time.monotonic()+155
    while not hits(r'^QA READY frame \d+$') and time.monotonic()<end:time.sleep(.2)
    assert 'LIVE title presented' in read(g)
    sample('FRESH TITLE')
    step('8 115 0');sample('HOLD START DOES NOT EXIT')
    step('0 45 0');sample('AFTER RELEASE')
    step('100 24 0');step('0 150 0');sample('NEW GAME PROGRESS')
    if 'GAMEPLAY: enter intro' not in read(g) and 'GAMEPLAY: enter training' not in read(g):
        step('100 24 0');step('0 220 0');sample('NEW GAME FOLLOW-UP')
    captures=0
    ccaptures=0
    sage=set()
    shore=False
    for k in range(123):
        g0=read(g)
        c_active=('PLAYSTR start' in g0 and 'SOURCE opening C first authored picture' in g0 and
                  'PLAYSTR stop name=sidekick-human-intro-sequence-c' not in g0)
        cut='SOURCE original opening C 20: rendered-authored cast ready' in g0
        n=36 if c_active and cut else 360
        step(f'0 {n} 0');sample(f'OPENING SAMPLE {k}')
        gs=read(g)
        if (not shore and c_active and 'SOURCE original C swapped to Village and Misty shore' in gs
                and 'PLAYSTR stop name=sidekick-human-intro-sequence-c' not in gs):
            print('SOURCE SHORE PICTURE',cmd('j',r'^QA CAPTURE frame (\d+)$'),flush=True)
            shore=True
        for part in ('D1','D2','E'):
            if 'SOURCE opening '+part+' first authored picture' in gs and part not in sage:
                print('SOURCE SAGE PICTURE',part,cmd('j',r'^QA CAPTURE frame (\d+)$'),flush=True)
                sage.add(part)
        if 'GAMEPLAY: enter training' in gs:
            def live():
                q=cmd('b',r'^QA BEACH .+$')
                hit=re.search(r' name=(\w+) xyz=([-0-9.,]+)',q)
                if hit is None:raise RuntimeError(q)
                return hit[1],tuple(float(a) for a in hit[2].split(','))
            for _ in range(8):
                step('0 120 0')
                if live()[0]=='2af8' and 'SOURCE render stage 1: recorded draws' in read(g):
                    break
            else:raise RuntimeError('Geyser Rock after intro never acquired native camera and render')
            step('0 30 0') # Let the real entrance and landing settle first.
            for attempt in range(9):
                print("VIS HALT CHECK",attempt,cmd('v',r'^QA NATIVE VIS HANDOFF DONE frame (\d+)$'),flush=True)
                if not re.search(r' state=77454 ',cmd('b',r'^QA BEACH .+$')):
                    break
                step('0 180 0')
            before=live()
            print('GAMEPLAY TRAINING PICTURE',cmd('j',r'^QA CAPTURE frame (\d+)$'),flush=True)
            for command,rex in (('z',r'^QA OPENING .+$'),('b',r'^QA BEACH .+$'),('h',r'^QA SOURCE PAD .+$'),('f',r'^QA BEACH CONTROL .+$')):
                print('POST LANDING RAW OBS',cmd(command,rex),flush=True)
            step('100 13 0')
            jumping=live()
            step('0 86 0')
            landing=live()
            # Choose the direction toward the first authored route, rather
            # than the camera's arbitrary current right axis at fade-out.
            basis=cmd('f',r'^QA BEACH CONTROL .+$')
            chart=re.search(r' sm=([-0-9.,]+)',basis)
            rx,rz,fx,fz,*_=map(float,chart[1].split(','))
            dd=rx*fz-rz*fx
            assert abs(dd)>.2,basis
            dx,dz=.545,-.838
            a,b=(dx*fz-dz*fx)/dd,(rx*dz-rz*dx)/dd
            n=math.hypot(a,b)
            step(f'p {int(-a*19800/n)} {int(-b*19800/n)} 0 60 0')
            running=live()
            travelled=math.hypot(running[1][0]-landing[1][0],running[1][2]-landing[1][2])
            print('ORIGINAL TITLE TO GEYSER ROCK NORMAL CONTROLS',before,jumping,landing,running,travelled,flush=True)
            assert travelled>.4 and jumping[1][1]>before[1][1]+.2 and running[0]=='2af8'
            print('AUTHORED VIS WAKE USED', 'SOURCE original target-continue resumed on authenticated Training VIS' in read(g),flush=True)
            print('GAMEPLAY TRAINING AFTER JUMP',cmd('j',r'^QA CAPTURE frame (\d+)$'),flush=True)
            def ledger():
                note=cmd('m',r'^QA ORIGINAL TRAINING LEDGER .+$')
                m=re.search(r'cells=(\d+) orbs=(\d+) flies=(\d+)',note)
                return tuple(int(n) for n in m.groups())
            print('ORIGINAL TRAINING INITIAL TOTALS',ledger(),flush=True)
            actor_file=Path(sys.argv[2])
            authored=json.loads(actor_file.read_text())
            orb=next(a for a in authored if a['aid']==17601 and a['etype']=='money')
            gx,gy,gz,_=orb['trans']
            assert len([a for a in authored if a['etype']=='money'])==50
            prev=1e9;blocked=0
            for j in range(56):
                if ledger()[1]>0:
                    print('ORIGINAL TRAINING COLLECTED VIA NORMAL INPUT',ledger(),flush=True)
                    print('GAMEPLAY FIRST ORB PICTURE',cmd('j',r'^QA CAPTURE frame (\d+)$'),flush=True)
                    break
                stage,(x,y,z)=live()
                assert stage=='2af8'
                dx,dz=gx-x,gz-z
                d=math.hypot(dx,dz)
                blocked=blocked+1 if prev-d<.13 else 0
                prev=d
                sm=cmd('f',r'^QA BEACH CONTROL .+$')
                rxy=re.search(r' sm=([-0-9.,]+)',sm)
                rx,rz,fx,fz,*_=map(float,rxy[1].split(','))
                det=rx*fz-rz*fx
                assert abs(det)>.2,sm
                a,b=(dx*fz-dz*fx)/det,(rx*dz-rz*dx)/det
                h=math.hypot(a,b)
                if h<.2:
                    step('100 17 82')
                    continue
                a,b=-a/h,-b/h
                if blocked:
                    ang=.36*(-1 if blocked%2 else 1)*min(3,blocked)
                    a,b=a*math.cos(ang)-b*math.sin(ang),a*math.sin(ang)+b*math.cos(ang)
                mag=24000 if d>2 else 16000
                ticks=max(8,min(85,int(d*19)))
                if blocked>0 or (d<2.5 and y<gy-.1):
                    step(f'p {int(a*mag)} {int(b*mag)} 100 17 0')
                step(f'p {int(a*mag)} {int(b*mag)} 0 {ticks} 30')
                print('TRAINING AUTHORED ORB ROUTE',j,round(d,4),stage,flush=True)
            step('0 180 0')
            final=cmd('m',r'^QA ORIGINAL TRAINING LEDGER .+$')
            quantities=tuple(int(re.search(rf' {field}=(-?[0-9]+)',final)[1])
                             for field in ('orbs','wallet','local-orbs'))
            print('ORIGINAL TRAINING FIRST ORB PASSED',quantities==(1,1,1),final,flush=True)
            assert quantities==(1,1,1), 'Need all three original counts without a QA award'
            def menus(page,option=None):
                for turn in range(4):
                    row=cmd('y',r'^QA SOURCE PROGRESS .+$')
                    val=re.search(r' screens=([0-9a-f]+),([0-9a-f]+) option=([0-9a-f]+)',row)
                    if val:
                        a,b,x=(int(k,16) for k in val.groups())
                        if a==b==page and (option is None or x==option):
                            print('FRESH STOCK MENU',row,flush=True)
                            return
                    step('0 150 0')
                raise AssertionError(('fresh save menu',page,option,row))
            from hashlib import sha256
            bank=g.parent/'saves3ds'/'slot2.a'
            assert not bank.exists(), 'fresh save slot must initially be empty'
            step('8 14 160'); menus(0)
            step('1 12 140'); menus(3,0)
            for _ in range(4): step('20 12 50')
            menus(3,4)
            step('100 14 165'); menus(17,0)
            step('20 14 95'); menus(17,1)
            step('100 18 45');step('0 420 0')
            assert bank.is_file() and bank.stat().st_size==67584 and 'SOURCE native bank saved slot=2 bank=a generation=1' in read(g)
            digest=sha256(bank.read_bytes()).hexdigest()
            print('FRESH NATIVE SLOT 2 WRITTEN',bank.stat().st_size,digest,flush=True)
            (p/'fresh-save-slot2-sha256.txt').write_text(digest+'\n')

            break
        if ('SOURCE opening B first authored picture' in gs and
            'PLAYSTR stop name=sidekick-human-intro-sequence-b' not in gs and captures<4):
            print('SOURCE PICTURE',cmd('j',r'^QA CAPTURE frame (\d+)$'),flush=True)
            captures+=1
        if ('SOURCE opening C first authored picture' in gs and
            'PLAYSTR stop name=sidekick-human-intro-sequence-c' not in gs and ccaptures<5):
            print('SOURCE C PICTURE',cmd('j',r'^QA CAPTURE frame (\d+)$'),flush=True)
            ccaptures+=1
    assert captures>=2,'did not verify original B picture'
    assert ccaptures>=2,'did not verify original C picture'
    assert "PLAYSTR stop name=sidekick-human-intro-sequence-c" in read(g),"did not reach the end of original C"
    gs=read(g)
    whole=bool(re.search(r'name=training-vis .* typ=8828 verdict=LINKED',gs)) and 'GAMEPLAY: enter training' in gs
    print("EXACT TRAINING BSP TYPE FIXUPS AND NATIVE ENTRY",whole,flush=True)
    if not whole:
        raise RuntimeError("No qualified Training entry")
    assert 'PLAYSTR stop name=sage-intro-sequence-d1' in gs and 'PLAYSTR stop name=sage-intro-sequence-d2' in gs
    assert shore
    print("ORIGINAL SHORE PICTURE VERIFIED",shore,flush=True)
    print("ORIGINAL SAGE PICTURES",sorted(sage),flush=True)
    for line in read(g).splitlines():
        if 'GAMEPLAY: enter' in line or 'aud' in line.lower() and any(x in line.lower() for x in ('stream','voice','open','intro')):
            print(line,flush=True)
finally:
    try:
        fd=os.open(p/'control',os.O_WRONLY|os.O_NONBLOCK)
        try:os.write(fd,b'q\n')
        finally:os.close(fd)
    except OSError:pass
