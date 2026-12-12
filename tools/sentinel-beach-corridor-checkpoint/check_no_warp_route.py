"""Audit an isolated original Beach run: real start, normal controls and rendering."""
from hashlib import sha256
from pathlib import Path
import math,re,sys
from check_beach_entry_floor import heights

lane=Path(sys.argv[1])
raw=Path(sys.argv[2]).read_bytes()
assert sha256(raw).hexdigest()=="1d61c04b6797791ad1f08b01a8e97b47740e2ea106164771675a8fc27978fa28"
g=(lane/"home/share/azahar-emu/sdmc/jak3ds/jakp0-s2-log.txt").read_text(errors="replace")
e=(lane/"emulator.log").read_text(errors="replace")
r=(lane/"result.log").read_text(errors="replace")
assert (lane/"exit.txt").read_text().strip()=="0 0"
assert "LIVE title presented" in g and "MC native load slot=1 result=1" in g and "GAMEPLAY: enter beach" in g
assert "AUDIO-RPC play=walk-sand2 queued=1" in g
assert "Native no-warp route complete:" in r and "QA RESTORE" not in e
assert "Undefined Instruction" not in e and not (lane/"load.state").exists()
points=re.findall(r'^QA BEACH frame=(\d+) target=([0-9a-f]+) state=[0-9a-f]+ level=[0-9a-f]+ name=([0-9a-f]+) xyz=([-0-9.,]+) draw=(\d+).*$',e,re.M)
assert len(points)>55 and all(x[1:3]==(points[0][1],"2dc0") and x[4]=="47584" for x in points)
xyz=[tuple(map(float,x[3].split(","))) for x in points]
start,finish=xyz[0],xyz[-1]
assert math.dist(start,(-123.2813,2.3139,-54.5688))<.05
dist=math.hypot(start[0]-finish[0],start[2]-finish[2])
assert 50<dist<54 and 0<finish[1]<2 and finish[2]<-106
assert max(math.dist(a,b) for a,b in zip(xyz,xyz[1:]))<2.6
traces=[]
for p in (start, xyz[len(xyz)//2], finish):
    hs=heights(raw,p[0],p[2])
    assert hs and min(abs(y-p[1]) for y in hs)<.07,(p,hs)
    traces.append((p,min(hs,key=lambda t:abs(t-p[1]))))
assert len(set(re.findall(r'^QA BEACH CONTROL frame=(\d+) ',e,re.M)))>53
print(f"{len(xyz)} successive live samples; {dist:.2f} m displacement, original floor contact: {traces}")
