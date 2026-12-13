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

    def hop(x,y,z,wx,wy,wz,second=False,style=0):
        # No native game-state writes. Each pulse is a documented controller action.
        d=math.hypot(x-wx,z-wz)
        def push_toward(level, action, frames, settle):
            u,v=steer(x,z,wx,wz,level)
            cmd(f'p {u} {v} {action} {frames} {settle}')
        if style==1:
            cmd('c00 28 0') # stationary crouch, followed by original high jump
            cmd('d00 18 0')
        else:
            push_toward(29800 if d>2.0 else 19600,'100',18,0)
        x,y,z=player()
        d=math.hypot(x-wx,z-wz)
        push_toward(28900 if d>2.0 else 16500,'0',7,0)
        x,y,z=player()
        d=math.hypot(x-wx,z-wz)
        if second and style!=1:
            push_toward(29000 if d>2.0 else 14200,'100',15,1)
        for step in range(8):
            old_y=y
            x,y,z=player()
            d=math.hypot(x-wx,z-wz)
            if d<.58 or step>=4 and y<wy-1.0 and y<old_y-.15:
                cmd('0 48 0')
                break
            push_toward(28200 if d>1.5 else 16800,'0',
                        max(7,min(25,round(d*11))),0)
        cmd('0 37 0')
        return player()

    for index,(wx,wy,wz,mode) in enumerate(route['waypoints']):
        best=math.inf; stale=0; hops=0
        for n in range(26):
            x,y,z=player()
            dist=math.hypot(wx-x,wz-z)
            if n==0 or n%6==0:
                print(f'Native original Geyser waypoint {index}/{len(route["waypoints"])-1} {mode}: '
                      f'{dist:.2f}m horizontally, {wy-y:+.2f}m vertically; {x:.4f}, {y:.4f}, {z:.4f}',flush=True)
            last=log.read_text(errors='ignore').rsplit('QA TARGET MOTION frame=',1)[-1]
            flags=re.search(r'flags=([0-9a-f]+)',last)
            standing=bool(flags and int(flags[1],16)&1)
            if dist<(1.22 if mode=="jump" else 1.45) and standing and y>=wy-(.63 if mode=="jump" else .85):
                if index==13:
                    print('Original ledger after the first real climb:',inspect('m',r'^QA ORIGINAL TRAINING LEDGER .*local-orbs=-?\d+$'),flush=True)
                if mode=='jump':
                    inspect('j',r'^QA CAPTURE frame (\d+)$')
                break
            if y+9.0<wy and dist<8:
                raise RuntimeError(('too low on proper authored route, no warp attempted',index,(x,y,z),wy))
            stale=0 if dist+.17<best else stale+1
            best=min(best,dist)
            if hops<5 and ((mode=='jump' and ((n==0 and (dist<=8)) or (stale>=3 and y<wy-.65)))
                           or (mode=='walk' and stale>=5 and dist<6.5)):
                variant_angle=0. if hops in (0,1) else (.13 if hops%2==0 else -.13)
                if index==13 and hops>=1 and x>-1286.65 and y<8.1:
                    u,v=steer(x,z,-1287.5,1015.6,22000)
                    cmd(f'p {u} {v} 0 44 18')
                    x,y,z=player()
                hx=wx+variant_angle*(wz-z); hz=wz-variant_angle*(wx-x)
                q=hop(x,y,z,hx,wy,hz,second=(mode=='jump' or wy-y>1.4),style=1 if ((hops%3==0 and wy-y>1.6) or hops%3==1) else 0)
                print(f'Ordinary pad jump {index}:{hops+1} from {(x,y,z)} to {q}',flush=True)
                hops+=1; stale=0
                continue
            angle=0.0 if stale<2 else math.copysign(min(0.51,stale*.12),(-1)**stale)
            u,v=steer(x,z,wx,wz,25500 if dist>3.2 else 17500,angle)
            cmd(f'p {u} {v} 0 {max(6,min(89,round(dist*15)))} {8 if dist>3 else 13}')
        else:
            inspect('j',r'^QA CAPTURE frame (\d+)$')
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
            hop(x,y,z,gx,gy,gz,second=(attempt>=2))
            cmd('0 150 0')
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
