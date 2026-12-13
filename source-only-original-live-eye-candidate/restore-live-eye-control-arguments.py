#!/usr/bin/env python3
"""Repair the specific eye animation uint64 lowering in the ARM port."""
import argparse
from pathlib import Path
import re

FUNC = 'gkfn_convert_eye_data'
CALLER = 'gkfn_merc_eye_anim'
MACHINE = '''# byte positions are the game’s unsigned/signed fixed-point coefficients
    add ip, r10, r0
    mov r3, #0x3c000000
    vmov s1, r3
    sxtb r3, r1
    vmov s2, r3
    vcvt.f32.s32 s2, s2
    vmul.f32 s2, s2, s1
    vstr s2, [ip]
    sxtb r3, r1, ror #8
    vmov s2, r3
    vcvt.f32.s32 s2, s2
    vmul.f32 s2, s2, s1
    vstr s2, [ip,#4]
    sxtb r3, r1, ror #16
    vmov s2, r3
    vcvt.f32.s32 s2, s2
    vmul.f32 s2, s2, s1
    vstr s2, [ip,#8]
    sxtb r3, r1, ror #24
    vmov s2, r3
    vcvt.f32.s32 s2, s2
    vmul.f32 s2, s2, s1
    vstr s2, [ip,#12]
    vadd.f32 s1, s1, s1
    uxtb r3, r2
    vmov s2, r3
    vcvt.f32.u32 s2, s2
    vmul.f32 s2, s2, s1
    vstr s2, [ip,#16]
    vmov r0, s2
    uxtb r3, r2, ror #8
    vmov s2, r3
    vcvt.f32.u32 s2, s2
    vmul.f32 s2, s2, s1
    vstr s2, [ip,#20]
    uxtb r3, r2, ror #16
    vmov s2, r3
    vcvt.f32.u32 s2, s2
    vmul.f32 s2, s2, s1
    vstr s2, [ip,#24]
    uxtb r3, r2, ror #24
    vmov s2, r3
    vcvt.f32.u32 s2, s2
    vmul.f32 s2, s2, s1
    vstr s2, [ip,#28]
    bx lr
'''
# Original vector math uses exactly 1/128 (0x3c000000) and 1/64.

def block(src,name):
    b=re.search(rf'(?m)^{name}:\n.*?^\t\.size {name}, \.\-{name}$',src,re.S|re.M)
    if b is None:
        raise ValueError(f'missing exact ARM function {name}')
    return b

def fix(src):
    decode=block(src,FUNC)
    if ('vmov\ts12, r1' in decode[0] or 'vmov s12, r1' in decode[0]):
        old=decode[0]
    else:
        match=re.search(r'(?m)^\s+vmov +s12, r1$',decode[0])
        if not match:raise ValueError('unknown eye converter input ABI')
        old=decode[0]
    if old.count('vstmia')<2 or 'bx lr' in old:raise ValueError('not the original ARM body')
    src=src[:decode.start()]+FUNC+':\n'+MACHINE+f'\t.size {FUNC}, .-{FUNC}'+src[decode.end():]
    caller=block(src,CALLER)
    original=caller[0]
    for shadow, label, jumpreg in ((140,165,2),(160,181,3),(184,246,2),(208,265,3)):
        changed=re.compile(rf'(str r12, \[sp, #{shadow}\]\n\.Lgk3011_{label}:\n\.Lgk3011_{label+1}:\n)'
                           rf'\tadd r12, r10, r{jumpreg}\n\tblx r12\n')
        def replacement(m):return m[1]+f'\tldr r2, [sp, #{shadow}]\n\tbl {FUNC}\n'
        original,n=changed.subn(replacement,original)
        if n!=1:raise ValueError(f'could not match original 64-bit eye call at label {label}')
    if original.count(f'\tbl {FUNC}\n')!=4:raise ValueError('expected four frame/eye calls')
    return src[:caller.start()]+original+src[caller.end():]

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('exact_generated_arm',type=Path)
    p.add_argument('--emit-fixture-body',action='store_true')
    a=p.parse_args()
    if a.emit_fixture_body:
        print('.syntax unified\n.arm\n.fpu vfp\n.text\n'+MACHINE,end='')
    else:
        p=a.exact_generated_arm
        s=fix(p.read_text())
        p.write_text(s)
        print('Restored four original eye animation calls with both input words.')
