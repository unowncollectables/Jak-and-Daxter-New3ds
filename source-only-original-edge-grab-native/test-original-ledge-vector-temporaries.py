"""Exercise the actual emitted shift instructions without needing an ISO."""
from importlib.util import module_from_spec, spec_from_file_location
from pathlib import Path
import re
import sys

path = Path(__file__).with_name('fix-original-ledge-vector-temporaries.py')
spec = spec_from_file_location("ledgefix", path)
mod = module_from_spec(spec)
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
    return value, tuple(regs[k] == before[k] for k in ('sp','r0','r1'))

original, repaired = [Path(p).read_text() for p in sys.argv[1:3]]
assert repaired == mod.repair_assembly(original)
start=original.index('\n' + mod.METHOD + ':\n')
end=original.index('\n\t.global gkfn_', start)
blocks=list(mod.FRAME.finditer(original,start,end))
assert len(blocks)==2
for block in blocks:
    old=block[0]
    start_header = "\tpush {r0, r1}\n\tsub sp, sp, #32\n\tvstmia sp, {" + block[1] + "}\n\tldr r0, [sp, #4]"
    norm = repaired.index(start_header, start)
    new = repaired[norm:repaired.index("\n\tpop {r0, r1}", norm) + len("\n\tpop {r0, r1}")]
    assert len(new.splitlines())==len(old.splitlines())
    for v in (bytes(range(16)), bytes((i*97+130)&255 for i in range(16)), bytes([255]*16)):
        expected=v[4:]+bytes(4)
        assert run(old.splitlines(),v)!=(expected,(True,True,True))
        assert run(new.splitlines(),v)==(expected,(True,True,True))
try:
    mod.repair_assembly(repaired)
except ValueError:
    pass
else:
    raise AssertionError('Reapplication should fail closed')
print('Both original ARM ledge vector shifts now return correct bytes, restore SP/r0/r1, and fail closed on reapply')
