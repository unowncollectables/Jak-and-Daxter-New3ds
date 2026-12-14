"""ROM-free ARM tests for bounded retry of the original score startup."""
from pathlib import Path
from struct import pack
from sys import argv
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM,UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_R0,UC_ARM_REG_R1,UC_ARM_REG_R3,UC_ARM_REG_R6,UC_ARM_REG_R10,UC_ARM_REG_SP
P,EE,BASE,ACT,S,TRACK,SC=0x4fe000,0x8000000,0x6cac44,0x35000,0x710000,0x93a1c0,0x6ca270
load,log,grade,miss_end=0x46dc28,0x48de18,0x48b700,0x46d8b4
b=Path(argv[1]).read_bytes();witness=int(argv[2],16)
for name,lv,bank,blocks,running,expected in (
    ('valid startup',0x65404,b'village1\0',12,True,1),
    ('other scene',0x65e34,b'village1\0',12,True,0),
    ('wrong score',0x65404,b'beach\0\0\0\0',12,True,0),
    ('later underrun',0x65404,b'village1\0',33,True,0),
    ('bank inactive',0x65404,b'village1\0',12,False,0),
    ('left training',0x65404,b'village1\0',12,True,0),
    ('other owner',0x65404,b'village1\0',12,True,0)):
    u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
    for a in sorted({P,S,EE+ACT,EE+0x2000,BASE&~4095,TRACK&~4095,SC&~4095,load&~4095,log&~4095}):
        u.mem_map(a,4096)
    def w(a,x):u.mem_write(a,pack('<I',x))
    u.mem_write(P,b)
    w(BASE,EE)
    w(EE+0x2110,ACT)
    w(EE+ACT+472,lv)
    data=u.mem_write
    data(SC+64,bank)
    data(SC+45,bytes([running]))
    w(SC+76,blocks)
    w(SC+80,7)
    calls=[]
    def hook(u,pc,n,ignore):
        assert u.reg_read(UC_ARM_REG_SP)%8==0
        if pc==load:
            assert u.reg_read(UC_ARM_REG_R0)==SC
            p=u.reg_read(UC_ARM_REG_R1)
            assert u.mem_read(p,9)==b'village1\0'
            calls.append('restart')
            u.reg_write(UC_ARM_REG_R0,1)
        else:assert u.reg_read(UC_ARM_REG_R1)==1
    for a in (load,log):
        w(a,0xe12fff1e);u.hook_add(UC_HOOK_CODE,hook,begin=a,end=a)
    u.reg_write(UC_ARM_REG_SP,S+0x800)
    u.reg_write(UC_ARM_REG_R10,SC)
    u.emu_start(P+witness,miss_end,count=90)
    assert u.reg_read(UC_ARM_REG_R3)==7 and u.reg_read(UC_ARM_REG_SP)==S+0x800
    u.mem_write(SC+45,b'\x00')  # Original stop ran after the witness.
    if name=='left training':w(EE+ACT+472,0x65e34)
    if name=='other owner':w(EE+0x2110,0x35020);w(EE+ACT+0x20+472,0x65404)
    for frame in (200,201,247,248,250,2000):
        u.reg_write(UC_ARM_REG_R0,frame)
        u.reg_write(UC_ARM_REG_R6,frame)
        u.emu_start(P,grade,count=95)
        assert u.reg_read(UC_ARM_REG_R0)==frame and u.reg_read(UC_ARM_REG_SP)==S+0x800
    assert calls==['restart']*expected,(name,calls,expected)
    assert u.mem_read(SC+80,4)==pack('<I',7)
print('PASS: genuine startup/dropout gates, deferred original reload once, preserves cleanup/counting, cancellation on target/level change.')
