"""ROM-free test: native slot 5 unchanged, slot 6 draw, other slots skip."""
from pathlib import Path
from struct import pack,unpack_from
from sys import argv
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM,UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_R7
from make_sage_scene_e_village_context import HOOK,KEEP,VISUAL

data=Path(argv[1]).read_bytes()
get=lambda off:unpack_from('<I',data,off)[0]
x=512*get(0x1a0)
code=x+512+get(x+8)
start=get(0x218)-12+0x100000
def original(a,n): return data[code+a-0x100000:code+a-0x100000+n]

for i in range(1,9):
    u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
    for a in {HOOK&~4095,KEEP&~4095,start&~4095,VISUAL&~4095}:u.mem_map(a,4096)
    # Include the original comparison; skip only its unrelated store.
    u.mem_write(HOOK-8,original(HOOK-8,4)+pack('<I',0xe1a00000)+original(HOOK,4))
    u.mem_write(start,original(start,12))
    u.reg_write(UC_ARM_REG_R7,i)
    stops=[]
    def stop(uc,addr,sz,ctx):
        if addr in (KEEP,VISUAL,HOOK+4):
            stops.append(addr)
            uc.emu_stop()
    u.hook_add(UC_HOOK_CODE,stop)
    u.emu_start(HOOK-8,0,count=12)
    assert stops==[VISUAL if i==6 else (HOOK+4 if i==5 else KEEP)],(i,stops)
    assert u.reg_read(UC_ARM_REG_R7)==i
print('PASS: eight actual patched dispatch cases preserve the artist slot and original other paths.')
