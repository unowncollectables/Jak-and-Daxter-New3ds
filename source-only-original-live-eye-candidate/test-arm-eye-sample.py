#!/usr/bin/env python3
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM
from unicorn.arm_const import (UC_ARM_REG_FPEXC, UC_ARM_REG_R0, UC_ARM_REG_R1,
                             UC_ARM_REG_R2, UC_ARM_REG_R10, UC_ARM_REG_LR)
from struct import pack, unpack
from pathlib import Path
import sys
code=Path(sys.argv[1]).read_bytes()
emulator=Uc(UC_ARCH_ARM,UC_MODE_ARM)
emulator.mem_map(0x1000,0x4000);emulator.mem_write(0x1000,code)
emulator.reg_write(UC_ARM_REG_FPEXC,0x40000000)
for i in range(256):
    bytes8=bytes([i,255-i,(i+37)%256,(i+56)%256,(i*3)%256,i,255-i,(i+19)%256])
    lo,hi=unpack('<2I',bytes8)
    emulator.reg_write(UC_ARM_REG_R0,0x0100);emulator.reg_write(UC_ARM_REG_R1,lo);emulator.reg_write(UC_ARM_REG_R2,hi)
    emulator.reg_write(UC_ARM_REG_R10,0x2000);emulator.reg_write(UC_ARM_REG_LR,0x1800)
    emulator.emu_start(0x1000,0x1800,count=100)
    values=unpack('<8f',emulator.mem_read(0x2100,32))
    expected=tuple(n/128 for n in unpack('<4b',bytes8[:4]))+tuple(n/64 for n in bytes8[4:])
    assert values==expected,(i,values,expected)
    assert emulator.reg_read(UC_ARM_REG_R0)==unpack('<I',pack('<f',expected[4]))[0]
print('PASS 256 real ARM doubleword eye conversions including every signed offset and scale byte')
