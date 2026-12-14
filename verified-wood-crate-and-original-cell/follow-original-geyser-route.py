"""Ordinary-control route driver. Waypoints are private landscape proposals, not state writes."""
from pathlib import Path
import json
import math
import re


def run(path, actor_file, aid, cmd, inspect, game, log):
    route=json.loads(Path(path).read_text())
    assert route['within_goal_bounds'], route['loss']
    actor,=(a for a in json.loads(Path(actor_file).read_text()) if a['aid']==aid)
    gx,gy,gz,_=actor['trans']
    allowed='fuel-cell' if aid==18827 else 'crate'
    assert actor['etype']==allowed
    def player():
        row=inspect('b',r'^QA BEACH .+$')
        r=re.search(r' name=2af8 xyz=([-0-9.]+),([-0-9.]+),([-0-9.]+)',row)
        if not r:raise RuntimeError(('left original Training',row))
        return tuple(map(float,r.groups()))
    def steer(x,z,goalx,goalz,level,angle=0.):
        row=inspect('f',r'^QA BEACH CONTROL .+$')
        r=re.search(r' sm=([-0-9.,]+)',row)
        rx,rz,fx,fz=map(float,r[1].split(',')[:4])
        det=rx*fz-rz*fx
        assert abs(det)>.2,row
        dx,dz=goalx-x,goalz-z
        u,v=-(dx*fz-dz*fx)/det,-(rx*dz-rz*dx)/det
        mag=math.hypot(u,v)
        if mag<.025:return 0,0
        u,v=u*math.cos(angle)-v*math.sin(angle),u*math.sin(angle)+v*math.cos(angle)
        return int(u*level/mag),int(v*level/mag)
    for index,(wx,wy,wz,mode) in enumerate(route['waypoints']):
        last=math.inf;stuck=0
        for n in range(32):
            x,y,z=player()
            dist=math.hypot(wx-x,wz-z)
            if n==0 or n%8==0:
                print(f'Native original Geyser waypoint {index}/{len(route["waypoints"])-1} {mode}: '
                      f'{dist:.2f}m horizontally, {wy-y:+.2f}m vertically',flush=True)
            if dist<(0.85 if mode=="jump" else 1.18) and abs(wy-y)<1.1:
                break
            if y+9.0<wy and dist<8:
                raise RuntimeError(('too low on proper authored route, no warp attempted',index,(x,y,z),wy))
            if mode=='jump':
                if y<wy-1.10 and n%5==0:
                    u,v=steer(x,z,wx,wz,15000)
                    cmd(f'p {u} {v} 100 {max(12,min(37,int(dist*15)))} 0')
                    cmd('100 56 34')
                else:
                    u,v=steer(x,z,wx,wz,14000)
                    cmd(f'p {u} {v} 0 {max(5,min(32,int(dist*10)))} 20')
                continue
            stuck=stuck+1 if last-dist<.12 else 0
            last=dist
            angle=0.0 if stuck<2 else math.copysign(min(0.55,stuck*.14),(-1)**stuck)
            u,v=steer(x,z,wx,wz,25500 if dist>3.5 else 17000,angle)
            cmd(f'p {u} {v} 0 {max(6,min(96,round(dist*16)))} {10 if dist>4 else 18}')
        else:
            raise RuntimeError(('ordinary waypoint blocked',index,mode,(wx,wy,wz),(x,y,z)))

    before=inspect('m',r'^QA ORIGINAL TRAINING LEDGER .*local-orbs=-?\d+$')
    old_c=int(re.search(r' cells=(\d+)',before)[1])
    old_f=int(re.search(r' flies=(\d+)',before)[1])
    actor_regex=rf'^QA GEYSER ACTOR frame=.* aid={aid} .*'
    def active_receipt():
        n=len(re.findall(actor_regex,log.read_text(errors='ignore'),re.M))
        inspect(f'o {aid}',r'^QA GEYSER ACTOR DONE .+$')
        rows=re.findall(actor_regex,log.read_text(errors='ignore'),re.M)
        if len(rows)<=n:raise RuntimeError("no original target actor receipt")
        return rows[-1]
    box=active_receipt()
    assert not int(re.search(r' perm=([0-9a-f]+)',box)[1],16)&4,box
    print('Exact original collectible actor before input:',box,flush=True)
    for attempt in range(6):
        x,y,z=player()
        u,v=steer(x,z,gx,gz,17000)
        if aid==18827:
            cmd(f'p {u} {v} 100 {max(10,min(36,int(math.hypot(x-gx,z-gz)*13)))} 0')
            cmd('100 66 58')
        else:
            cmd(f'p {u} {v} 100 17 0')
            cmd('100 30 25')
            cmd('2 18 125')
        now=inspect('m',r'^QA ORIGINAL TRAINING LEDGER .*local-orbs=-?\d+$')
        cells=int(re.search(r' cells=(\d+)',now)[1])
        flies=int(re.search(r' flies=(\d+)',now)[1])
        final=active_receipt()
        print('Normal collectible attempt',attempt,now,final,flush=True)
        if (aid==18827 and cells==old_c+1) or (aid!=18827 and flies==old_f+1):
            assert int(re.search(r' perm=([0-9a-f]+)',final)[1],16)&4,final
            inspect('j',r'^QA CAPTURE frame (\d+)$')
            return True
    return False
