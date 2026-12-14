#!/usr/bin/env python3
"""Verify the original V4 ripple descriptor without copying any retail data."""
from argparse import ArgumentParser
from pathlib import Path
from struct import unpack_from
import math

def fields(dgo):
    n=unpack_from('<I',dgo)[0]
    k=64
    for _ in range(n):
        if len(dgo)-k<64:break
        size=unpack_from('<I',dgo,k)[0]
        label=dgo[k+4:k+64].split(b'\0')[0]
        k+=64
        if size>len(dgo)-k:raise ValueError('truncated original archive')
        if label==b'water-anim-training':
            ob=dgo[k:k+size]
            tag,linklen,version,dlen=unpack_from('<4I',ob)
            if (tag,version)!=(0xffffffff,4) or 16+dlen+linklen>len(ob):
                raise ValueError('unknown lake archive layout')
            data=ob[16:16+dlen]
            # Art group has three original elements; its second MERC
            # object has one effect. All offsets come from original types.
            elem=unpack_from('<I',data,36)[0]
            if elem<4 or elem+160>len(data) or unpack_from('<I',data,elem+52)[0]!=1:
                raise ValueError('wrong original lake art element')
            effect=elem+108
            if not data[effect+17]&4:raise ValueError('original ripple effect absent')
            extra=unpack_from('<I',data,effect+28)[0]
            if not 0<extra<len(data)-16:raise ValueError('truncated ripple metadata')
            ripple=extra+16*data[extra+3]
            x,z,grid,angle=unpack_from('<4f',data,ripple)
            if not all(map(math.isfinite,(x,z,grid,angle))) or grid<=0:
                raise ValueError('invalid original ripple descriptor')
            return x,z,grid,angle
        k+=(size+15)&-16
    raise ValueError('original lake art element was not found')

if __name__=='__main__':
    ap=ArgumentParser(description=__doc__);ap.add_argument('tra_dgo',type=Path)
    a=ap.parse_args();print('Original lake grid (GOAL units):',*fields(a.tra_dgo.read_bytes()))
