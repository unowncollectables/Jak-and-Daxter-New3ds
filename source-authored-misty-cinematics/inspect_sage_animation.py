#!/usr/bin/env python3
"""Validate original Jak Sequence E joint streams using linked data annotations.

Link independent OpenGOAL .asm labels to the exact owner-supplied STR bytes
before doing any animation arithmetic. No mesh, frame, or asset is bundled.
"""
from argparse import ArgumentParser
from collections import Counter
from hashlib import sha256
import json
import math
from pathlib import Path
import re
from struct import unpack_from,pack

NAMES=('eichar','fishermans-boat','sage','sidekick')
SCENE='sage-intro-sequence-e'
FILE_HASH='b7c957c5bd7d94f01b562cfd3970f50c7d49bde77513516709755bdda37bcddd'

def unpack(buf,at,code):return unpack_from('<'+code,buf,at)
def word(buf,at):return unpack(buf,at,'I')[0]
def f32(buf,at):return unpack(buf,at,'f')[0]

def chunks(raw):
    assert sha256(raw).hexdigest()==FILE_HASH
    cols=unpack(raw,0,'13I')
    assert cols==(1,56,127,191,252,310,368,407,448,481,513,546,579)
    assert len(raw)%2048==0
    for a,b in zip(cols,(*cols[1:],len(raw)//2048)):
        yield raw[a*2048:b*2048]

def load_annotation(asm, chunk):
    labels={}
    fields=[]
    for l in asm.splitlines():
        l=l.strip()
        if not l or l.startswith(';'):continue
        if re.fullmatch(r'L\d+:',l):
            k=l[:-1]
            assert k not in labels
            labels[k]=len(fields)*4
        elif l.startswith(('.word ','.type ','.symbol ')):
            fields.append(tuple(l.split(maxsplit=1)))
    offset=word(chunk,4)
    assert unpack(chunk,0,'III')[::2]==(0xffffffff,2)
    assert 12<offset<len(chunk) and offset%4==0
    data=chunk[offset:offset+len(fields)*4]
    kinds={}
    num=0
    # Labels, type words, and literal words are independently checked against
    # the raw object. Reject accidentally examining the wrong STR slice.
    for i,(directive,arg) in enumerate(fields):
        a=i*4
        v=word(data,a)
        if directive=='.type':
            assert v==0xffffffff
            kinds[a]=arg
        elif directive=='.symbol':
            assert v==0xffffffff
        elif arg in labels:
            assert v==labels[arg],(a,v,labels[arg])
        elif arg.startswith('0x'):
            assert v==int(arg,16),(a,v,arg)
            num+=1
        else:
            m=re.fullmatch(r'(L\d+)\+(\d+)',arg)
            assert m and v==labels[m[1]]+int(m[2]),(a,v,arg)
    return data,kinds,num

def read_string(data,kinds,ptr):
    assert ptr%4==0 and kinds.get(ptr-4)=='string'
    n=word(data,ptr)
    assert 0<=n<=126 and data[ptr+4+n]==0
    return data[ptr+4:ptr+4+n].decode('ascii')

def unpack_clip(data,kinds,p,*,expected_scene=None,expected_speed=0.5):
    scene=SCENE if expected_scene is None else expected_scene
    assert kinds.get(p-4)=='art-joint-anim'
    def val(o):return word(data,p+o)
    def string(o):return read_string(data,kinds,val(o))
    name=string(4); count=val(8)
    speed,base,step=unpack(data,p+16,'3f')
    master=string(28);number=val(32)
    assert name==master+'-'+scene and speed==expected_speed and step>0
    control=val(40)
    nf,fq,aq=unpack(data,control,'3I')
    assert 1<=nf<=250 and 0<fq<256 and 0<aq<256
    fixed=word(data,control+12)
    frames=list(unpack(data,control+16,str(nf)+'I'))
    assert frames[0]>=fixed+16*fq and all(b==a+16*aq for a,b in zip(frames,frames[1:]))
    blocks=[data[fixed:fixed+16*fq],*(data[q:q+16*aq] for q in frames)]
    codes=unpack(blocks[0],0,'14I')
    k,m=unpack(blocks[0],56,'II')
    assert k+2==count and 0<=m<4
    joints=[]
    for i,addr in enumerate(unpack(data,p+44,str(count)+'I')):
        assert kinds.get(addr-4)=='joint-anim-compressed'
        no,l=unpack(data,addr+4,'HH')
        assert l==nf and no==i,(name,i,no,l,nf)
        joints.append(read_string(data,kinds,word(data,addr)))
    a=range(2)
    def stream(block,isfixed):
        b=64 if isfixed else 0
        x,y,z,pad=unpack(block,b,'IIII')
        assert x==0 and pad==0 and x<=y<=z<=len(block)-b-16
        start=b+16
        slices=[block[start+x:start+y],block[start+y:start+z],block[start+z:]]
        offsets=[0,0,0]
        def rd(src,fmt):
            at=offsets[src]
            offsets[src]+=int(fmt[:-1] or '1')*{'h':2,'f':4}[fmt[-1]]
            return unpack(slices[src],at,fmt)
        mats={i:rd(0,'16f') for i in a if bool(m&(1<<i))!=isfixed}
        rows=[]
        for i in range(k):
            ctrl=((codes[i//8]>>(4*(i%8)))&15)^ (15 if isfixed else 0)
            trans=(0.,0.,0.);q=(0.,0.,0.,0.);s=(0.,0.,0.)
            if ctrl&1:
                if ((codes[i//8]>>(4*(i%8)))&8):trans=tuple(t/4096 for t in (*rd(0,'2f'),*rd(1,'f')))
                else:trans=tuple(t/1024 for t in (*rd(1,'2h'),*rd(2,'h')))
            if ctrl&2:q=tuple(t/32768 for t in rd(0,'4h'))
            if ctrl&4:s=tuple(t/4096 for t in (*rd(1,'2h'),*rd(2,'h')))
            rows.append((trans,q,s))
        residual=[len(s)-n for s,n in zip(slices,offsets)]
        assert residual[0:2]==[0,0] and 0<=residual[2]<16,(name,residual)
        return slices,mats,rows
    fixed_s,fm,fr=stream(blocks[0],True)
    streams=[];matrix_frames=[];decoded=[]
    for frame in blocks[1:]:
        sl,dm,dr=stream(frame,False)
        streams.append(sl)
        finalmat=[(fm|dm)[i] for i in a]
        assert all(math.isfinite(x) for mat in finalmat for x in mat)
        matrix_frames.append(finalmat)
        res=[]
        for fixed_components,dynamic_components in zip(fr,dr):
            t,q,s=tuple(tuple(a+b for a,b in zip(fc,dc)) for fc,dc in zip(fixed_components,dynamic_components))
            assert all(math.isfinite(x) for x in (*t,*q,*s))
            assert 0.97<=math.hypot(*q)<=1.03,(name,q)
            res.append((*t,*q,*s))
        decoded.append(tuple(res))
    return dict(name=name,master=master,speed=speed,base=base,step=step,joints=joints,k=k,m=m,nf=nf,
                 fq=fq,aq=aq,number=number,fixed=fixed_s,streams=streams,mats=matrix_frames,
                 data=decoded,codes=codes,eye=val(0)!=0xffffffff,blerc=val(36)!=0xffffffff)

def j3da_string(x):
    d=x.encode('ascii')
    return pack('<I',len(d))+d
def get_joints(d):
    assert d[:8]==b'J3DA\x01\0\0\0'
    nj=word(d,8); p=16
    header=[]
    for _ in range(3):
        n=word(d,p)
        header.append(d[p+4:p+4+n].decode())
        p+=n+4
    start=p
    joint_names=[]
    for _ in range(nj):
        n=word(d,p)
        joint_names.append(d[p+4:p+4+n].decode())
        p+=n+4+4+64
    return header[0],joint_names,d[start:p]
def emit_j3da(b,rig,*,scene=None):
    scene=SCENE if scene is None else scene
    rig_title,joints,raw=get_joints(rig)
    assert joints==b['joints'],(rig_title,len(joints),len(b['joints']),[(i,a,c) for i,(a,c) in enumerate(zip(joints,b['joints'])) if a!=c])
    h=pack('<4sIII',b'J3DA',1,len(joints),1)+j3da_string(rig_title)+j3da_string(b['master'])+j3da_string(scene)
    a=j3da_string(b['name'])+pack('<f5I',b['speed'],b['nf'],b['fq'],b['aq'],b['k'],b['m'])+pack('<14I',*b['codes'])
    for segment in [b['fixed'],*b['streams']]:
        for s in segment:a+=pack('<Q',len(s))+s
    # This bridge emits rigid/skeletal motion only. Face and eye animation
    # are separately tracked and must not be presented as finished.
    return h+raw+a+pack('<3I',0,b['k'],b['nf'])+b''.join(pack('<10f',*q) for f in b['data'] for q in f)
def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument('stream',type=Path)
    p.add_argument('linked',type=Path)
    p.add_argument('report',type=Path)
    p.add_argument('--rigs',type=Path)
    p.add_argument('--out',type=Path)
    c=p.parse_args()
    assert bool(c.rigs)==bool(c.out)
    result=[]
    known=Counter()
    for idx,chunk in enumerate(chunks(c.stream.read_bytes())):
        asm=c.linked/f'{SCENE}+{idx}-ag.asm'
        data,kinds,words=load_annotation(asm.read_text(),chunk)
        assert kinds.get(0)=='art-group'
        count=word(data,12)
        assert count==4
        row=[]
        for ptr in unpack(data,32,str(count)+'I'):
            b=unpack_clip(data,kinds,ptr)
            actor=b['master']
            known[actor]+=1
            assert actor in NAMES
            m0_0=b['mats'][0][0][12:15]
            m1_0=b['mats'][0][1][12:15]
            m0_z=b['mats'][-1][0][12:15]
            m1_z=b['mats'][-1][1][12:15]
            animated=sum(1 for i in range(b['k']) if len({x[i] for x in b['data']})>1)
            row.append(dict(actor=actor,frames=b['nf'],joints=len(b['joints']),artist_base=b['base'],artist_step=b['step'],
                            eye=b['eye'],blerc=b['blerc'],animated=animated,
                            align_start_m=[v/4096 for v in m0_0],prejoint_start_m=[v/4096 for v in m1_0],
                            align_end_m=[v/4096 for v in m0_z],prejoint_end_m=[v/4096 for v in m1_z]))
            if c.rigs:
                f=c.rigs/(actor+'.j3da')
                if f.is_file():
                    payload=emit_j3da(b,f.read_bytes())
                    c.out.mkdir(exist_ok=True,parents=True)
                    (c.out/f'{actor}-opening-e-{idx}.j3da').write_bytes(payload)
        assert {r['actor'] for r in row}==set(NAMES)
        result.append(dict(chunk=idx,literal_words=words,actors=row))
    assert known=={k:13 for k in NAMES}
    c.report.write_text(json.dumps(result,indent=2)+'\n')
    print('Verified linked labels, original byte ranges and exact stream consumption for',sum(known.values()),'clips in',len(result),'chunks.')
if __name__=='__main__':main()
