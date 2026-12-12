"""Measure the native rendered roof and near cloud against the actual camera."""
from argparse import ArgumentParser
from pathlib import Path
import re
import numpy as np
from PIL import Image

def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument('lane',type=Path)
    p.add_argument('--orb-journal',type=Path,help='Exact earlier normal post-Orb capture to match.')
    a=p.parse_args()
    assert (a.lane/'exit.txt').read_text().strip()=='0 0'
    s=(a.lane/'emulator.log').read_text()
    def v(txt):return tuple(float(x) for x in txt.split(','))
    eye={int(f):v(e) for f,e in re.findall(r'^QA CAMERA frame=(\d+) eye=([0-9.,-]+) target=',s,re.M)}
    mesh={int(f):(v(r),v(c)) for f,r,c in re.findall(r'^QA CAMERA layer frame=(\d+) roof=([0-9.,-]+) clouds=([0-9.,-]+)$',s,re.M)}
    assert len(eye)>=3 and eye.keys()==mesh.keys()
    K=sorted(eye)
    e=np.array([eye[k] for k in K])
    rr=np.array([mesh[k][0] for k in K])
    cc=np.array([mesh[k][1] for k in K])
    err=max(np.abs(np.diff(rr-e,axis=0)).max(),np.abs(np.diff(cc-e,axis=0)).max())
    travelled=float(np.linalg.norm(e[-1]-e[0]))
    assert travelled>(35 if a.orb_journal else 3.5) and err<0.0004,(travelled,err)
    shots=[np.asarray(Image.open(a.lane/'shots'/f'f{k-1:06d}.ppm').convert('RGB')) for k in K]
    if a.orb_journal:
        assert re.search(r'QA ORB ACCOUNT frame \d+ wallet 0.00 lifetime 0.00 geyser 0',s)
        assert len(re.findall(r'QA ORB ACCOUNT frame \d+ wallet 1.00 lifetime 1.00 geyser 1',s))==2
        old=np.asarray(Image.open(a.orb_journal).convert('RGB'))
        assert all(np.array_equal(im[240:],old[240:]) for im in shots[-2:])
        assert not np.array_equal(shots[0][240:],old[240:])
    else:
        assert len({im[240:].tobytes() for im in shots})==1
    holes=[int(np.all(im[:240]==[122,171,200],axis=2).sum()) for im in shots]
    assert not any(holes),holes
    for k,x,y,z in zip(K,e,rr,cc):
        print(k,'eye',x,'roof',y,'cloud',z)
    print(f'{travelled:.3f} m of native eye travel; sky drift {err:.6f} m; uncovered blue pixels {holes}; Journal pixel-identical.')
if __name__=='__main__':main()
