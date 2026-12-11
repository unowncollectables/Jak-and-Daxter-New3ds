"""Private visual proof of the shared original Village1 ocean mesh.

Uses the same map that native Village1 and Beach reference. Preserves original
world coordinates, sea level, and vertex colors. Does not simulate waves,
reflections, textures, or swimming.
"""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack
from merge_village_daylight_roof import decode

SANDO_OCEAN_SHA='f3fc2a4e6d81be21e2d407ae37848bd8fde044bab74970029ce6a9d20abb4b7e'
def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument('terrain_sky',type=Path)
    p.add_argument('original_ocean',type=Path)
    p.add_argument('out',type=Path)
    p.add_argument('--last',action='store_true')
    p.add_argument('--neutral-material',action='store_true')
    a=p.parse_args()
    original=a.original_ocean.read_bytes()
    assert sha256(original).hexdigest()==SANDO_OCEAN_SHA
    wt,wv,wi,wd=decode(original)
    assert not wt and wd==[(0,len(wi),-1,0)]
    assert len(wv)==2133 and len(wi)==12012 and (wv[:,1]==0.).all()
    t,v,i,d=decode(a.terrain_sky.read_bytes())
    n=len(wi)
    off=len(wv)
    assert len(v)+off<=60000 and len(i)+n<=360000 and len(d)+1<=128
    material=-1
    if a.neutral_material:
        # The preview renderer's untextured branch may leak GPU combiner
        # state. A white factor stays on the normal textured path without
        # changing an original color or pretending to be a water texture.
        material=len(t)
        assert material<64
        t.append(pack('<HHBBI',8,8,4,0,256)+bytes([255])*256)
    body=pack('<4sII',b'J3DL',3,len(t))+b''.join(t)
    body+=pack('<4I',1,len(v)+off,len(i)+n,len(d)+1)
    if a.last or a.neutral_material:
        # Native untextured material changes GPU state. Keep all normal
        # textured draws before this isolated sea pass for a control.
        body+=v.tobytes()+wv.tobytes()+i.tobytes()+(wi+len(v)).astype('<u2').tobytes()
        body+=b''.join(pack('<IIiI',*draw) for draw in d)
        body+=pack('<IIiI',len(i),len(wi),material,0)
    else:
        body+=wv.tobytes()+v.tobytes()+wi.tobytes()+(i+off).astype('<u2').tobytes()
        body+=pack('<IIiI',*wd[0])+b''.join(pack('<IIiI',s+n,k,m,f) for s,k,m,f in d)
    with a.out.open('xb') as out:out.write(body)
    print('Original static ocean render proof only:',len(body),sha256(body).hexdigest())
if __name__=='__main__':main()
