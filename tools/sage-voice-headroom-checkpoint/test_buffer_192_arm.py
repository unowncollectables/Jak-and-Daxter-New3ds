"""Validate exact ARM immediates used for ring allocation, wrap and look-ahead."""
from random import Random
from struct import pack
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM
from unicorn.arm_const import *
from buffer_192 import PATCH

u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
base=0x10000
u.mem_map(base,4096)
for variant in (0,1):
    capacity=96 if variant==0 else 192
    ahead=80 if variant==0 else 160
    code=(
        PATCH[0x4a03c4][variant], # r2 = r0 + prefill
        PATCH[0x4a042c][variant], # r8 = r8 << shift, entering r8 = 3*samples
        PATCH[0x4a0d30][variant], # r0 = r0 << shift, entering r0 = 21*(samples/28)
        PATCH[0x4a073c][variant], # r9 = r5 + refill target
        # Original exact high-multiply and modulus words (ubfx not available on ARM11).
        0xe08e139a,PATCH[0x4a0760][variant],0xe0822082,PATCH[0x4a0768][variant],
    )
    u.mem_write(base,pack("<8I",*code))
    for k in (1,2,4,28,35,68,96):
        s=28*k
        u.reg_write(UC_ARM_REG_R0,713)
        u.emu_start(base,base+4)
        assert u.reg_read(UC_ARM_REG_R2)==713+capacity
        u.reg_write(UC_ARM_REG_R8,s*3)
        u.reg_write(UC_ARM_REG_R0,k*21)
        u.reg_write(UC_ARM_REG_R5,713)
        u.reg_write(UC_ARM_REG_R7,0x42)
        u.emu_start(base+4,base+16)
        size=u.reg_read(UC_ARM_REG_R0)
        assert size==u.reg_read(UC_ARM_REG_R8)==2*s*capacity
        assert u.reg_read(UC_ARM_REG_R9)==713+ahead
        assert 2*s*(capacity-1)+2*s==size
    rand=Random(818)
    for block in [*range(4000),*(rand.randrange(2**32) for _ in range(3000))]:
        u.reg_write(UC_ARM_REG_R3,block)
        u.reg_write(UC_ARM_REG_R10,0xaaaaaaab)
        u.emu_start(base+16,base+32)
        assert u.reg_read(UC_ARM_REG_R3)==block%capacity,(variant,block,u.reg_read(UC_ARM_REG_R3))
print("ARM combined voice buffer: 14,000 committed wrap cases, refill/prefill and byte-exact channel/allocation agreement.")
