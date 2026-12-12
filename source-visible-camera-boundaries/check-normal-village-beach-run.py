"""Audit an isolated emulator route. This is not a physical-hardware receipt."""
from argparse import ArgumentParser
import math
from pathlib import Path
import re

POSITION=re.compile(
    r'^QA BEACH frame=(\d+) target=([0-9a-f]+) state=[0-9a-f]+ '
    r'level=[0-9a-f]+ name=([0-9a-f]+) xyz=([\d.,-]+)',re.M)
SHOT=re.compile(
    r'^QA SOURCE GATE frame=\d+ camera=[\d.,-]+ sampled=([\d.,-]+)',re.M)

def verify(emulator,guest,handoff_only=False):
    disallowed=('QA PRIVATE native move','QA DISPOSABLE COAST REPOSITION','QA RESTORE','Exception Type:')
    if any(x in emulator or x in guest for x in disallowed):
        raise ValueError('assisted route or emulator exception')
    e=list(POSITION.finditer(emulator))
    q=[(int(x[1]),x[2],x[3],tuple(map(float,x[4].split(',')))) for x in e]
    if len(q)<200 or q[0][2]!='2d98' or q[-1][2]!='2dc0':
        raise ValueError('missing ordinary Sandover-to-Beach route')
    if len({p[1] for p in q})!=1:
        raise ValueError('native target identity changed')
    if any(math.dist(a[3],b[3])>5.5 for a,b in zip(q,q[1:])):
        raise ValueError('route has a discontinuity')
    for aid,span in ((765,(155.,171.,17.,22.)),(764,(107.,125.,10.,17.))):
        z0,z1,y0,y1=span
        h=[p[3][1] for p in q if p[2]=='2d98' and z0<p[3][2]<z1]
        if len(h)<6 or any(not y0<y<y1 for y in h) or f'SOURCE Village bridge authored pose refreshed AID {aid}' not in guest:
            raise ValueError(f'no natural support across authored bridge {aid}')
    eye=[tuple(map(float,x.split(','))) for x in SHOT.findall(emulator)]
    if len(eye)<2 or max(math.dist(eye[0],u) for u in eye)<2.:
        raise ValueError('the original camera boundary did not receive moving eye samples')
    if not all(word in guest for word in
               ('LIVE title presented','SOURCE original level-setup after native continue 2dc0 actual 2dc0',
                'GAMEPLAY: enter beach','SOURCE VIEW stage=3')):
        raise ValueError('no original checkpoint, level ownership, and Beach render combination')
    b=[p[3] for p in q if p[2]=='2dc0']
    if not handoff_only:
        if 'SOURCE VIEW first camera' not in guest.split('SOURCE VIEW stage=3',1)[1]:
            raise ValueError('no completed first Beach draw')
        if math.hypot(b[-1][0]-b[0][0],b[-1][2]-b[0][2])<=.15:
            raise ValueError('no subsequent normal movement in native Beach')
    print('Verified same target, both original bridges, and the original native Beach handoff.'
          + (' Beach movement was not required by this audit.' if handoff_only else ' Movement and the first Beach draw verified.'))
    print('Native route samples:',len(q),'first Beach',b[0],'last Beach',b[-1])

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    p.add_argument('emulator_log',type=Path)
    p.add_argument('guest_log',type=Path)
    p.add_argument('--handoff-only',action='store_true')
    a=p.parse_args()
    verify(a.emulator_log.read_text(errors='replace'),a.guest_log.read_text(errors='replace'),a.handoff_only)
