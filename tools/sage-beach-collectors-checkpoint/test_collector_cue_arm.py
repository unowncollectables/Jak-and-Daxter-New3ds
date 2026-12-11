"""Exercise the real ARM cue gate without booting or needing game assets."""
from pathlib import Path
from struct import pack,unpack
from sys import argv
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM,UC_HOOK_CODE
from unicorn.arm_const import *
from make_collector_cue_cxi import START

u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
BEACH=0x991f50
OTHER=0x991ea0
DRAW=0x4c4584
ARTIST=0x700000
RET=0x720000
for p in (BEACH&~4095,DRAW&~4095,ARTIST,RET):
    u.mem_map(p,4096)
u.mem_write(START,(Path(argv[1])/"collector_cue.bin").read_bytes())
u.mem_write(DRAW,pack("<I",0xe12fff1e))
events=[]
regs=(UC_ARM_REG_R0,UC_ARM_REG_R1,UC_ARM_REG_R2,UC_ARM_REG_R3,UC_ARM_REG_R9,UC_ARM_REG_SP)
def hook(u,at,size,user):
    if at==DRAW:
        events.append(tuple(u.reg_read(k) for k in regs))
u.hook_add(UC_HOOK_CODE,hook)
def w(a,v):u.mem_write(a,pack("<I",v))
def r(a):return unpack("<I",u.mem_read(a,4))[0]
def run(actor,frame,expected):
    w(ARTIST,frame)
    params=(actor,11,22,33,ARTIST+3076,0x702000)
    for k,v in zip(regs,params):u.reg_write(k,v)
    u.reg_write(UC_ARM_REG_LR,RET)
    events.clear()
    u.emu_start(START,RET,count=200)
    assert events==[params] and r(actor+20)==expected
    assert u.reg_read(UC_ARM_REG_PC)==RET
w(BEACH+20,68)
w(OTHER+20,53)
for f,ns in ((937,58),(938,68),(1140,68),(1161,68),(1162,58),(1312,58),(938,68),(0,58)):
    run(BEACH,f,ns)
    assert r(BEACH+36)==68
run(OTHER,1000,53)
assert r(OTHER+36)==0
for v in (0,57,58,99):
    w(BEACH+20,v)
    w(BEACH+36,0)
    run(BEACH,938,v)
print("ARM collector cue: exact 938–1161 visibility, old stage/other scene safety and unchanged full draw ABI.")
