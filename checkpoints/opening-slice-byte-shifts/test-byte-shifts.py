"""Check all emitted blocks byte-for-byte against SSE reference semantics."""
from importlib.util import module_from_spec, spec_from_file_location
from pathlib import Path
from collections import Counter
import random
import re
import sys

spec=spec_from_file_location("repair", Path(__file__).with_name("repair-byte-shifts.py"))
mod=module_from_spec(spec)
spec.loader.exec_module(mod)

def run(block, value):
    mem = bytearray([0xC5] * 128)
    regs = {'sp': 80, 'r0': 0x01234567, 'r1': 0x89abcdef, 'r12': 0}
    before = regs.copy()
    for line in block:
        op, *args = re.split(r'[ ,{}\[\]#]+', line.strip().strip('}'))
        args = [v for v in args if v]
        if op == 'nop':
            continue
        if op == 'push':
            regs['sp'] -= 8
            base = regs['sp']
            for i, reg in enumerate(args):
                mem[base+4*i:base+4*i+4] = regs[reg].to_bytes(4, 'little')
        elif op == 'pop':
            for i, reg in enumerate(args):
                base = regs['sp'] + 4*i
                regs[reg] = int.from_bytes(mem[base:base+4], 'little')
            regs['sp'] += 8
        elif op in ('add', 'sub'):
            regs[args[0]] = regs[args[1]] + (1 if op == 'add' else -1)*int(args[2])
        elif op == 'vstmia':
            assert args[0] == 'sp'
            base = regs['sp']
            mem[base:base+16] = value
        elif op == 'vldmia':
            loc = args[0]
            base = regs[loc.rstrip('!')]
            value = bytes(mem[base:base+16])
            if loc.endswith('!'):
                regs[loc[:-1]] += 16
        elif op == 'mov':
            regs[args[0]] = int(args[1])
        elif op == 'lsr':
            regs[args[0]] = regs[args[1]] >> int(args[2])
        elif op in ('ldr','str','ldrh', 'strh', 'strb'):
            base = regs[args[1]] + int(args[2])
            count = {'ldr':4,'str':4,'ldrh':2,'strh':2,'strb':1}[op]
            if op in ('ldr','ldrh'):
                regs[args[0]] = int.from_bytes(mem[base:base+count], 'little')
            else:
                mem[base:base+count] = (regs[args[0]] % (1<<(8*count))).to_bytes(count, 'little')
        else:
            raise AssertionError((op,args))
    return value, tuple(regs[k] == before[k] for k in ('sp','r0','r1','r12'))


original,repaired=[Path(p).read_text() for p in sys.argv[1:]]
assert repaired==mod.repair(original)
oldlines,newlines=original.splitlines(),repaired.splitlines()
rng=random.Random(41381)
samples=[bytes(range(16)),bytes(16),bytes([255]*16)]+[rng.randbytes(16) for _ in range(253)]
blocks=list(mod.PAT.finditer(original))
assert len(blocks)==70
covered=set()
for m in blocks:
    s=original.count("\n",0,m.start())
    span=len(m[0].splitlines())
    a,b=oldlines[s:s+span],newlines[s:s+span]
    covered.update(range(s,s+span))
    src,dst=m.groups()
    assert a[2]==b[2]==f"\tvstmia sp, {{{src}}}"
    assert f"\tvldmia r0, {{{dst}}}" in b
    assert run(a,samples[0])[1]!=(True,)*4
    for sample in samples:
        assert run(b,sample)==(sample[4:]+bytes(4),(True,)*4)
assert all(a==b for i,(a,b) in enumerate(zip(oldlines,newlines)) if i not in covered)
for unexpected in (repaired, original.replace(mod.original_body(), "unexpected\n", 1)):
    try:
        mod.repair(unexpected)
    except ValueError:
        pass
    else:
        raise AssertionError("Must fail closed")
print(f"{len(blocks)} actual shifts, {len(samples)} inputs each; identical other lines and exact restored registers")
