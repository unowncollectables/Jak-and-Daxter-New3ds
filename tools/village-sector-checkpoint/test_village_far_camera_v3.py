"""ROM-free ARM test: finite fallback direction, radius and strict scene guard."""
from pathlib import Path
from struct import pack,unpack
from sys import argv
from math import dist,isclose
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM,UC_HOOK_CODE
import unicorn.arm_const as R

B=0x110000
STACK=0x300000
JOIN,REJECT=0x4b2af0,0x4b2734
shim=Path(argv[1]).read_bytes()

def f32(f):return unpack('<I',pack('<f',f))[0]
def vf(m,i):return unpack('<f',pack('<I',m.reg_read(getattr(R,'UC_ARM_REG_S'+str(i)))))[0]
def run(ctx,eye,target,sq,valid,wanted):
    u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
    u.mem_map(B,4096);u.mem_write(B,shim)
    u.mem_map(STACK,4096);u.mem_map(JOIN&~4095,4096)
    u.reg_write(R.UC_ARM_REG_C1_C0_2,0x00f00000)
    u.reg_write(R.UC_ARM_REG_FPEXC,0x40000000)
    u.reg_write(R.UC_ARM_REG_CPSR,0x20000013 if valid else 0x30000013)
    u.reg_write(R.UC_ARM_REG_R8,ctx)
    u.reg_write(R.UC_ARM_REG_R12,0x12345678)
    u.reg_write(R.UC_ARM_REG_SP,STACK+2048)
    x,y,z=eye; tx,ty,tz=target
    registers={18:x,1:y,17:z,19:tx,20:ty,21:tz,23:tx-x,13:(tz-z)**2,24:tz-z,14:sq,15:(tx-x)**2}
    for i,v in registers.items():
        u.reg_write(getattr(R,'UC_ARM_REG_S'+str(i)),f32(v))
    stops=[]
    def hook(u,addr,size,_):
        if addr in (JOIN,REJECT):stops.append(addr);u.emu_stop()
    u.hook_add(UC_HOOK_CODE,hook,begin=REJECT,end=JOIN)
    u.emu_start(B,0,count=60)
    assert stops==[wanted],stops
    assert u.reg_read(R.UC_ARM_REG_R12)==0x12345678 and u.reg_read(R.UC_ARM_REG_SP)==STACK+2048
    assert all(isclose(vf(u,k),registers[k],abs_tol=5e-5) for k in (19,20,21))
    want=(x,y,z) if wanted==REJECT else tuple(t+(q-t)*18/sq**.5 for q,t in zip(eye,target))
    got=tuple(vf(u,k) for k in (18,1,17))
    assert dist(got,want)<1e-4,(got,want)
    if wanted==JOIN:
        assert isclose(vf(u,13),(tz-got[2])**2,abs_tol=.002)
        assert isclose(vf(u,15),(tx-got[0])**2,abs_tol=.002)

eye=(-52.,60.,130.)
target=(-158.,35.,210.)
sq=dist(eye,target)**2
run(0x93a400,eye,target,sq,True,JOIN)
run(0x93a500,eye,target,sq,True,REJECT)
run(0x93a400,eye,target,float('nan'),False,REJECT)
run(0x93a400,eye,target,float('inf'),True,REJECT)
extreme=(1500.,60.,130.)
run(0x93a400,extreme,target,dist(extreme,target)**2,True,REJECT)
print('PASS: exact ARM VFP fallback preserves true native target and eye direction at 18m, original scene guard, target registers and stack; rejects NaN/Inf/extreme.')
