"""Check exact ARM branch outcome without manipulating any retail save."""
from pathlib import Path
from struct import unpack_from, pack
from sys import argv
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM
from unicorn.arm_const import UC_ARM_REG_PC,UC_ARM_REG_R3,UC_ARM_REG_SP,UC_ARM_REG_R12
start=0x3f2c5c
pop,enter=0x3f2cb0,0x3f2c74
def evaluate(path):
    b=Path(path).read_bytes()
    x=unpack_from('<I',b,0x1a0)[0]*512
    off=x+512+start-0x100000
    u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
    u.mem_map(0x3f2000,4096);u.mem_map(0x800000,4096)
    u.mem_write(start,b[off:off+24])
    def run(low,hi):
        u.reg_write(UC_ARM_REG_SP,0x800400)
        u.mem_write(0x800400+152,pack('<I',hi))
        u.reg_write(UC_ARM_REG_R3,low)
        u.reg_write(UC_ARM_REG_R12,hi)
        u.emu_start(start,0,count=6)
        return u.reg_read(UC_ARM_REG_PC)
    return run
old,new=map(evaluate,argv[1:])
assert old(0xffffffff,0)==enter
assert new(0xffffffff,0)==pop
assert old(0xffffffff,0xffffffff)==new(0xffffffff,0xffffffff)==pop
cases=[(i,0) for i in range(128)]+[(0,1),(27,1),(0,0xffffffff),(5,0xffffffff),(0xfffffffe,0)]
for low,hi in cases:
    assert new(low,hi)==old(low,hi),(low,hi,new(low,hi),old(low,hi))
print(f'{len(cases)+2} actual ARM cases: only zero-extended invalid sentinel now pops the original menu stack.')
