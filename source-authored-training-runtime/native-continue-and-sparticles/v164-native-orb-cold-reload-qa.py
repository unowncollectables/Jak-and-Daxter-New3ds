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

    def inspect(c,pat):
        before=len(re.findall(pat,read(log),re.M))
        push(c)
        for _ in range(140):
            rows=re.findall(pat,read(log),re.M)
            if len(rows)>before:return rows[-1]
            time.sleep(.05)
        raise RuntimeError(c)
    led=inspect('m',r'^QA ORIGINAL TRAINING LEDGER .+$')
    values=tuple(int(re.search(rf' {field}=(-?[0-9]+)',led)[1])
                for field in ('orbs','wallet','local-orbs'))
    assert values==(1,1,1),led
    print('Native cold-load still 1 lifetime, 1 wallet and 1 Geyser Orb:',led,flush=True)
    at=read(log).count('QA GEYSER ACTOR frame=')
    inspect('o 17601',r'^QA GEYSER ACTOR DONE .+$')
    actor=[s for s in read(log).splitlines() if s.startswith('QA GEYSER ACTOR frame=')][at:]
    assert len(actor)==1 and int(re.search(r' perm=([0-9a-f]+)',actor[0])[1],16)&4,actor
    print('Stock saved death bit persisted for original AID17601:',actor[0],flush=True)
    assert sha256(bank.read_bytes()).hexdigest()==saved
    inspect('j',r'^QA CAPTURE frame (\d+)$')
finally:
    try:push('q')
    except OSError:pass
