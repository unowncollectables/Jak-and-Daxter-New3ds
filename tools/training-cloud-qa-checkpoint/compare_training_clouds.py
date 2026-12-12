"""Check native Azahar frames with scrolling and frozen original clouds."""
import argparse
from pathlib import Path
import re
import numpy as np
from PIL import Image

def audit(root,frozen):
    text=(root/'emulator.log').read_text()
    assert (root/'exit.txt').read_text().strip()=='0 0'
    sky=re.findall(r'cloud-UV=([0-9a-f,]+)',text)
    rows=re.findall(r'QA CLOUD STAGE frame=(\d+) ptr=([0-9a-f]+) updated=(\d+) drawn=(\d+) uv=([0-9a-f]+)',text)
    assert len(sky)==len(rows)==3 and len(set(sky))==3
    for (_,ptr,updates,draws,_) in rows:
        assert int(ptr,16) and int(updates)>0 and int(draws)==2*int(updates)
    assert len({row[-1] for row in rows})==(1 if frozen else 3)
    return tuple(np.array(Image.open(root/'shots'/f'f{int(fr)-1:06d}.ppm').convert('RGB')) for fr,*_ in rows[1:])

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('moving',type=Path);p.add_argument('frozen',type=Path)
    a=p.parse_args()
    moving,frozen=audit(a.moving,False),audit(a.frozen,True)
    assert len({im[240:].tobytes() for im in (*moving,*frozen)})==1,'Journal changed'
    # The right-hand rectangle contains only native sky. A spatial second
    # difference removes the gently sloped low-frequency day-clock gradient.
    def rock(im):return im[23:36,80:175]
    def detail(pair):
        roi=[im[6:46,349:397].astype('i2') for im in pair]
        delta=roi[1]-roi[0]
        k=np.diff(delta,n=2,axis=1)
        return delta,k
    d,k=detail(moving);c,h=detail(frozen)
    live=float(np.mean(np.abs(k)));still=float(np.mean(np.abs(h)))
    flicker=int(np.count_nonzero(np.any(rock(moving[0])!=rock(moving[1]),axis=-1)))
    assert live>still+0.43,(live,still)
    assert flicker<=14,flicker
    print('Sky-only native pixels changed:',np.count_nonzero(np.any(d,axis=-1)),'moving;',np.count_nonzero(np.any(c,axis=-1)),'frozen')
    print(f'Temporal spatial detail {live:.3f} moving vs {still:.3f} frozen; rock band {flicker} pixels changed; Journal pixel-identical.')

if __name__=='__main__':main()
