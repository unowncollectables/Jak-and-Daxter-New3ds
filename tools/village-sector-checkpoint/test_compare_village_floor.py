"""ROM-free overlapping/sloped/vertical faces and adjacency check."""
import numpy as np
from compare_village_floor import ray
test = np.array([
    [[0.,1.,0.],[2.,3.,0.],[0.,1.,2.]],   # y=1+x
    [[0.,2.,2.],[2.,2.,0.],[2.,2.,2.]],   # a second floor.
    [[0.,0.,0.],[0.,0.,2.],[2.,0.,0.]],   # below first face.
    [[0.,0.,0.],[0.,3.,2.],[0.,3.,0.]],   # wall, not a floor.
    [[0.,8.,0.],[2.,8.,0.],[0.,8.,2.]],   # roof above the player.
])
assert ray(test,.5,1.5,.5)==[1.5,0.]
assert ray(test,1.,2.,1.)==[2.,0.] # same edge hit de-duplicated.
assert ray(test,0.,1.,1.)==[1.,0.] # vertical face cannot override.
assert ray(test,3.,1.,3.)==[]
assert ray(test,.5,8.,.5)==[8.,1.5,0.]
print('PASS: original-coordinate floor comparator on asset-free geometry.')
