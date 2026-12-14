"""ROM-free check of level selection, lazy loading and draw delegation."""
from pathlib import Path
from struct import pack
from sys import argv
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM,UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_CPSR,UC_ARM_REG_SP,UC_ARM_REG_R0,UC_ARM_REG_R1,UC_ARM_REG_R6,UC_ARM_REG_R8,UC_ARM_REG_R12,UC_ARM_REG_LR
image=Path(argv[1]).read_bytes(); inner=int(argv[2],16); mark=int(argv[3],16)
P,EE,BASE,TRACK,CTX,S,ACT=0x4fe000,0x8000000,0x6cac44,0x93a1b0,0x93a400,0x710000,0x35000
LOAD,DRAW,LOG=0x4c3bf4,0x4b26c0,0x48de18
WHATS=(('title',0x65e34,0,False,True,[],0x4b4788),
       ('training',0x65404,0,True,True,[],0x4b4770),
       ('village',0x65e34,1,False,True,['load','log','draw','draw'],0x4b4780),
       ('village-stock-condition',0x65e34,1,True,True,['load','log','draw','draw'],0x4b4780),
       ('village-without-daxter',0x65e34,1,False,True,['load','log','draw','draw'],0x4b4780),
       ('absent',0x65e34,1,False,False,['load'],0x4b4788),
       ('irrelevant-level',0x65abc,1,False,True,[],0x4b4788))
for name,lv,prior,zero,has_asset,expect,end in WHATS:
    u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
    for a in (P,S,S+4096,EE,EE+ACT,EE+0x2000,BASE&~4095,TRACK&~4095,LOAD&~4095,DRAW&~4095,LOG&~4095):
        u.mem_map(a,4096)
    def w(a,x):u.mem_write(a,pack('<I',x))
    u.mem_write(P,image)
    w(BASE,EE);w(EE+0x2110,ACT);w(EE+ACT+472,lv);w(TRACK,prior)
    state=[]
    native_jak=bytes(range(1,41))
    u.mem_write(S+0xe24,native_jak)
    borrowed=native_jak[:32]+b'\x00'+native_jak[33:]
    native_dax=bytes(range(50,86)) if name!='village-without-daxter' else bytes(36)
    u.mem_write(S+0x12e4,native_dax)
    def hook(u,a,size,extra):
        assert u.reg_read(UC_ARM_REG_SP)%8==0
        if a==LOAD:
            state.append('load')
            assert u.reg_read(UC_ARM_REG_R0)==CTX and u.reg_read(UC_ARM_REG_R1)==0x597cb8
            if has_asset:w(CTX,0x123000)
            u.reg_write(UC_ARM_REG_R0,int(has_asset))
        elif a==DRAW:
            state.append('draw')
            assert u.reg_read(UC_ARM_REG_R0)==CTX and u.reg_read(UC_ARM_REG_R1)==3072
            assert u.mem_read(CTX+476,40)==borrowed
            assert u.mem_read(S+0xe24,40)==native_jak
            assert u.mem_read(CTX+1692,36)==native_dax
            assert u.mem_read(S+0x12e4,36)==native_dax
            assert u.mem_read(CTX+1728,1)==bytes(1)
            u.reg_write(UC_ARM_REG_R0,1)
        elif a==LOG:state.append('log')
    for a in (LOAD,DRAW,LOG):
        w(a,0xe12fff1e)
        u.hook_add(UC_HOOK_CODE,hook,begin=a,end=a)
    for _ in range(2):
        u.reg_write(UC_ARM_REG_SP,S+0x800)
        u.reg_write(UC_ARM_REG_R6,3072)
        u.reg_write(UC_ARM_REG_CPSR,0x40000013 if zero else 0x13)
        u.emu_start(P,end,count=245)
        assert u.reg_read(UC_ARM_REG_SP)==S+0x800
    assert u.mem_read(CTX+476,40)==(borrowed if 'draw' in expect else bytes(40))
    assert u.mem_read(CTX+1692,36)==(native_dax if 'draw' in expect else bytes(36))
    assert state==expect,(name,state,expect)
    assert int.from_bytes(u.mem_read(TRACK,4),'little')==prior
    for selected,dest in [(True,0x4b28e8),(False,0x4b28a8)]:
        u.reg_write(UC_ARM_REG_R8,CTX if selected else S)
        u.reg_write(UC_ARM_REG_R1,3)
        u.emu_start(P+inner,dest,count=10)
        assert u.reg_read(UC_ARM_REG_SP)==S+0x800
    u.reg_write(UC_ARM_REG_R0,0x35000)
    u.reg_write(UC_ARM_REG_R1,1)
    u.reg_write(UC_ARM_REG_LR,0x123456)
    u.reg_write(UC_ARM_REG_R12,0x2bcd98)
    u.emu_start(P+mark,0x2bcd98,count=10)
    assert int.from_bytes(u.mem_read(TRACK,4),'little')==1
    assert u.reg_read(UC_ARM_REG_R0)==0x35000 and u.reg_read(UC_ARM_REG_R1)==1
    assert u.reg_read(UC_ARM_REG_LR)==0x123456 and u.reg_read(UC_ARM_REG_SP)==S+0x800
print('PASS: native-level and real-warp witness, one load, missing-bank fallback, no non-Village draw; borrow Daxter only when originally initialized.')
