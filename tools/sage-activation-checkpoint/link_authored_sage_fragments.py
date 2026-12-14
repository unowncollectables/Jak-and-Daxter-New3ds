"""Relink only the authored diagnostic snippets; no input game data required."""
from argparse import ArgumentParser
from pathlib import Path
from struct import unpack_from
import re
import subprocess

def main():
    p=ArgumentParser(description=__doc__)
    for k in ('parent','selector','camera','ring','reprime','sage','toolchain','work'):
        p.add_argument(k,type=Path)
    a=p.parse_args()
    old=a.parent.read_bytes()
    assert old[0x100:0x104]==b'NCCH'
    start=unpack_from('<I',old,0x218)[0]+0x100000
    assert start==0x4fdb6c
    a.work.mkdir(mode=0o700,parents=True,exist_ok=False)
    defs={}
    def symbol(value):
        v=int(value,16)
        n=f'private_join_{v:x}'
        defs[n]=v
        return n
    def replace_branch(m):
        return f'    b{m[1]} {symbol(m[2])}'
    def relative_joins(s):
        return re.sub(r'^    ldr(eq|ne|cs|cc|hi|ls|vs|vc)?? pc,=(0x[a-fA-F0-9]+)$',
                      lambda m:replace_branch((None,m[1] or '',m[2])),s,flags=re.M)
    def call(m):
        return f'    bl {symbol(m[1])}'
    objs=[]
    for name in ('selector','camera','ring','reprime','sage'):
        s=getattr(a,name).read_text()
        if name=='selector':
            s=s.replace('current_level:\n','.global current_level\ncurrent_level:\n')
        if name=='reprime':
            lo=s.index('    ldr r1,=0x6cac44')
            hi=s.index('    ldr r3,=0x65404',lo)
            s=s[:lo]+'    bl current_level\n    mov r2,r0\n'+s[hi:]
        s=relative_joins(s)
        # C ABI for these original native helpers marks ip as volatile.
        # Only known exact internal entries may use this rewrite.
        s=re.sub(r'^    ldr ip,=(0x(?:48de18|4c3bf4|4b26c0|4d19ac|4d18e4))\n    blx ip$',
                 call,s,flags=re.M)
        src=a.work/(name+'.S')
        obj=a.work/(name+'.o')
        src.write_text(s)
        subprocess.run([str(a.toolchain)+'-as',str(src),'-o',str(obj)],check=True)
        objs.append(obj)
    out=a.work/'linked.elf'
    ld=[str(a.toolchain)+'-ld','-Ttext',hex(start),'-e','village_frame_gate','-o',str(out)]
    ld += [f'--defsym={n}={hex(v)}' for n,v in sorted(defs.items())]+[str(x) for x in objs]
    subprocess.run(ld,check=True)
    obj=a.work/'linked.bin'
    subprocess.run([str(a.toolchain)+'-objcopy','-O','binary','-j','.text',str(out),str(obj)],check=True)
    sizesz=obj.stat().st_size
    l={n:int(v,16) for v,_,n in (s.split(maxsplit=2) for s in subprocess.check_output(
        [str(a.toolchain)+'-nm','-n',str(out)],text=True).splitlines() if len(s.split())==3)}
    for n in ('village_frame_gate','village_level_gate','village_warp_witness','village_far_camera',
              'slot24','ring_reprime','sage_native_birth_probe'):
        print(n,hex(l[n]))
    print('text end',hex(start+sizesz),'bytes',sizesz,'remaining',0x4fe000-start-sizesz)
    assert start+sizesz<=0x4fe000
if __name__=='__main__':main()
