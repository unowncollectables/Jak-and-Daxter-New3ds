"""Execute the normally compiled ARM camera helper and exact preview draw adapter."""
from math import dist,isfinite
from pathlib import Path
from struct import pack,unpack
from sys import argv
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM
from unicorn.arm_const import *

text=0x5a5900
stock=0x4c457c
ctx=0x93a400
state=0xae28c0
mem=0x8000000
sp=mem+0x1000
one=mem+0x100
two=mem+0x200

camera=(-152.701492,43.575542,195.382339)
focus=(-163.760742,43.682968,209.583801)
def trial(eye,target,actual,expected):
    emu=Uc(UC_ARCH_ARM,UC_MODE_ARM)
    for a,n in ((0x5a5000,0x1000),(0x4c4000,0x1000),(state&~0xfff,0x1000),(mem,0x2000)):
        emu.mem_map(a,n)
    emu.mem_write(text,Path(argv[1]).read_bytes())
    oe,ot=pack('<4f',1,*eye[::-1]),pack('<4f',1,*target[::-1])
    emu.mem_write(one,oe)
    emu.mem_write(two,ot)
    emu.mem_write(sp,pack('<I',two))
    emu.reg_write(UC_ARM_REG_FPEXC,1<<30)
    inputs=(actual,0x123,0x456,one,0x789,0x1004,sp,0x601,0x701)
    regs=(UC_ARM_REG_R0,UC_ARM_REG_R1,UC_ARM_REG_R2,UC_ARM_REG_R3,UC_ARM_REG_IP,UC_ARM_REG_LR,UC_ARM_REG_SP,UC_ARM_REG_R6,UC_ARM_REG_R7)
    for k,v in zip(regs,inputs):emu.reg_write(k,v)
    for k in range(8):emu.reg_write(UC_ARM_REG_D0+k,0x4abc0000+k)
    emu.emu_start(text,stock,count=6000)
    assert emu.reg_read(UC_ARM_REG_PC)==stock
    assert tuple(emu.reg_read(k) for k in regs)==inputs
    assert [emu.reg_read(UC_ARM_REG_D0+k) for k in range(8)]==[0x4abc0000+k for k in range(8)]
    e=bytes(emu.mem_read(one,16))
    assert ot==bytes(emu.mem_read(two,16)) and e[:4]==oe[:4]
    applied=unpack('<I',emu.mem_read(state+36,4))[0]
    if not expected:
        assert e==oe and applied==0
        if actual!=ctx: assert emu.mem_read(state,40)==bytes(40)
        return
    assert applied==1
    n=unpack('<4f',e)[1:][::-1]
    assert all(isfinite(k) for k in n)
    expected_arm=dist(eye,target) if expected=='partial' else 6.0
    distance=dist(n,target)
    assert (6.0<distance<expected_arm) if expected=='partial' else abs(distance-expected_arm)<0.00005
    factors=[(new-f)/(old-f) for new,old,f in zip(n,eye,target) if abs(old-f)>.01]
    assert max(factors)-min(factors)<.00015

trial(camera,focus,ctx,True)
trial((-144.,48.,194.),(-155.,45.,209.),ctx,'partial')
trial((-123.,48.,197.),(-139.,47.,210.),ctx,False) # hut behavior untouched
trial(camera,focus,0x93a420,False)
trial(camera,(focus[0],40.,220.),ctx,False)
trial((-163.,44.,207.),focus,ctx,False)
trial((float('inf'),44.,207.),focus,ctx,False)
trial((-90.,44.,207.),focus,ctx,False)
trial((-149.883377,32.740868,180.718292),(-160.909668,34.849937,194.788574),ctx,True)
print('9 native ARM cases: real west framing and feather, input state, register ABI, and rejects.')
