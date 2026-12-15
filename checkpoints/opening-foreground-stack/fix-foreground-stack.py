"""Correct eight malformed ARM byte-shifts in the original foreground Y probe.

This is deliberately scoped to the verified linked slice. It rejects
a changed layout, never writes the input, and changes no game data.
The ARMv6 emitter has an equivalent backend patch for a clean rebuild.
"""
import argparse
from pathlib import Path
import re

METHOD = 'gkfn__x28method_x20fill_from_foreground_using_y_probe_x20collide_cache_x29'
FRAME = re.compile(
    r'(?m)^\tpush \{r0, r1\}\n\tsub sp, sp, #32\n'
    r'\tvstmia sp, \{(s\d+-s\d+)\}\n'
    r'((?:\t(?:mov|lsr|ldrh|str[bh]) [^\n]+\n)+)'
    r'\tvldmia sp!, \{\1\}\n\tpop \{r0, r1\}$'
)

def repair_assembly(text):
    start = text.index('\n' + METHOD + ':\n')
    ends = list(re.finditer(r'(?m)^\t\.global gkfn_[^\n]+$', text[start:]))
    if not ends:
        raise ValueError("Cannot find the end of the original foreground Y probe")
    end = start + ends[0].start()
    method = text[start:end]
    if ('\tvldmia sp!, {s8-s11}' not in method or
        '\tvldmia sp!, {s12-s15}' not in method):
        raise ValueError("Unexpected original vector layout (or already repaired)")
    def repair(m):
        # VPSRLDQ 4 is an unsigned 128-bit shift right by four bytes.
        # This exact site has four zeroes followed by the first source
        # twelve in the bad emitter. Match that bad expansion explicitly.
        body=m[2]
        if not (body.startswith("\tmov r0, #0\n\tstrb r0, [sp, #16]\n") and
                body.endswith("\tstrb r0, [sp, #31]\n") and
                body.count("ldrh")==12):
            raise ValueError("Unexpected original VPSRLDQ 4 expansion")
        out=[f"\tpush {{r0, r1}}", "\tsub sp, sp, #32",
             f"\tvstmia sp, {{{m[1]}}}"]
        for j in (0,4,8):
            out.extend([f"\tldr r0, [sp, #{j+4}]",f"\tstr r0, [sp, #{j+16}]"])
        out.extend(["\tmov r0, #0","\tstr r0, [sp, #28]",
                    "\tadd r12, sp, #16",f"\tvldmia r12, {{{m[1]}}}",
                    "\tadd sp, sp, #32"])
        # The runtime uses static addresses from the linked manifest. Keep every
        # following address identical in this scoped fix (one ARM word per line).
        pad=len(m[0].splitlines())-len(out)-1
        if pad < 0:
            raise ValueError("The fixed slice must not grow")
        out.extend(["\tnop"]*pad)
        out.append("\tpop {r0, r1}")
        return "\n".join(out)
    method, count = FRAME.subn(repair, method)
    if count != 8:
        raise ValueError(f"Expected exactly eight foreground Y probe vector shifts, found {count}")
    return text[:start] + method + text[end:]

def main():
    p = argparse.ArgumentParser(__doc__)
    p.add_argument('input', type=Path)
    p.add_argument('output', type=Path)
    a = p.parse_args()
    if a.output.exists() or a.output.is_symlink():
        p.error("Refusing to replace an existing output")
    content = repair_assembly(a.input.read_text())
    with a.output.open('x') as out:
        out.write(content)

if __name__ == '__main__':
    main()
