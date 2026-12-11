"""Verify selective native draw routing, clock, and state using ROM-free ARM."""
from math import isclose
from pathlib import Path
from struct import pack,unpack_from
from sys import argv
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_HOOK_CODE
from unicorn.arm_const import *
from make_scene_e_actor import LIMITS
u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
p=Path(argv[1])
entry=LIMITS['bridge'][0]
state=0x991ec0
stage=0x780000
stack=0x700000
end=0x800000
model=0x900000
art=0x5a51d0
tools={0x4c45d8:'draw',0x4e64e0:'alloc',0x4ea280:'free',
       0x4c3bf4:'material',0x4a85e4:'mesh',0x4ace0c:'clip',0x46d0a8:'match',
       0x4a191c:'swap',0x4ae7a8:'sample',0x4a30f0:'skin',0x4c4894:'upload',
       0x4e5d08:'fmt',0x4a59fc:'log'}
pages={stack,stage,end,state&~4095}
for lo,hi in LIMITS.values():pages.update(range(lo&~4095,(hi+4095)&~4095,4096))
pages.update(a&~4095 for a in tools)
for q in sorted(pages):u.mem_map(q,4096)
u.mem_map(model,0x8000)
for n,(q,_) in LIMITS.items():u.mem_write(q,(p/(n+'.bin')).read_bytes())
for a in tools:u.mem_write(a,pack('<I',0xe12fff1e))
def set_reg(r,value):u.reg_write(r,value)
def reg(r):return u.reg_read(r)
def writ(a,value):u.mem_write(a,pack('<I',value))
def read(a):return unpack_from('<I',u.mem_read(a,4))[0]
def cstr(a):return bytes(u.mem_read(a,64)).split(b'\0',1)[0].decode()
def s0():return unpack_from('<f',pack('<I',reg(UC_ARM_REG_S0)))[0]
set_reg(UC_ARM_REG_C1_C0_2,0xf00000)
set_reg(UC_ARM_REG_FPEXC,0x40000000)
events=[]
has_mesh=True
has_clip=True
def hooked(m,a,size,opaque):
    t=tools.get(a)
    if not t:return
    r0,r1,r2,r3=map(reg,(UC_ARM_REG_R0,UC_ARM_REG_R1,UC_ARM_REG_R2,UC_ARM_REG_R3))
    events.append(t)
    if t=='draw':
        assert r1==0x2222 and r2==0x3333 and r3==0x4444
        assert read(reg(UC_ARM_REG_SP))==0x5555 and read(reg(UC_ARM_REG_SP)+4)==0x6666
        assert isclose(s0(),66.25)
        assert r0 in (0x1111,state+16)
        events.append(r0)
        set_reg(UC_ARM_REG_R0,73 if r0==0x1111 else 18)
    elif t=='alloc':
        assert (r0,r1)==(1,0x7da0);set_reg(UC_ARM_REG_R0,model if has_mesh else 0)
    elif t=='mesh':
        assert r0==model and cstr(r1).endswith('/sage-intro.j3dm') and cstr(r2)=='sage-lod0'
        assert read(model+0x1a68)==0x3f800000 and read(model+0x1aa4)==0x3f800000
        writ(model+0x7c,4153);writ(model+0x30,0x13579);writ(model+0x6c,0x2468)
        set_reg(UC_ARM_REG_R0,1)
    elif t=='material':
        assert r0==state+16 and cstr(r1).endswith('/sage.j3dl')
        writ(r0+8,4153);set_reg(UC_ARM_REG_R0,1)
    elif t=='fmt':
        assert r1==72;out=(cstr(r2)%r3).encode()
        u.mem_write(r0,out+b'\0');set_reg(UC_ARM_REG_R0,len(out))
    elif t=='clip':
        assert r0==model and cstr(r2)=='sage-sage-intro-sequence-e'
        events.append(cstr(r1));set_reg(UC_ARM_REG_R0,has_clip)
    elif t=='match':
        assert r0==model+0x1a28 and cstr(r1)=='sage-sage-intro-sequence-e';set_reg(UC_ARM_REG_R0,0)
    elif t=='swap':
        assert r0==model
        for z in (0,69,70):writ(r1+4*z,0)
    elif t=='free':assert r0==0
    elif t=='sample':assert r0==model;events.append(s0())
    elif t=='skin':
        assert r0==model
        root=unpack_from('<16f',u.mem_read(r1,64))
        assert max(abs(a-b) for a,b in zip(root,(1,0,0,-132.659,0,1,0,46.198,0,0,1,213.468,0,0,0,1)))<.00002
    elif t=='upload':
        assert (r0,r1,r2,r3)==(state+16,4153,0x13579,0x2468);set_reg(UC_ARM_REG_R0,1)
    elif t=='log':events.append(cstr(r0))
u.hook_add(UC_HOOK_CODE,hooked)
def run(scene,f):
    events.clear()
    sp=stack+0x900
    for r,v in ((UC_ARM_REG_SP,sp),(UC_ARM_REG_LR,end),(UC_ARM_REG_R9,stage+3076),
                (UC_ARM_REG_R7,scene),(UC_ARM_REG_R0,0x1111),(UC_ARM_REG_R1,0x2222),
                (UC_ARM_REG_R2,0x3333),(UC_ARM_REG_R3,0x4444),(UC_ARM_REG_R4,0xaa04),
                (UC_ARM_REG_R5,0xaa05),(UC_ARM_REG_S0,unpack_from('<I',pack('<f',66.25))[0])):
        set_reg(r,v)
    writ(stage,f);writ(sp,0x5555);writ(sp+4,0x6666)
    u.emu_start(entry,end,count=20000)
    assert reg(UC_ARM_REG_PC)==end and reg(UC_ARM_REG_R0)==73
    assert reg(UC_ARM_REG_SP)==sp and reg(UC_ARM_REG_R4)==0xaa04 and reg(UC_ARM_REG_R5)==0xaa05
    assert events.count(0x1111)==1
    return list(events)
for s in (0,1,2,3,4,5,7):assert run(s,118)==['draw',0x1111]
assert run(6,1531)==['draw',0x1111]
for f,expected,sample in ((0,0,0),(100,None,100/30),(118,1,0),(660,5,71/30),(1530,12,117/30),(0,0,0)):
    e=run(6,f)
    assert e[-4:]==['draw',0x1111,'draw',state+16]
    if expected is not None:assert f'sdmc:/jak3ds/sage-opening-e-{expected}.j3da' in e
    else: assert 'clip' not in e and 'free' not in e
    assert isclose(e[e.index('sample')+1],sample,abs_tol=5e-6)
    assert e.count('mesh')==(f==0 and expected==0 and 'material' in e)
has_clip=False
assert 'clip' in run(6,118) and 'sample' not in events and events[-2:]==['draw',0x1111]
assert run(6,125)==['draw',0x1111]
u.mem_write(state,bytes(48));has_mesh=False
assert 'mesh' not in run(6,500) and 'alloc' in events and events[-2:]==['draw',0x1111]
assert run(6,501)==['draw',0x1111]
print('PASS: ARM preserves stock draw args and result, exact slot-6 scope, original artist clock, and no false actor on missing asset.')
