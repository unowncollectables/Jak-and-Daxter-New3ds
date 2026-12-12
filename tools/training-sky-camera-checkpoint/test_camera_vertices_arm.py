"""Execute the real ARM float translation against guarded vertex fixtures."""
from pathlib import Path
import struct
import sys
import math
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM
from unicorn.arm_const import *

TEXT=0x5a5480
STATE=0xada000
DATA=STATE+0x8440
VBO=0x14020000
EXIT=0x10000
anchor=(-1325.10864,11.63529,1063.30444)
code=Path(sys.argv[1]).read_bytes()
entry=int(sys.argv[2],16)
source=Path(sys.argv[3]).read_bytes()
assert len(source)==84*12
real=list(struct.iter_unpack('<3f',source))
assert len(real)==84
def f(x):return struct.unpack('<f',struct.pack('<f',x))[0]
def run(cases):
    emu=Uc(UC_ARCH_ARM,UC_MODE_ARM)
    for a,n in ((EXIT,0x1000),(0x5a5000,0x1000),(STATE,0x9000),(VBO,0x1000)):emu.mem_map(a,n)
    emu.mem_write(TEXT,code)
    emu.mem_write(DATA,source)
    emu.reg_write(UC_ARM_REG_FPEXC,1<<30)
    sent=bytes([0x52,0x33])*1400
    emu.mem_write(VBO,sent)
    last=sent
    for cam in cases:
        emu.mem_write(STATE+0x1e0,struct.pack('<3f',*cam[::-1]))
        emu.reg_write(UC_ARM_REG_R0,VBO)
        emu.reg_write(UC_ARM_REG_R4,STATE)
        emu.reg_write(UC_ARM_REG_LR,EXIT)
        emu.emu_start(entry,EXIT,count=5000)
        assert emu.reg_read(UC_ARM_REG_PC)==EXIT
        out=bytes(emu.mem_read(VBO,len(sent)))
        valid=all(math.isfinite(v) and abs(v)<=100000 for v in cam)
        if not valid:
            assert out==last
        else:
            delta=tuple(f(f(v)-f(a)) for v,a in zip(cam,anchor))
            for k,vertex in enumerate(real):
                p=out[k*32:k*32+12]
                assert struct.unpack('<3f',p)==tuple(f(v+d) for v,d in zip(vertex,delta))
                assert out[k*32+12:(k+1)*32]==sent[k*32+12:(k+1)*32]
            assert out[84*32:]==sent[84*32:]
            assert bytes(emu.mem_read(DATA,len(source)))==source
        last=out

run([anchor,(-1145.,-8.,1253.),(-1445.,95.,755.),anchor,(-1320.,float('inf'),1000.),(float('nan'),12.,1000.),(-100001.,12.,1000.)])
print('7 exact ARM frames: 4 authored moves/no drift, 3 rejected cameras; colors, UVs, and terrain untouched.')
