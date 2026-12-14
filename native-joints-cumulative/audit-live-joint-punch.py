"""Cross-check independent gameplay, genuine joint data, and authored crate receipts."""
from pathlib import Path
from argparse import ArgumentParser
import math
import re
p=ArgumentParser(description=__doc__)
p.add_argument("lane",type=Path)
p.add_argument("--require-ground",action="store_true")
p.add_argument("--require-animated-fist",action="store_true")
p.add_argument("--require-break",action="store_true")
a=p.parse_args()
lane=a.lane
res=(lane/'result.log').read_text(errors='replace')
guest=(lane/'home/share/azahar-emu/sdmc/jak3ds/jakp0-s2-log.txt').read_text(errors='replace')
grounded='PASS ground remains active after the original punch' in res
mats=re.findall(r'QA ATTACK JOINT strike-b .* trans=\(([^)]+)\) w=([0-9a-f]+)',guest)
coords=[]
for row,bits in mats:
    xyz=tuple(map(float,row.split(',')))
    if int(bits,16) and all(map(math.isfinite,xyz)) and max(map(abs,xyz))>1:
        coords.append(xyz)
owner_world=bool(re.search(r'SOURCE native joint packet .* fist-valid=1',guest))
animated=len(set(coords))>1 and owner_world
crate_xyz=[]
for row,bits in re.findall(r'QA ATTACK JOINT static-mesh .* trans=\(([^)]+)\) w=([0-9a-f]+)',guest):
    xyz=tuple(map(float,row.split(',')))
    if int(bits,16) and all(map(math.isfinite,xyz)) and max(map(abs,xyz))>1:
        crate_xyz.append(xyz)
attack='QA TRAINING ATTACK sent aid=17623 ' in guest
dead=any(int(perm,16)&4 for perm in re.findall(r'Original wood crate response: .*aid=17623 .*perm=([a-f0-9]+)',res))
print(f'Ground holds through first normal punch: {grounded}')
print(f'Native fist joint world matrices move: {animated} ({len(set(coords))} distinct observed positions); live matrix dispatch receipt={owner_world}')
print(f'Original crate mesh matrices at real world points: {len(set(crate_xyz))} observations')
print(f'Original crate attack event={attack}, original crate permanent death flag={dead}')
if a.require_ground: assert grounded
if a.require_animated_fist: assert animated
if a.require_break: assert crate_xyz and attack and dead
