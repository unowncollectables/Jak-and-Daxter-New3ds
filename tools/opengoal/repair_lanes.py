#!/usr/bin/env python3
"""Repairs two faults in what the ARMv6 compiler writes: tests of four numbers
at once, and numbers lost by rounding them down.

  repair_lanes.py IN.s OUT.s      writes the repaired text
  repair_lanes.py --check IN.s    only says what it finds (nothing written)

The game packs the four answers of a compare into one 64-bit number (.ppach)
and looks at that: "is this sphere in view", "do these boxes overlap", "is this
the point I looked up last". armv6-goalc-target.patch got it wrong three times:

 - VPSRLDQ and VPSLLDQ, a shift of all 16 bytes, shifted the other way, gave
   back the unshifted value, overwrote r0 and r1 with parts of the result and
   left the stack 16 bytes lower. A function that uses them returns to a wrong
   address;
 - VPSHUFLW and VPSHUFHW wrote the lanes over the ones they still had to read,
   so with the .ppach pattern (0x88) the fourth lane came out as the first,
   and VPSHUFHW worked on bytes 4 to 11 where the high half is 8 to 15;
 - the 64-bit number was tested by its lower 32 bits, so z and w never
   counted, and where the game first shifts w out (shl 16) only x did.

22 functions of the engine are affected, among them guard-band-cull, which
decides how every character is drawn, and the collision and nav-mesh tests of
enemies. In the owner's gkslice.s some of them had the stack put right by hand
(source-village-bridges-v112/repair-arm-foreground-and-primitive-groups.py),
which stopped the crash and left the wrong answers. Those are repaired too.
legalize_slice.py runs this over everything the compiler writes;
../wide-args/make-slice.sh over the owner's gkslice.s. ../level-code/test/
lanes_test.c compares the results with the same rules written in C.

The second fault: (the int x) turned x itself into the whole number, in its own
register. Where the game still needs x afterwards it read the bits of that
whole number as a fraction, about 0. (- x (the float (the int x))), the part
of a frame an animation has gone past its last picture, became minus the
picture's number, so every moving joint and every face shape was drawn that
many pictures too far along a straight line: small for a joint that turns
slowly, wild for ears, lips, hair and beards in a cutscene. x is kept now
wherever it may be read again. tools/opengoal/animation_test.sh runs the game's own
animation code with and without this.

Afterwards every function's stack is followed to its returns; one that does
not come out even is named, and so is one that packs and whose test was not
found."""
import re
import sys

REGS = re.compile(r'\{(s\d+-s\d+)\}')
MOVE = re.compile(r'\s*(ldrh|strh|strb) r0, \[sp, #(\d+)\]$')


def shift_block(lines, i):
    """(lines used, repaired lines) for a VPSRLDQ/VPSLLDQ block at i, or None"""
    if lines[i + 1:i + 2] != ['\tsub sp, sp, #32'] or not lines[i + 2].startswith('\tvstmia sp, {'):
        return None
    src = REGS.search(lines[i + 2])[1]
    zero, last, j = [], None, i + 3
    while MOVE.match(lines[j]) or lines[j] in ('\tmov r0, #0', '\tlsr r0, r0, #8'):
        m = MOVE.match(lines[j])
        if lines[j] == '\tmov r0, #0':
            last = 0
        elif m and m[1] == 'ldrh':
            last = 1
        elif m and m[1] == 'strb' and last == 0:
            zero.append(int(m[2]) - 16)
        j += 1
    if lines[j] == '\tadd sp, sp, #16':  # a copy whose stack was put right by hand, its direction not
        j += 1
    if not lines[j].startswith('\tvldmia sp!, {') or lines[j + 1] != '\tpop {r0, r1}':
        return None
    dst, n = REGS.search(lines[j])[1], len(zero)
    if not 0 < n < 16 or zero not in (list(range(n)), list(range(16 - n, 16))):
        raise SystemExit(f'line {i + 1}: a byte shift of a kind not seen before')
    right = zero[0] == 0  # the compiler had it the wrong way round: VPSRLDQ zeroed the low bytes
    step, load, store = (4, 'ldr', 'str') if n % 4 == 0 else (1, 'ldrb', 'strb')
    out = ['\tpush {r0}', '\tsub sp, sp, #32', f'\tvstmia sp, {{{src}}}']
    for b in range(0, 16, step):
        a = b + n if right else b - n
        out.append(f'\t{load} r0, [sp, #{a}]' if 0 <= a < 16 else '\tmov r0, #0')
        out.append(f'\t{store} r0, [sp, #{16 + b}]')
    out += ['\tadd sp, sp, #16', f'\tvldmia sp, {{{dst}}}', '\tadd sp, sp, #16', '\tpop {r0}']
    return j + 2 - i, out


