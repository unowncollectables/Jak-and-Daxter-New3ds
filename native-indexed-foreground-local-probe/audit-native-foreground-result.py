"""Validate ordinary Geyser route receipts, never use process exit as a gameplay pass."""
from argparse import ArgumentParser
from pathlib import Path
import hashlib
import re
p=ArgumentParser(description=__doc__)
p.add_argument("lane",type=Path)
p.add_argument("--slot-sha",required=True)
p.add_argument("--require-crate",action="store_true")
a=p.parse_args()
base=a.lane/'home/share/azahar-emu/sdmc/jak3ds'
outer=(a.lane/'result.log').read_text(errors='replace')
guest=(base/'jakp0-s2-log.txt').read_text(errors='replace')
assert hashlib.sha256((base/'saves3ds/slot2.a').read_bytes()).hexdigest()==a.slot_sha
assert 'Native cold-load still 1 lifetime, 1 wallet and 1 Geyser Orb' in outer
assert 'Stock saved death bit persisted for original AID17601' in outer
assert 'SOURCE native indexed foreground mesh installed' in guest
assert not re.search(r'\b(warped|teleported|forced stage inject)\b',outer,re.I)
meshes=re.findall(r'^QA SOURCE FG MESH aid=(\d+) .*?appended=(\d+)',guest,re.M)
hit=any(int(n) for actor,n in meshes if actor=='17623')
contact=re.findall(r'^QA TRAINING CONTACT aid=17623 .*',guest,re.M)
attack=re.findall(r'^QA TRAINING ATTACK sent aid=17623 .*',guest,re.M)
responses=re.findall(r'^Original wood crate response: .*aid=17623 .*perm=([a-f0-9]+)',outer,re.M)
broken=any(int(v,16)&4 for v in responses)
print('Original Training save byte-identical; previously earned Orb retained without respawn.')
print(f'Original crate 17623: triangles admitted={hit}, touching pairs={len(contact)}, stock attack sends={len(attack)}, broken={broken}')
if a.require_crate:
    assert hit and attack and broken,'normal crate attack is not verified'
