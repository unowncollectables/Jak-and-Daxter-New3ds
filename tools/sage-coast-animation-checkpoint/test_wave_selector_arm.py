"""Check ABI, draw-count gating and all immutable frame selection offsets."""
from pathlib import Path
from struct import pack,unpack
from sys import argv
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM,UC_HOOK_CODE
from unicorn.arm_const import *
START,DRAW=0x4c4838,0x4c4584
BEACH,OTHER=0x991f50,0x991ea0
ART,STACK,TABLE,RET=0x700000,0x701000,0x702000,0x720000

def main(code):
    u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
    for p in (BEACH&~4095,DRAW&~4095,ART,STACK,TABLE,RET):
        u.mem_map(p,4096)
    u.mem_write(START,code)
    u.mem_write(DRAW,pack("<I",0xe12fff1e))
    regs=(UC_ARM_REG_R0,UC_ARM_REG_R1,UC_ARM_REG_R2,UC_ARM_REG_R3,
          UC_ARM_REG_R4,UC_ARM_REG_R9,UC_ARM_REG_SP,UC_ARM_REG_LR,
          UC_ARM_REG_D0,UC_ARM_REG_D1)
    events=[]
    def hook(u,at,size,user):
        if at==DRAW:
            events.append(tuple(u.reg_read(k) for k in regs))
    u.hook_add(UC_HOOK_CODE,hook)
    def w(a,v):u.mem_write(a,pack("<I",v))
    def r(a):return unpack("<I",u.mem_read(a,4))[0]
    n=0
    for actor,marker in [(BEACH,0x48000),(BEACH,134526),(OTHER,0x48000)]:
        w(actor+12,marker)
        for f in list(range(900,1550))+[0,0x80000000,0xffffffff]:
            w(actor+20,83);w(actor+28,TABLE);w(ART,f)
            w(TABLE+32,12006);w(TABLE+36,1152);w(TABLE+40,0xffffffff)
            params=(actor,11,22,33,44,ART+3076,STACK+4096,RET,0x12345678,0x87654321)
            for k,v in zip(regs,params):u.reg_write(k,v)
            events.clear()
            u.emu_start(START,RET,count=200)
            assert events==[params] and u.reg_read(UC_ARM_REG_PC)==RET
            changed=actor==BEACH and marker==0x48000
            if changed:
                assert r(actor+20)==(82 if 938<=f<=1161 else 72),f
                d=(f-1160)&0xffffffff
                signed=d if d<0x80000000 else d-0x100000000
                expect=0x24000+(max(0,min(255,signed))//4)*2048
                assert r(TABLE+32)==expect and expect+1152<=marker
            else:
                assert r(actor+20)==83 and r(TABLE+32)==12006
            assert r(TABLE+36)==1152 and r(TABLE+40)==0xffffffff
            n+=1
    print(f"ARM: {n} matching cases, original props gated precisely, stored wave windows in range, caller ABI intact.")
if __name__=="__main__":main(Path(argv[1]).read_bytes())
