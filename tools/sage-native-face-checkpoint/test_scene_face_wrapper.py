"""ROM-free native variant: isolated actors and exact authored scenery window and overlay ABI."""
from math import isclose
from pathlib import Path
from struct import pack,unpack_from
from sys import argv
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_HOOK_CODE
from unicorn.arm_const import *
from make_scene_e_face import BRIDGE,symbols
LIMITS={'release':(0x47bbc4,0x47bc48),'initialize':(0x47bda0,0x47be60),
        'bridge':BRIDGE,'metadata':(0x5a51d0,0x5a6000)}
u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
p=Path(argv[1])
entry=LIMITS['bridge'][0]
entries=symbols(p/'symbols.txt')
state=0x991ec0
beach=0x991f50
stage=0x780000
stack=0x700000
end=0x800000
heap=0x900000
names=('sage','eichar','sidekick')
counts=(4153,3328,1311)
native={entries['draw_scene']:'draw',0x4e64e0:'alloc',0x4ea280:'free',0x4a4490:'mesh free',
        0x4c3bf4:'material',0x4a85e4:'mesh',0x4ace0c:'clip',0x46d0a8:'match',
        0x4a191c:'swap',0x4ae7a8:'sample',entries['face_skin']:'skin',0x4c4894:'upload',
        0x4e5d08:'fmt',0x4c4254:'eyes',entries['draw_scene_eyes']:'eye draw'}
pages={stack,stage,end,state&~4095}
for lo,hi in LIMITS.values():pages.update(range(lo&~4095,(hi+4095)&~4095,4096))
pages.update(a&~4095 for a in native)
for q in sorted(pages):u.mem_map(q,4096)
u.mem_map(heap,0x18000)
models=[heap+0x8000*i for i in range(3)]
def who(a):return models.index(a)
draws=[state+48*i+16 for i in range(3)]
for n,(q,_) in LIMITS.items():u.mem_write(q,(p/(n+'.bin')).read_bytes())
for a in native:u.mem_write(a,pack('<I',0xe12fff1e))
def wr(a,value):u.mem_write(a,pack('<I',value))
def rd(a):return unpack_from('<I',u.mem_read(a,4))[0]
def string(a):return bytes(u.mem_read(a,64)).split(b'\0',1)[0].decode()
def s0():return unpack_from('<f',pack('<I',u.reg_read(UC_ARM_REG_S0)))[0]
u.reg_write(UC_ARM_REG_C1_C0_2,0xf00000)
u.reg_write(UC_ARM_REG_FPEXC,0x40000000)
events=[]
allocated=0
have_beach=True
have_clips=[True]*3
def hook(m,a,sz,unused):
    t=native.get(a)
    if not t:return
    r0,r1,r2,r3=map(u.reg_read,(UC_ARM_REG_R0,UC_ARM_REG_R1,UC_ARM_REG_R2,UC_ARM_REG_R3))
    result=None
    if t=='eyes':
        assert r0==0 and r1==draws[r2] and r3==rd(stage)
        events.append(('eyes',r2,r3));result=0xaabc+r2
    if t in ('draw','eye draw'):
        assert (r1,r2,r3)==(2,3,4)
        assert (rd(u.reg_read(UC_ARM_REG_SP)),rd(u.reg_read(UC_ARM_REG_SP)+4))==(5,6)
        assert isclose(s0(),65)
        assert r0 in (1,beach,*draws)
        if t=='eye draw':
            assert rd(u.reg_read(UC_ARM_REG_SP)+8)==0xaabc+draws.index(r0)
        else:
            assert r0 in (1,beach)
        events.append(('draw',r0));result=27 if r0 in (1,beach) else 58
    elif t=='alloc':
        global allocated
        assert (r0,r1)==(1,0x7da0)
        result=models[allocated];allocated+=1
    elif t=='mesh':
        i=who(r0);assert string(r2)==names[i]+'-lod0'
        assert string(r1).endswith('sage-intro.j3dm' if i==0 else 'game-merc.j3dm')
        wr(r0+0x7c,counts[i]);wr(r0+0x30,0xbbb0+i);wr(r0+0x6c,0xfff0+i)
        assert rd(r0+0x1aa4)==rd(r0+0x1a68)==0x3f800000
        result=1
    elif t=='material':
        if r0==beach:
            assert string(r1).endswith('beach-original-cut.j3dl');events.append(('load beach',have_beach))
            wr(r0,int(have_beach));result=int(have_beach)
        else:
            i=draws.index(r0)
            assert string(r1).endswith(names[i]+'.j3dl')
            wr(r0+8,counts[i]);result=1
    elif t=='fmt':
        assert r1==64;s=(string(r2)%r3).encode()
        u.mem_write(r0,s+b'\0');result=len(s)
    elif t=='clip':
        i=who(r0);assert string(r2)==names[i]+'-sage-intro-sequence-e'
        events.append(('clip',string(r1)));result=int(have_clips[i])
    elif t=='match':
        assert string(r1)==names[who(r0-0x1a28)]+'-sage-intro-sequence-e';result=0
    elif t=='swap':
        who(r0)
        for x in (0,69,70):wr(r1+4*x,0)
    elif t=='free':assert r0==0
    elif t=='sample':events.append(('sample',who(r0),s0()))
    elif t=='skin':
        assert who(r0)==r2 and r3==rd(stage)
        events.append(('face',r2,r3))
        v=unpack_from('<16f',u.mem_read(r1,64))
        assert max(abs(a-b) for a,b in zip(v,(1,0,0,-132.659,0,1,0,46.198,0,0,1,213.468,0,0,0,1)))<.00002
    elif t=='upload':
        i=draws.index(r0)
        assert (r1,r2,r3)==(counts[i],0xbbb0+i,0xfff0+i);result=1
    elif t=='mesh free':raise AssertionError('Unexpected fail cleanup')
    if result is not None:u.reg_write(UC_ARM_REG_R0,result)
