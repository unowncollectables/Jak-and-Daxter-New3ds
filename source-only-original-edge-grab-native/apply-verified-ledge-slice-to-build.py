"""Keep the rest of a *matching* compiled developer image byte-for-byte.

The replacement comes from the same original ledge filter rebuilt with
fix-original-ledge-vector-temporaries.py. This niche bridge only accepts
the exact linked baseline and verifies both assembler boundaries; it
does not change archives, saved games, or other methods.
"""
import argparse
from hashlib import sha256
from pathlib import Path
from struct import unpack_from
import re
import subprocess

SYM='gkfn__x28method_x20should_add_to_list_q_x20collide_edge_work_x29'
EXPECTED='2a20e8895338121853ca059f3d0dd105320dcd914429134604a8bc8e81630c5a'
def va_offset(elf,va,n):
    assert elf[:6]==b'\x7fELF\x01\x01'
    (table,)=unpack_from('<I',elf,28)
    width,count=unpack_from('<HH',elf,42)
    for i in range(count):
        ty,off,vaddr,_,file_size,_,flags,_=unpack_from('<8I',elf,table+i*width)
        if ty==1 and flags&1 and vaddr<=va and va+n<=vaddr+file_size:
            return off+(va-vaddr)
    raise ValueError("Ledge function is not in executable file bytes")
def disasm(tool,elf):
    lines=subprocess.check_output([tool,'-d','--disassemble='+SYM,str(elf)],text=True)
    return [(int(pc,16),int(code,16),mn) for pc,code,mn in
            re.findall(r'(?m)^ +([0-9a-f]+):\s+([0-9a-f]{8})\s+(.+)$',lines)]
def locate(ops,old):
    points=[]
    for i in range(len(ops)-3):
        if [x[1] for x in ops[i:i+2]]!=[0xe92d0003,0xe24dd020]:continue
        if ops[i+2][1] not in (0xec8d4a04,0xec8d6a04):continue
        for j in range(i+3,i+48):
            if ops[j][1]!=0xe8bd0003:continue
            window=ops[i:j+1]
            if old:
                assert window[-2][1] in (0xecbd4a04,0xecbd6a04)
            else:
                assert [x[1] for x in window[3:5]]==[0xe59d0004,0xe58d0010]
                assert sum(x[1]==0xe28dd020 for x in window)==1
                assert 'nop' in window[-2][2]
            assert all('bl' not in x[2].split()[0] for x in window)
            points.append((ops[i][0],len(window)*4));break
    assert len(points)==2
    assert len(set(p[1] for p in points))==1
    return points
def main():
    p=argparse.ArgumentParser(__doc__)
    p.add_argument('old',type=Path,help='Folder with exact baseline candidate.elf and candidate.3dsx')
    p.add_argument('rebuilt_elf',type=Path)
    p.add_argument('new',type=Path)
    p.add_argument('--objdump',default='arm-none-eabi-objdump')
    a=p.parse_args()
    orig=(a.old/'candidate.elf').read_bytes()
    new_code=a.rebuilt_elf.read_bytes()
    packed=(a.old/'candidate.3dsx').read_bytes()
    assert sha256(packed).hexdigest()==EXPECTED
    header,relocs=unpack_from('<HH',packed,4)
    assert packed[:4]==b'3DSX' and header>=32 and relocs==8
    code_offset=header+3*relocs
    old=disasm(a.objdump,a.old/'candidate.elf')
    new=disasm(a.objdump,a.rebuilt_elf)
    old_frames,new_frames=locate(old,True),locate(new,False)
    replace_packed=bytearray(packed);replace_elf=bytearray(orig)
    for (op,size),(np,nsize) in zip(old_frames,new_frames,strict=True):
        assert size==nsize and op-old[0][0]==np-new[0][0]
        x=va_offset(orig,op,size);y=va_offset(new_code,np,size)
        o=code_offset+(op-0x100000)
        assert packed[o:o+size]==orig[x:x+size]
        assert new_code[y:y+size]!=orig[x:x+size]
        replace_packed[o:o+size]=new_code[y:y+size]
        replace_elf[x:x+size]=new_code[y:y+size]
        print(f'Updated actual ARM ledge filter at 0x{op:08x} ({size} bytes), no addresses moved')
    for name,data in (('candidate.elf',replace_elf),('candidate.3dsx',replace_packed)):
        with (a.new/name).open('xb') as f:f.write(data)
        print(sha256(data).hexdigest(),name)
if __name__=='__main__': main()
