"""Require both real no-warp, normal-control bridge witnesses."""
import argparse
from pathlib import Path
import re

POS=re.compile(r'^-?[\d.]+,-?[\d.]+ at (-?[\d.]+),(-?[\d.]+),(-?[\d.]+) d=[\d.]+ stage=2d98 drawn=58752$',re.M)

def check(s):
    if 'Stock Sandover save, no warp:' not in s:
        raise ValueError('Missing stock checkpoint testimony')
    rows=[tuple(map(float,m)) for m in POS.findall(s)]
    for xx,zz,yy in (
        ((-118,-113),(168,174),(20,22.8)),
        ((-114,-109),(161,167),(18.8,21)),
        ((-108,-103),(152,159),(17.4,19.6)),
        ((-102,-98),(146,149),(16.9,18)),
        ((-99,-95),(142,145),(16.9,17.9)),  # distinct route east of original post
        ((-96,-91),(121,126),(14.4,17.3)),
        ((-97,-91),(109,117),(12.0,14.3)),
        ((-100,-94),(100,106),(9.8,11.7)),
        ((-100,-94),(88,94),(8.9,10.5))):
        if not any(xx[0]<=x<=xx[1] and zz[0]<=z<=zz[1] and yy[0]<=y<=yy[1] for x,y,z in rows):
            raise ValueError(f'Missing supported route band z={zz}')
    if 'WAYPOINT_SHOT 166.5 QA CAPTURE frame' not in s or 'WAYPOINT_SHOT 112.5 QA CAPTURE frame' not in s:
        raise ValueError('Missing exact on-span witness frames')
    print('Both original rope bridges crossed from one stock Sandover save in Azahar.')

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('real_witness_log',type=Path)
    a=p.parse_args()
    check(a.real_witness_log.read_text(errors='replace'))
