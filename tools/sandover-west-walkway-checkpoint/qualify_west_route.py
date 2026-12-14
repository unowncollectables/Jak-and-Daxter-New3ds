"""Check the original Sandover traversal, renderer, and authored floor without changing gameplay."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
import re
import numpy as np
from PIL import Image
from compare_village_floor import read_obj,ray

def main():
    cli=ArgumentParser(description=__doc__)
    cli.add_argument('lane',type=Path);cli.add_argument('original_collision_obj',type=Path)
    a=cli.parse_args()
    assert sha256(a.original_collision_obj.read_bytes()).hexdigest()=='7128602ba6dc316fb90c5514196191c8ff461c89efdc9097fa9ff719712c1e2b'
    assert a.lane.joinpath('exit.txt').read_text().strip()=='0 0'
    s=(a.lane/'result.log').read_text()
    w=re.findall(r'^WEST ROUTE checkpoint (.+): capture=(\d+) XYZ=\(([^)]+)\)',s,re.M)
    assert len(w)==6,w
    values=[(n,int(f),tuple(map(float,v.split(',')))) for n,f,v in w]
    end=re.search(r'^WEST ROUTE final settled capture=(\d+) XYZ=\(([^)]+)\)$',s,re.M)
    assert end
    xyz=tuple(map(float,end[2].split(',')))
    assert xyz[0]<-163.70 and xyz[1]>40 and 208.4<xyz[2]<212.6
    floor=read_obj(a.original_collision_obj)
    for n,f,v in values+[('settled',int(end[1]),xyz)]:
        image=np.array(Image.open(a.lane/'shots'/f'f{f:06d}.ppm').convert('RGB'))
        top=image[:240]
        assert 0.65<float(np.mean(np.any(top>8,axis=-1))), (n,f)
        y0=ray(floor,*v)
        assert y0 and abs(v[1]-y0[0])<0.18,(n,v,y0)
        print(n, f, tuple(round(z,3) for z in v), 'native/retail floor delta (m)',round(v[1]-y0[0],4))
    print('Final original walkway',xyz,'earlier qualified endpoint -159.1497 x')

if __name__=='__main__':main()
