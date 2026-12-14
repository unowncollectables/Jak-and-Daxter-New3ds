"""Audit the actual linked two-child repair and PC-relative arithmetic."""
from importlib.util import module_from_spec,spec_from_file_location
from pathlib import Path
from struct import unpack,unpack_from
import sys

p=Path(__file__).with_name('apply-exact-ledge-exit-inheritance.py')
spec=spec_from_file_location("ledgeexit",p)
m=module_from_spec(spec);spec.loader.exec_module(m)
def ror(val,rot):
    return ((val>>rot)|(val<<(32-rot)))&0xffffffff
def reference(words,site,guest_start):
    for i,word in enumerate(words[:3]):
        op=(word>>21)&15
        displacement=ror(word&255,2*((word>>8)&15))
        r=(site+8 if i==0 else r)+(displacement if op==4 else -displacement)
    assert words[3:]==(0xe042200a,0xe320f000)
    return (r-guest_start)&0xffffffff

old,new=map(Path,sys.argv[1:3])
for site in (0x441b08,0x441d6c,0x10ff40):
    target=0x003ad490
    words=unpack('<5I',m.bind_at(site,target))
    for slide in (0,0x200000,0x3000):
        assert reference(words,site+slide,0x8170000)==(target+slide-0x8170000)&0xffffffff
for name in ('candidate.elf','candidate.3dsx'):
    a=(old/name).read_bytes()
    b=(new/name).read_bytes()
    assert len(a)==len(b)
    if name.endswith('.elf'):
        off,v,_=m.segment(a)
    else:
        hs,rs=unpack_from('<HH',a,4)
        off,v=hs+3*rs,0x100000
    expected=bytearray(a)
    for site in (0x441b08,0x441d6c):
        o=off+site-v
        expected[o:o+20]=m.bind_at(site,0x003ad490)
    assert bytes(expected)==b,(name,'Found an unrelated change')
print('Exact two original exit callbacks, preserved addresses and correct PC-relative result at three load positions.')
