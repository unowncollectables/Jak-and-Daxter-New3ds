"""Use only stock controls, checking the selected native settings and save slot."""
import os,re,time,sys
from pathlib import Path
from hashlib import sha256
lane=Path(sys.argv[1]); game=lane/'home/share/azahar-emu/sdmc/jak3ds/jakp0-s2-log.txt'
log=lane/'emulator.log'; fifo=lane/'control'; slots=game.parent/'saves3ds'
def read(p):
    return p.read_text(errors='ignore') if p.exists() else ''
def ready():
    return [int(v) for v in re.findall(r'^QA READY frame (\d+)$',read(log),re.M)]
def push(action):
    fd=os.open(fifo,os.O_WRONLY|os.O_NONBLOCK)
    try:os.write(fd,(action+'\n').encode())
    finally:os.close(fd)
def wait_ready(after=0):
    deadline=time.monotonic()+180
    while time.monotonic()<deadline:
        f=ready()
        if f and f[-1]>after:return f[-1]
        if 'QA END' in read(log):break
        time.sleep(.15)
    raise RuntimeError(f'No emulator ready after {after}')
def cmd(s, title=None):
    prev=ready()[-1];push(s)
    f=wait_ready(prev)
    if title is not None:print(f'{title} {f-1}',flush=True)
    return f
def state(page,option=None):
    for attempt in range(3):
        rows=re.findall(r'^PROGRESS frame=(\d+) p=([0-9a-f]+) pos=(\d+) disp=(-?\d+)/(-?\d+) option=(-?\d+)$',read(game),re.M)
        if rows and int(rows[-1][3])==page and int(rows[-1][4])==page and (option is None or int(rows[-1][5])==option):
            print('Progress native',rows[-1],flush=True)
            return int(rows[-1][5])
        if attempt<2:cmd('0 450 0')
    raise AssertionError((page,option,rows[-8:]))
try:
    bank=slots/'slot2.a'
    saved=sha256(bank.read_bytes()).hexdigest()
    assert bank.stat().st_size==67584
    wait_ready()
    assert 'LIVE title presented' in read(game)
    cmd('8 18 52')
    cmd('20 18 52')
    cmd('100 28 150');state(16,0)
    cmd('20 16 100');state(16,1)
    cmd('100 24 550')
    for _ in range(5):
        if re.search(r'LIVE target frame=\d+ .*level=65404 state=.*?/target-stance',read(game)):break
        cmd('0 1500 0')
    else:raise RuntimeError('Cold-loaded game did not reach actual Training.')
    assert 'MC native load slot=2 result=1 generation=1' in read(game)
    assert sha256(bank.read_bytes()).hexdigest()==saved
    cmd('0 30 0','cold-return')
    cmd('p 0 -15000 0 50 45','cold-move')
    samples=[]
    for n in range(3):
        push('t')
        for _ in range(140):
            hits=[l for l in read(log).splitlines() if l.startswith('QA TRAINING SKY')]
            if len(hits)==n+1: break
            time.sleep(.05)
        else: raise RuntimeError('No read-only native sky state was observed.')
        print(hits[-1],flush=True)
        m=re.search(r'native-sky-key=([0-9a-f]+) descriptor=([0-9a-f]+) texture=([0-9a-f]+) sample=([0-9a-f]+)',hits[-1])
        assert m
        samples.append(tuple(int(v,16) for v in m.groups()))
        if n<2:cmd('p 0 -15000 0 135 15','camera-move')
    assert all(k!=0xffffffff and d for k,d,_,_ in samples),samples
    assert len({k for k,*_ in samples})>=2,samples
    assert len({d for _,d,*_ in samples})==1
    print('Native texture mix changed from the real clock. Bank stayed unchanged:',saved,flush=True)
finally:
    try:push('q')
    except OSError:pass
