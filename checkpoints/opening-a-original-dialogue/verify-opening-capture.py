"""Compare a private Azahar stereo capture to a locally decoded original VAG."""
import sys
import numpy as np
from scipy.signal import correlate

capture_file,reference_file=sys.argv[1:]
c=np.fromfile(capture_file,'<i2')
c=c[:len(c)//2*2].reshape(-1,2).astype('f8').mean(1)
ref=np.fromfile(reference_file,'<i2').astype('f8')
rate=32728
reference=np.interp(np.arange(int(len(ref)*rate/48000))*48000/rate,np.arange(len(ref)),ref)
first=np.flatnonzero(c)[0]
for s in (0.25,2.,9.,18.,27.,36.,48.,60.):
    start=first+round(s*rate)
    v=c[start:start+4096].copy()
    assert len(v)==4096, f'missing capture at {s}s'
    v-=v.mean()
    i=max(0,round((s-.28)*rate)); j=min(len(reference),round((s+.28)*rate)+len(v))
    x=reference[i:j]
    y=correlate(x,v,mode='valid')
    u=np.r_[0,np.cumsum(x**2)]; m=np.r_[0,np.cumsum(x)]; n=len(v)
    e=(u[n:]-u[:-n])-(m[n:]-m[:-n])**2/n
    score=y/np.sqrt(np.maximum(e,1)*np.dot(v,v))
    peak=float(score.max())
    assert np.isfinite(peak) and peak>.98, (s,peak)
    print(f'{s:.2f}s reference match {peak:.5f}')