def shuffle_block(lines, i):
    """the same for VPSHUFLW/VPSHUFHW"""
    if lines[i + 1:i + 2] != ['\tsub sp, sp, #16'] or not lines[i + 2].startswith('\tvstmia sp, {'):
        return None
    moves = [MOVE.match(l) for l in lines[i + 3:i + 11]]
    if (not all(moves) or [m[1] for m in moves] != ['ldrh', 'strh'] * 4 or not lines[i + 11].startswith('\tvldmia sp, {')
            or lines[i + 12:i + 14] != ['\tadd sp, sp, #16', '\tpop {r0}']):
        return None
    src, dst = REGS.search(lines[i + 2])[1], REGS.search(lines[i + 11])[1]
    out = ['\tpush {r0}', '\tsub sp, sp, #32', f'\tvstmia sp, {{{src}}}', '\tadd r0, sp, #16', f'\tvstmia r0, {{{src}}}']
    # the high half begins at byte 8; the compiler took it, and put it, at byte 4
    high = 4 if [int(m[2]) for m in moves[1::2]] == [4, 6, 8, 10] else 0
    for a, b in zip(moves[::2], moves[1::2]):
        out += [f'\tldrh r0, [sp, #{high + int(a[2])}]', f'\tstrh r0, [sp, #{16 + high + int(b[2])}]']
    out += ['\tadd sp, sp, #16', f'\tvldmia sp, {{{dst}}}', '\tadd sp, sp, #16', '\tpop {r0}']
    return 14, out


def repair(lines):
    """(repaired lines, {function: blocks repaired})"""
    out, seen, name, i = [], {}, '?', 0
    while i < len(lines):
        l = lines[i]
        if l.startswith('gkfn_') and l.endswith(':'):
            name = l[:-1]
        r = shift_block(lines, i) if l == '\tpush {r0, r1}' else shuffle_block(lines, i) if l == '\tpush {r0}' else None
        if r:
            out += r[1]
            seen[name] = seen.get(name, 0) + 1
            i += r[0]
        else:
            out.append(l)
            i += 1
    return out, seen


PACK = ['\tldr r0, [sp, #12]', '\tstr r0, [sp, #24]', '\tmov r0, #0', '\tstr r0, [sp, #28]']  # a repaired 4-byte shift
ALL_THREE = ('gkfn_vector_eq', 'gkfn_matrix_axis_sin_cos_bang')  # (logior packed (shl #xffff 48)) = -1
BOTH = ('gkfn__x28method_x20find_poly_fast_x20nav_mesh_x29',  # tests both halves already
        'gkfn_update_mood_itimes')  # keeps the packed numbers, tests none


def writes(line, s):
    """does this instruction set the register s<s>?"""
    m = re.match(r'\tv(?!st|cmp|push|mrs)[\w.]+ (?:[\w!]+, \{(?:s(\d+)-s(\d+)|[^}]*)\}|s(\d+)\b)', line)
    return bool(m) and (int(m[1]) <= s <= int(m[2]) if m[1] else int(m[3]) == s if m[3] else False)


