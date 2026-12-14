"""Synthetic no-game-data checks for depth and triangle coverage."""
import numpy as np
from check_beach_mark import closest
eye=np.zeros(3)
d=np.array([0.,0.,1.])
# Area one visible face, one in the far plane, and one shifted aside.
a=np.array([[[-1.,-1.,3.],[1.,-1.,3.],[0.,1.,3.]],
            [[-1.,-1.,451.],[1.,-1.,451.],[0.,1.,451.]],
            [[3.,3.,2.],[5.,3.,2.],[3.,5.,2.]]])
assert closest(eye,d,a)==3.0
assert closest(eye,d,a[:1,::-1,:])==3.0
assert np.isinf(closest(eye,d,a[1:]))
print("Triangle probe: original-side facing, near surface choice, far and disjoint rejection.")
