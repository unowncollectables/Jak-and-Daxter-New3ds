"""Check both complete matrices and all transform words before aliasing any clip."""
from pathlib import Path
from sys import argv
import numpy as np
from validate_hero_anim import parse_j3da, matrix_at

root=Path(argv[1])
def static_words(a):
    frames=a['num_frames']
    def bits(x):return np.ascontiguousarray(x,dtype='<f4').view('<u4')
    for f in range(frames):
        yield (bits(a['tq'][f]),*tuple(bits(matrix_at(a,m,f)) for m in range(2)))

for actor,first in (('eichar',2),('sidekick',6)):
    source=None
    total=0
    for i in range(first,13):
        d=parse_j3da(root/f'{actor}-opening-e-{i}.j3da')
        a=d['anims'][actor+'-sage-intro-sequence-e']
        for pose in static_words(a):
            if source is None:source=pose
            assert all(np.array_equal(x,y) for x,y in zip(source,pose)),(actor,i)
            total+=1
    print(actor,'all pose words identical:',total,'frames, chunks',first,'through 12')
print('PASS: 16 redundant bone reloads can be skipped; does not alias face, eyes, or camera.')
