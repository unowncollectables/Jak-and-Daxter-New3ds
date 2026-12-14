"""Use the original leave callback for both stock child states.

At this exact staged build, the earlier AOT assignments evaluated
parent.exit before the parent existed. Keep the original early,
address-stable state stores and bind them to the parent's actual
emitted ARM callback. Rebuild-friendly source hook is stored separately.
"""
import argparse
import hashlib
from pathlib import Path
import re
from struct import pack, unpack_from
import subprocess

SHA='3f6bb836f49360b0d77e8f989029bd2393469d979ba0e0bfa522aef50c07e531'

def segment(code):
    assert code[:6]==b'\x7fELF\x01\x01'
    (table,)=unpack_from('<I',code,28)
    width,count=unpack_from('<HH',code,42)
    regions=[unpack_from('<8I',code,table+i*width) for i in range(count)]
    regions=[(off,va,size) for ty,off,va,_,size,_,f,_ in regions if ty==1 and f&1]
    assert len(regions)==1
    return regions[0]

def immediate(v):
    for rot in range(16):
        c=((v<<(2*rot))|(v>>(32-2*rot)))&0xffffffff
        if c<256:return (rot<<8)|c
    raise ValueError(f'0x{v:08x} cannot be a single ARM immediate')

def bind_at(start,target):
    delta=target-(start+8)
    assert 0<abs(delta)<0x1000000 and target%4==0
    # PC-relative arithmetic preserves native text relocatability.
    op1,op2=(0xe28f2000,0xe2822000) if delta>=0 else (0xe24f2000,0xe2422000)
    v=abs(delta)
    plan=(op1|immediate(v&0xff0000),op2|immediate(v&0x00ff00),
          op2|immediate(v&0x0000ff),0xe042200a) # SUB r2,r2,r10 (EE-relative)
    # Suppress the fifth original instruction, which would replace the new
    # callback with the exit read from the not-yet-registered parent.
    return pack('<5I',*plan,0xe320f000)

def locate(elf,top,limit,pbase,voff,size):
    def adr(v):
        if not voff<=v<voff+size-4 or v&3:raise ValueError('Not an ARM word in text')
        return pbase+v-voff
    def word(v):return unpack_from('<I',elf,adr(v))[0]
    def pcrel(v,w):
        if w&0xff7f0000!=0xe51f0000:return None
        off=w&4095
        return word(v+8+(off if w&(1<<23) else -off))
    matches=[]
    for pc in range(top+4,limit-28,4):
        # ldr r12, =target-edge-grab symbol offset;
        # add sym base; read parent; read parent.exit; store child.exit.
        data=word(pc)
        if data&0xf000!=0xc000:continue
        if tuple(word(pc+i*4) for i in range(1,7))!=(0xe08cc00b,0xe79a200c,0xe08ac002,0xe59c2008,0xe08ac003,0xe58c2008):continue
        if pcrel(pc,data)!=24424:continue
        prior=word(pc-4)
        if prior&0xf000!=0x3000:continue
        child=pcrel(pc-4,prior)
        if child in (0x76bc4,0x76c44):matches.append((pc,child))
    if [v for _,v in matches]!=[0x76bc4,0x76c44]:
        raise ValueError(f"Could not verify both original child registrations: {matches}")
    return matches

def main():
    p=argparse.ArgumentParser(__doc__)
    p.add_argument("source",type=Path)
    p.add_argument("output",type=Path)
    p.add_argument("--nm",default="arm-none-eabi-nm")
    a=p.parse_args()
    elf=(a.source/'candidate.elf').read_bytes()
    packed=(a.source/'candidate.3dsx').read_bytes()
    if hashlib.sha256(packed).hexdigest()!=SHA or packed[:4]!=b'3DSX':
        raise ValueError("Wrong authored executable")
    ph,br=unpack_from('<HH',packed,4)
    assert br==8 and ph>=32
    code=ph+3*br
    region=segment(elf)
    listing=subprocess.check_output([a.nm,'-an',str(a.source/'candidate.elf')],text=True)
    names={name:int(v,16) for v,name in re.findall(r'(?m)^([0-9a-f]{8}) [Tt] (\S+)$',listing)}
    old=locate(elf,names['gkfn_top_level'],names['gk_func_table'],*region)
    cb=names['gkfn_anon_function_671']
    assert cb==0x003ad490
    e=bytearray(elf); z=bytearray(packed)
    for start,child in old:
        b=region[0]+(start-region[1]); c=code+start-0x100000
        assert packed[c:c+20]==elf[b:b+20]
        out=bind_at(start,cb)
        assert len(out)==20 and elf[b:b+20]!=out
        e[b:b+20]=out
        z[c:c+20]=out
        print(f"Original authored exit 0x{cb:08x} is bound at early child 0x{child:05x}, code {start:08x}")
    for name,buf in (('candidate.elf',e),('candidate.3dsx',z)):
        with (a.output/name).open('xb') as f:f.write(buf)
        print(hashlib.sha256(buf).hexdigest(),name)
if __name__=='__main__':main()
