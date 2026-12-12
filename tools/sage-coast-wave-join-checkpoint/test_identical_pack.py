"""ROM-free packing fixtures including distinct bit patterns with equal floats."""
import numpy as np
from combine_wave_and_shore import stable_identical

v=np.zeros((7,8),dtype="<f4")
v[1,0]=np.float32(-0.)
v[2,0]=np.float32(+0.)
v[3,3]=.5
v[3,7]=.75
v[4]=v[3]
v[5,7]=.125
v[6]=v[1]
i=np.array([6,4,0,1,5,3,2],dtype="<u2")
v1,i1=stable_identical(v,i)
assert len(v1)==4
assert i1.tolist()==[1,2,0,1,3,2,0]
assert v[i].tobytes()==v1[i1].tobytes()
print("Stable bit-exact vertex packing passed, including signed zero.")
