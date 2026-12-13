#!/usr/bin/env python3
"""Add original Beach-only scenery using local game extraction; no app/save writes."""
import argparse
from hashlib import sha256
import importlib.util
from pathlib import Path
import numpy as np

p=argparse.ArgumentParser(description=__doc__)
for n in ('earlier_private_j3dl','locally_extracted_beach_glb','new_private_j3dl'):p.add_argument(n,type=Path)
a=p.parse_args()
spec=importlib.util.spec_from_file_location('original_beach_scenery',Path(__file__).with_name('restore-original-beach-orb-corridor.py'))
m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
src=a.earlier_private_j3dl.read_bytes()
assert sha256(src).hexdigest()==m.BASE_SHA
assert sha256(a.locally_extracted_beach_glb.read_bytes()).hexdigest()==m.ORIGINAL_SHA
coast=m.append(src,m.Background(a.locally_extracted_beach_glb))
assert sha256(coast).hexdigest()=='5af2ac28f646503264920a4e1a72aefa8872cda1ecf793071c085f3c97406fff'
m.LO=np.array((-104,-3,-208),dtype=np.float32)
m.HI=np.array((-60,33,-149),dtype=np.float32)
east=m.append(coast,m.Background(a.locally_extracted_beach_glb))
assert sha256(east).hexdigest()=='547fc154bf3e4e903cb8db4ca3346c5042838c233d0fe634fdbc238e8dbeb560'
with a.new_private_j3dl.open('xb') as f:f.write(east)
print(len(east),sha256(east).hexdigest())
