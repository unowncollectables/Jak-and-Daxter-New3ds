"""Repair the exact broken VPSRLDQ-4 expansion without moving any ARM symbol."""
import re, sys
from pathlib import Path

def original_body():
    out=[]
    for j in range(16):
        i=j-4
        if i<0:
            out.extend(('mov r0, #0',f'strb r0, [sp, #{16+j}]'))
        elif i%2:
            out.extend((f'ldrh r0, [sp, #{i-1}]','lsr r0, r0, #8',f'strb r0, [sp, #{16+j}]'))
        else:
            out.extend((f'ldrh r0, [sp, #{i}]',f'strh r0, [sp, #{16+j}]'))
    return ''.join(f'\t{i}\n' for i in out)

PAIR=r'(s\d+-s\d+)'
PREFIX='\tpush {r0, r1}\n\tsub sp, sp, #32\n'
PAT=re.compile(r'^'+re.escape(PREFIX+'\tvstmia sp, {')+PAIR+'}\n'+re.escape(original_body()+'\tvldmia sp!, {')+PAIR+r'}\n\tpop \{r0, r1\}$',re.M)
BROKEN=re.compile(r'\tvldmia sp!, \{s\d+-s\d+\}\n\tpop \{r0, r1\}')

def repair(text):
    # The exact linked opening slice has 70 copies. A dedicated earlier
    # recovery candidate already fixed the 8 foreground Y-probe ones.
    n=len(BROKEN.findall(text))
    if n not in (62,70):
        raise ValueError(f'Unexpected linked opening slice: {n} candidates')
    def fixed(m):
        src,dst=m.groups()
        for pair in (src,dst):
            lo,hi=map(lambda s:int(s[1:]),pair.split('-'))
            if hi!=lo+3 or not 0<=lo<=28:
                raise ValueError(f'Unexpected VFP register range: {pair}')
        out=[*PREFIX.rstrip().splitlines(),f'\tvstmia sp, {{{src}}}']
        for i in (0,4,8):
            out.extend((f'\tldr r0, [sp, #{i+4}]',f'\tstr r0, [sp, #{i+16}]'))
        out.extend(('\tmov r0, #0','\tstr r0, [sp, #28]','\tadd r0, sp, #16',f'\tvldmia r0, {{{dst}}}', '\tadd sp, sp, #32'))
        out.extend(['\tnop']*(len(m[0].splitlines())-len(out)-1))
        return '\n'.join((*out,'\tpop {r0, r1}'))
    dest,changed=PAT.subn(fixed,text)
    if changed!=n or BROKEN.search(dest) or len(dest.splitlines())!=len(text.splitlines()):
        raise ValueError(f'Unrecognized instruction pattern: {changed}/{n}')
    return dest

if __name__=='__main__':
    inp,out=map(Path,sys.argv[1:])
    result=repair(inp.read_text())
    with out.open('x') as f:
        f.write(result)
