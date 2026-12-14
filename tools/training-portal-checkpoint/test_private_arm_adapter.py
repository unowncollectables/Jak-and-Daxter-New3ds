"""Synthetic ARM register test that executes the exact original event handler."""
from pathlib import Path
from struct import pack,unpack
from hashlib import sha256
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM,UC_PROT_READ,UC_PROT_WRITE,UC_PROT_EXEC
from unicorn.arm_const import UC_ARM_REG_SP, UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11, UC_ARM_REG_LR

ROOT=Path(__file__).resolve().parent
original=(ROOT.parent/'b250/build250-program.bin').read_bytes()
assert sha256(original).hexdigest()=='18e86318e39c7f3ad4c3ac0ac0ac3a348fabaf132f4805ed0e0478bce940aec0'
WORK=(ROOT/'b250_private_post.bin').read_bytes()
TEXT,ADAPTER,EVENT,PAUSE,POST,STOP=0x100000,0x4fd8a8,0x2bcd98,0x4fd680,0x4fdf10,0x4fdf20
ST,EE,TRACK,STACK=0x1000,0x8000000,0x93a000,0x700000
STATE,TARGET,DRAW,LEVEL,DISPLAY=0x625c4,0x35000,0x39000,0x65404,0x68000
RDW=UC_PROT_READ|UC_PROT_WRITE
def p(n): return pack('<I',n&0xffffffff)
def scenario(which):
    h=Uc(UC_ARCH_ARM,UC_MODE_ARM)
    h.mem_map(TEXT,0x3fe000,RDW|UC_PROT_EXEC)
    h.mem_write(TEXT,original[:0x3fe000])
    h.mem_write(ADAPTER,WORK)
    h.mem_write(POST,p(0xe12fff1e)) # stock tail mock, returns without changing user regs
    h.mem_write(PAUSE,p(0xe28b0008 if which=='paused' else 0xe1a0000b)+p(0xe12fff1e))
    h.mem_protect(TEXT,0x3fe000,UC_PROT_READ|UC_PROT_EXEC)
    for base,n in [(TRACK,4096),(STACK,4096),(EE,0x100000)]:
        h.mem_map(base,n,RDW)
    def w(o,n):h.mem_write(EE+o,p(n))
    def u(o):return unpack('<I',h.mem_read(EE+o,4))[0]
    def b(o):return h.mem_read(EE+o,1)[0]
    st=STATE if which!='wrong-state' else 0x400
    w(ST+0x1110,TARGET)
    w(ST+0x17d8,PAUSE-EE)
    w(ST+0x6138,POST-EE)
    w(ST+0x1b8,DISPLAY)
    w(STATE+28,EVENT-EE if which!='wrong-handler' else POST-EE)
    w(TARGET+52,st)
    w(TARGET+116,DRAW)
    w(TARGET+472,LEVEL)
    w(LEVEL,ST+0x1af8 if which!='other-level' else ST)
    w(DRAW+76,0x29 if which!='other-effect' else 0x30)
    w(DRAW+84,TARGET if which!='other-owner' else 0x2220)
    h.mem_write(EE+DRAW+72,bytes((31,31)))
    def step(frame):
        w(DISPLAY+780,frame)
        h.reg_write(UC_ARM_REG_SP,STACK+0x800)
        h.reg_write(UC_ARM_REG_LR,STOP)
        h.reg_write(UC_ARM_REG_R9,TARGET)
        h.reg_write(UC_ARM_REG_R10,EE)
        h.reg_write(UC_ARM_REG_R11,ST)
        h.emu_start(ADAPTER,STOP,count=300)
    for i in range(31):
        if which=='stock-renderer' and i:h.mem_write(EE+DRAW+72,bytes((31-i,)))
        step(i*5)
        before=(b(DRAW),b(DRAW+72))
        step(i*5)
        assert (b(DRAW),b(DRAW+72))==before
    want=(2,1) if which=='ordinary' else (0,1) if which=='stock-renderer' else (0,31)
    assert (b(DRAW),b(DRAW+72))==want,(which,(b(DRAW),b(DRAW+72)),want)
    assert u(TARGET+472)==LEVEL
    return want

for which in ['ordinary','stock-renderer','paused','wrong-state','wrong-handler','other-level','other-effect','other-owner']:
    print(which,scenario(which))
print('Exact ARM adapter drove the original ROM-free handler to its normal hidden bit; no duplicate step or simulation-side level/task changes.')
