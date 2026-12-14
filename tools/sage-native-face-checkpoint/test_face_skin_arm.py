"""Run the real compiled face application code against synthetic geometry."""
from pathlib import Path
from struct import pack,unpack
from sys import argv
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM,UC_HOOK_CODE
from unicorn.arm_const import *
from make_scene_e_face import BAND, symbols

root=Path(argv[1]); addrs=symbols(root/"symbols.txt")
REF=0x992000
SKIN=0x4a30f0
RETURN=0x800000
POS=(0x700600,0x700800,0x700a00)
MESH=(0x700100,0x700200,0x700300)
STAGED=(0x992030,0x992100,0x992200)
MARKER=0x770000
INIT=(-1.,-2.,-3.)
BASE=(4.,0.,-8.)
T0=(4.,8.,12.)
T1=(2.,4.,6.)
u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
for a in {BAND[0]&~4095,0x700000,RETURN,SKIN&~4095,0x991000,0x992000,0x77f000}:
    u.mem_map(a,4096)
u.mem_write(BAND[0],(root/"drawband.bin").read_bytes())
u.mem_write(SKIN,pack("<I",0xe12fff1e))
u.mem_write(REF,pack("<3I",*STAGED))
u.reg_write(UC_ARM_REG_C1_C0_2,0xf00000)
u.reg_write(UC_ARM_REG_FPEXC,0x40000000)
for i in range(3):
    g=pack("<4s5I",b"J3FM",1,4,4,2,1)
    g+=bytes((64,64,128,32,96,128,64,64))
    g+=pack("<HH3f",i,2,*BASE)+pack("<I3f",0,*T0)+pack("<I3f",1,*T1)
    u.mem_write(STAGED[i],g)
    u.mem_write(MESH[i]+20,pack("<I",POS[i]))
    u.mem_write(POS[i],pack("<3f",*INIT)*4)

def xyz(a):return unpack("<12f",u.mem_read(POS[a],48))
seen=[]
def hook(u,addr,size,c):
    if addr!=SKIN:return
    r0,r1=(u.reg_read(x) for x in (UC_ARM_REG_R0,UC_ARM_REG_R1))
    assert r1==MARKER
    a=MESH.index(r0);seen.append((a,xyz(a)))
    u.reg_write(UC_ARM_REG_R0,0xdead)
u.hook_add(UC_HOOK_CODE,hook)

def run(a,f,expected,writes):
    seen.clear()
    for k,v in ((UC_ARM_REG_R0,MESH[a]),(UC_ARM_REG_R1,MARKER),(UC_ARM_REG_R2,a),
                (UC_ARM_REG_R3,f),(UC_ARM_REG_LR,RETURN),(UC_ARM_REG_SP,0x77fc00)):
        u.reg_write(k,v)
    u.emu_start(addrs["face_skin"],RETURN,count=1400)
    assert u.reg_read(UC_ARM_REG_PC)==RETURN and u.reg_read(UC_ARM_REG_SP)==0x77fc00
    assert u.reg_read(UC_ARM_REG_R0)==0xdead
    got=xyz(a)
    expected=INIT*a+expected+INIT*(3-a)
    assert got==expected and seen==[(a,expected)]
    if writes:
        assert int.from_bytes(u.mem_read(0x991f90+2*a,2),"little")==f+1
run(2,0,BASE,True)
run(2,1,(5.5,3.,-3.5),True)
run(1,2,(6.,4.,-2.),True)
run(2,1,(5.5,3.,-3.5),False)
run(2,3,BASE,True)
run(0,2,(6.,4.,-2.),True)
u.mem_write(REF+4,bytes(4))
run(1,3,(6.,4.,-2.),False)
print("ARM morph: weighted XYZ, neutral restoration, immutable actor selection, frame revisit and original native skin dispatch passed.")
