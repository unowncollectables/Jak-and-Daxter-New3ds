"""Read-only supplemental Azahar check after a normally played fatal hit."""
import math,os,re,sys,time
from pathlib import Path
root=Path(sys.argv[1]); path=root/'emulator.log'
def log():
    return path.read_text(errors='replace').rpartition('\n')[0]+'\n' if path.exists() else ''
def wait(pattern,from_count=0):
    for _ in range(1400):
        m=re.findall(pattern,log(),re.M)
        if len(m)>from_count:return m[-1]
        if 'Exception Type: Undefined Instruction' in log():break
        time.sleep(.09)
    raise RuntimeError(pattern)
def send(s):
    fd=os.open(root/'control',os.O_WRONLY|os.O_NONBLOCK)
    try:os.write(fd,(s+'\n').encode())
    finally:os.close(fd)
def call(s,pattern):
    old=len(re.findall(pattern,log(),re.M));send(s);return wait(pattern,old)
def state():
    return call('l',r'^QA ORIGINAL RESPawn DONE .+$')
def ring():
    return call('z',r'^QA STOCK DEATH LOG DONE .+$')
try:
    wait(r'^QA RESTORE 1$');wait(r'^QA READY frame (\d+)$')
    state(); ring()
    for i in range(6):
        call('0 255 0',r'^QA READY frame (\d+)$')
        state(); ring()
        res=[x for x in log().splitlines() if re.match(r'QA ORIGINAL RESPawn frame=\d+ target=',x)]
        row=res[-1]
        print('Stock death wait:',row,flush=True)
        h=float(re.search(r'health=([-0-9.]+)',row)[1])
        if h>0. and re.search(r' state=(ba174|baa14)/\w+',row):
            origin=call('b',r'^QA BEACH .+$')
            q=lambda v:tuple(map(float,re.search(r' xyz=([-0-9.]+),([-0-9.]+),([-0-9.]+)',v).groups()))
            assert ' name=2af8 ' in origin,origin
            for p in ('p 0 -17500 0 65 20','p 0 17500 0 65 20','p 17500 0 65 20'):
                call(p,r'^QA READY frame (\d+)$')
                moved=call('b',r'^QA BEACH .+$')
                if ' name=2af8 ' in moved and math.dist(q(origin),q(moved))>.45:break
            else:raise RuntimeError(('Health returned, but normal walking has not been verified',origin,moved))
            print('Original upper-spike death cutscene returned health and normal walking:',row,origin,moved,flush=True)
            break
    else:
        raise RuntimeError('Upper damage death did not respawn after 1530 unmodified frames in this exact build.')
finally:
    for s in [x for x in log().splitlines() if x.startswith(('QA DEATH ART','QA DEATH CAMERA','QA STOCK DEATH LOG','QA ORIGINAL RESPawn state'))][-54:]:
        print(s,flush=True)
    try:send('q')
    except OSError:pass
