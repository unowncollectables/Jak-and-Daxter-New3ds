"""Check the native camera witness ABI and the Village-only store."""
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
v0=(-130.,48.,210.)
v1=(-136.,45.,209.)
def trial(actual):
    emu=Uc(UC_ARCH_ARM,UC_MODE_ARM)
    for a,n in ((0x5a5000,0x1000),(0x4c4000,0x1000),(state&~0xfff,0x1000),(mem,0x2000)):
        emu.mem_map(a,n)
    emu.mem_write(text,Path(argv[1]).read_bytes())
    for p,v in ((one,v0),(two,v1)):
        emu.mem_write(p,pack('<4f',1,*v[::-1]))
    emu.mem_write(sp,pack('<I',two))
    inputs=(actual,0x123,0x456,one,0x789,0x1004,sp)
    registers=(UC_ARM_REG_R0,UC_ARM_REG_R1,UC_ARM_REG_R2,UC_ARM_REG_R3,UC_ARM_REG_IP,UC_ARM_REG_LR,UC_ARM_REG_SP)
    for k,v in zip(registers,inputs):emu.reg_write(k,v)
    emu.emu_start(text,stock,count=100)
    assert emu.reg_read(UC_ARM_REG_PC)==stock
    assert tuple(emu.reg_read(k) for k in registers)==inputs
    contents=bytes(emu.mem_read(state,24))
    assert contents==(pack('<6f',*v0[::-1],*v1[::-1]) if actual==ctx else bytes(24))
for v in (ctx,ctx+0x20,0x810768,0):
    trial(v)
print('4 native ARM cases: actual Village eye and focus recorded, unrelated layers untouched, render arguments restored.')
