#!/usr/bin/env python3
"""Build 61: post-pass over goalc-armv6 GNU asm. The ARMv6 emitter
assumes small immediates; the GAME ladder (pc-settings, big types,
2k+ symbols) produced offsets the encodings cannot hold:
  ldrh/strh/ldrsh/ldrsb/ldrd/strd [r12,#off]  off>255
  ldr/str/ldrb/strb [r12,#off]                off>4095
  add/sub rd, rn, #imm                         imm not a rotated 8-bit
r12 is the emitter's transient address register; we bump it, access,
and bump it back so its value is preserved for following uses.
Any out-of-range form on another base is reported, not rewritten.
repair_lanes.py then puts the byte shifts, halfword shuffles and rounded
numbers right."""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from repair_lanes import halves, repair, rounded

def enc(v):
    for r in range(0, 32, 2):
        if ((v << r) | (v >> (32 - r))) & 0xffffffff < 256:
            return True
    return False

def chunks(v):
    out = []
    while v:
        lo = (v & -v).bit_length() - 1
        lo -= lo & 1
        c = v & (0xff << lo)
        out.append(c); v &= ~c
    return out

MISC = re.compile(r'^(\s*)(ldrh|strh|ldrsh|ldrsb|ldrd|strd)\s+(\w+(?:,\s*\w+)?),\s*\[(\w+),\s*#(-?\d+)\]\s*$')
WORD = re.compile(r'^(\s*)(ldr|str|ldrb|strb)\s+(\w+),\s*\[(\w+),\s*#(-?\d+)\]\s*$')
ADD = re.compile(r'^(\s*)(add|sub)\s+(\w+),\s*(\w+),\s*#(-?\d+)\s*$')
src, dst = sys.argv[1], sys.argv[2]
out, fixed, bad = [], 0, []
for n, line in enumerate(open(src), 1):
    s = line.rstrip('\n')
    m = MISC.match(s) or WORD.match(s)
    if m:
        ind, op, regs, base, off = m.groups(); off = int(off)
        lim = 255 if op in ('ldrh', 'strh', 'ldrsh', 'ldrsb', 'ldrd', 'strd') else 4095
        if abs(off) > lim:
            if base != 'r12':
                bad.append((n, s)); out.append(line); continue
            mask = 0xff if lim == 255 else 0xfff
            sign = -1 if off < 0 else 1
            hi, lo = (abs(off) & ~mask), abs(off) & mask
            bump = 'add' if sign > 0 else 'sub'
            back = 'sub' if sign > 0 else 'add'
            for c in chunks(hi):
                out.append(f'{ind}{bump} r12, r12, #{c}\n')
            out.append(f'{ind}{op} {regs}, [r12, #{lo}]\n')
            if 'r12' not in regs.replace(' ', '').split(',') or op.startswith('st'):
                for c in chunks(hi):
                    out.append(f'{ind}{back} r12, r12, #{c}\n')
            fixed += 1; continue
    m = ADD.match(s)
    if m:
        ind, op, rd, rn, imm = m.groups(); imm = int(imm)
        if imm < 0:
            op = 'sub' if op == 'add' else 'add'; imm = -imm
        if not enc(imm) and rn != 'pc':
            cs = chunks(imm)
            out.append(f'{ind}{op} {rd}, {rn}, #{cs[0]}\n')
            for c in cs[1:]:
                out.append(f'{ind}{op} {rd}, {rd}, #{c}\n')
            fixed += 1; continue
    out.append(line)
lines, lanes = repair(''.join(out).split('\n'))
lines, tests, _ = halves(lines)
lines, kept, odd = rounded(lines)
bad += [(0, f'rounding {x}') for x in odd]
open(dst, 'w').write('\n'.join(lines))
print(f'legalize_slice: fixed={fixed} lanes={sum(lanes.values())} tests={sum(tests.values())} rounded={sum(kept.values())} unhandled={len(bad)}')
for n, s in bad[:20]:
    print(f'  UNHANDLED line {n}: {s.strip()}')
sys.exit(1 if bad else 0)
