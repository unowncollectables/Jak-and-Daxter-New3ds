#!/usr/bin/env python3
"""ARM execution of the generated entity kill method using synthetic owners."""
import argparse
from importlib.machinery import SourceFileLoader
from importlib.util import module_from_spec, spec_from_loader
from pathlib import Path
import re
from struct import pack, unpack
import subprocess, tempfile
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_HOOK_CODE
from unicorn.arm_const import (UC_ARM_REG_SP, UC_ARM_REG_LR, UC_ARM_REG_R0,
                             UC_ARM_REG_R1, UC_ARM_REG_R10, UC_ARM_REG_R11)

def fixture(path, tools):
    root=Path(__file__).resolve().parent
    loader=SourceFileLoader("actor_guard",str(root/"guard-original-entity-kill-owner.py"))
    m=module_from_spec(spec_from_loader(loader.name,loader));loader.exec_module(m)
    text=m.apply(path.read_text())
    start=text.index('\n'+m.NAME+':\n')+1
    body=text[start:text.index('\n\t.size '+m.NAME+',',start)]
    with tempfile.TemporaryDirectory() as td:
        d=Path(td)
        body='.syntax unified\n.arm\n.text\n.set __gk_symoff_entity_deactivate_handler, 64\n'+body+'\n.ltorg\n'
        (d/'test.s').write_text(body)
        subprocess.run([tools+'as','-march=armv6k',d/'test.s','-o',d/'test.o'],check=True)
        subprocess.run([tools+'objcopy','-O','binary','-j','.text',d/'test.o',d/'test.bin'],check=True)
        return (d/'test.bin').read_bytes()

def run(code, pointer, pid, owner, wanted):
    boot=0x20000000; obj=0x15104; link=0x16104; alive=0x17104; type_slot=0x18104
    f=0x1000; handle=0x1800; deactivate=0x1810; ret=0x1900
    em=Uc(UC_ARCH_ARM,UC_MODE_ARM)
    em.mem_map(0x1000,0x4000);em.mem_map(boot,0x20000)
    em.mem_write(f,code)
    em.mem_write(handle,pack('<I',0xe12fff1e));em.mem_write(deactivate,pack('<I',0xe12fff1e))
    def put(p,x):em.mem_write(boot+p,pack('<I',x&0xffffffff))
    put(0x1040,handle-boot);put(obj+20,link);put(link+12,pointer)
    put(alive-4,type_slot);put(type_slot+56,deactivate-boot)
    put(alive+36,pid);put(alive+48,owner)
    calls=[]
    def observe(mu,a,size,data):
        if a in (handle,deactivate):calls.append((a,mu.reg_read(UC_ARM_REG_R0),mu.reg_read(UC_ARM_REG_R1)))
    em.hook_add(UC_HOOK_CODE,observe)
    em.reg_write(UC_ARM_REG_SP,0x4200);em.reg_write(UC_ARM_REG_LR,ret)
    em.reg_write(UC_ARM_REG_R0,obj);em.reg_write(UC_ARM_REG_R10,boot);em.reg_write(UC_ARM_REG_R11,0x1000)
    em.emu_start(f,ret,count=100)
    assert len(calls)==1 and calls[0][0]==(deactivate if wanted else handle),calls
    assert calls[0][1]==pointer
    if not wanted:assert calls[0][2]==obj
    assert em.reg_read(UC_ARM_REG_R0)==obj
    assert struct_word(em,boot+link+12)==pointer  # no unrequested mutation in the dispatcher

def struct_word(em,addr):return unpack('<I',em.mem_read(addr,4))[0]

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('baseline_asm',type=Path);p.add_argument('arm_tool_prefix')
    a=p.parse_args();code=fixture(a.baseline_asm,a.arm_tool_prefix)
    for row in [
        (0x17104,22,0x15104,True), (0x17104,22,0x15104,True),
        (0x17104,0,0x1000,False), (0x17104,22,0x15108,False),
        (0x17104,0,0x15104,False), (0x1000,0,0x1000,False),
        (0,0,0x1000,False), (0x17105,22,0x15104,False), (0xfffffffc,22,0x15104,False),
    ]: run(code,*row)
    print('PASS exact ARM dispatch: live stock cleanup, unlinks dead, recycled, and malformed actor links')
