"""Synthetic exact comparisons against the existing individual camera ray test."""
import numpy as np
from audit_stage import Ray, closest

rng=np.random.default_rng(1997)
tester=Ray()
try:
    E,F,U,R=tuple(np.array(v,dtype=np.float32) for v in ((0,0,0),(0,0,1),(0,1,0),(1,0,0)))
    for k in range(6):
        t=rng.normal(size=(220,3,3)).astype('f4')*np.float32(5)
        t[:,:,2]+=np.float32(k*.77)
        t[-2,:,:]=np.array([(-150,-150,400),(0,150,400),(150,-150,400)])
        t[-1,:,:]=np.array([(-10,-10,910),(0,10,910),(10,-10,910)])
        fov=np.float32(.53)
        width,height=17,13
        z,ids=tester.trace(t,(E,F,U,R,fov),width,height)
        for y in range(height):
            for x in range(width):
                D=F+R*((x+.5)*2/width-1)*(5/3)*fov+U*(1-(y+.5)*2/height)*fov
                expected=closest(E,D,t)
                if np.isinf(expected):
                    assert ids[y,x]<0
                else:
                    assert ids[y,x]>=0 and abs(z[y,x]-expected)<1e-4,(x,y,z[y,x],expected)
    print("Depth grid matches independent scalar witness on 1,326 rays.")
finally:
    tester.close()