def halves(lines):
    """(lines, {function: tests repaired}, functions that pack and have none)"""
    out, seen, lost, i = [], {}, [], 0
    while i < len(lines):
        l = lines[i]
        if not (l.startswith('gkfn_') and l.endswith(':')):
            out.append(l)
            i += 1
            continue
        name, end = l[:-1], i + 1
        while end < len(lines) and not (lines[end].startswith('gkfn_') and lines[end].endswith(':')):
            end += 1
        body = lines[i:end]
        i = end
        if not any(body[k:k + 4] == PACK for k in range(len(body))):
            out += body
            continue
        code = [k for k, x in enumerate(body) if x.startswith('\t')]
        add, have = {}, False  # have: repaired before
        for n, k in enumerate(code[:-4]):
            m = re.fullmatch(r'\tvmov (r\d+), s(\d+)', body[k])
            # only a packed number: put together on the stack (VPUNPCKLQDQ) just before
            if not m or next((body[x] for x in reversed(code[max(0, n - 400):n]) if writes(body[x], int(m[2]))), '') != f'\tvldr s{m[2]}, [sp, #0]':
                continue
            r, z = m[1], f'\tvmov r12, s{int(m[2]) + 1}'
            after = [body[x].strip() for x in code[n + 1:n + 5]]
            if after[0] == z.strip():
                have = True
                continue
            pair = re.fullmatch(r'vmov (r\d+), s(\d+)', after[0])
            if after[0] == f'lsl {r}, {r}, #16':  # x, y or z
                add[k] = [z, f'\torr {r}, {r}, r12, lsl #16', f'\torr {r}, {r}, {r}, lsr #16']
            elif after[0].startswith('ldr r') and after[0].endswith(', =0x0') and after[2] == f'cmp {r}, {after[0][4:].split(",")[0]}':
                add[k] = [z, f'\torr {r}, {r}, r12']  # any of the four
            elif pair and pair[1] != 'r12' and after[1] == f'and {r}, {r}, {pair[1]}':  # two packs, lane by lane
                add[k] = [z, f'\tuxtb16 {r}, {r}', '\tuxtb16 r12, r12', f'\torr {r}, {r}, r12, lsl #8']
                add[code[n + 1]] = [f'\tvmov r12, s{int(pair[2]) + 1}', f'\tuxtb16 {pair[1]}, {pair[1]}', '\tuxtb16 r12, r12',
                                    f'\torr {pair[1]}, {pair[1]}, r12, lsl #8']
            elif name in ALL_THREE and re.fullmatch(rf'orr (r\d+), (\1, {r}|{r}, r\d+)', after[0]):
                add[k] = [z, f'\tand {r}, {r}, {r}, lsr #16', f'\tand {r}, {r}, r12']
        done = sum('\tvmov r12, s' in a[0] for a in add.values())
        if done:
            seen[name] = done
        elif not have and name not in BOTH:
            lost.append(name)
        for k, x in enumerate(body):
            out.append(x)
            out += add.get(k, [])
    return out, seen, lost


KEPT = '@ rounded numbers kept (repair_lanes.py)'  # the Makefile looks for this line
ROUND = re.compile(r'\tvcvt\.s32\.f32 s(\d+), s\1$')


