"""Verify original Sandover floor, staged connector, and native workshop approach."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
import re
import numpy as np
from PIL import Image
from compare_village_floor import read_obj,ray

def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument('lane',type=Path);p.add_argument('collision',type=Path)
    a=p.parse_args()
    assert sha256(a.collision.read_bytes()).hexdigest()=='7128602ba6dc316fb90c5514196191c8ff461c89efdc9097fa9ff719712c1e2b'
    assert (a.lane/'exit.txt').read_text().strip()=='0 0'
    result=(a.lane/'result.log').read_text()
    emu=(a.lane/'emulator.log').read_text()
    assert 'vertices=57968 indices=145551 draws=112' in emu
    assert 'No space left on device' not in emu
    assert 'native workshop approach reached;' in result
    ptn=r'^LOWER VILLAGE checkpoint (.+): capture=(\d+) XYZ=\(([^)]+)\)$'
    samples=re.findall(ptn,result,re.M)
    t=read_obj(a.collision)
    measured=0
    for n,k,s in samples:
        xyz=tuple(map(float,s.split(',')))
        f=ray(t,*xyz)
        assert f and abs(f[0]-xyz[1])<0.35,(n,xyz,f)
        p=a.lane/'shots'/f'f{int(k):06d}.ppm'
        im=np.array(Image.open(p).convert('RGB'))
        assert im.shape==(480,400,3) and np.mean(np.any(im[:240]>8,axis=-1))>0.65,(n,k)
        print(n, k, tuple(round(x,3) for x in xyz),'original floor difference',round(xyz[1]-f[0],4))
        measured+=1
    assert measured>=8
    g=(a.lane/'guest.log').read_text(errors='replace')
    assert set(re.findall(r'sage-intro-sequence-e file=SAISE.STR chunk=(\d+)',g))=={str(x) for x in range(13)}
    assert not re.search(r'^CINE AUDIO .*underrun|^CINE AUDIO .*restart',g,re.I|re.M)
    print(f'{measured} original lower-route floor and visual samples; the added connector is resident in native renderer.')

if __name__=='__main__':main()
