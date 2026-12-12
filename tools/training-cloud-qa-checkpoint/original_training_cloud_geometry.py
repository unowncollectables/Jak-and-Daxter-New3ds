"""Private geometry reference for the original two Geyser Rock cloud layers.

This is not a renderer or release asset. It mirrors the original numeric
model in sky-tng-setup-cloud-layer/setup-clouds and emits local reference data.
Projected vertices remain in original local sky units until a native pass
applies the camera-relative projection and additive blend.
"""
import argparse
from pathlib import Path
from math import sqrt
from hashlib import sha256
import numpy as np
from PIL import Image
# Four rim polygons, four shoulder polygons, one center polygon.
QUADS=np.array([
 (0,1,9,8),(1,2,10,9),(2,3,11,10),(3,0,8,11),(8,9,5,4),
 (9,10,6,5),(10,11,7,6),(11,8,4,7),(4,5,6,7)],dtype=np.uint8)
CLOUD_SHA='1d3beeab568c5a06f1c929fa1c9d73b8c85f8df3f3f7d899f82b1d9667f69e27'
def rotate(xz,sn):
    cs=sqrt(1-sn*sn)
    x,z=xz.T
    return np.stack((x*cs+z*sn,z*cs-x*sn),axis=1)
def layer(inner_sine,outer_sine,channels):
    corner=np.array([[-1,-1],[1,-1],[1,1],[-1,1]],dtype=np.float32)
    rim,inner=rotate(corner*22.,outer_sine),rotate(corner*2.,inner_sine)
    out=np.empty((12,3),np.float32)
    out[:4,::2]=rim;out[:4,1]=0
    out[4:8,::2]=inner;out[4:8,1]=1
    out[8:]=(out[:4]+out[4:8])*0.5
    uv=np.empty((12,2),np.float32)
    uv[:4]=-4+(corner+1)*4.5
    uv[4:8]=-4+((corner*2+22)/44)*9
    uv[8:]=(uv[:4]+uv[4:8])*0.5
    col=np.tile(np.array(channels,dtype=np.uint8),(12,1))
    col[:4,3]=0
    return out[QUADS],uv[QUADS],col[QUADS]
def stage(path):
    assert sha256(path.read_bytes()).hexdigest()==CLOUD_SHA
    i=np.asarray(Image.open(path).convert('RGBA'))
    assert i.shape==(64,64,4)
    pos,uv,col=map(np.stack,zip(layer(0.,0.,(20,20,20,128)),layer(.05584,.01396,(20,20,30,128))))
    assert pos.shape==(2,9,4,3) and uv.shape==(2,9,4,2) and col.shape==(2,9,4,4)
    assert np.isfinite(pos).all() and np.isfinite(uv).all()
    assert set(np.unique(pos[...,1]))=={0,0.5,1}
    assert np.array_equal(col[...,3]==0,pos[...,1]==0)
    return pos,uv,col,i
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('original_texture',type=Path);p.add_argument('private_output',type=Path);a=p.parse_args()
    pos,uv,col,i=stage(a.original_texture)
    with a.private_output.open('xb') as f:np.savez(f,pos=pos,uv=uv,color=col,rgba=i)
    print('Verified original 64×64 cloud source; both 9-quad layers projected in local sky units.')