u.hook_add(UC_HOOK_CODE,hook)
def run(slot,f):
    events.clear()
    sp=stack+0x900
    order=(UC_ARM_REG_R0,UC_ARM_REG_R1,UC_ARM_REG_R2,UC_ARM_REG_R3,UC_ARM_REG_R4,UC_ARM_REG_R5,UC_ARM_REG_R6,
           UC_ARM_REG_R7,UC_ARM_REG_R9,UC_ARM_REG_SP,UC_ARM_REG_LR,UC_ARM_REG_S0)
    values=(1,2,3,4,0xaa04,0xaa05,0xaa06,slot,stage+3076,sp,end,0x42820000)
    for k,v in zip(order,values):u.reg_write(k,v)
    wr(stage,f);wr(sp,5);wr(sp+4,6)
    u.emu_start(entry,end,count=20000)
    assert u.reg_read(UC_ARM_REG_PC)==end and u.reg_read(UC_ARM_REG_SP)==sp
    for k,v in zip(order[4:9],values[4:9]):assert u.reg_read(k)==v
    assert u.reg_read(UC_ARM_REG_R0)==27
    return list(events)
for slot in (0,1,2,3,4,5,7):assert run(slot,1000)==[('draw',1)]
assert run(6,1531)==[('draw',1)]
starts=(0,118,236,354,471,589,707,824,942,1060,1177,1295,1413)
limits=(12,2,6)
loaded=[-1]*3
for f,world in ((0,1),(117,1),(118,1),(936,1),(937,beach),(942,beach),(1312,beach),(1313,1),(1530,1)):
    e=run(6,f)
    assert [x[1] for x in e if x[0]=='draw']==[world,*draws],e
    assert [x[1:] for x in e if x[0]=='eyes']==[(i,f) for i in range(3)],e
    assert [x[1:] for x in e if x[0]=='face']==[(i,f) for i in range(3)],e
    assert sum(x[0]=='load beach' for x in e)==(f==937)
    seg=max(k for k,start in enumerate(starts) if start<=f)
    should=[min(seg,last) for last in limits]
    ss=[(x[1],x[2]) for x in e if x[0]=='sample']
    assert len(ss)==3 and all(i==j and isclose(t,(f-starts[should[i]])/30,abs_tol=.00001) for i,(j,t) in enumerate(ss))
    expected=[f'sdmc:/jak3ds/{n}-opening-e-{k}.j3da' for n,k,old in zip(names,should,loaded) if k!=old]
    assert [x[1] for x in e if x[0]=='clip']==expected
    loaded=should
# Missing props should not suppress the backdrop or the other original actors.
u.mem_write(beach,bytes(36));u.mem_write(state+2*48+4,bytes(4));have_beach=False;have_clips[2]=False
e=run(6,1000)
assert [x[1] for x in e if x[0]=='draw']==[1,*draws[:2]] and ('load beach',False) in e
e=run(6,1001)
assert [x[1] for x in e if x[0]=='draw']==[1,*draws[:2]] and all(x[0]!='load beach' for x in e)
print('PASS: all three independent actor contexts, native ABI and exact 937–1312 Beach routing, cached fallback, static body-segment aliases, and outside-scene negatives.')
