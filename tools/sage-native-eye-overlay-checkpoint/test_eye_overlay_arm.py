"""Validate the actual linked ARM eye loader with generated tiles, no game data."""
from pathlib import Path
from struct import pack,unpack
from sys import argv
from unicorn import Uc,UC_ARCH_ARM,UC_MODE_ARM,UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_R0,UC_ARM_REG_R1,UC_ARM_REG_R2,UC_ARM_REG_R3,UC_ARM_REG_SP,UC_ARM_REG_LR,UC_ARM_REG_PC

CALLS={0x4e3b20:"open",0x4e0cac:"read",0x4eb74c:"close",0x4e64e0:"alloc",
       0x4ea280:"free",0x4e07c4:"copy",0x4ca080:"tex",0x4ca354:"flush",0x4ca398:"drop"}
ENTRY=0x4c4254
END=0x730000
DRAW=0x700100
TEX=0x700180
LEGACY=0x700800
STACK=0x71f000
BINARY=(Path(argv[1])/"eyes.bin").read_bytes()
REGS=(UC_ARM_REG_R0,UC_ARM_REG_R1,UC_ARM_REG_R2,UC_ARM_REG_R3,UC_ARM_REG_SP,UC_ARM_REG_LR)

def fixture(version,bad=""):
    start,n=(356,119) if version==1 else (0,1531)
    pairs=[(0,1)]*n
    pairs[1]=(1,0)
    pairs[-1]=(1,4 if bad=="tile" else 1)
    d=pack("<4s5I2H",b"J3EY",version,start,n,2,4096,2,4 if bad=="slot" else 3)
    d+=b"".join(pack("<2H",*f) for f in pairs)+b"A"*4096+b"Z"*4096
    return d[:-1] if bad=="short" else d

class Probe:
    def __init__(self,blob,fail_second=False):
        self.u=u=Uc(UC_ARCH_ARM,UC_MODE_ARM)
        for p in {END,0x991000,0x5a5000,*(a&~4095 for a in (*CALLS,ENTRY))}:
            u.mem_map(p,4096)
        u.mem_map(0x700000,0x20000)
        u.mem_map(0x800000,0x40000)
        u.mem_write(ENTRY,BINARY)
        u.mem_write(0x5a51d0,(Path(argv[1])/"metadata.bin").read_bytes())
        for a in CALLS:u.mem_write(a,pack("<I",0xe12fff1e))
        self.w(DRAW+16,4); self.w(DRAW+24,TEX)
        for i in range(4): self.w(TEX+24*i+8,0x80008)
        u.hook_add(UC_HOOK_CODE,self.hook)
        self.blob=blob;self.fail_second=fail_second;self.at=0;self.ptr=0x800000;self.ntex=0
    def w(self,a,n):self.u.mem_write(a,pack("<I",n))
    def r(self,a):return unpack("<I",self.u.mem_read(a,4))[0]
    def hook(self,u,addr,size,ctx):
        if addr not in CALLS:return
        kind=CALLS[addr];self.events.append(kind)
        p,q,r,s=(u.reg_read(k) for k in REGS[:4])
        ret=0
        if kind=="open":
            self.at=0;ret=55 if self.blob is not None else 0
        elif kind=="read":
            assert s==55
            data=self.blob[self.at:self.at+q*r];self.at+=len(data)
            u.mem_write(p,data);ret=len(data)//q
        elif kind=="alloc":
            assert p==1 and 0<q<=20000
            ret=self.ptr;self.ptr+=(q+15)&~15
        elif kind=="tex":
            assert (q,r,s)==(0,0x200020,0)
            if not(self.ntex==1 and self.fail_second):
                self.ntex+=1;self.w(p,self.ptr);self.ptr+=4096;ret=1
        elif kind=="copy":
            assert r==4096
            u.mem_write(p,bytes(u.mem_read(q,r)));ret=p
        elif kind=="flush":assert self.r(p)!=0
        u.reg_write(UC_ARM_REG_R0,ret)
    def go(self,f,actor=2):
        self.events=[]
        p,a=(LEGACY,0x700040) if actor<0 else (0,actor)
        for k,v in zip(REGS,(p,DRAW,a,f,STACK,END)):
            self.u.reg_write(k,v)
        self.u.emu_start(ENTRY,END,count=35000)
        assert self.u.reg_read(UC_ARM_REG_PC)==END and self.u.reg_read(UC_ARM_REG_SP)==STACK
        return self.u.reg_read(UC_ARM_REG_R0)
    def pair(self,s):
        return b"".join(self.u.mem_read(self.r(s+24*i),1) for i in (0,1))

for version,first,last,actor in ((1,356,474,-1),(2,0,1530,2)):
    q=Probe(fixture(version))
    assert q.go(last+1,actor)==0 and not q.events
    if actor<0:assert q.go(first-1,actor)==0 and not q.events
    s=q.go(first,actor)
    assert q.pair(s)==b"AZ" and q.events.count("copy")==2 and q.events.count("close")==1
    assert q.go(first,actor)==s and not q.events
    assert q.go(first+1,actor)==s and q.pair(s)==b"ZA" and q.events==["copy","flush"]*2
    assert q.go(last,actor)==s and q.pair(s)==b"ZZ" and q.events==["copy","flush"]
for bad in ("tile","slot","short"):
    q=Probe(fixture(2,bad))
    assert q.go(0)==0 and "tex" not in q.events
    assert q.go(1)==0 and not q.events
q=Probe(None)
assert q.go(0)==0 and "open" in q.events
assert q.go(1)==0 and not q.events
q=Probe(fixture(2),True)
assert q.go(0)==0 and q.events[-2:]==["drop","free"]
q=Probe(fixture(2))
assert q.go(0,3)==0 and not q.events
print("ARM: separate scene/legacy time, tile cache, bad tile/slot/length, absence and failed texture cleanup passed.")
