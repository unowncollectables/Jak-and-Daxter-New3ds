"""Seam integrity and compiled CPU wave math, synthetic keys, no game data."""
from pathlib import Path
from ctypes import CDLL, POINTER, c_float, c_int8, c_uint16, c_uint32
from tempfile import TemporaryDirectory
import subprocess

import numpy as np

from bake_near_wave_stage import mesh, sample
from decode_original_ocean_waves import grid


def test():
    orig = np.zeros((9,8), dtype="<f4")
    orig[:,0] = np.tile([0,96,192],3)
    orig[:,2] = np.repeat([0,96,192],3)
    orig[:,5:] = np.arange(9).reshape(-1,1)/16
    ix = np.array([0,3,1,4,1,3, 3,6,4,7,4,6, 4,7,5,8,5,7], dtype="<u2")
    rng = np.random.default_rng(642)
    b = rng.integers(-128,128,size=(64,32,32),dtype=np.int8).tobytes()
    cells = ((0,0),(0,96),(96,96))
    f,v,i,k,w = mesh(orig,ix,b,47,(0,0),cells,bindings=True)
    assert len(v)==3201 and len(i)==18432 and not len(f)
    assert len(np.unique(v[:,[0,2]],axis=0)) == len(v)
    tr = v[i.reshape(-1,3)]
    cross = np.cross(tr[:,1,:3]-tr[:,0,:3], tr[:,2,:3]-tr[:,0,:3])
    assert np.all(cross[:,1]==9)
    assert not ((v[:,0]>96)&(v[:,2]<96)).any()  # exact mask hole
    flat = (v[:,0]==0)|(v[:,0]==192)|(v[:,2]==0)|(v[:,2]==192)
    assert np.all(w[flat]==0) and np.all(v[flat,1]==0)
    np.testing.assert_array_equal(sample(grid(b,47), v[:,[0,2]], (0,0))*w, v[:,1])
    np.testing.assert_array_equal(grid(b,0), grid(b,2048))
    a = np.vstack((orig,v)).copy()
    with TemporaryDirectory() as p:
        so = Path(p)/"ocean.so"
        src = Path(__file__).with_name("ocean_height_update.c")
        subprocess.run(["gcc","-O2","-Wall","-Wextra","-Werror","-shared","-fPIC",
                        "-ffp-contract=off",str(src),"-o",str(so)],check=True)
        fn = CDLL(str(so)).coast_update_height
        fn.argtypes = [POINTER(c_float),c_uint32,c_uint32,POINTER(c_int8),c_uint32,c_uint32,
                       POINTER(c_uint16),POINTER(c_float),c_uint32]
        def run(time, index=k, weight=w, first=len(orig), size=len(b)):
            return fn(a.ctypes.data_as(POINTER(c_float)),len(a),first,
                      (c_int8*len(b)).from_buffer_copy(b),size,time,
                      index.ctypes.data_as(POINTER(c_uint16)),
                      weight.ctypes.data_as(POINTER(c_float)),len(k))
        for t in (*range(2048),0xffffffff):
            assert run(t)==1
            np.testing.assert_array_equal(a[len(orig):,1], grid(b,t).ravel()[k]*w)
        np.testing.assert_array_equal(a[:len(orig)], orig)
        np.testing.assert_array_equal(a[len(orig):,2:],v[:,2:])
        np.testing.assert_array_equal(a[len(orig):,0],v[:,0])
        base = a.tobytes()
        k_bad,w_bad=k.copy(),w.copy()
        k_bad[-1]=1024
        w_bad[-1]=np.nan
        for args in ({"index":k_bad},{"weight":w_bad},{"first":len(orig)+1},{"size":len(b)-1}):
            assert run(0,**args)==0 and a.tobytes()==base
    print("Compiled height update: all 2048 phases and rollover exact;",
          "3 occupied cells / 3,201 vertices, seam and original mask pass.")


if __name__ == "__main__":
    test()
