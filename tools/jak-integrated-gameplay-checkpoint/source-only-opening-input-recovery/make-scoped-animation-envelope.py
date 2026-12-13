#!/usr/bin/env python3
"""Make a private annotated-object input from six original, local STR files."""
import argparse,json
from pathlib import Path
from struct import pack,unpack_from
streams=(
 ('SIHISB',11,'sidekick-human-intro-sequence-b'),
 ('SIHISC',22,'sidekick-human-intro-sequence-c'),
 ('SAISA',22,'sage-intro-sequence-a'),
 ('SAISD1',17,'sage-intro-sequence-d1'),
 ('SAISD2',20,'sage-intro-sequence-d2'),
 ('SAISE',13,'sage-intro-sequence-e'),
)
def head(n,name):
    b=name.encode('ascii')
    if not b or len(b)>=60:raise ValueError('original object name bounds')
    return pack('<I60s',n,b)
def collect(base):
    for file,expected,stem in streams:
        a=(base/(file+'.STR')).read_bytes()
        offsets=unpack_from('<64I',a)
        lengths=unpack_from('<64I',a,256)
        if len(a)>16*1024*1024 or not len(a)%2048==0:
            raise ValueError('wrong original STR envelope')
        trailing=sum(bool(x) for x in offsets)
        if trailing!=expected:raise ValueError(('original STR cue count',file,trailing))
        prev=2048
        for j in range(expected):
            at=offsets[j]*2048;l=lengths[j];end=at+l
            if at<prev or l<16 or l%16 or end>len(a):raise ValueError('bad native chunk byte span')
            b=a[at:end];m,h,v=unpack_from('<III',b)
            if m!=0xffffffff or v!=2 or h<16 or h>=l:raise ValueError('expected original V2 art data')
            # OpenGOAL recognizes an art group by content and appends -ag
            # itself. Keep the original bytes separate from this envelope.
            yield f'{stem}+{j}',b
            prev=end
def run():
    arg=argparse.ArgumentParser(description=__doc__)
    arg.add_argument('private_stream_dir',type=Path)
    arg.add_argument('new_private_directory',type=Path)
    a=arg.parse_args();dst=a.new_private_directory;dst.mkdir(exist_ok=False)
    objs=list(collect(a.private_stream_dir))
    assert len(objs)==105 and len({name for name,_ in objs})==len(objs)
    with (dst/'RECLIP.DGO').open('xb') as f:
        f.write(head(len(objs),'RECLIP.DGO'))
        for name,b in objs:f.write(head(len(b),name));f.write(b)
    with (dst/'inputs-recovery-animation.jsonc').open('x') as o:
        json.dump(dict(dgo_names=['DGO/RECLIP.DGO'],object_file_names=[],str_file_names=[],
          streamed_audio_file_names=[],levels_to_extract=[]),o,indent=2)
    print('Prepared 105 untouched original art-group chunks for local annotations.')
if __name__=='__main__':run()
