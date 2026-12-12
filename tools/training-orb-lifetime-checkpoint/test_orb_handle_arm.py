"""Synthetic ARM fixture for the original pickup attribution path."""
from pathlib import Path
from struct import pack
from sys import argv
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM
from unicorn.arm_const import *
BASE=0x0816c000
CODE,CONT=0x3c2d34,0x3c2dc8
CELL,PROC,ENT=0x2100,0x2600,0x2900
FALSE=0x1000

def main(code):
    assert len(code)==148
    u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
    u.mem_map(CODE&~4095,4096);u.mem_map(BASE,0x5000)
    u.mem_write(CODE,code)
    template={CELL:PROC,PROC-4:0x12f4f0,PROC+20:CELL,
              PROC+36:56,PROC+48:ENT,ENT+44:17601}
    tests=[
        ('verified original Geyser Rock Orb',CELL,{},PROC),
        ('native uncropped PID zero',CELL,{PROC+36:0,ENT+44:17593},PROC),
        ('original false handle',FALSE,{},FALSE),
        ('null',0,{},FALSE),
        ('misaligned',CELL+2,{},FALSE),
        ('unmapped',0x7e000000,{},FALSE),
        ('invalid pointer contents',CELL,{CELL:0xfffffffc},FALSE),
        ('foreign type',CELL,{PROC-4:0x11dc70},FALSE),
        ('foreign Orb',CELL,{ENT+44:17602},FALSE),
        ('stale process handle cell',CELL,{PROC+20:0x3100},FALSE),
        ('missing live entity',CELL,{PROC+48:0x1000},FALSE),
    ]
    for label,q,override,ret in tests:
        for a,v in (template|override).items():u.mem_write(BASE+a,pack('<I',v))
        for reg,v in ((UC_ARM_REG_R5,0x3500),(UC_ARM_REG_R6,0x3f800000),
                      (UC_ARM_REG_R7,q),(UC_ARM_REG_R10,BASE),(UC_ARM_REG_R11,FALSE),
                      (UC_ARM_REG_D8,0x123456789abc)):
            u.reg_write(reg,v)
        before=u.mem_read(BASE,0x5000)
        u.emu_start(CODE,CONT,count=150)
        assert u.reg_read(UC_ARM_REG_PC)==CONT and u.reg_read(UC_ARM_REG_R3)==ret,label
        assert u.mem_read(BASE,0x5000)==before
        assert u.reg_read(UC_ARM_REG_R5)==0x3500 and u.reg_read(UC_ARM_REG_R6)==0x3f800000
        assert u.reg_read(UC_ARM_REG_D8)==0x123456789abc
    print(f'{len(tests)} exact ARM tests: retains native handle path, restores verified first Orb attribution only, no memory writes.')
if __name__=='__main__':main(Path(argv[1]).read_bytes())
