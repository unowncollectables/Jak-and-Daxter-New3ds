"""Serialize only the qualified prototype's roof and cloud positions privately."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
import numpy as np
from merge_village_daylight_roof import decode

STAGE='de2e5654485e7203eb3c57504d0ac6db8990f3f059c95a8264be712f81e84f5d'
ANCHOR=(-1325.10864,11.63529,1063.30444)

def positions(b):
    assert sha256(b).hexdigest()==STAGE
    tx,v,ids,draw=decode(b)
    assert (len(tx),len(v),len(ids),len(draw))==(5,24350,57744,10)
    assert draw[:3]==[(0,12,3,0x30000),(12,54,4,0),(66,54,4,0)]
    assert (ids[:120]<84).all() and (ids[120:]>=84).all()
    return np.ascontiguousarray(v[:84,:3],dtype='<f4').tobytes()

def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument('stage',type=Path);p.add_argument('out',type=Path);a=p.parse_args()
    table=positions(a.stage.read_bytes())
    with a.out.open('xb') as f:f.write(table)
    print('Private positions only:',len(table),sha256(table).hexdigest())

if __name__=='__main__':main()
