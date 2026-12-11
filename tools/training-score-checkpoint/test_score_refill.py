"""ROM-free ARM test: at most one extra refill, with the stock call preserved."""
from pathlib import Path
from struct import pack
import argparse
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM,UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_R0,UC_ARM_REG_R1,UC_ARM_REG_R2,UC_ARM_REG_R3,UC_ARM_REG_R6,UC_ARM_REG_LR,UC_ARM_REG_SP
P=argparse.ArgumentParser()
P.add_argument('directory',type=Path)
args=P.parse_args()
CALL,TICK,LOG,SCORE,STACK,EXIT,TAIL=0x4fdab8,0x46d654,0x48de18,0x6ca270,0x700000,0x700800,0x4942e0
paths=[('score-0.bin',False,True),('score-1.bin',True,True),('score-no-diag.bin',True,False)]
for name,enable,diagnostic in paths:
  for frame in (0,1,255,256,257,0xffffff00):
    u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
    events=[]
    for page in (CALL&~4095,TICK&~4095,LOG&~4095,SCORE&~4095,TAIL&~4095,STACK):
      u.mem_map(page,4096)
    u.mem_write(CALL,(args.directory/name).read_bytes())
    u.mem_write(SCORE+76,pack('<I',103))
    u.mem_write(SCORE+88,pack('<I',3))
    u.reg_write(UC_ARM_REG_R6,frame)
    u.reg_write(UC_ARM_REG_SP,STACK+0x400)
    u.reg_write(UC_ARM_REG_LR,EXIT)
    gprs=(UC_ARM_REG_R0,UC_ARM_REG_R1,UC_ARM_REG_R2,UC_ARM_REG_R3)
    args_before=(1,0xaaaa,22,0xbbbb)
    for reg,v in zip(gprs,args_before):u.reg_write(reg,v)
    def hook(u,a,size,unused):
      assert u.reg_read(UC_ARM_REG_SP)%8==0
      if a==LOG:
        fmt=u.reg_read(UC_ARM_REG_R0)
        assert u.mem_read(fmt,40).split(b'\0')[0]==b'QA SCORE frame=%u blocks=%u underruns=%u'
        assert tuple(u.reg_read(i) for i in gprs[1:])==(frame,103,3)
        events.append('log')
      elif a==TICK: events.append('tick')
      elif a==TAIL:
        assert tuple(u.reg_read(i) for i in gprs)==args_before
        assert u.reg_read(UC_ARM_REG_SP)==STACK+0x400
        events.append('original')
        return
      else: raise AssertionError(hex(a))
      for reg in gprs:u.reg_write(reg,0x999)
    for a in (LOG,TICK,TAIL):
      u.mem_write(a,pack('<I',0xe12fff1e))
      u.hook_add(UC_HOOK_CODE,hook,begin=a,end=a)
    u.emu_start(CALL,EXIT,count=64)
    assert events==(['tick'] if enable else [])+(['log'] if diagnostic and frame%256==0 else [])+['original'],(name,frame,events)
print('PASS: all 18 ARM cases preserve native arguments and original call; one optional refill; sparse QA only.')
