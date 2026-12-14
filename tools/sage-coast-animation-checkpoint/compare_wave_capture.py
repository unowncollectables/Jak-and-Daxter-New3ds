"""Find matched emulated camera views before looking for actual wave differences."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from PIL import Image
import numpy as np

def load(q):
    result={}
    for p in sorted(q.glob("f*.ppm")):
        f=int(p.stem[1:])
        if not 10080<=f<=11040: continue
        a=np.array(Image.open(p))
        assert a.shape==(480,400,3),a.shape
        # Sky/lighthouse and actual unchanged cliff top fix a camera pose.
        if len(np.unique(a[:84].reshape(-1,3),axis=0))<100:continue
        k=sha256(a[:84].tobytes()).digest()
        result[k]=(f,a,p)
    return result

def main(a,b):
    reference=load(a)
    wave=load(b)
    results=[]
    n=0
    for k in reference.keys() & wave.keys():
        fa,im,p=reference[k]; fb,other,q=wave[k]
        assert np.array_equal(im[:84],other[:84])
        if not np.array_equal(im[240:],other[240:]):continue
        d=np.max(np.abs(im[84:240].astype('i2')-other[84:240]),axis=2)
        changed=(d>=4)
        n+=1
        if not np.any(changed):continue
        y,x=np.where(changed)
        results.append((int(changed.sum()),fa,fb,(min(x),min(y)+84,max(x),max(y)+84),str(p),str(q)))
    print(f"Matched {n} distinct camera views with the exact same Journal; {len(results)} differ by four or more channel levels below row 84.")
    for r in sorted(results,reverse=True)[:12]:
        print(*r)
if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    p.add_argument("frozen",type=Path);p.add_argument("moving",type=Path)
    a=p.parse_args();main(a.frozen,a.moving)