def touches(line, s):
    """does this instruction name the register s<s>?"""
    text = line.split('@')[0].partition('=')[0]
    for a, b in re.findall(r'\bs(\d+)(?:-s(\d+))?\b', text):
        if int(a) <= s <= int(b or a):
            return True
    return any(int(a) <= s // 2 <= int(b or a) for a, b in re.findall(r'\bd(\d+)(?:-d(\d+))?\b', text))


def only_sets(line, s):
    """does it give s<s> a new value without looking at the old one?"""
    if not writes(line, s) or re.match(r'\tv(n?ml[as]|ldmia \w+!?, \{[^}]*\} *@)', line):
        return False
    m = re.match(r'\tv[\w.]+ s\d+, (.*)', line)
    return not m or not touches(m[1], s)


def rounded(lines):
    """(lines, {function: numbers kept}, blocks of a kind not seen before)

    r12 is the compiler's own passing register: nothing is in it between two
    of its steps (legalize_slice.py)."""
    out, seen, odd, name, i = [], {}, [], '?', 0
    while i < len(lines):
        l = lines[i]
        if l.startswith('gkfn_') and l.endswith(':'):
            name = l[:-1]
        m = ROUND.match(l)
        if not m:
            out.append(l)
            i += 1
            continue
        s = int(m[1])
        before = next((x for x in reversed(out) if x.startswith('\t')), '')
        if before == f'\tvmov r12, s{s}' or ROUND.match(before) or ROUND.match(lines[i + 1]):
            out.append(l)  # repaired before, or the four lanes of a vector, whose result this is
            i += 1
            continue
        if not re.fullmatch(rf'\tvmov r\d+, s{s}', lines[i + 1]):
            odd.append(f'{name}: {lines[i + 1].strip()}')
            out.append(l)
            i += 1
            continue
        keep = True
        for x in lines[i + 2:]:
            if re.match(r'\t(b|bl|bx|blx|pop|b[a-z][a-z])\b', x) or x.startswith('\t.size'):
                break  # the next user may be anywhere
            if x.startswith('\t') and touches(x, s):
                keep = not only_sets(x, s)
                break
        if keep:
            out += [f'\tvmov r12, s{s}', l, lines[i + 1], f'\tvmov s{s}, r12']
            seen[name] = seen.get(name, 0) + 1
        else:
            out += [l, lines[i + 1]]
        i += 2
    return out, seen, odd


def size(regs):
    n = 0
    for r in regs.split(','):
        m = re.fullmatch(r'\s*([sdr])(\d+)\s*-\s*[sdr](\d+)\s*', r)
        n += (int(m[3]) - int(m[2]) + 1 if m else 1) * (8 if r.strip()[0] == 'd' else 4)
    return n


def uneven(lines):
    """functions whose stack ends lower than it began, following the code from
    top to bottom to the function's last return"""
    bad, name, depth, left = [], None, 0, 0
    for l in lines:
        s = l.split('@')[0].strip()
        if s.startswith('gkfn_') and s.endswith(':'):
            name, depth, left = s[:-1], 0, 0
        if name is None:
            continue
        if m := re.fullmatch(r'v?push\s*\{(.*)\}', s):
            depth += size(m[1])
        elif m := re.fullmatch(r'(sub|add)\s+sp,\s*sp,\s*#(\d+)', s):
            depth += int(m[2]) * (1 if m[1] == 'sub' else -1)
        elif m := re.fullmatch(r'vldmia\s+sp!,\s*\{(.*)\}', s):
            depth -= size(m[1])
        elif m := re.fullmatch(r'v?pop\s*\{(.*)\}', s):
            depth -= size(m[1])
        elif m := re.fullmatch(r'str\s+\w+,\s*\[sp,\s*#-(\d+)\]!', s):
            depth += int(m[1])
        elif m := re.fullmatch(r'ldr\s+\w+,\s*\[sp\],\s*#(\d+)', s):
            depth -= int(m[1])
        if re.fullmatch(r'bx\s+lr|pop\s*\{.*pc.*\}', s):
            left = depth
        elif s.startswith('.size'):
            if left > 0:
                bad.append((name, left))
            name = None
    return bad


def main(argv):
    check = argv[1:2] == ['--check']
    if len(argv) != 3:
        raise SystemExit(__doc__)
    text = open(argv[2] if check else argv[1], encoding='utf-8', newline='').read().replace('\r\n', '\n').split('\n')
    out, seen = repair(text)
    out, tests, lost = halves(out)
    print(f'repair_lanes: {sum(seen.values())} instructions in {len(seen)} functions {"to repair" if check else "repaired"}')
    for n in sorted({**seen, **tests}):
        print(f'  {n}: {seen.get(n, 0)}, tests {tests.get(n, 0)}')
    out, kept, odd = rounded(out)
    print(f'repair_lanes: {sum(kept.values())} rounded numbers in {len(kept)} functions {"to keep" if check else "kept"}')
    for n in sorted(kept):
        print(f'  {n}: {kept[n]}')
    for n in odd:
        print(f'  ROUNDING NOT KNOWN {n}')
    for n in lost:
        print(f'  TEST NOT FOUND {n}')
    for n, d in uneven(out):
        print(f'  STACK {n}: {d} bytes lower at its return')
    if not check:
        with open(argv[2], 'w', encoding='utf-8', newline='\n') as f:
            f.write('\n'.join(out if out[0] == KEPT else [KEPT] + out))


if __name__ == '__main__':
    main(sys.argv)
