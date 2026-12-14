"""Reconcile both stock camera channels with original linked animation chunks."""
from argparse import ArgumentParser
from hashlib import sha256
import gzip
from importlib.util import module_from_spec,spec_from_file_location
from pathlib import Path
from struct import unpack_from
import tempfile
import numpy as np
from validate_hero_anim import parse_j3da,walk
def module(p):
    s=spec_from_file_location(p.stem,p)
    m=module_from_spec(s);s.loader.exec_module(m)
    return m

def main():
    p=ArgumentParser(description=__doc__)
    for n in ('original_str','linked_asm','rig','camera','source_parser','camera_pose_builder'):
        p.add_argument(n,type=Path)
    p.add_argument("--private-clips",type=Path)
    args=p.parse_args()
    boot=module(args.source_parser);boot.SCENE='sage-intro-sequence-a'
    pose=module(args.camera_pose_builder).pose
    raw=args.original_str.read_bytes()
    offsets=unpack_from('<128I',raw,0)
    camera=args.camera.read_bytes()
    magic,ver,count,fps,ticks,ncuts,nspans,*anchor=unpack_from('<4s6I3f',camera)
    assert (magic,ver,count,fps,ticks,ncuts,nspans)==(b'J3CA',1,2579,30,1024,10,22)
    spans=[unpack_from('<2I',camera,40+8*(ncuts+i)) for i in range(nspans)]
    rows=np.frombuffer(camera[40+8*(ncuts+nspans):],dtype='<f4').reshape(count,2,10)
    max_distance=0.; comparisons=0
    for i,(base,frames) in enumerate(spans):
        start=offsets[i]*2048
        blob=raw[start:start+offsets[64+i]]
        path=args.linked_asm/f'{boot.SCENE}+{i}-ag.asm'
        ann=path.read_text() if path.exists() else gzip.decompress(path.with_suffix('.asm.gz').read_bytes()).decode()
        data,kinds,_=boot.load_annotation(ann,blob)
        matches=[a+4 for a,k in kinds.items() if k=='art-joint-anim' and
                 boot.read_string(data,kinds,boot.word(data,a+32))=='sage']
        assert len(matches)==1,(i,matches)
        info=boot.unpack_clip(data,kinds,matches[0])
        assert info['base']==base and info['nf']==frames and info['step']==1.0
        encoded=boot.emit_j3da(info,args.rig.read_bytes())
        with tempfile.TemporaryDirectory() as d:
            p=Path(d)/'rig.j3da';p.write_bytes(encoded)
            rig=parse_j3da(p)
        if args.private_clips:
            args.private_clips.mkdir(exist_ok=True,parents=True)
            with (args.private_clips/f'sage-live-a-{i}.j3da').open('xb') as f:f.write(encoded)
        indices=[next(j+1 for j,bone in enumerate(rig['joints']) if bone['name']==key) for key in ('camera','cameraB')]
        for z in (0,frames//2,frames-1):
            f=base+z
            if f>=count or (i+1<nspans and f>=spans[i+1][0]):continue
            d=walk(rig['joints'],next(iter(rig['anims'].values())),z,True)
            for v,j in enumerate(indices):
                actual=np.array(pose(d[j],np.array(anchor)))
                error=np.abs(rows[f,v]-actual)
                assert (error<np.array([.0002]*3+[.008]*6+[.00004])).all(),(i,f,v,error)
                max_distance=max(max_distance,np.linalg.norm(error[:3]))
                comparisons+=1
    print(f"{comparisons} original camera channel samples, 22 animation chunks, max position difference {max_distance:.7f} m")
    print("Private camera SHA-256:",sha256(camera).hexdigest())
if __name__=='__main__':main()
