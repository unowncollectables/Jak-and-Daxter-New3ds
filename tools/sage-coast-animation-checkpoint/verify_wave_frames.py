"""Verify every archived native wave sample independently from the packed keys."""
from pathlib import Path
from sys import argv
import numpy as np
from bake_wave_frames import decode,PHASES,ARCHIVE,SLOT,NEAR

def scalar(k, X,Z):
    i,f=divmod(k%2048,32)
    x,z=((int(X)+2304)//3)%32,((int(Z)+2304)//3)%32
    v=np.float32(k256[i,z,x])*512
    w=np.float32(k256[(i+1)%64,z,x])*512
    return (v*(np.float32(1-f/32)*np.float32(.333))+w*(np.float32(f/32)*np.float32(.333)))/4096

def weight(X,Z):
    origin=[(a,b) for a,b in NEAR if a<=X<=a+96 and b<=Z<=b+96]
    assert origin
    u=[]
    for a,b in origin:
        ax,az=X-a,Z-b
        for x,z,d in [(-96,0,ax),(96,0,96-ax),(0,-96,az),(0,96,96-az)]:
            if (a+x,b+z) not in NEAR:
                q=np.clip(d/24,0,1)
                u.append(q*q*(3-2*q))
    return min(u,default=1.)

if __name__=="__main__":
    k256=np.frombuffer(Path(argv[1]).read_bytes(),dtype='i1').reshape(64,32,32)
    tc,v,i,d=decode(Path(argv[2]).read_bytes())
    _,bv,bi,bd=decode(Path(argv[3]).read_bytes())
    assert d==bd and d[2]==(12006,1152,-1,0) and len(d)==83
    assert d[-1][0]+d[-1][1]==len(i)
    count=0; strengths=[]
    for j,f in enumerate(PHASES):
        o=ARCHIVE+SLOT*j
        water=v[i[o:o+1152]]
        ctrl=bv[bi[o:o+1152]]
        assert water[:,[0,2,3,4,5,6,7]].tobytes()==ctrl[:,[0,2,3,4,5,6,7]].tobytes()
        assert not i[o+1152:o+SLOT].any()
        for X,h,Z,*_ in np.unique(water,axis=0):
            assert (int(X)%12,int(Z)%12)==(0,0)
            assert abs(h-scalar(f*2,X,Z)*weight(X,Z))<2e-7
            count+=1
        strengths.append(np.count_nonzero(water[:,1]!=ctrl[:,1]))
    assert strengths[0]==0 and all(n>350 for n in strengths[1:])
    print(f"{count} independently checked vertex samples; all later phase draws differ from frozen, with identical positions in X/Z and colors.")
