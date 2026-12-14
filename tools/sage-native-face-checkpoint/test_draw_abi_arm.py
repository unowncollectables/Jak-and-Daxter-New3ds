"""Differential ARM11 test of every draw veneer; exact base image is private."""
from pathlib import Path
from struct import pack,unpack
from sys import argv
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM,UC_HOOK_CODE
from unicorn.arm_const import *
from make_scene_e_face import VENEERS, symbols, img_offset

old=Path(argv[1]).read_bytes()
root=Path(argv[2])
new=(root/"drawband.bin").read_bytes()
names=symbols(root/"symbols.txt")
o=img_offset(old)
head=min(VENEERS)
baseline=old[o(head):o(0x4c4894)]
HOOKS=(0x4c3704,0x4c8fa4,0x4c8f78,0x4c8fd0)
SP=0x7fec00
RET=0x800000
MESH=0x700000
R_ARGS=(UC_ARM_REG_R0,UC_ARM_REG_R1,UC_ARM_REG_R2,UC_ARM_REG_R3)
R_FP=(UC_ARM_REG_S0,UC_ARM_REG_S1,UC_ARM_REG_S2,UC_ARM_REG_S3)
SP_VALUES=(0x21,0x43212000,0x12390003,0x5,0x6,0x7)

def probe(code,address,active):
    u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
    for p in {head&~4095,RET,MESH,SP&~4095,*(h&~4095 for h in HOOKS)}:
        u.mem_map(p,4096)
    u.mem_write(head,code)
    for h in HOOKS:u.mem_write(h,pack("<I",0xe12fff1e))
    u.mem_write(MESH,pack("<I",int(active)))
    u.mem_write(SP,pack("<6I",*SP_VALUES))
    u.reg_write(UC_ARM_REG_C1_C0_2,0xf00000)
    u.reg_write(UC_ARM_REG_FPEXC,0x40000000)
    u.reg_write(UC_ARM_REG_SP,SP)
    u.reg_write(UC_ARM_REG_LR,RET)
    for reg,v in zip(R_ARGS,(MESH,0x101,0x102,0x103)):u.reg_write(reg,v)
    for i,reg in enumerate(R_FP):u.reg_write(reg,0x41400000+0x100000*i)
    result=[]
    def hook(u,addr,size,ctx):
        if addr not in HOOKS:return
        registers=tuple(u.reg_read(r) for r in R_ARGS)
        sp=u.reg_read(UC_ARM_REG_SP)
        if addr==HOOKS[0]:
            args=list(unpack("<8I",u.mem_read(sp,32)))
            if args[4]:args[4]=bytes(u.mem_read(args[4],16))
            if args[6]:args[6]=bytes(u.mem_read(args[6],12))
            result.append((addr,registers,tuple(u.reg_read(r) for r in R_FP),args))
        elif addr==HOOKS[3]:
            result.append((addr,registers,bytes(u.mem_read(sp,8))))
        else:result.append((addr,registers[:3]))
        # Force callers to respect ordinary ARM caller-saved registers.
        for i,r in enumerate(R_ARGS):u.reg_write(r,0x20+i)
        u.reg_write(UC_ARM_REG_IP,0x334)
    u.hook_add(UC_HOOK_CODE,hook)
    u.emu_start(address,RET,count=1500)
    assert u.reg_read(UC_ARM_REG_PC)==RET and u.reg_read(UC_ARM_REG_SP)==SP
    return result,u.reg_read(UC_ARM_REG_R0)
for at,key in VENEERS.items():
    for active in (False,True):
        a=probe(baseline,at,active)
        b=probe(new,names[key],active)
        assert a==b,(key,active,a,b)
print("ARM draw ABI: seven stock entry variants; parameter, return, and GPU restore parity on active and empty meshes.")
