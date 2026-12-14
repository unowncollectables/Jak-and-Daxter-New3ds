"""Check warped native controls and original later Beach actor in Azahar."""
from math import dist
from pathlib import Path
from sys import argv
import re
p=Path(argv[1])
assert (p/"exit.txt").read_text().split()==["0","0"]
l=(p/"result.log").read_text(errors="replace")
assert "GAMEPLAY: enter beach" in l
assert re.search(r"aid=2230 .*proc=(?!1000)\w+ perm=01000000 type=12f4f0 state=350b4",l)
pos=[tuple(map(float,row)) for row in re.findall(r"xyz=(-?[\d.]+),(-?[\d.]+),(-?[\d.]+) draw=22685",l)]
assert len(pos)>=5
assert abs(pos[-4][2]+200.09)<.1 and abs(pos[-4][1]-3.4244)<.035
assert dist(pos[-3],pos[-4])>1 and pos[-1][1]-pos[-2][1]>1
print("Later original sector grounded and controllable; native first Orb initialized, collection not verified.")
