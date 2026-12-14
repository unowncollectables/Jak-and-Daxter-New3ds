#!/usr/bin/env python3
"""Follow the original Geyser path and punch a genuine authored wood crate.

Call only in a loaded disposable Azahar test using the native FIFO commands.
No emulator memory writes or stage warps; no save changes.
"""
from pathlib import Path
import json
import math
import os
import re
import sys
import time

def run(lane,actor_file):
    events=lane/"emulator.log"
    fifo=lane/"control"
    def read():return events.read_text(errors="replace")
    def trans(c,pattern):
        n=len(re.findall(pattern,read(),re.M))
        fd=os.open(fifo,os.O_WRONLY|os.O_NONBLOCK)
        try:os.write(fd,(c+"\n").encode())
        finally:os.close(fd)
        end=time.monotonic()+90
        while time.monotonic()<end:
            data=read()
            m=re.findall(pattern,data[:data.rfind("\n")+1],re.M)
            if len(m)>n:return m[-1]
            if "Exception Type:" in data or "QA END" in data:break
            time.sleep(.06)
        raise RuntimeError(c)
    def step(c):return trans(c,r"^QA READY frame (\d+)$")
    def player():
        row=trans("b",r"^QA BEACH .+$")
        m=re.search(r" name=(\w+) xyz=([-\d.,]+)",row)
        assert m and m[1]=="2af8", row
        return tuple(map(float,m[2].split(",")))
    def crate(aid):
        before=len(re.findall(rf"^QA GEYSER ACTOR frame=.* aid={aid} .*",read(),re.M))
        trans(f"o {aid}",r"^QA GEYSER ACTOR DONE .+$")
        hits=re.findall(rf"^QA GEYSER ACTOR frame=.* aid={aid} .*",read(),re.M)
        assert len(hits)==before+1
        row=hits[-1]
        return int(re.search(r" perm=([0-9a-f]+)",row)[1],16),row
    def level_axes():
        row=trans("f",r"^QA BEACH CONTROL .+$")
        return tuple(map(float,re.search(r" sm=([-0-9.,]+)",row)[1].split(",")))[:4]
    data=json.loads(actor_file.read_text())
    aid=17623
    actor,=(a for a in data if a["aid"]==aid)
    assert actor["etype"]=="crate" and actor["lump"].get("crate-type","wood")=="wood"
    assert actor["lump"].get("eco-info") is None
    gx,gy,gz,_=actor["trans"]
    initial,row=crate(aid)
    assert initial&4==0,row
    travelled=math.inf
    blocked=0
    for j in range(76):
        x,y,z=player()
        dx,dz=gx-x,gz-z
        d=math.hypot(dx,dz)
        print("Native wood crate approach",j,d,(x,y,z),flush=True)
        # A now-solid original crate stops Jak outside the old approach threshold.
        if d<2.2 and abs(y-gy)<.7:break
        blocked=blocked+1 if travelled-d<.10 else 0
        travelled=d
        rx,rz,fx,fz=level_axes()
        det=rx*fz-rz*fx
        assert abs(det)>.2
        a,b=-(dx*fz-dz*fx)/det,-(rx*dz-rz*dx)/det
        h=math.hypot(a,b)
        if h<.1:raise RuntimeError("authored crate is not reachable with its current vertical geometry")
        angle=.25*(-1 if blocked%2 else 1)*min(4,blocked)
        a,b=a*math.cos(angle)-b*math.sin(angle),a*math.sin(angle)+b*math.cos(angle)
        level=24000 if d>3 else 16500
        buttons="100" if blocked==3 else "0"
        step(f"p {int(a*level/h)} {int(b*level/h)} {buttons} {max(5,min(70,int(d*13)))} 24")
    else:raise RuntimeError("couldn't approach the original crate within this normal-control route")
    held_rows=0
    for index in range(6):
        x,y,z=player()
        dx,dz=gx-x,gz-z
        distance=math.hypot(dx,dz)
        rx,rz,fx,fz=level_axes()
        det=rx*fz-rz*fx
        assert abs(det)>.2
        a,b=-(dx*fz-dz*fx)/det,-(rx*dz-rz*dx)/det
        h=math.hypot(a,b)
        if index in (1,2,4) and distance>.65 and h>.1:
            # Close slightly using the real movement vector, not a warp.
            step(f"p {int(16000*a/h)} {int(16000*b/h)} 0 {max(3,min(11,int(9*distance)))} 12")
        if index==0:
            step(f"p {int(17000*a/h) if h>.1 else 0} {int(17000*b/h) if h>.1 else 0} 2 15 55")
            # ordinary ground punch with movement aimed at the original actor
        elif index==3:
            step("1 17 46")    # ordinary stock circle spin
        elif index==5:
            step(f"p {int(15500*a/h) if h>.1 else 0} {int(15500*b/h) if h>.1 else 0} 2 14 55")
        else:
            step("2 16 58")
        all_rows=[line for line in read().splitlines() if line.startswith("QA PUNCH EDGE")]
        pulses=all_rows[held_rows:]
        held_rows=len(all_rows)
        if index!=3:
            assert pulses,"use a host built with observe-native-punch.py"
            assert any("abs=8000 " in line for line in pulses),pulses
            print("Native attack input receipt:",pulses[0],pulses[-1],flush=True)
        after,row=crate(aid)
        print("Original wood crate response:",index,distance,row,flush=True)
        if after&4:
            trans("j",r"^QA CAPTURE frame (\d+)$")
            return
    raise AssertionError(("crate did not break with normal held inputs and multiple distances",row))

if __name__=="__main__":
    run(Path(sys.argv[1]),Path(sys.argv[2]))
