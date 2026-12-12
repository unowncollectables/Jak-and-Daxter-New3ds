"""ARM proof for the two authorized additive draws and exact background guard."""
import math,struct,subprocess,sys
from pathlib import Path
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM,UC_HOOK_CODE
from unicorn.arm_const import *
st=0x5a5480
binary=Path(sys.argv[1]).read_bytes()
entry=int(sys.argv[2],16)
uv=Path(sys.argv[3]).read_bytes()
layer,verts,tex,draw,ctx,ee,sky,stop=0x7100000,0x14010000,0x7101000,0x7102000,0x9332e8,0x2000000,0x19000,0x110000
state=0xada000
native=(0x4ae6bc,0x4b1f1c,0x4c457c,0x4c8c5c,0x4c8f78,0x4c8fd0,0x4d44f0)

def emulate(start,*,valid=True,valid_sky=True,cloud_draw=False,draw_case='first'):
    u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
    for a,n in [(0x110000,0x1000),(0x4ae000,0x27000),(0x5a5000,0x2000),(0x6ca000,0x1000),(0x933000,0x1000),(state,0x9000),(ee,0x20000),(layer,0x8000),(verts,0x2000),(0x8000000,0x8000)]:
        u.mem_map(a,n)
    u.mem_write(st,binary)
    u.mem_write(state+0x8200,uv)
    for p in native:u.mem_write(p,struct.pack('<I',0xe12fff1e))
    def write(a,*x):u.mem_write(a,struct.pack('<'+'I'*len(x),*x))
    def w(a):return struct.unpack('<I',u.mem_read(a,4))[0]
    def args(n=4):return [u.reg_read(k) for k in (UC_ARM_REG_R0,UC_ARM_REG_R1,UC_ARM_REG_R2,UC_ARM_REG_R3)[:n]]
    u.reg_write(UC_ARM_REG_FPEXC,1<<30)
    u.reg_write(UC_ARM_REG_SP,0x8007000)
    u.reg_write(UC_ARM_REG_LR,stop)
    write(layer,verts,verts+4096,24350 if valid else 0,57744,0,10,tex,draw)
    write(draw,0,12,3,0x30000,12,54,4,0,66,54,4,0)
    write(tex+72,verts,0x10000,0x00200020,0,0,0)
    write(tex+96,verts+0x400,0x40000,0x00400040,0,0,0)
    write(0x6cac44,ee)
    write(ee+0x3178,sky if valid_sky else 0)
    u.mem_write(ee+sky+112,struct.pack('<4H',0,65535,32768,1024))
    write(ctx+252,0x1f61,0x01010000,0x800099)
    write(ctx+216,0x104)
    u.reg_write(UC_ARM_REG_R0,layer)
    calls=[]
    if cloud_draw:
        write(state+0x1d0,layer)
        write(state+0x1ec,0 if draw_case=='disabled' else 1)
        write(draw+24,4 if draw_case!='wrong_tex' else 3)
        u.reg_write(UC_ARM_REG_R0,0)
        u.reg_write(UC_ARM_REG_R1,54 if draw_case!='wrong_count' else 52)
        u.reg_write(UC_ARM_REG_R2,1)
        u.reg_write(UC_ARM_REG_R3,verts+4096)
        u.reg_write(UC_ARM_REG_R6,layer if draw_case!='wrong_layer' else tex)
        u.reg_write(UC_ARM_REG_R10,draw+(32 if draw_case=='second' else 16))
    def hook(_,a,size,ud):
        if a not in native:return
        v=args()
        calls.append((a,*v))
        if a==0x4c8f78:
            assert v[:3]==[1,6,15]
            write(ctx+252,0x0f61)
        if a==0x4c8fd0:
            assert v==[0,0,1,1]
            assert struct.unpack('<2I',u.mem_read(u.reg_read(UC_ARM_REG_SP),8))==(1,1)
            write(ctx+260,0x01110000)
            write(ctx+216,0x204)
        if a in (0x4ae6bc,0x4c457c) or (a==0x4c8c5c and len(calls)==1):
            assert u.reg_read(UC_ARM_REG_SP)==0x8007000
    u.hook_add(UC_HOOK_CODE,hook)
    u.emu_start(start,stop,count=10000)
    assert u.reg_read(UC_ARM_REG_PC)==stop
    if cloud_draw:
        if draw_case in ('first','second'):
            assert [n for n,*_ in calls]==[0x4c8f78,0x4c8fd0,0x4c8c5c]
            assert w(state+0x1d8)==1 and w(ctx+252)==0x1f61 and w(ctx+260)==0x800099 and w(ctx+216)==0x104
        elif draw_case=='disabled':
            assert not calls and w(state+0x1d8)==0
            return
        else:
            assert [n for n,*_ in calls]==[0x4c8c5c] and w(state+0x1d8)==0
        assert calls[-1][1:]==(0,52 if draw_case=='wrong_count' else 54,1,verts+4096)
    elif not valid:
        assert [n for n,*_ in calls]==[0x4ae6bc] and w(state+0x1d0)==0
    elif not valid_sky:
        assert [n for n,*_ in calls]==[0x4b1f1c,0x4c457c] and w(state+0x1d0)==layer and w(state+0x1ec)==0
    else:
        assert [n for n,*_ in calls]==[0x4d44f0,0x4b1f1c,0x4c457c]
        assert calls[0][1:3]==(verts+384,2304)
        assert w(state+0x1d0)==layer and w(state+0x1d4)==1
        for j,(x,y) in enumerate(struct.iter_unpack('<ff',uv)):
            ox,oy=((0,65535),(32768,1024))[j//36]
            tx,ty=struct.unpack('<ff',u.mem_read(verts+384+j*32+12,8))
            assert math.isclose(tx,x+ox/65536,abs_tol=5e-7) and math.isclose(ty,y+oy/65536,abs_tol=5e-7)
        assert u.mem_read(verts,384)==bytes(384) and u.mem_read(verts+2688,32)==bytes(32)

emulate(st);emulate(st,valid=False);emulate(st,valid_sky=False)
for scenario in ('first','second','wrong_tex','wrong_count','wrong_layer','disabled'):
    emulate(entry,cloud_draw=True,draw_case=scenario)
print('9 exact ARM cases: two UV scrolls and additive draws, cloud-only state and fallback restored.')
