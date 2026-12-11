"""ROM-free checks of the exact ARM HUD renderer and original frame counter."""
from pathlib import Path
from struct import pack
from sys import argv
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM,UC_HOOK_CODE
from unicorn.arm_const import *
from make_companion_hud_candidate import SECTIONS
p=Path(argv[1])
EE=0x8000000
INFO=0x31000
TARGET=0x42000
LEVEL=0x525a0
STACK=0x700000
FRAME=0x20000000
STOP=0x900000
calls=[]
u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
pages={STACK,STOP,0x47b000,0x47c000,0x4cb000,0x4cc000,0x4fe000,
       0x498000,0x6ca000,0x5a7000,0x93a000,EE+0x1000,EE+0x2000,
       EE+INFO-4096,EE+INFO,EE+TARGET,EE+LEVEL&~4095}
for page in pages:u.mem_map(page,4096)
u.mem_map(FRAME,4096*57)
for k,(at,_,_) in SECTIONS.items():u.mem_write(at,(p/(k+'.bin')).read_bytes())
u.mem_write(0x4fe62c,b'\x1f'*295) # synthetic valid 5x7 glyph columns
def w(a,n):u.mem_write(a,pack('<I',n))
def fp(a,n):u.mem_write(a,pack('<f',n))
def r(x):return u.reg_read(x)
def reg(x,val):u.reg_write(x,val)
targets={0x4cbf0c,0x47bab4,0x4cbfac,0x4cc0ac,0x49825c}
for a in targets:w(a,0xe12fff1e)
u.reg_write(UC_ARM_REG_C1_C0_2,0xf00000)
u.reg_write(UC_ARM_REG_FPEXC,0x40000000)
def hook(m,a,size,user):
    if a==0x4cbf0c:
        assert r(UC_ARM_REG_R0)==1 and r(UC_ARM_REG_R1)==0
        for regid,n in ((UC_ARM_REG_R2,240),(UC_ARM_REG_R3,320)):
            m.mem_write(r(regid),pack('<H',n))
        reg(UC_ARM_REG_R0,FRAME)
        calls.append('frame')
    elif a==0x47bab4:
        x,y=r(UC_ARM_REG_R1),r(UC_ARM_REG_R2)
        raw=m.mem_read(r(UC_ARM_REG_R3),37)
        n=raw.find(b'\0')
        assert n>=0 and 0<=x<=314 and 0<=y<=233
        calls.append(raw[:n].decode())
    elif a==0x4cbfac:calls.append('flush')
    elif a==0x4cc0ac:
        assert r(UC_ARM_REG_R0)==1 and r(UC_ARM_REG_R1)==0
        calls.append('bottom swap')
u.hook_add(UC_HOOK_CODE,hook)
def invoke(a):
    reg(UC_ARM_REG_SP,STACK+0x800);reg(UC_ARM_REG_LR,STOP)
    u.emu_start(a,STOP,count=2500000)
    assert r(UC_ARM_REG_PC)==STOP and r(UC_ARM_REG_SP)==STACK+0x800
w(0x6cac44,EE)
w(EE+0x1a30,INFO);w(EE+0x2110,TARGET)
w(EE+INFO-4,0x123730);w(EE+INFO,0x2a50)
w(EE+TARGET+472,LEVEL);w(EE+LEVEL-4,0x12acc0);w(EE+LEVEL,0x2af8)
fp(EE+INFO+20,11.0);fp(EE+INFO+88,7.0);fp(EE+INFO+92,4.0)
w(0x5a780c,1)
invoke(0x47bee8)
assert {'GEYSER ROCK','SCOUT FLIES','POWER CELLS','PRECURSOR ORBS','bottom swap'}<=set(calls)
assert int.from_bytes(u.mem_read(0x93a210,4),'little')==4+(11<<8)+(7<<21)
calls.clear()
invoke(0x47bee8)
assert not calls
fp(EE+INFO+20,12.0)
reg(UC_ARM_REG_R6,6);invoke(0x47bd0c);assert r(UC_ARM_REG_R6)==7 and not calls
invoke(0x47bd0c);assert r(UC_ARM_REG_R6)==8 and 'bottom swap' in calls
assert int.from_bytes(u.mem_read(0x93a210,4),'little')==4+(12<<8)+(7<<21)
calls.clear()
fp(EE+INFO+20,float('nan'));invoke(0x47bee8)
assert 'PRECURSOR ORBS' not in calls and 'FOLLOW THE TOP SCREEN' in calls
calls.clear()
w(EE+TARGET+472,0xfffffff0);w(0x5a780c,1);invoke(0x47bee8)
assert 'bottom swap' in calls and 'POWER CELLS' not in calls
calls.clear()
w(EE+TARGET+472,LEVEL);w(EE+LEVEL,0x3320);fp(EE+INFO+20,12.0)
invoke(0x47bee8)
assert 'PRECURSOR ORBS' not in calls and 'FOLLOW THE TOP SCREEN' in calls

print('PASS: real HUD code uses the original totals, repaints changes only, preserves frame tick and rejects invalid gameplay pointers or numbers.')
