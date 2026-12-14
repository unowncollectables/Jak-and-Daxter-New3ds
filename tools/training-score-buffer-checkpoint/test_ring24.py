"""ROM-free ARM check for every slot and 64-bit wrap-around edges."""
from pathlib import Path
from random import Random
from sys import argv
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM
from unicorn.arm_const import UC_ARM_REG_R3,UC_ARM_REG_R4,UC_ARM_REG_R5,UC_ARM_REG_R6,UC_ARM_REG_LR
rom=Path(argv[1]).read_bytes()
h=Uc(UC_ARCH_ARM,UC_MODE_ARM)
h.mem_map(0x4fe000,4096);h.mem_write(0x4fe000,rom)
rng=Random(24601)
samples=list(range(512))+list(range(2**32-100,2**32+100))+list(range(2**64-100,2**64))+[rng.randrange(2**64) for _ in range(10000)]
for x in samples:
    for reg,v in ((UC_ARM_REG_R3,x>>32),(UC_ARM_REG_R4,x&0xffffffff),(UC_ARM_REG_R5,0xbeef),(UC_ARM_REG_R6,0x311c),(UC_ARM_REG_LR,0xdeadbeef)):
        h.reg_write(reg,v)
    h.emu_start(0x4fe000,0x46d724,count=18)
    i=h.reg_read(UC_ARM_REG_R4)
    assert i==x%24 and (i+1)*960<=24*960
    assert h.reg_read(UC_ARM_REG_R5)==0xbeef and h.reg_read(UC_ARM_REG_R6)==0x311c and h.reg_read(UC_ARM_REG_LR)==0xdeadbeef
print(f'PASS: {len(samples)} ring positions; correct modulo including 32/64-bit wraps; each slot fits.')
