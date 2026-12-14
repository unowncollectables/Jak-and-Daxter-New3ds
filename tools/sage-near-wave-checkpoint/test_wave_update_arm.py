"""Run the freestanding ARM11 sample loop with synthetic arrays under Unicorn."""
from argparse import ArgumentParser
from pathlib import Path
from struct import pack
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM
from unicorn.arm_const import (
    UC_ARM_REG_C1_C0_2, UC_ARM_REG_FPEXC, UC_ARM_REG_PC,
    UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3,
    UC_ARM_REG_SP, UC_ARM_REG_LR,
)
import numpy as np
from bake_near_wave_stage import grid

CODE=0x100000; RETURN=0x101000; STACK=0x200fe0
WAVE=0x300000; V=0x400000; IDX=0x401000; WEIGHT=0x402000
N=40; FIRST=3; CHANGED=32

def run(code):
    u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
    for a,n in ((CODE,8192),(STACK&~4095,4096),(WAVE,65536),(V,12288)):
        u.mem_map(a,n)
    u.mem_write(CODE,code)
    u.reg_write(UC_ARM_REG_C1_C0_2,0xf00000)
    u.reg_write(UC_ARM_REG_FPEXC,0x40000000)
    r=np.random.default_rng(404)
    wave=r.integers(-128,128,size=65536,dtype=np.int8).tobytes()
    v=r.uniform(-3,3,(N,8)).astype("<f4")
    ix=r.integers(0,1024,size=CHANGED,dtype="<u2")
    w=r.choice(np.array([0,.25,.5,.75,1],dtype="<f4"),size=CHANGED).astype("<f4")
    u.mem_write(WAVE,wave)
    u.mem_write(V,v.tobytes())
    u.mem_write(IDX,ix.tobytes())
    u.mem_write(WEIGHT,w.tobytes())
    def case(t,size=65536,expected=1):
        for k,a in zip((UC_ARM_REG_R0,UC_ARM_REG_R1,UC_ARM_REG_R2,UC_ARM_REG_R3),
                       (V,N,FIRST,WAVE)):
            u.reg_write(k,a)
        u.reg_write(UC_ARM_REG_SP,STACK)
        u.reg_write(UC_ARM_REG_LR,RETURN)
        u.mem_write(STACK,pack("<5I",size,t,IDX,WEIGHT,CHANGED))
        u.emu_start(CODE,RETURN,count=3000)
        assert u.reg_read(UC_ARM_REG_PC)==RETURN and u.reg_read(UC_ARM_REG_R0)==expected
        return np.frombuffer(u.mem_read(V,v.nbytes),dtype="<f4").reshape(N,8)
    expected=v.copy()
    for t in (0,1,15,31,32,63,511,700,2015,2016,2047,2048,0xffffffff):
        expected[FIRST:FIRST+CHANGED,1]=grid(wave,t).ravel()[ix]*w
        np.testing.assert_array_equal(case(t),expected)
    np.testing.assert_array_equal(case(1,size=4,expected=0),expected)
    print("ARM11 software CPU wave kernel: exact native-layout float words across 13 phases and bad-size fallback.")

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    p.add_argument("code", type=Path)
    run(p.parse_args().code.read_bytes())
