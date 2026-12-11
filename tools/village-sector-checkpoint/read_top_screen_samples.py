"""Quantify exact top-screen samples captured by the native test frontend."""
import argparse,re
from pathlib import Path
import numpy as np
from PIL import Image

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('lane',type=Path)
    a=p.parse_args()
    log=(a.lane/'result.log').read_text()
    frames={}
    for line in log.splitlines():
        if line.startswith(('SANDOVER ROUTE','BALCONY ')):
            f=re.search(r'frame=(\d+)',line)
            if f: frames[int(f[1])]=line
    for n,line in sorted(frames.items()):
        path=a.lane/'shots'/f'f{n:06d}.ppm'
        with Image.open(path) as image:
            assert image.size==(400,480)
            original=np.asarray(image)
            top=original[:240]
            visible=np.any(top!=0,axis=-1)
            bottom=np.any(original[240:]!=0,axis=-1)
            print(f'{n:6}: {np.count_nonzero(visible):5}/96000 top, {np.count_nonzero(bottom):5}/96000 bottom; {line}')
if __name__=='__main__': main()
