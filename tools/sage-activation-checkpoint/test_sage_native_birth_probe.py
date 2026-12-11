"""ROM-free ARM control test of the exact saved diagnostic fragment."""
from pathlib import Path
from struct import pack
from sys import argv
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM,UC_HOOK_CODE
from unicorn import arm_const as R

BASE=0x08000000
CODE=0x110000
STACK=0x300000
JOIN=0x21d238
LIVE=0x93a1b0
TYPE=0x1395d0
ENTITY=0x25000
METHOD=0x407e34
shim=Path(argv[1]).read_bytes()

def run(aid=15730,typ=TYPE,witness=1,method=METHOD,rejected=0x1000,accept=True):
    m=Uc(UC_ARCH_ARM,UC_MODE_ARM)
    for q,size in ((BASE,0x140000),(CODE,4096),(STACK,4096),
                   (JOIN&~4095,4096),(LIVE&~4095,4096)):
        m.mem_map(q,size)
    m.mem_write(CODE,shim)
    def put(a,v):m.mem_write(a,pack('<I',v&0xffffffff))
    put(BASE+ENTITY+44,aid)
    put(BASE+TYPE+60,method-BASE)
    put(LIVE,witness)
    regs={R.UC_ARM_REG_R0:0xaaaa,R.UC_ARM_REG_R1:0xbbbb,R.UC_ARM_REG_R4:0x4444,
          R.UC_ARM_REG_R5:ENTITY,R.UC_ARM_REG_R6:typ,R.UC_ARM_REG_R7:0x7777,
          R.UC_ARM_REG_R8:0x8888,R.UC_ARM_REG_R10:BASE,
          R.UC_ARM_REG_R11:0x1000,R.UC_ARM_REG_SP:STACK+2048,R.UC_ARM_REG_LR:0xbca0}
    for r,v in regs.items():m.reg_write(r,v)
    m.reg_write(R.UC_ARM_REG_R2,0x4545)
    m.reg_write(R.UC_ARM_REG_R3,rejected)
    stops=[]
    def stop(uc,a,size,context):
        stops.append(a)
        uc.emu_stop()
    m.hook_add(UC_HOOK_CODE,stop,begin=JOIN,end=JOIN)
    m.emu_start(CODE,0,count=55)
    assert stops==[JOIN]
    assert all(m.reg_read(r)==v for r,v in regs.items())
    assert m.reg_read(R.UC_ARM_REG_R2)==0x1000
    assert m.reg_read(R.UC_ARM_REG_R3)==(0x1008 if accept else rejected)
    assert m.mem_read(LIVE,4)==pack('<I',witness)

run()
run(aid=15731,accept=False)
run(typ=TYPE+0x200,accept=False)
run(witness=0,accept=False)
run(witness=2,accept=False)
run(method=METHOD+4,accept=False)
run(rejected=0x2000,accept=False)
print('PASS: seven ARM Sage birth checks; existing rejection, code identity and stack preserved.')
