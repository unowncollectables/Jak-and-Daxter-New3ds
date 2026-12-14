#!/usr/bin/env python3
"""Verify the candidate did not alter the old scene or index/texture contracts."""
from argparse import ArgumentParser
from pathlib import Path
from struct import unpack_from
import numpy as np

def parse(b):
    magic,ver,count=unpack_from('<4sII',b)
    if (magic,ver)!=(b'J3DL',3) or not 0<count<=1024:
        raise ValueError('invalid J3DL header')
    a=12
    tex=[]
    for _ in range(count):
        w,h,fmt,mip,n=unpack_from('<HHBBI',b,a)
        if fmt!=4 or mip or not (8<=w<=1024 and 8<=h<=1024) or n!=w*h*4 or a+10+n>len(b):
            raise ValueError('invalid texture record')
        tex.append(b[a:a+10+n]);a+=10+n
    nch=unpack_from('<I',b,a)[0];a+=4
    if not 0<nch<=5:raise ValueError('invalid chunk count')
    chunks=[]
    for _ in range(nch):
        start=a
        nv,ni,nd=unpack_from('<III',b,a);a+=12
        if not 0<nv<=60000 or not 0<ni<=360000 or not 0<nd<=128 or ni%3:
            raise ValueError('invalid geometry lengths')
        v=np.frombuffer(b,'<f4',nv*8,a).reshape(-1,8);a+=nv*32
        i=np.frombuffer(b,'<u2',ni,a);a+=ni*2
        if int(i.max())>=nv or not np.isfinite(v).all():raise ValueError('invalid vertex reference')
        draws=[unpack_from('<IIiI',b,a+16*k) for k in range(nd)];a+=16*nd
        end=0
        for start_index,span,material,flags in draws:
            if start_index!=end or not span or span%3 or not -1<=material<count:
                raise ValueError('invalid draw record')
            end+=span
        if end!=ni:raise ValueError('draw record does not match its indices')
        chunks.append((b[start:a],nv,ni,nd))
    if a!=len(b):raise ValueError('unexpected trailing content')
    return tex,chunks

def verify(before,after):
    orig,geometry=parse(before)
    tex,chunks=parse(after)
    if len(geometry)!=1 or len(chunks)<2 or orig!=tex[:len(orig)] or geometry[0]!=chunks[0]:
        raise ValueError('the established scene was changed or no supplemental scenery was added')
    if sum(len(t)-10 for t in tex)>8*1024*1024:
        raise ValueError('texture budget exceeded')
    return {
        'extra_chunks':len(chunks)-1,
        'extra_vertices':sum(c[1] for c in chunks[1:]),
        'extra_triangles':sum(c[2]//3 for c in chunks[1:]),
        'extra_draws':sum(c[3] for c in chunks[1:]),
        'extra_textures':len(tex)-len(orig),
    }

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    p.add_argument('before',type=Path)
    p.add_argument('after',type=Path)
    a=p.parse_args()
    print(verify(a.before.read_bytes(),a.after.read_bytes()))
