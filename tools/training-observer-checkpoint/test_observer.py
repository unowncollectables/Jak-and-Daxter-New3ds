"""ROM-free ARM address and register test covering all observer slots."""
from pathlib import Path
from struct import pack,unpack
import sys
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM
from unicorn.arm_const import UC_ARM_REG_R0,UC_ARM_REG_R2,UC_ARM_REG_R3,UC_ARM_REG_R12,UC_ARM_REG_LR,UC_ARM_REG_SP,UC_ARM_REG_CPSR
E=0x4fe000; S=0x900000; A=0x93a080
h=Uc(UC_ARCH_ARM,UC_MODE_ARM)
for a in (E,S,A&~4095): h.mem_map(a,4096)
h.mem_write(E,Path(sys.argv[1]).read_bytes())
h.mem_write(A-4,pack('<I',0xdeadbeef))
h.mem_write(A+200,pack('<I',0xfadeface))
R0,R2,R3=UC_ARM_REG_R0,UC_ARM_REG_R2,UC_ARM_REG_R3
cases=((R0,R0,2,0x48bcfc),(R3,R3,0,0x48bd08),(R3,R3,3,0x48bdf8),(R3,R2,2,0x48be08),(R0,R0,2,0x48c3c0),(R3,R3,0,0x48c3cc))
for j in range(621):
 slot=(7*j)%25
 for i,(out,inp,shift,stop) in enumerate(cases):
    fld=int(i in (1,3,5))
    off=8*slot+4*fld
    for reg,v in ((R0,0xf0),(R2,0x70),(R3,0x30),(UC_ARM_REG_SP,S+256),(UC_ARM_REG_LR,0x8888),(UC_ARM_REG_R12,0xbeef),(UC_ARM_REG_CPSR,0xa0000013)):
       h.reg_write(reg,v)
    h.reg_write(inp,off>>shift)
    h.emu_start(E+20*i,stop,count=5)
    p=h.reg_read(out)+0x470
    assert p==A+off
    assert h.reg_read(UC_ARM_REG_SP)==S+256 and h.reg_read(UC_ARM_REG_LR)==0x8888
    assert h.reg_read(UC_ARM_REG_R12)==0xbeef and h.reg_read(UC_ARM_REG_CPSR)&0xf0000000==0xa0000000
    v=1234500+j*2+fld
    if i in (0,1,4,5):h.mem_write(p,pack('<I',v))
    else:assert unpack('<I',h.mem_read(p,4))[0]==v
assert unpack('<I',h.mem_read(A-4,4))[0]==0xdeadbeef
assert unpack('<I',h.mem_read(A+200,4))[0]==0xfadeface
print('PASS: all 25 pairs exercised across 621 updates; six paths agree; both boundary sentinels preserved.')
