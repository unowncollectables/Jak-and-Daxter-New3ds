#!/usr/bin/env python3
"""Check the emitted ARM sequence and math against original GOAL equations."""
from pathlib import Path
from random import Random
import re,sys

def original(seed):
    def signed(n):return (n^0x80000000)-0x80000000
    prod=(signed(seed)*16807)&0xffffffffffffffff
    hi=prod>>32
    lo=signed(prod&0xffffffff)
    a1=((lo&0xffffffffffffffff)>>31)&0xffffffff
    return (lo+((hi+hi)|a1))&0x7fffffff

def arm_arithmetic(seed):
    # Signed multiply followed by the real ARM ASR/OR/add/BIC sequence.
    mask=0xffffffff
    se=seed if seed<0x80000000 else seed-0x100000000
    product=se*16807
    low=product&mask
    high=(product>>32)&mask
    high=(high<<1)&mask
    high|=mask if low&0x80000000 else 0
    return ((low+high)&mask)&0x7fffffff

def check_assembly(text):
    words=re.findall(r'^\s+[0-9a-f]+:\s+([0-9a-f]{8})\s+',text,re.M)
    # All instructions, including the seed address-preserving load/store
    # and stack-free return, are pinned after cross-assembly.
    assert words[:10]==[
        'e79a1000','e59fc01c','e0c32c91','e1a03083','e1833fc2',
        'e0822003','e3c22102','e78a2000','e1a00002','e12fff1e'
    ],words

if __name__=='__main__':
    check_assembly(Path(sys.argv[1]).read_text())
    rng=Random(20261212)
    seeds=[0,1,0x7fffffff,0x80000000,0xffffffff,0x666edd1e]
    seeds.extend(rng.getrandbits(32) for _ in range(100000))
    result=0x666edd1e
    actual=result
    for step in range(65536):
        result=original(result)
        actual=arm_arithmetic(actual)
        assert result==actual
    assert all(original(n)==arm_arithmetic(n) for n in seeds)
    print(f'ARM instruction guards, {len(seeds)} arithmetic vectors, and 65536 consecutive original seeds passed')
