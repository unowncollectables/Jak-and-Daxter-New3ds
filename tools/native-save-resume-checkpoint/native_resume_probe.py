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
def snap(label):
    rows=re.findall(r'^PROGRESS frame=(\d+) p=([0-9a-f]+) pos=(\d+) disp=(-?\d+)/(-?\d+) option=(-?\d+)$',read(game),re.M)
    assert rows
    prev=read(log).count('QA PROGRESS DATA')
    push('r '+rows[-1][1])
    for _ in range(60):
        if read(log).count('QA PROGRESS DATA')>prev:
            print('Captured native progress state',label,rows[-1],flush=True)
            return
        time.sleep(.05)
    raise RuntimeError('No native state capture')
def state(page,option=None):
    for attempt in range(3):
        rows=re.findall(r'^PROGRESS frame=(\d+) p=([0-9a-f]+) pos=(\d+) disp=(-?\d+)/(-?\d+) option=(-?\d+)$',read(game),re.M)
        if rows and int(rows[-1][3])==page and int(rows[-1][4])==page and (option is None or int(rows[-1][5])==option):
            print('Progress native',rows[-1],flush=True)
            return
        if attempt<2:cmd('0 450 0')
    raise AssertionError((page,option,rows[-8:]))
try:
    their={p.name:sha256(p.read_bytes()).hexdigest() for p in slots.glob('slot1.?')}
    assert their
    first=wait_ready()
    assert 'LIVE title presented' in read(game)
    cmd('8 18 52')
    cmd('20 18 52')
    cmd('100 28 120')
    cmd('100 32 500')
    for _ in range(4):
        if re.search(r'LIVE target frame=\d+ .*level=65404 state=.*?/target-stance',read(game)):break
        cmd('0 1800 0')
    else:raise RuntimeError('No native live Training.')
    assert 'MC native load slot=1 result=1' in read(game)
    cmd('0 30 0','playing-before')
    cmd('8 14 160','pause');state(0);snap('pause')
    cmd('1 12 140','settings');state(3,0);snap('settings')
    for n in range(4):
        cmd('20 12 50','settings-save' if n==3 else None)
    state(3,4)
    cmd('100 14 165','save');state(17,0)
    snap('save')
    cmd('20 14 95','save-slot2');state(17,1);snap('slot2')
    cmd('100 18 45','save-working');snap('saving-or-transition')
    cmd('0 420 0','after-save');snap('after-save')
    d=read(game)
    assert 'MC native save slot=2 result=1 generation=1' in d,d[-4000:]
    for p in slots.glob('slot1.?'):assert sha256(p.read_bytes()).hexdigest()==their[p.name]
    bank=slots/'slot2.a'
    assert bank.stat().st_size==67584
    saved=sha256(bank.read_bytes()).hexdigest()
    print('Saved exact new bank',saved,flush=True)
    state(3,4);snap('returned-to-native-options')
    cmd('20 12 45')
    cmd('20 12 70','back-from-options');state(3,6)
    cmd('100 14 225','returned-to-native-pause');state(0,0);snap('returned-to-native-pause')
    cmd('8 12 240','resume-gameplay')
    hits=r'TRA controls frame=\d+ target=([^,]+),([^,]+),([^ ]+)'
    first=re.findall(hits,read(game))
    assert first, 'No target observation before moving'
    cmd('p 0 -18000 0 75 105','ordinary-movement-after-save')
    last=re.findall(hits,read(game))
    assert last and len(last)>len(first)
    start=tuple(map(float,first[-1])); end=tuple(map(float,last[-1]))
    assert (start[0]-end[0])**2+(start[2]-end[2])**2>.04,(start,end)
    assert sha256(bank.read_bytes()).hexdigest()==saved
    print('Native save, menu pop, START resume and ordinary movement:',start,end,flush=True)
finally:
    try:push('q')
    except OSError:pass
