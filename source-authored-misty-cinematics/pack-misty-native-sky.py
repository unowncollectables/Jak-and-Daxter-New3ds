#!/usr/bin/env python3
"""Pack original Misty Island sky snapshots from original texture page 520."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack
import numpy as np
from PIL import Image

def swizzle_rgba(rgba):
    h,w,_=rgba.shape
    y,x=np.indices((h,w))
    order=((x>>3)+(w//8)*(y>>3))*64
    for bit in range(3):
        order+=((x>>bit)&1)<<(2*bit)
        order+=((y>>bit)&1)<<(2*bit+1)
    sw=np.empty((w*h,4),np.uint8)
    sw[order.ravel()]=rgba[:,:,::-1].reshape(-1,4)
    assert np.array_equal(sw[order.ravel(),::-1],rgba.reshape(-1,4))
    return sw.tobytes()

def original_cloud_data(path):
    from original_training_cloud_geometry import layer
    tex=np.asarray(Image.open(path/'misty-clouds.png').convert('RGBA'))
    assert tex.shape==(64,64,4) and np.all(tex[:,:,3]==128)
    assert np.array_equal(tex[:,:,0],tex[:,:,1]) and np.array_equal(tex[:,:,1],tex[:,:,2])
    parts=[]
    inds=(0,1,2,0,2,3)
    for r0,r1,col in ((0.,0.,(20,20,20,128)),(.05584,.01396,(20,20,30,128))):
        pos,uv,rgba=layer(r0,r1,col)
        # Original cloud coordinates are view-relative, so uniform scaling
        # into the portable near/far range preserves the authored projection.
        p=pos[:,inds,:].reshape(-1,3)*24.
        t=uv[:,inds,:].reshape(-1,2)
        c=rgba[:,inds,:].reshape(-1,4).astype(np.float32)
        rgb=c[:,:3]*c[:,3:]/(128.*256.)
        parts.append(np.concatenate((p,t,rgb),axis=1).astype('<f4').tobytes())
    assert sum(map(len,parts))==108*32
    return swizzle_rgba(tex)+b''.join(parts)

def pack_sky(path,clouds=False):
    images=[]
    for i in range(8):
        f=path/f'misty-sky-{i:02}.png'
        rgba=np.asarray(Image.open(f).convert('RGBA'))
        if rgba.shape!=(32,32,4) or not np.all(rgba[:,:,3]==128):
            raise ValueError(f'{i} is not the original Misty sky snapshot format')
        images.append(swizzle_rgba(rgba))
    if len({sha256(a).digest() for a in images})!=8:
        raise ValueError('original eight images must be distinct')
    return pack('<4sIII',b'MTSK',2 if clouds else 1,8,32)+b''.join(images)+(original_cloud_data(path) if clouds else b'')

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    for n in ('original_tex_page','private_out'):p.add_argument(n,type=Path)
    p.add_argument('--clouds',action='store_true')
    a=p.parse_args()
    data=pack_sky(a.original_tex_page,a.clouds)
    with a.private_out.open('xb') as f:f.write(data)
    print(len(data),sha256(data).hexdigest())
