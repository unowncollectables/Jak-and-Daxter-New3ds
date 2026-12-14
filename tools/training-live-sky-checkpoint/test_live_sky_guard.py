"""Exact wrapper fixture: no unrelated layer selection or register changes."""
import sys
from pathlib import Path
from struct import pack,unpack
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM,UC_HOOK_CODE
from unicorn.arm_const import (
 UC_ARM_REG_R0,UC_ARM_REG_R1,UC_ARM_REG_R2,UC_ARM_REG_R3,UC_ARM_REG_R4,
 UC_ARM_REG_SP,UC_ARM_REG_LR,UC_ARM_REG_PC)
ENTRY,UPDATE,DRAW,STATE=0x4ae6bc,0x4b1f1c,0x4c457c,0xada000
LAYER,TABLE,TEX=0x802000,0x802100,0x802200
STACK=0x803fe0
u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
u.mem_map(0x800000,0x4000)
for p in (ENTRY,UPDATE,DRAW,STATE):u.mem_map(p&~4095,4096)
u.mem_write(ENTRY,Path(sys.argv[1]).read_bytes())
u.mem_write(UPDATE,pack('<I',0xe12fff1e))
def put(p,v):u.mem_write(p,pack('<I',v))
def get(p):return unpack('<I',u.mem_read(p,4))[0]
events=[]
def hit(machine,address,size,data):
 if address==UPDATE:
  assert machine.reg_read(UC_ARM_REG_R0)==STATE
  assert get(STATE+292)==TEX+72
  events.append(address)
u.hook_add(UC_HOOK_CODE,hit)
base={LAYER+8:24278,LAYER+12:57636,LAYER+20:8,LAYER+24:TEX,LAYER+28:TABLE,
      TABLE+4:12,TABLE+8:3,TEX+72:0x14002000,TEX+76:0x10000,TEX+80:0x200020}
regs=(UC_ARM_REG_R0,UC_ARM_REG_R1,UC_ARM_REG_R2,UC_ARM_REG_R3,UC_ARM_REG_R4,
      UC_ARM_REG_SP,UC_ARM_REG_LR)
args=(LAYER,0x01020304,0x40506070,0x00c0ffee,0x1234face,STACK,0x1800010)
cases=[({},True)]+[({k:v^1},False) for k,v in base.items()
   if k not in (LAYER+24,LAYER+28,TEX+72)]
cases.extend([({LAYER+24:0},False),({LAYER+28:0},False),({TEX+72:0},False)])
for patch,expected in cases:
 for p,v in (base|patch).items():put(p,v)
 put(STATE+292,0);put(STATE+448,1)
 events.clear()
 for r,v in zip(regs,args):u.reg_write(r,v)
 u.emu_start(ENTRY,DRAW,count=120)
 assert u.reg_read(UC_ARM_REG_PC)==DRAW
 assert [u.reg_read(r) for r in regs]==list(args)
 assert bool(events)==expected,(patch,events)
 assert get(STATE+448)==(0xffffffff if expected else 1)
print(f'{len(cases)} exact native wrapper cases, qualified sky texture only; renderer arguments preserved.')
