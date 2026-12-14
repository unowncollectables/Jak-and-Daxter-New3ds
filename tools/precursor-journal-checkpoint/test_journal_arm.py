"""Exact ARM framebuffer test; no game files or retail data are inputs."""
from pathlib import Path
from struct import pack
from sys import argv
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM,UC_HOOK_CODE
from unicorn.arm_const import *
from make_journal_candidate import SECTIONS,ART
p=Path(argv[1])
EE=0x8000000
INFO=0x31000
TARGET=0x42000
LEVEL=0x525a0
STACK=0x700000
FRAME=0x20000000
STOP=0x900000
SIZE=320*240*3
calls=[]
u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
pages={STACK,STOP,0x47b000,0x47c000,0x4cb000,0x4cc000,
       0x6ca000,0x5a7000,0x93a000,EE+0x1000,EE+0x2000,
       EE+INFO-4096,EE+INFO,EE+TARGET,(EE+LEVEL)&~4095}
for page in pages:u.mem_map(page,4096)
u.mem_map(FRAME,4096*57)
art=(p/'journal_art.raw').read_bytes()
u.mem_map(ART,(len(art)+4095)&~4095);u.mem_write(ART,art)
for k,(at,_) in SECTIONS.items():u.mem_write(at,(p/(k+'.bin')).read_bytes())
def w(a,n):u.mem_write(a,pack('<I',n))
def fp(a,n):u.mem_write(a,pack('<f',n))
def r(x):return u.reg_read(x)
def reg(x,n):u.reg_write(x,n)
targets={0x4cbf0c,0x4cbfac,0x4cc0ac}
for a in targets:w(a,0xe12fff1e)
u.reg_write(UC_ARM_REG_C1_C0_2,0xf00000)
u.reg_write(UC_ARM_REG_FPEXC,0x40000000)
where=FRAME
guard=b'Native field journal boundary witness'
u.mem_write(FRAME+SIZE+1,guard)
def hook(m,a,size,user):
    if a==0x4cbf0c:
        assert r(UC_ARM_REG_R0)==1 and r(UC_ARM_REG_R1)==0
        for rid,n in ((UC_ARM_REG_R2,240),(UC_ARM_REG_R3,320)):
            m.mem_write(r(rid),pack('<H',n))
        reg(UC_ARM_REG_R0,where)
        calls.append('frame')
    elif a==0x4cbfac:calls.append('flush')
    elif a==0x4cc0ac:
        assert r(UC_ARM_REG_R0)==1 and r(UC_ARM_REG_R1)==0
        calls.append('bottom swap')
u.hook_add(UC_HOOK_CODE,hook)
def invoke(a=0x47bee8):
    reg(UC_ARM_REG_SP,STACK+0x800);reg(UC_ARM_REG_LR,STOP)
    u.emu_start(a,STOP,count=3600000)
    assert r(UC_ARM_REG_PC)==STOP and r(UC_ARM_REG_SP)==STACK+0x800
    assert bytes(u.mem_read(FRAME+SIZE+1,len(guard)))==guard
def capture():return bytes(u.mem_read(where,SIZE))
def rectangle(sx,sy,w,h,data=None):
    if data is None:data=capture()
    return b''.join(data[x*720+3*(240-sy-h):x*720+3*(240-sy)] for x in range(sx,sx+w))
def check_area(page):
    assert rectangle(39,73,240,21)==art[SIZE+page*15120:SIZE+(page+1)*15120]
def compare(expected,areas):
    pixels=capture()
    assert all(pixels[i]==expected[i] or any(low<=i<hi for low,hi in areas.get(i//720,()))
               for i in range(SIZE))
def bounds(a,b,y,h):return {x:((x*720+3*(240-y-h),x*720+3*(240-y)),) for x in range(a,b)}

w(0x6cac44,EE)
w(EE+0x1a30,INFO);w(EE+0x2110,TARGET)
w(EE+INFO-4,0x123730);w(EE+INFO,0x2a50)
w(EE+TARGET+472,LEVEL);w(EE+LEVEL-4,0x12acc0);w(EE+LEVEL,0x2af8)
fp(EE+INFO+20,0.0);fp(EE+INFO+88,7.0);fp(EE+INFO+92,4.0)
game_before=bytes(u.mem_read(EE+INFO,128))
w(0x5a780c,1);invoke()
assert calls==['frame','flush','bottom swap']
assert int.from_bytes(u.mem_read(0x93a210,4),'little')==4+(7<<21)
check_area(1)
base={**bounds(39,279,73,21)}
# This check must account for both allowed regions in overlapping columns.
for x,v in {**bounds(64,77,104,23),**bounds(157,170,104,23),**bounds(250,263,104,23)}.items():
    base[x]=base.get(x,())+v
compare(art[:SIZE],base)
delta=rectangle(64,104,13,23)
colors={delta[i:i+3] for i in range(0,len(delta),3)}
assert len(colors)>40 and b'\x9b\xde\xff' in colors,'Soft glyph coverage lost'
assert game_before==bytes(u.mem_read(EE+INFO,128))
old=capture()
calls.clear();invoke();assert not calls
fp(EE+INFO+20,4095.0)
reg(UC_ARM_REG_R6,6);invoke(0x47bd0c);assert r(UC_ARM_REG_R6)==7 and not calls
invoke(0x47bd0c);assert r(UC_ARM_REG_R6)==8 and calls==['frame','flush','bottom swap']
assert int.from_bytes(u.mem_read(0x93a210,4),'little')==4+(4095<<8)+(7<<21)
compare(old,bounds(157,206,104,23))
for stage,page in ((0x2d98,2),(0x2dc0,3),(0x4300,0)):
    w(EE+LEVEL,stage);invoke();check_area(page)
fp(EE+INFO+20,float('nan'));invoke();check_area(4)
assert rectangle(15,96,290,54)==art[SIZE+5*15120:SIZE+5*15120+290*54*3]
w(EE+TARGET+472,0xfffffff0);w(0x5a780c,1);invoke();check_area(4)
w(EE+TARGET+472,LEVEL);w(EE+LEVEL,0x3320);fp(EE+INFO+20,12.0);invoke();check_area(4)
# Non-word-aligned framebuffer exercises the explicit safe byte-copy branch.
where=FRAME+1;w(0x5a780c,1);invoke();check_area(4)
print('PASS: native journal pixels, anti-aliased digits, exact original totals and areas, 4095 bound, gated menu art, idle cache, ARM tick and buffer guards.')
