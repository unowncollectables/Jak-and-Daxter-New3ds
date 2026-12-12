"""Synthetic exact ARM QA. The fake stock sender writes no game values."""
from pathlib import Path
from struct import pack,unpack
from sys import argv
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM,UC_HOOK_CODE
from unicorn.arm_const import *

CODE=0x4872cc
LOOKUP,DRAIN,STOCK=0x49141c,0x480c30,0x100408
EE,STACK,RET=0x0816c000,0x0a000000,0x720000
TYPE,LEVEL,TARGET,TROOT,ORB,OROOT,ENT=0x6000,0x2040,0x2200,0x2300,0x2400,0x2500,0x2600
TPRIM,OPRIM,TL,HEAD=0x2700,0x2800,0x3000,0x3300
P=0x43f0
EXACT_AID=17601
DEFAULT_CTX=0x11223344
SIZE=364
ORIGINAL=0x450000
ORIGINAL_ARG=0x765432

def main(code):
    assert len(code)==SIZE
    u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
    for n in (CODE,LOOKUP,DRAIN,STOCK,0x6cac44,RET):
        k=n&~4095
        u.mem_map(k,4096)
    u.mem_map(EE,0x8000);u.mem_map(STACK,0x2000)
    u.mem_write(CODE,code)
    for n in (LOOKUP,STOCK):u.mem_write(n,pack('<I',0xe12fff1e))
    w=lambda n,v:u.mem_write(n,pack('<I',v))
    r=lambda n:unpack('<I',u.mem_read(n,4))[0]
    s=STACK+0x1000
    calls=[]
    def trace(u,pc,size,data):
        R=u.reg_read
        if pc==LOOKUP:
            ret={0x563aa0:TARGET,0x5643a0:TL}.get(R(UC_ARM_REG_R0))
            assert ret is not None
            u.reg_write(UC_ARM_REG_R0,ret)
        if pc==STOCK and R(UC_ARM_REG_R0)==ORIGINAL:
            assert R(UC_ARM_REG_R1)==EE and R(UC_ARM_REG_R2)==DEFAULT_CTX
            assert R(UC_ARM_REG_R3)==0x1000 and R(UC_ARM_REG_SP)==s and r(s)==ORIGINAL_ARG
            calls.append('original')
        elif pc==STOCK:
            assert R(UC_ARM_REG_R0)==EE+TYPE and R(UC_ARM_REG_R1)==EE
            assert R(UC_ARM_REG_R2)==DEFAULT_CTX and R(UC_ARM_REG_R3)==0x1000
            sp=R(UC_ARM_REG_SP)
            assert sp%8==0
            p=r(sp)+EE
            assert list(unpack('<6I',u.mem_read(p,24)))==[1,5,TROOT,OROOT,0,HEAD]
            calls.append('stock')
    u.hook_add(UC_HOOK_CODE,trace)
    template={
        0x6cac44:EE, 0x6ca5d0+596:TYPE, EE+LEVEL+16:0x65404,
        EE+TARGET+108:TROOT,EE+OROOT+136:ORB,EE+OROOT+156:OPRIM,
        EE+ORB+48:ENT,EE+ORB+108:OROOT,EE+ENT+44:EXACT_AID,
        EE+TL:3,EE+TL+4:5,EE+TL+8:0x1000,EE+TL+12:0x1000,
        EE+TL+24:TROOT, EE+TL+28:OROOT,EE+TL+36:HEAD,
        EE+TL+40:0x1000,EE+TPRIM:TROOT, EE+HEAD+16:TPRIM,EE+HEAD+128:OPRIM,
    }
    cuts=[
        ({},True),({'level':0x65e34},False),
        ({EE+TL:0},False),({EE+TL:33},False),
        ({EE+TL+24:0x4300},False),({EE+TL+28:0xffffffff},False),
        ({EE+ENT+44:17602},False),({EE+ORB+108:0x77a0},False),
        ({EE+HEAD+128:0x1000},False),({EE+TPRIM:0x77a0},False),
        ({0x6ca5d0+596:0},False),
    ]
    for diff,ok in cuts:
        for addr,v in (template|diff).items():
            if addr!="level":w(addr,v)
        w(s,ORIGINAL_ARG)
        before=u.mem_read(EE,0x8000)
        calls.clear()
        for reg,v in ((UC_ARM_REG_R0,ORIGINAL),(UC_ARM_REG_R1,EE),
                      (UC_ARM_REG_R2,DEFAULT_CTX),(UC_ARM_REG_R3,0x1000),
                      (UC_ARM_REG_R11,diff.get("level",0x65404)),
                      (UC_ARM_REG_LR,RET),(UC_ARM_REG_SP,s),(UC_ARM_REG_D8,P)):
            u.reg_write(reg,v)
        u.emu_start(CODE,RET,count=2000)
        assert calls==(['stock','original'] if ok else ['original']),(diff,calls)
        assert u.mem_read(EE,0x8000)==before and u.reg_read(UC_ARM_REG_D8)==P
    print(len(cuts),'ARM controls: real original pair only; stack temporary; no fact, collision or save writes.')
if __name__=='__main__':main(Path(argv[1]).read_bytes())
