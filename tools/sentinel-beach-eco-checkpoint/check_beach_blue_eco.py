"""Verify the actual Blue Eco actor and native touching pair in a preview lane."""
from math import dist
from pathlib import Path
from sys import argv
import re

r=Path(argv[1])
assert (r/"exit.txt").read_text().split()==["0","0"]
g=(r/"home/share/azahar-emu/sdmc/jak3ds/jakp0-s2-log.txt").read_text(errors="replace")
l=(r/"result.log").read_text(errors="replace")
assert "GAMEPLAY: enter beach" in g
assert "AUDIO-RPC play=blue-eco-idle" in g
assert re.search(r"aid=14465 .*proc=\w+ perm=00000000 type=11dc70 state=34d14",l)
pairs=0
for ln in l.splitlines():
    if not ln.startswith("QA BEACH CONTACT") or " pair0=" not in ln:continue
    v=re.findall(r"sphere[01]=([-0-9.,]+) masks=([0-9a-f]+)/([0-9a-f]+)",ln)
    assert len(v)==2
    a,b=(list(map(float,q[0].split(","))) for q in v)
    assert int(v[0][1],16)&int(v[1][2],16) and int(v[1][1],16)&int(v[0][2],16)
    assert dist(a[:3],b[:3])<a[3]+b[3]
    pairs+=1
assert pairs>0
print("Original Blue Eco actor plus",pairs,"native overlapping pair samples.")
print("Pickup audio cue witnessed:" ,"AUDIO-RPC play=b-eco-pickup" in g)
