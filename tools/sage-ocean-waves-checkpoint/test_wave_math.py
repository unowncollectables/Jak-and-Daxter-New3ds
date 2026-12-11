"""Synthetic fixtures; no original animation data in source control."""
import struct
import numpy as np
from decode_original_ocean_waves import packed_source,grid,MODULO

words=["#x7f0180ff"]+["#x0"]*16383
a=packed_source("(define *ocean-wave-frames* (new 'static 'array uint32 16384 "+"\n".join(words)+"))")
assert a[:4]==struct.pack("<4b",-1,-128,1,127)
m=grid(a,0).ravel()
np.testing.assert_allclose(m[:4],np.array([-1,-128,1,127])*0.041625,rtol=1e-6)
np.testing.assert_array_equal(grid(a,16),grid(a,0)*.5)
np.testing.assert_array_equal(grid(a,32),np.zeros((32,32),np.float32))
np.testing.assert_array_equal(grid(a,MODULO-16),grid(a,0)*.5)
np.testing.assert_array_equal(grid(a,MODULO),grid(a,0))
try:
    packed_source("(define *ocean-wave-frames* (new 'static 'array uint32 16384 #x0))")
    raise AssertionError("truncated asset accepted")
except ValueError:
    pass
print("Wave math: exact signed packed samples, blend, 2048-tick closure and short-input rejection.")
