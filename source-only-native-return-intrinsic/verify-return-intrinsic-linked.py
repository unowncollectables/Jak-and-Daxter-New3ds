#!/usr/bin/env python3
"""Check exactly what address the linked ARM return-state code calls."""
import argparse
from pathlib import Path
import struct

def sym(nm, name):
    rows=[s.split() for s in Path(nm).read_text().splitlines() if s.split() and s.split()[-1]==name]
    if len(rows)!=1:
        raise ValueError(f'expected exactly one linked symbol named {name}')
    return int(rows[0][0],16)

def native_word(elf, addr):
    data=Path(elf).read_bytes()
    if data[:6]!=b'\x7fELF\x01\x01' or struct.unpack_from('<H',data,18)[0]!=40:
        raise ValueError('expected a little-endian ARM ELF32 file')
    off=struct.unpack_from('<I',data,32)[0]
    size,count=struct.unpack_from('<HH',data,46)
    for i in range(count):
        _, typ, flags, base, p, n=struct.unpack_from('<6I',data,off+i*size)
        if typ==1 and flags&4 and base<=addr and addr+4<=base+n:
            return struct.unpack_from('<I',data,p+addr-base)[0]
    raise ValueError(f'missing ARM text address {addr:#x}')

def prove(elf, nm, expect_patched):
    start=sym(nm,'gk_appendix_fn_anon_function_1')+0x2fc
    words=[native_word(elf,start+4*i) for i in range(7)]
    if words[3:]!=[0xe1a00004,0xe08ac003,0xe12fff3c,0xee0a0a10]:
        raise ValueError('wrong authored call site or changed call/return convention')
    if not expect_patched:
        if words[:3]!=[0xe3a0c010,0xe08cc00b,0xe79a300c]:
            raise ValueError('expected unpatched call through the mutable slot')
        return
    if (words[0]&0xfffff000)!=0xe59fc000 or words[1:3]!=[0xe04c300a,0xe320f000]:
        raise ValueError('portal return does not use the intrinsic address')
    target=native_word(elf,start+8+(words[0]&0xfff))
    if target!=sym(nm,'gkfn_vector_length'):
        raise ValueError('portal return literal is not the canonical vector-length code')

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for item in ('before_elf','before_nm','after_elf','after_nm'):p.add_argument(item)
    a=p.parse_args()
    prove(a.before_elf,a.before_nm,False)
    prove(a.after_elf,a.after_nm,True)
    try:
        prove(a.before_elf,a.before_nm,True)
    except ValueError:
        print('Unpatched control rejected; linked return code calls the exact canonical intrinsic.')
    else:
        raise ValueError('unpatched control must fail the canonical-binding check')
