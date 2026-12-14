"""Assert native Beach actor loading, original clips and real control samples."""
import math
import re
from pathlib import Path
from sys import argv

root=Path(argv[1])
game=root/"home/share/azahar-emu/sdmc/jak3ds/jakp0-s2-log.txt"
log=game.read_text(errors="replace").split("GAMEPLAY: enter beach",1)[1]
assert (root/"exit.txt").read_text().split()==["0","0"]
for witness in (
    "MERC-LIVE Daxter original stance mesh attached at Jak shoulder bone 14.",
    "MERC-LIVE original Jak mesh clip=eichar-stance-loop verts=3328",
    "MERC-LIVE state=target-walk clip=eichar-walk",
    "MERC-LIVE state=target-jump clip=eichar-jump-loop",
    "AUDIO-RPC play=walk-sand2 queued=1",
    "AUDIO-RPC play=jump queued=1",
):
    assert witness in log,witness
lines=(root/"result.log").read_text()
positions=[tuple(map(float,x)) for x in re.findall(r"xyz=(-?[\d.]+),(-?[\d.]+),(-?[\d.]+) draw=45700",lines)]
assert len(positions)>=5
assert math.dist(positions[-4],positions[-3])>2
assert positions[-1][1]-positions[-2][1]>1
print("Original Jak and Daxter loaded; normal walk/jump and sound requests witnessed.")
