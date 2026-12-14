"""ARM fixture: exact native prefill ABI, honest accounting, bounded recovery."""
from pathlib import Path
from struct import pack, unpack
from sys import argv
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM,UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_R0,UC_ARM_REG_R1,UC_ARM_REG_R3,UC_ARM_REG_R4,UC_ARM_REG_R8,UC_ARM_REG_R10,UC_ARM_REG_SP,UC_ARM_REG_PC
TEXT,EE,BASE,ACT,S,COUNT,SC=0x4fe000,0x8000000,0x6cac44,0x35000,0x710000,0x93a1f0,0x6ca270
STOP,FLUSH,PREFILL,LOG=0x4d19ac,0x4d18e4,0x46df8c,0x48de18
ORIGINAL,RECOVERED=0x46d8b4,0x46d67c
b=Path(argv[1]).read_bytes()
for case,initial,delta,lv,track,engine,hardware,ok,wanted in (
  ('first recovery',0,0,0x65404,b'village1\0',True,True,1,True),
  ('second recovery',1,15,0x65404,b'village1\0',True,True,1,True),
  ('cap',2,63,0x65404,b'village1\0',True,True,1,False),
  ('earned recovery budget',2,64,0x65404,b'village1\0',True,True,1,True),
  ('large genuine advance',2,800,0x65404,b'village1\0',True,True,1,True),
  ('Village before real portal',0,0,0x65e34,b'village1\0',True,True,1,False),
  ('Village after real portal',0,0,0x65e34,b'village1\0',True,True,1,True),
  ('Village without scenery',0,0,0x65e34,b'village1\0',True,True,1,False),
  ('different scene',0,0,0x65e38,b'village1\0',True,True,1,False),
  ('different score',0,0,0x65404,b'beach\0\0\0\0',True,True,1,False),
  ('unloaded decoder',0,0,0x65404,b'village1\0',False,True,1,False),
  ('inactive device',0,0,0x65404,b'village1\0',True,False,1,False),
  ('native prefill fails',0,0,0x65404,b'village1\0',True,True,0,True),
):
  u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
  for a in sorted({TEXT,S,EE+ACT,EE+0x2000,BASE&~4095,COUNT&~4095,SC&~4095,STOP&~4095,FLUSH&~4095,PREFILL&~4095,LOG&~4095}):
      u.mem_map(a,4096)
  def w(a,v):u.mem_write(a,pack('<I',v))
  def r(a):return unpack('<I',u.mem_read(a,4))[0]
  u.mem_write(TEXT,b)
  w(BASE,EE);w(EE+0x2110,ACT);w(EE+ACT+472,lv)
  w(0x93a1b0,int(case in ('Village after real portal','Village without scenery')))
  w(0x93a400,0x3b000 if case=='Village after real portal' else 0)
  w(COUNT,initial);w(COUNT+4,1400 if initial else 0);w(SC+76,1400+delta);w(SC,0xaabbccdd if engine else 0)
  w(SC+40,0x20000);w(SC+44,0x101 if hardware else 0)
  u.mem_write(SC+64,track);w(SC+80,7)
  events=[]
  def hook(u,pc,n,ignored):
      assert u.reg_read(UC_ARM_REG_SP)%8==0
      if pc==STOP:
          assert u.reg_read(UC_ARM_REG_R0)==15 and u.reg_read(UC_ARM_REG_R1)==0
          events.append('stop')
      if pc==FLUSH:
          assert u.reg_read(UC_ARM_REG_R0)==1
          events.append('flush')
      if pc==PREFILL:
          assert u.reg_read(UC_ARM_REG_R8)==SC and u.mem_read(u.reg_read(UC_ARM_REG_R4),9)==b'village1\0'
          assert u.reg_read(UC_ARM_REG_SP)==S+0x800-40-88 and r(SC)==0xaabbccdd
          if ok:
              w(SC+44,0x101)
              w(SC+76,r(SC+76)+24)
          u.reg_write(UC_ARM_REG_R0,ok)
          events.append('prefill')
      if pc==LOG:
          assert u.reg_read(UC_ARM_REG_R1)==8
          events.append('log')
  for a in (STOP,FLUSH,PREFILL,LOG):
      w(a,0xe28dd034 if a==PREFILL else 0xe12fff1e)
      if a==PREFILL:w(a+4,0xe8bd8ff0)
      u.hook_add(UC_HOOK_CODE,hook,begin=a,end=a)
  u.reg_write(UC_ARM_REG_SP,S+0x800)
  u.reg_write(UC_ARM_REG_R10,SC)
  u.reg_write(UC_ARM_REG_R0,0x1234)
  end=RECOVERED if wanted and ok else ORIGINAL
  u.emu_start(TEXT,end,count=180)
  assert u.reg_read(UC_ARM_REG_SP)==S+0x800 and u.reg_read(UC_ARM_REG_R0)==0x1234,(case,hex(u.reg_read(UC_ARM_REG_PC)),hex(u.reg_read(UC_ARM_REG_SP)),u.reg_read(UC_ARM_REG_R0),end,events)
  assert r(COUNT)==(0 if initial and delta>=64 and wanted else initial)+int(wanted),(case,r(COUNT),events)
  assert r(COUNT+4)==(1424+delta if wanted and ok else 1400 if initial else 0)
  assert r(SC+80)==7+int(wanted and ok)
  assert events==((['stop','flush','prefill']+(['log'] if ok else [])) if wanted else [])
  assert r(SC)==(0xaabbccdd if engine else 0)
  if end==ORIGINAL:assert u.reg_read(UC_ARM_REG_R3)==7
print('PASS: thirteen ARM cases, exact stock prefill ABI, honest underruns, same decoder, and recovery budget only after sustained real progress.')
