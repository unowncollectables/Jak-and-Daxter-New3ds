"""Compare native frames from the known stopped Geyser Rock camera."""
from pathlib import Path
from sys import argv
import numpy as np
from PIL import Image
before,after=(np.asarray(Image.open(Path(p)).convert('RGB')) for p in argv[1:])
assert before.shape==after.shape==(480,400,3)
bg=(before[:240]==(122,171,200)).all(2)
d=(before[:240]!=after[:240]).any(2)
assert int(bg.sum())>=4000 and (d[bg]).all()
# The matched stopped camera may show a character animation variation lower
# down. The visible cliff silhouette and texture in the upper band must agree.
assert not (d&~bg)[:75].any()
assert np.array_equal(before[240:],after[240:])
assert np.unique(after[:240][bg],axis=0).shape[0]>24
print(f'Replaced {int(bg.sum())} flat-fill pixels; cliff band and Journal unchanged.')
