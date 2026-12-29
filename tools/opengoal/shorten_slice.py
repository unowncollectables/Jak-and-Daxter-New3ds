#!/usr/bin/env python3
"""Takes the instructions that do nothing out of the compiled game code.

    shorten_slice.py [--keep] gkslice-wide.s gkslice-short.s

The Makefile runs this for JAK_SHORT_CODE=1; --keep leaves an OUT.s that was
made from the same file by the same version of this tool.

The compiler writes every small step on its own: a number goes into a register
before it is compared, a value is copied before it is used, true or false is
built and then tested, and an address is worked out again for each field that
is read. This reads each function, follows the values through it and writes the
same function with fewer instructions.

What it keeps, so that the result does what the original does:
 - every load and store of memory outside the function's own stack slots, in the
   same order, with the same address, size and value;
 - every call, with the same registers r0-r11 and s0-s31 and the same stack;
 - what a function hands back: r0, s0-s3 (and r1, which 64-bit results use), the
   saved registers r4-r11 and s16-s31, and the stack.
A function with an instruction it doesn't know is written out as it was. Data
is copied line by line. shorten_test.py runs both versions of every function and
compares them.
"""
import hashlib, os, re, sys

M32 = 0xffffffff
ST = 0x1000     # what r11 holds everywhere in the port: GK_SYMTAB_OFF in gklite.h, checked there
GPR = ['r%d' % i for i in range(13)] + ['lr']
GSET = set(GPR)
SREG = ['s%d' % i for i in range(32)]
SSET = set(SREG)
CONDS = ('eq', 'ne', 'cs', 'cc', 'hs', 'lo', 'mi', 'pl', 'vs', 'vc', 'hi', 'ls', 'ge', 'lt', 'gt', 'le')
INV = {'eq': 'ne', 'ne': 'eq', 'hs': 'lo', 'lo': 'hs', 'mi': 'pl', 'pl': 'mi',
       'hi': 'ls', 'ls': 'hi', 'ge': 'lt', 'lt': 'ge', 'gt': 'le', 'le': 'gt', 'cs': 'cc', 'cc': 'cs', 'vs': 'vc', 'vc': 'vs'}
LIVE_RET = frozenset(['r0', 'r1', 'r9', 'r10', 'r11', 'sp', 's0', 's1', 's2', 's3'] +
                     ['r%d' % i for i in range(4, 9)] + ['s%d' % i for i in range(16, 32)])
LIVE_CALL = frozenset(['r%d' % i for i in range(12)] + ['sp'] + SREG)
CLOBBER = frozenset(['r0', 'r1', 'r2', 'r3', 'r12', 'lr', 'f', 'ff'] + ['s%d' % i for i in range(16)])
ALU3 = {'add', 'sub', 'and', 'orr', 'eor', 'rsb', 'lsl', 'lsr', 'asr', 'mul', 'bic'}
ALU2 = {'mov', 'mvn', 'uxtb16'}
VF3 = {'vadd.f32', 'vsub.f32', 'vmul.f32', 'vdiv.f32'}
VF2 = {'vmov.f32', 'vsqrt.f32', 'vcvt.f32.s32', 'vcvt.s32.f32'}
LOADS = {'ldr': 4, 'ldrb': 1, 'ldrh': 2, 'ldrsb': 1, 'ldrsh': 2}
STORES = {'str': 4, 'strb': 1, 'strh': 2}
MEMRE = re.compile(r'^\[(\w+)(?:, (#-?\w+|\w+))?\]$')


class Unknown(Exception):
    pass


def enc(v):
    v &= M32
    for r in range(0, 32, 2):
        if ((v << r) | (v >> (32 - r))) & M32 < 256:
            return True
    return False


def split_ops(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch in '[{':
            depth += 1
        elif ch in ']}':
            depth -= 1
        if ch == ',' and not depth:
            out.append(cur.strip())
            cur = ''
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def reglist(s):
    out = []
    for p in s.strip('{}').split(','):
        p = p.strip()
        if '-' in p:
            a, b = p.split('-')
            out += [a[0] + str(i) for i in range(int(a[1:]), int(b[1:]) + 1)]
        else:
            out.append(p)
    r = []
    for x in out:
        if x[0] == 'd':
            r += ['s%d' % (2 * int(x[1:])), 's%d' % (2 * int(x[1:]) + 1)]
        else:
            r.append(x)
    return r


class I:
    """one instruction: kind, reads, writes"""
    __slots__ = ('mn', 'base', 'cond', 'ops', 'rd', 'wr', 'kind', 'mem', 'target', 'srd', 'swr')

    def __init__(self, mn, ops):
        self.srd = self.swr = frozenset()    # stack slots, see Fn.slots
        self.set(mn, ops)

    def set(self, mn, ops):
        self.mn, self.ops = mn, ops
        self.cond = None
        self.mem = None
        self.target = None
        base = mn
        if mn == 'b' or (mn[0] == 'b' and mn[1:] in CONDS):
            self.kind = 'b'
            self.base = 'b'
            self.cond = mn[1:] or None
            self.target = ops[0]
            self.rd = {'f'} if self.cond else set()
            self.wr = set()
            return
        for sfx in ('.f32', ''):
            stem = mn[:-len(sfx)] if sfx and mn.endswith(sfx) else mn
            if sfx and not mn.endswith(sfx):
                continue
            if stem[-2:] in CONDS and (stem[:-2] + sfx) in (ALU2 | VF2 | {'cmp', 'cmn', 'tst', 'ldr'}):
                self.cond = stem[-2:]
                base = stem[:-2] + sfx
                break
        self.base = base
        self.kind = 'op'
        rd, wr = set(), set()

        def src(o):
            """register, #imm, or 'reg, shift' pieces"""
            o = o.strip()
            if o in GSET or o == 'sp':
                rd.add(o)
            elif o[0] == '#':
                pass
            else:
                m = re.match(r'^(lsl|lsr|asr) (#\d+|\w+)$', o)
                if not m:
                    raise Unknown(mn + ' ' + ', '.join(ops))
                if m.group(2)[0] != '#':
                    src(m.group(2))

        def dst(o):
            if o not in GSET and o != 'sp':
                raise Unknown(mn + ' ' + ', '.join(ops))
            wr.add(o)

        def sd(o):
            if o not in SSET:
                raise Unknown(mn + ' ' + ', '.join(ops))
            return o
        if base in ALU3:
            dst(ops[0])
            for o in ops[1:]:
                src(o)
        elif base in ALU2:
            dst(ops[0])
            for o in ops[1:]:
                src(o)
        elif base in ('adds', 'subs', 'movs'):
            dst(ops[0])
            wr.add('f')
            for o in ops[1:]:
                src(o)
        elif base in ('adc', 'sbc', 'sbcs'):
            dst(ops[0])
            rd.add('f')
            if base == 'sbcs':
                wr.add('f')
            for o in ops[1:]:
                src(o)
        elif base in ('cmp', 'tst', 'cmn'):
            wr.add('f')
            for o in ops:
                src(o)
        elif base == 'umull':
            dst(ops[0])
            dst(ops[1])
            src(ops[2])
            src(ops[3])
        elif base == 'mla':
            dst(ops[0])
            for o in ops[1:]:
                src(o)
        elif base in LOADS or base in STORES:
            ld = base in LOADS
            if ops[1][0] == '=':
                if base != 'ldr' or self.cond:
                    raise Unknown(mn)
                dst(ops[0])
                self.kind = 'lit'
            else:
                m = MEMRE.match(ops[1])
                if not m or len(ops) != 2:
                    raise Unknown(mn + ' ' + ', '.join(ops))
                self.mem = (m.group(1), m.group(2))
                src(m.group(1))
                if m.group(2):
                    src(m.group(2))
                self.kind = 'ld' if ld else 'st'
                (dst if ld else src)(ops[0])
        elif base in ('vldr', 'vstr'):
            m = MEMRE.match(ops[1])
            if not m or (m.group(2) and m.group(2)[0] != '#'):
                raise Unknown(mn)
            self.mem = (m.group(1), m.group(2))
            src(m.group(1))
            self.kind = 'ld' if base == 'vldr' else 'st'
            (wr if base == 'vldr' else rd).add(sd(ops[0]))
        elif base in ('vldmia', 'vstmia'):
            if ops[0][-1] == '!':
                raise Unknown(mn)
            src(ops[0])
            self.mem = (ops[0], '#0')
            self.kind = 'ldm' if base == 'vldmia' else 'stm'
            (wr if base == 'vldmia' else rd).update(sd(x) for x in reglist(ops[1]))
        elif base in VF3:
            wr.add(sd(ops[0]))
            rd.update((sd(ops[1]), sd(ops[2])))
        elif base in VF2:
            wr.add(sd(ops[0]))
            rd.add(sd(ops[1]))
        elif base == 'vmov':
            if len(ops) != 2:
                raise Unknown(mn)
            if ops[0] in SSET:
                wr.add(ops[0])
                src(ops[1])
            else:
                dst(ops[0])
                rd.add(sd(ops[1]))
        elif base == 'vcmp.f32':
            wr.add('ff')
            rd.update((sd(ops[0]), sd(ops[1])))
        elif base == 'vmrs':
            rd.add('ff')
            wr.add('f')
        elif base in ('push', 'vpush', 'pop', 'vpop'):
            self.kind = 'stack'
            rd.add('sp')
            wr.add('sp')
            regs = reglist(ops[0])
            if base in ('push', 'vpush'):
                rd.update(regs)
            else:
                if 'pc' in regs:
                    self.kind = 'ret'
                    regs.remove('pc')
                wr.update(regs)
        elif base in ('blx', 'bl'):
            self.kind = 'call'
            rd.update(LIVE_CALL)
            if base == 'blx':
                if ops[0] != 'r12':
                    raise Unknown(mn + ' ' + ops[0])
                rd.add('r12')
            wr.update(CLOBBER)
        elif base == 'bkpt':
            self.kind = 'bkpt'
            rd.update(LIVE_CALL)
            rd.add('r12')
        else:
            raise Unknown(mn)
        if self.cond:
            rd.add('f')
            rd.update(wr - {'f', 'ff'})
        self.rd, self.wr = rd, wr

    def text(self):
        return '\t' + self.mn + ((' ' + ', '.join(self.ops)) if self.ops else '') + '\n'


class Lab:
    __slots__ = ('name',)

    def __init__(self, name):
        self.name = name


class Raw:
    """.ltorg: only ever behind a jump that is always taken"""
    __slots__ = ('line',)

    def __init__(self, line):
        self.line = line


class Fn:
    def __init__(self, name, lines, sym, uid):
        self.name, self.sym, self.uid, self.nlab = name, sym, uid, 0
        code = []
        nums = {}
        flat = []
        for ln in lines:
            t = ln.split('@')[0].strip() if '@' in ln else ln.strip()
            while True:
                m = re.match(r'^([.\w]+):\s*', t)
                if not m:
                    break
                flat.append(('L', m.group(1)))
                t = t[m.end():]
            if t:
                flat.append(('I', t))
        # 1: and 1f, 1b get names of their own
        where = {}
        for k, (a, t) in enumerate(flat):
            if a == 'L' and t.isdigit():
                nm = self.newlab()
                where.setdefault(t, []).append((k, nm))
                flat[k] = ('L', nm)
        for k, (a, t) in enumerate(flat):
            if a == 'L':
                code.append(Lab(t))
                continue
            if t[0] == '.':
                if t != '.ltorg':
                    raise Unknown(t)
                code.append(Raw('\t.ltorg\n'))
                continue
            mn, _, ops = t.partition(' ')
            mn = mn.lower()
            if mn in ('it', 'nop') or re.match(r'^it[te]{1,3}$', mn):
                continue
            ops = split_ops(ops.strip())
            ops = [re.sub(r'\s+', ' ', o) for o in ops]
            ops = [re.sub(r'\[(\w+),\s*', r'[\1, ', o) for o in ops]
            if mn[0] == 'b' and ops and re.match(r'^\d+[fb]$', ops[0]):
                n, d = ops[0][:-1], ops[0][-1]
                c = [x for x in where[n] if (x[0] > k) == (d == 'f')]
                ops = [(c[0] if d == 'f' else c[-1])[1]]
            code.append(I(mn, ops))
        self.code = code

    def newlab(self):
        self.nlab += 1
        return '.Lgks%d_%d' % (self.uid, self.nlab)

    # ---- tidy: labels nobody uses, code nobody reaches, jumps to the next line
    def tidy(self):
        while True:
            used = {x.target for x in self.code if type(x) is I and x.target}
            out, dead, n0 = [], False, len(self.code)
            for x in self.code:
                if type(x) is Lab:
                    if x.name not in used:
                        continue
                    dead = False
                    out.append(x)
                elif type(x) is Raw:
                    if not dead:
                        raise Unknown('.ltorg in the way')
                    out.append(x)
                elif not dead:
                    out.append(x)
                    if x.kind == 'ret' or (x.kind == 'b' and not x.cond):
                        dead = True
            # jump to a label that follows at once
            res = []
            for k, x in enumerate(out):
                if type(x) is I and x.kind == 'b':
                    j, hit, raw = k + 1, False, False
                    while j < len(out) and type(out[j]) is not I:
                        if type(out[j]) is Raw:
                            raw = True
                        elif out[j].name == x.target:
                            hit = True
                        j += 1
                    if hit and not raw:
                        continue
                res.append(x)
            self.code = res
            if len(res) == n0:
                return

    # ---- the function's own stack slots
    def slots(self):
        """When no address in the stack is ever taken, a word of the frame is as
        private as a register: name each by its place from the entry's sp."""
        ok, d, frame, at = True, 0, None, {}
        for x in self.code:
            if type(x) is Lab:
                if at.setdefault(x.name, d) != d:
                    ok = False
            if type(x) is not I:
                continue
            if frame is None and x.base not in ('push', 'vpush') and not (x.base == 'sub' and x.ops[0] == 'sp'):
                frame = d
            if x.kind == 'b' and at.setdefault(x.target, d) != d:
                ok = False
            x.srd = x.swr = frozenset()
            if not ok or 'sp' not in x.rd | x.wr or x.kind == 'call':
                continue
            if x.kind in ('stack', 'ret'):
                n = 4 * (len(reglist(x.ops[0])))
                if x.base in ('push', 'vpush'):
                    d += n
                else:       # a result is sometimes put where a register waits
                    x.srd = frozenset('m%d' % w for w in range(-d, n - d, 4))
                    d -= n
            elif x.base in ('add', 'sub') and x.ops[:2] == ['sp', 'sp'] and x.ops[2][0] == '#':
                n = int(x.ops[2][1:], 0)
                d += n if x.base == 'sub' else -n
            elif x.mem and x.mem[0] == 'sp' and (x.mem[1] is None or x.mem[1][0] == '#') and not x.cond:
                o = int(x.mem[1][1:], 0) if x.mem[1] else 0
                size = 4 * len(reglist(x.ops[1])) if x.kind in ('ldm', 'stm') else LOADS.get(x.base) or STORES.get(x.base) or 4
                a = o - d
                words = frozenset('m%d' % w for w in range(a & ~3, a + size, 4))
                if x.kind in ('ld', 'ldm'):
                    x.srd = words
                elif a % 4 == 0 and size >= 4:
                    x.swr = words
                else:
                    x.srd = words        # part of a word: the rest stays
            elif x.kind != 'bkpt':
                ok = False
            # behind a way out the frame is whole again
            if x.kind == 'ret':
                d = frame
        if not ok:
            for x in self.code:
                if type(x) is I:
                    x.srd = x.swr = frozenset()
        self.private = ok

    # ---- which registers are read later
    def liveness(self):
        code = self.code
        self.slots()
        at = {x.name: k for k, x in enumerate(code) if type(x) is Lab}
        n = len(code)
        livein = {name: frozenset() for name in at}
        self.after = after = [None] * n
        change = True
        while change:
            change = False
            live = frozenset()
            for k in range(n - 1, -1, -1):
                x = code[k]
                if type(x) is Lab:
                    if live != livein[x.name]:
                        livein[x.name] = live
                        change = True
                    continue
                if type(x) is Raw:
                    continue
                if x.kind == 'b':
                    live = (live | livein[x.target] | x.rd) if x.cond else livein[x.target]
                    after[k] = live
                    continue
                if x.kind == 'ret':
                    after[k] = LIVE_RET
                    live = (LIVE_RET - x.wr) | x.rd | x.srd
                    continue
                if x.kind == 'bkpt':
                    live = live | x.rd
                    after[k] = live
                    continue
                after[k] = live
                live = (live - x.wr - x.swr) | x.rd | x.srd if not x.cond else live | x.rd | x.srd
        self.livein = livein
        self.at = at

    PURE = ALU3 | ALU2 | VF3 | VF2 | {'vmov', 'cmp', 'cmn', 'tst', 'vcmp.f32', 'vmrs', 'adds', 'subs', 'movs', 'adc', 'sbc', 'sbcs', 'umull', 'mla'}

    def dce(self):
        self.liveness()
        out, n = [], len(self.code)
        live_now = None
        for k in range(n - 1, -1, -1):
            x = self.code[k]
            if type(x) is I and (x.base in self.PURE or x.kind == 'lit' or
                                 (x.kind == 'ld' and x.mem[0] == 'sp')):
                # what is read later, without the lines this pass took out
                if live_now is None:
                    live_now = self.after[k]
                if 'sp' not in x.wr and not (x.wr & live_now):
                    continue
            if type(x) is I and self.private and x.kind in ('st', 'stm') and x.swr:
                if live_now is None:
                    live_now = self.after[k]
                if not (x.swr & live_now):
                    continue
            if type(x) is I:
                if x.base in ('mov', 'vmov.f32') and x.ops[0] == x.ops[1]:
                    continue
            out.append(x)
            if type(x) is not I:
                live_now = None
            elif x.kind in ('b', 'ret', 'bkpt'):
                live_now = None
            else:
                live = self.after[k] if live_now is None else live_now
                live_now = (live - x.wr - x.swr) | x.rd | x.srd if not x.cond else live | x.rd | x.srd
        out.reverse()
        self.code = out

    # ---- values
    def values(self, rewrite, thread):
        """Walks straight pieces of code with what each register is known to
        hold. rewrite: use it. thread: send jumps past tests whose answer is
        known there."""
        code = self.code
        V = Values(self.sym)
        out = []
        self.liveness()
        inserts = {}   # index -> labels to put before it
        for k, x in enumerate(code):
            if type(x) is Lab:
                if thread and V is not None and V.open:
                    t = self.past(V, k)
                    if t:
                        out.append(I('b', [self.lab_at(t, inserts)]))
                V = Values(self.sym)
                out.append(x)
                continue
            if type(x) is Raw:
                out.append(x)
                continue
            if x.kind == 'b':
                known = V.answer(x.cond) if x.cond else True
                if rewrite and x.cond and known is not None:
                    if known is False:
                        continue
                    x = I('b', x.ops)
                if thread and x.target in self.at:
                    st = V
                    if x.cond:
                        st = V.copy()
                        st.learn(x.cond)
                    t = self.past(st, self.at[x.target])
                    if t:
                        x = I(x.mn, [self.lab_at(t, inserts)])
                out.append(x)
                if x.cond:
                    V.learn(INV[x.cond])
                else:
                    V.open = False
                continue
            y = V.step(x, rewrite)
            if x.kind == 'ret':
                V.open = False
            if y is not None:
                out.append(y)
        if inserts:
            # out lines up with code only by object, so place by identity
            res = []
            mark = {id(code[k]): labs for k, labs in inserts.items()}
            for x in out:
                if id(x) in mark:
                    res += [Lab(n) for n in mark[id(x)]]
                res.append(x)
            out = res
        self.code = out

    def lab_at(self, k, inserts):
        if type(k) is str:
            return k
        nm = inserts.get(k)
        if nm:
            return nm[0]
        nm = self.newlab()
        inserts[k] = [nm]
        return nm

    def past(self, V, k):
        """The code at label k is only copies, a test and a jump on it, and V
        knows the answer: where it goes on, if nothing it set is read there."""
        code = self.code
        st = V.copy()
        wrote = set()
        for steps in range(14):
            k += 1
            if k >= len(code):
                return None
            x = code[k]
            if type(x) is Lab:
                continue
            if type(x) is Raw:
                return None
            if x.kind == 'b':
                if not x.cond:
                    if not wrote:
                        return x.target
                    if wrote & self.livein[x.target]:
                        return None
                    return x.target
                a = st.answer(x.cond)
                if a is None:
                    return None
                if a:
                    return None if wrote & self.livein[x.target] else x.target
                # goes on behind the jump
                j = k + 1
                while j < len(code) and type(code[j]) is Lab:
                    if not (wrote & self.livein[code[j].name]):
                        return code[j].name
                    return None
                if j >= len(code) or type(code[j]) is Raw:
                    return None
                y = code[j]
                live = self.before(j)
                if y.kind == 'b':
                    return None
                return None if wrote & live else j
            if x.kind == 'lit' or (x.base in ('mov', 'add', 'sub', 'cmp') and not x.cond and 'sp' not in x.wr):
                st.step(x, False)
                wrote |= x.wr
                continue
            return None
        return None

    def before(self, k):
        x = self.code[k]
        if x.kind == 'b':
            return self.after[k] | x.rd
        if x.cond:
            return self.after[k] | x.rd | x.srd
        return (self.after[k] - x.wr - x.swr) | x.rd | x.srd

    # ---- jumps to jumps
    def hops(self):
        at = {x.name: k for k, x in enumerate(self.code) if type(x) is Lab}
        for x in self.code:
            if type(x) is I and x.kind == 'b':
                seen = {x.target}
                t = x.target
                while True:
                    k = at[t]
                    while k < len(self.code) and type(self.code[k]) is Lab:
                        k += 1
                    if k >= len(self.code) or type(self.code[k]) is Raw:
                        break
                    y = self.code[k]
                    if y.kind == 'b' and not y.cond and y.target not in seen:
                        t = y.target
                        seen.add(t)
                    else:
                        break
                if t != x.target:
                    x.set(x.mn, [t])

    # ---- small patterns, with what is read later known
    def pairs(self):
        self.liveness()
        code, out, k = self.code, [], 0
        n = len(code)

        def plain(j):
            return j < n and type(code[j]) is I and not code[j].cond and code[j].kind != 'b'
        while k < n:
            x = code[k]
            if not plain(k):
                out.append(x)
                k += 1
                continue
            y = code[k + 1] if plain(k + 1) else None
            # a number the compiler put in the data, read and never written
            z = code[k + 2] if y is not None and plain(k + 2) else None
            if x.kind == 'lit' and z is not None and y.base == 'add' and y.ops == [x.ops[0], x.ops[0], 'r10'] and \
                    z.base == 'vldr' and z.mem == (x.ops[0], None) and type(self.sym.get(x.ops[1][1:])) is str and \
                    x.ops[0] not in self.after[k + 2]:
                out.append(I('ldr', [x.ops[0], self.sym[x.ops[1][1:]]]))
                out.append(I('vmov', [z.ops[0], x.ops[0]]))
                k += 3
                continue
            if x.kind == 'lit' and y is not None and y.base == 'vldr' and y.mem == (x.ops[0], None) and \
                    type(self.sym.get(x.ops[1][1:])) is str and x.ops[0] not in self.after[k + 1]:
                out.append(I('ldr', [x.ops[0], self.sym[x.ops[1][1:]]]))
                out.append(I('vmov', [y.ops[0], x.ops[0]]))
                k += 2
                continue
            # two sums, then a float at that address
            z = code[k + 2] if y is not None and plain(k + 2) else None
            if (z is not None and x.base == 'add' and y.base == 'add' and z.base in ('vldr', 'vstr') and
                    len(x.ops) == 3 and len(y.ops) == 3 and x.ops[2][0] == '#' and y.ops[2][0] == '#' and
                    x.ops[0] == y.ops[0] == y.ops[1] == z.mem[0] != 'sp' and x.ops[0] not in self.after[k + 2]):
                tot = int(x.ops[2][1:], 0) + int(y.ops[2][1:], 0) + (int(z.mem[1][1:], 0) if z.mem[1] else 0)
                lo = next((c for c in range(tot % 4, 1021, 4) if c % 4 == 0 and tot >= c and enc(tot - c)), None)
                if lo is not None:
                    out.append(I('add', [x.ops[0], x.ops[1], '#%d' % (tot - lo)]))
                    out.append(I(z.mn, [z.ops[0], '[%s, #%d]' % (x.ops[0], lo)]))
                    k += 3
                    continue
            # an address with a number added, used once
            if (x.base in ('add', 'sub') and len(x.ops) == 3 and x.ops[2][0] == '#' and y is not None and
                    y.mem and y.kind in ('ld', 'st') and y.mem[0] == x.ops[0] and x.ops[0] != 'sp' and
                    (y.mem[1] is None or y.mem[1][0] == '#') and
                    (x.ops[0] not in self.after[k + 1] or x.ops[0] in y.wr) and
                    not (y.kind == 'st' and y.ops[0] == x.ops[0])):
                off = int(x.ops[2][1:], 0) * (1 if x.base == 'add' else -1) + (int(y.mem[1][1:], 0) if y.mem[1] else 0)
                lim = 1020 if y.base[0] == 'v' else 4095 if y.base in ('ldr', 'str', 'ldrb', 'strb') else 255
                if abs(off) <= lim and (y.base[0] != 'v' or off % 4 == 0):
                    out.append(I(y.mn, [y.ops[0], '[%s, #%d]' % (x.ops[1], off)]))
                    k += 2
                    continue
            # a shift that only feeds the next sum
            if (x.base in ('lsl', 'lsr', 'asr') and x.ops[2][0] == '#' and 0 < int(x.ops[2][1:], 0) < 32 and
                    y is not None and y.base in ('add', 'orr', 'eor', 'and', 'sub') and len(y.ops) == 3 and
                    x.ops[0] in y.ops[1:] and y.ops[2][0] != '#' and y.ops[1] != y.ops[2] and
                    (x.ops[0] == y.ops[0] or x.ops[0] not in self.after[k + 1]) and 'sp' not in y.ops and 'sp' not in x.ops):
                other = y.ops[1] if y.ops[2] == x.ops[0] else y.ops[2]
                base = y.base
                if base == 'sub' and y.ops[1] == x.ops[0]:
                    base = 'rsb'
                out.append(I(base, [y.ops[0], other, x.ops[1], '%s %s' % (x.base, x.ops[2])]))
                k += 2
                continue
            out.append(x)
            k += 1
        self.code = out

    def into_place(self):
        """x = ...; y = x, and x is not read again: y = ..."""
        self.liveness()
        code = self.code
        gone = set()
        for k, x in enumerate(code):
            if type(x) is not I or x.cond or x.base not in ('mov', 'vmov.f32') or len(x.ops) != 2:
                continue
            d, s = x.ops
            if d == s or s in self.after[k] or s[0] == '#' or s in ('sp', 'r9', 'r10', 'r11', 'r12', 'lr') or \
                    d in ('sp', 'r9', 'r10', 'r11', 'r12', 'lr'):
                continue
            j, uses, ok = k - 1, [], False
            while j >= 0:
                y = code[j]
                if j in gone:
                    j -= 1
                    continue
                if type(y) is not I or y.kind in ('b', 'call', 'ret', 'stack', 'bkpt'):
                    break
                if s in y.wr:
                    if y.cond or d in y.wr or len(y.wr - {'f', 'ff'}) != 1 or y.kind in ('ldm', 'stm'):
                        break
                    ok = True
                    break
                if d in y.wr or d in y.rd or (s in y.rd and y.kind in ('ldm', 'stm')) or y.cond and s in y.rd:
                    break
                if s in y.rd:
                    uses.append(j)
                j -= 1
            if not ok:
                continue
            y = code[j]
            y.set(y.mn, [d] + y.ops[1:])
            for u in uses:
                z = code[u]
                z.set(z.mn, [re.sub(r'\b%s\b' % s, d, o) if (q or not (z.wr & {o}) or z.ops[0] == s) else o
                             for q, o in enumerate(z.ops)])
            gone.add(k)
            # keep later answers right
            for u in range(j, k):
                if type(code[u]) is I:
                    self.after[u] = (self.after[u] - {s}) | {d}
        self.code = [x for k, x in enumerate(code) if k not in gone]

    # ---- addresses: r12 and lr keep the last two
    def addresses(self):
        """Every `add r12, r10, rX` and every way to the symbol table becomes a
        request for an address; r12 and lr hold the two that are needed next."""
        self.liveness()
        code = self.code
        if not (code and type(code[0]) is I and code[0].base == 'push' and 'lr' in reglist(code[0].ops[0])):
            return
        for x in code[1:]:
            # lr belongs to the caller unless the function put it away
            if type(x) is I and x.kind == 'ret' and x.base != 'pop':
                return
        out = []
        n = len(code)
        # straight pieces between labels, jumps and calls
        k = 0
        while k < n:
            j = k
            while j < n and type(code[j]) is I and code[j].kind not in ('b', 'call', 'ret', 'stack', 'bkpt'):
                j += 1
            if j > k:
                out += self.piece(k, j)
            if j < n:
                out.append(code[j])
            k = j + 1
        self.code = out

    def piece(self, a, b):
        code = self.code
        ver = {}
        items = []     # (instruction, request) ; request = None or [key, make, users]
        k = a
        HI = 0x2000

        def key(r):
            return (r, ver.get(r, 0))
        busy_end = {'r12': 'r12' in (self.after[b - 1] or ()), 'lr': 'lr' in (self.after[b - 1] or ())}
        while k < b:
            x = code[k]
            made = None
            if x.base == 'add' and not x.cond and x.ops[0] == 'r12' and len(x.ops) == 3 and \
                    x.ops[1] in ('r10',) and x.ops[2] in GSET and x.ops[2] not in ('r12', 'lr'):
                made = [('a', key(x.ops[2])), x.ops[2], []]
                j = k + 1
            elif x.kind == 'lit' and x.ops[0] == 'r12' and type(self.sym.get(x.ops[1][1:])) is int and k + 2 < b and \
                    code[k + 1].mn == 'add' and code[k + 1].ops == ['r12', 'r12', 'r11'] and \
                    code[k + 2].base in ('ldr', 'str') and not code[k + 2].cond and code[k + 2].mem == ('r10', 'r12') and \
                    code[k + 2].ops[0] != 'r12' and 'r12' not in self.after[k + 2]:
                off = ST + self.sym[x.ops[1][1:]]
                hi = (off + HI // 2) // HI * HI
                if off - hi == -HI // 2:
                    hi = off            # neither side reaches it
                z = code[k + 2]
                items.append((('req', ('s', hi), hi), None))
                items.append((I(z.mn, [z.ops[0], '[r12, #%d]' % (off - hi)]), ('s', hi)))
                for r in z.wr:
                    ver[r] = ver.get(r, 0) + 1
                k += 3
                continue
            if made:
                # its readers: up to the next write of r12, all plain addressing
                users, ok = [], True
                while j < b:
                    y = code[j]
                    if 'r12' in y.rd:
                        if y.mem and y.mem[0] == 'r12' and (y.mem[1] is None or y.mem[1][0] == '#') and \
                                not (y.kind == 'st' and y.ops[0] == 'r12') and not y.cond and \
                                y.kind in ('ld', 'st', 'ldm', 'stm'):
                            users.append(j)
                        else:
                            ok = False
                            break
                    if 'r12' in y.wr:
                        break
                    j += 1
                else:
                    ok = not busy_end['r12']
                if ok and users:
                    items.append((('req', made[0], made[1]), None))
                    users = set(users)
                    # the readers and what stands between them
                    end = max(users)
                    for u in range(k + 1, end + 1):
                        y = code[u]
                        if u in users:
                            items.append((y, made[0]))
                        else:
                            items.append((y, None))
                        for r in y.wr:
                            ver[r] = ver.get(r, 0) + 1
                    k = end + 1
                    continue
            items.append((x, None))
            for r in x.wr:
                ver[r] = ver.get(r, 0) + 1
            k += 1
        if not any(type(i[0]) is tuple for i in items):
            return code[a:b]
        # when is each address needed next, and when is a register needed for something else
        n = len(items)
        out = []
        hold = {'r12': None, 'lr': None}
        dirty = {}   # register -> made of which key
        # positions where lr or r12 is used by the code itself
        own = {'r12': [], 'lr': []}
        for p, (x, ky) in enumerate(items):
            if type(x) is tuple:
                continue
            for r in ('r12', 'lr'):
                if r in x.wr or (r in x.rd and ky is None) or (r in x.rd and r == 'lr'):
                    own[r].append(p)
        reqs = {}
        for p, (x, ky) in enumerate(items):
            if type(x) is tuple:
                reqs.setdefault(x[1], []).append(p)
        lastuse = {}
        for p, (x, ky) in enumerate(items):
            if ky is not None:
                lastuse[p] = ky

        def next_own(r, p):
            for q in own[r]:
                if q >= p:
                    return q
            return n if busy_end[r] else n + 1

        def last_user(kk, p):
            """last reader of the request at p, before it is asked for again"""
            q, last = p + 1, p
            while q < n:
                x, ky = items[q]
                if type(x) is tuple and x[1] == kk:
                    break
                if ky == kk:
                    last = q
                q += 1
            return last

        def next_req(kk, p):
            for q in reqs.get(kk, ()):
                if q > p:
                    return q
            return n + 5

        def free(r, p, upto):
            # is r not holding a value of the code itself, from p to upto
            if live_own[r]:
                return False
            return next_own(r, p) > upto
        live_own = {'r12': False, 'lr': False}
        # a value of the code itself is alive between its write and its last read
        ownlive = {'r12': [False] * (n + 1), 'lr': [False] * (n + 1)}
        for r in ('r12', 'lr'):
            alive = busy_end[r]
            for p in range(n - 1, -1, -1):
                ownlive[r][p + 1] = alive
                x, ky = items[p]
                if type(x) is tuple:
                    continue
                if r in x.wr and not x.cond:
                    alive = False
                if r in x.rd and not (r == 'r12' and ky is not None):
                    alive = True
            ownlive[r][0] = alive
        place = {}
        for p, (x, ky) in enumerate(items):
            if type(x) is tuple:
                _, kk, what = x
                got = [r for r in ('r12', 'lr') if hold[r] == kk]
                end = last_user(kk, p)
                pick = None
                for r in got:
                    if not any(ownlive[r][p:end + 1]) and next_own(r, p) > end:
                        pick = r
                if pick is None:
                    # r12 first; lr only when r12's address is asked for again sooner
                    cand = [r for r in ('r12', 'lr') if not any(ownlive[r][p:end + 1]) and next_own(r, p) > end]
                    # a register whose address still has readers in this stretch can't go
                    cand = [r for r in cand if not (hold[r] and pending.get(r, -1) > p)]
                    if not cand:
                        return code[a:b]
                    empty = [r for r in cand if hold[r] is None]
                    if empty:
                        pick = empty[0]
                    else:
                        pick = max(cand, key=lambda r: next_req(hold[r], p))
                    if kk[0] == 'a':
                        out.append(I('add', [pick, 'r10', what]))
                    else:
                        out.append(I('add', [pick, 'r10', '#%d' % what]) if what else I('mov', [pick, 'r10']))
                    hold[pick] = kk
                place[kk] = pick
                pending[pick] = end
                continue
            if ky is not None and place[ky] != 'r12':
                x = I(x.mn, [re.sub(r'\br12\b', place[ky], o) if o[0] == '[' or (q == 0 and x.kind in ('ldm', 'stm')) else o
                             for q, o in enumerate(x.ops)])
            out.append(x)
            for r in ('r12', 'lr'):
                if r in x.wr:
                    hold[r] = None
        return out

    def run(self):
        self.tidy()
        for turn in range(4):
            before = sum(type(x) is I for x in self.code)
            self.values(False, True)
            self.tidy()
            self.values(True, False)
            self.hops()
            self.tidy()
            self.dce()
            self.pairs()
            self.into_place()
            self.dce()
            self.tidy()
            if sum(type(x) is I for x in self.code) == before:
                break
        self.addresses()
        self.dce()
        self.tidy()

    def lines(self):
        out = []
        for x in self.code:
            if type(x) is Lab:
                out.append(x.name + ':\n')
            elif type(x) is Raw:
                out.append(x.line)
            else:
                out.append(x.text())
        return out


class Values:
    """What each register holds: a number for each value; info gives the values
    that are a known number, or another value and a known number."""

    def __init__(self, sym):
        self.sym = sym
        self.n = 0
        self.info = {}
        self.keys = {}
        self.reg = {}
        self.since = {}
        self.clock = 0
        self.slots = {}
        self.flags = None
        self.same = {}
        self.diff = set()
        self.open = True
        self.name = {}

    def copy(self):
        c = Values.__new__(Values)
        c.sym, c.n, c.clock, c.flags, c.open = self.sym, self.n, self.clock, self.flags, self.open
        c.name = dict(self.name)
        c.info, c.keys, c.reg = dict(self.info), dict(self.keys), dict(self.reg)
        c.since, c.slots, c.same, c.diff = dict(self.since), dict(self.slots), dict(self.same), set(self.diff)
        return c

    def new(self):
        self.n += 1
        return self.n

    def of(self, r):
        v = self.reg.get(r)
        if v is None:
            v = self.reg[r] = self.new()
            self.since[r] = 0
        return v

    def lin(self, v):
        return self.info.get(v, (v, 0))

    def mk(self, base, k):
        k &= M32
        if base and k == 0:
            return base
        return self.key(('lin', base, k), (base, k))

    def key(self, ky, info=None):
        v = self.keys.get(ky)
        if v is None:
            v = self.keys[ky] = self.new()
            if info:
                self.info[v] = info
        return v

    def const(self, v):
        b, k = self.lin(v)
        return k if b == 0 else None

    def put(self, r, v):
        self.reg[r] = v
        self.clock += 1
        self.since[r] = self.clock

    def equal(self, a, b):
        """True, False or None"""
        if a == b:
            return True
        (ba, ka), (bb, kb) = self.lin(a), self.lin(b)
        if ba == bb:
            return ka == kb
        if (min(a, b), max(a, b)) in self.diff:
            return False
        if (min(a, b), max(a, b)) in self.same:
            return True
        return None

    def answer(self, cond):
        if self.flags is None:
            return None
        a, b = self.flags
        e = self.equal(a, b)
        if e is True:
            return {'eq': True, 'ne': False, 'hs': True, 'lo': False, 'mi': False, 'pl': True, 'hi': False, 'ls': True,
                    'ge': True, 'lt': False, 'gt': False, 'le': True}.get(cond)
        x, y = self.const(a), self.const(b)
        if x is not None and y is not None:
            sx, sy = x - ((x >> 31) << 32), y - ((y >> 31) << 32)
            return {'eq': x == y, 'ne': x != y, 'hs': x >= y, 'lo': x < y, 'hi': x > y, 'ls': x <= y,
                    'ge': sx >= sy, 'lt': sx < sy, 'gt': sx > sy, 'le': sx <= sy}.get(cond)
        if e is False:
            return {'eq': False, 'ne': True}.get(cond)
        return None

    def learn(self, cond):
        if self.flags is None:
            return
        a, b = self.flags
        p = (min(a, b), max(a, b))
        if cond in ('ne', 'lo', 'hi', 'lt', 'gt'):
            self.diff.add(p)
        elif cond == 'eq':
            self.same[p] = 1

    def best(self, r):
        """the register that has held this value longest"""
        v = self.of(r)
        if v == self.of('r11'):
            return 'r11'
        pool = SREG if r in SSET else GPR
        b, t = r, self.since[r]
        for q in pool:
            if q != r and self.reg.get(q) == v and self.since[q] < t and q not in ('r12', 'lr'):
                b, t = q, self.since[q]
        return b

    def holder(self, v, pool, skip):
        for q in pool:
            if q not in skip and q not in ('r12', 'lr') and self.reg.get(q) == v:
                return q
        return None

    def step(self, x, rw):
        base, ops = x.base, x.ops
        if x.kind == 'call':
            for r in list(self.reg):
                if r not in ('r9', 'r10', 'r11', 'sp'):
                    del self.reg[r]
            self.flags = None
            self.slots = {}
            return x
        if x.kind in ('stack', 'ret', 'bkpt'):
            for r in x.wr:
                self.put(r, self.new())
            self.slots = {}
            return x
        if x.cond:
            for r in x.wr:
                if r in ('f', 'ff'):
                    self.flags = None
                    if r == 'ff':
                        self.put('ff', self.new())
                else:
                    self.put(r, self.new())
            return x
        if base in ('vldmia', 'vstmia'):
            # its registers must stay as they stand
            if rw and ops[0] != 'sp':
                b = self.best(ops[0])
                if b != ops[0]:
                    x = I(x.mn, [b, ops[1]])
            for r in x.wr:
                self.put(r, self.new())
            if base == 'vstmia':
                self.slots = {}
            return x

        def g(o):
            return self.best(o) if rw and (o in GSET or o in SSET) else o

        # ---- memory
        if x.kind in ('ld', 'st'):
            b, o = x.mem
            r = ops[0]
            size = LOADS.get(base) or STORES.get(base) or 4
            slot = int(o[1:], 0) if b == 'sp' and o and o[0] == '#' else 0 if b == 'sp' and o is None else None
            nb, no = g(b), o if o is None or o[0] == '#' else g(o)
            if x.kind == 'ld':
                if slot is not None and size == 4 and slot in self.slots:
                    v = self.slots[slot]
                    pool = SREG if r in SSET else GPR
                    if rw:
                        if self.reg.get(r) == v:
                            return None
                        h = self.holder(v, pool, ())
                        if h:
                            self.put(r, v)
                            return I('vmov.f32' if r in SSET else 'mov', [r, h])
                        h = self.holder(v, GPR if r in SSET else SREG, ())
                        if h:
                            self.put(r, v)
                            return I('vmov', [r, h])
                    self.put(r, v)
                    return x
                y = x
                if rw and (nb != b or no != o):
                    y = I(x.mn, [r, '[%s%s]' % (nb, ', ' + no if no else '')])
                v = self.new()
                self.put(r, v)
                if slot is not None and size == 4:
                    self.slots[slot] = v
                return y
            v = self.of(r)
            nr = g(r)
            y = x
            if rw and (nb != b or no != o or nr != r):
                y = I(x.mn, [nr, '[%s%s]' % (nb, ', ' + no if no else '')])
            if slot is not None:
                if size == 4 and self.slots.get(slot) == v:
                    return None if rw else x
                for s in [s for s in self.slots if s < slot + size and slot < s + 4]:
                    del self.slots[s]
                if size == 4:
                    self.slots[slot] = v
            else:
                self.slots = {}
            return y

        # ---- numbers
        if x.kind == 'lit':
            t = ops[1][1:]
            try:
                v = self.mk(0, int(t, 0))
            except ValueError:
                v = self.key(('lit', t))
                self.name[v] = t
            return self.give(x, ops[0], v, rw)
        if base == 'mov':
            if ops[1][0] == '#':
                return self.give(x, ops[0], self.mk(0, int(ops[1][1:], 0)), rw)
            if ops[0] == 'sp' or len(ops) > 2:
                self.put(ops[0], self.new())
                if ops[0] == 'sp':
                    self.slots = {}
                return x
            if ops[1] == 'sp':
                self.put(ops[0], self.of('sp'))
                return x
            v = self.of(ops[1])
            if rw and self.reg.get(ops[0]) == v:
                return None
            s = g(ops[1])
            self.put(ops[0], v)
            if rw:
                c = self.const(v)
                if c is not None and enc(c):
                    return I('mov', [ops[0], '#%d' % c])
                if s != ops[1]:
                    return I('mov', [ops[0], s])
            return x
        if base == 'vmov.f32':
            v = self.of(ops[1])
            if rw and self.reg.get(ops[0]) == v:
                return None
            s = g(ops[1])
            self.put(ops[0], v)
            return I(base, [ops[0], s]) if s != ops[1] else x
        if base == 'vmov':
            v = self.of(ops[1])
            if rw and self.reg.get(ops[0]) == v:
                return None
            s = g(ops[1])
            if rw:
                h = self.holder(v, SREG if ops[0] in SSET else GPR, (ops[0],))
                if h and (ops[0] in SSET or h != 'sp'):
                    self.put(ops[0], v)
                    return I('vmov.f32' if ops[0] in SSET else 'mov', [ops[0], h])
            self.put(ops[0], v)
            return I(base, [ops[0], s]) if s != ops[1] else x
        if base in ('cmp', 'cmn', 'tst'):
            if base != 'cmp' or len(ops) != 2:
                self.flags = None
                return x
            va = self.of(ops[0])
            vb = self.mk(0, int(ops[1][1:], 0)) if ops[1][0] == '#' else self.of(ops[1])
            if rw and self.flags == (va, vb):
                return None
            self.flags = (va, vb)
            if not rw:
                return x
            a, b = g(ops[0]), ops[1]
            if b[0] != '#':
                c = self.const(vb)
                if c is not None and enc(c):
                    b = '#%d' % c
                elif c is not None and enc(-c) and c != 0x80000000:
                    b = '#-%d' % (-c & M32)
                else:
                    b = g(b)
            return I('cmp', [a, b]) if [a, b] != ops else x
        if base == 'vcmp.f32':
            self.put('ff', self.new())
            a, b = g(ops[0]), g(ops[1])
            return I(base, [a, b]) if [a, b] != ops else x
        if base == 'vmrs':
            self.flags = None
            return x
        if base in ('adds', 'subs', 'movs', 'adc', 'sbc', 'sbcs', 'umull', 'mla', 'uxtb16', 'mvn', 'rsb', 'bic') or \
                (base in ALU3 and (len(ops) != 3 or 'sp' in ops)):
            if 'f' in x.wr:
                self.flags = None
            if base == 'mvn' and len(ops) == 2:
                c = (int(ops[1][1:], 0) & M32) if ops[1][0] == '#' else self.const(self.of(ops[1]))
                if c is not None:
                    return self.give(x, ops[0], self.mk(0, ~c), rw)
                s = g(ops[1])
                v = self.key(('mvn', self.of(ops[1])))
                return self.give(I(base, [ops[0], s]), ops[0], v, rw)
            if base == 'add' and ops[0] != 'sp' and len(ops) == 3 and ops[1] == 'sp' and ops[2][0] == '#':
                v = self.mk(self.of('sp'), int(ops[2][1:], 0))
                return self.give(x, ops[0], v, rw)
            w = [r for r in x.wr if r != 'f']
            for r in w:
                self.put(r, self.new())
            if 'sp' in w:
                self.slots = {}
            return x
        if base in ALU3:
            d, a, b = ops
            va = self.of(a)
            vb = self.mk(0, int(b[1:], 0)) if b[0] == '#' else self.of(b)
            ca, cb = self.const(va), self.const(vb)
            v = None
            y = x
            na, nb = g(a), b if b[0] == '#' else g(b)
            sw = False
            if base in ('add', 'and', 'orr', 'eor', 'mul') and ca is not None and cb is None:
                va, vb, ca, cb, na, nb, sw = vb, va, cb, ca, nb, na, True
            if base == 'add':
                if cb is not None:
                    bb, k = self.lin(va)
                    v = self.mk(bb, k + cb)
                elif ca is None:
                    (b1, k1), (b2, k2) = self.lin(va), self.lin(vb)
                    ky = self.key(('sum', min(b1, b2), max(b1, b2)))
                    v = self.mk(ky, k1 + k2)
            elif base == 'sub':
                if cb is not None:
                    bb, k = self.lin(va)
                    v = self.mk(bb, k - cb)
                else:
                    (b1, k1), (b2, k2) = self.lin(va), self.lin(vb)
                    v = self.mk(0, k1 - k2) if b1 == b2 else self.key(('sub', va, vb))
            elif ca is not None and cb is not None:
                if base in ('lsl', 'lsr', 'asr'):
                    s = cb & 0xff
                    if s < 32:
                        sa = ca - ((ca >> 31) << 32)
                        v = self.mk(0, ca << s if base == 'lsl' else ca >> s if base == 'lsr' else sa >> s)
                else:
                    v = self.mk(0, {'and': ca & cb, 'orr': ca | cb, 'eor': ca ^ cb, 'mul': ca * cb}[base])
            if base == 'add' and rw:
                # a symbol's place: r11 is ST everywhere
                bb, k = self.lin(v)
                t = self.name.get(self.reg.get(b if a == 'r11' else a)) if 'r11' in (a, b) else None
                if t and t.startswith('__gk_symoff_'):
                    if t not in self.sym:
                        return self.give(I('ldr', [d, '=%s+0x%x' % (t, ST)]), d, v, rw)
                    bb, k = self.of('r11'), self.sym[t]
                if bb == self.of('r11') and k and d != 'r12':
                    y = I('add', [d, 'r11', '#%d' % k]) if enc(k) else I('ldr', [d, '=0x%x' % (ST + k & M32)])
                    return self.give(y, d, v, rw)
            if v is None:
                if base in ('and', 'orr', 'eor', 'mul'):
                    v = self.key((base, min(va, vb), max(va, vb)))
                else:
                    v = self.key((base, va, vb))
            if rw:
                if cb is not None and base != 'mul':
                    if base in ('add', 'sub'):
                        k = cb if base == 'add' else -cb & M32
                        if k == 0:
                            y = I('mov', [d, na])
                        elif enc(k):
                            y = I('add', [d, na, '#%d' % k])
                        elif enc(-k):
                            y = I('sub', [d, na, '#%d' % (-k & M32)])
                        elif [d, na, nb] != ops:
                            y = I(base, [d, na, nb])
                    elif base in ('lsl', 'lsr', 'asr'):
                        if cb == 0:
                            y = I('mov', [d, na])
                        elif cb < 32:
                            y = I(base, [d, na, '#%d' % cb])
                    elif enc(cb):
                        y = I(base, [d, na, '#%d' % cb])
                    elif base == 'and' and enc(~cb):
                        y = I('bic', [d, na, '#%d' % (~cb & M32)])
                    elif [d, na, nb] != ops:
                        y = I(base, [d, na, nb])
                elif base == 'mul':
                    if cb is not None and cb and cb & (cb - 1) == 0:
                        s = cb.bit_length() - 1
                        y = I('lsl', [d, na, '#%d' % s]) if s else I('mov', [d, na])
                    elif not sw:
                        p = [d, na, nb]
                        if p[0] == p[1]:       # ARMv5 and older wanted them apart; keep what stood there
                            p = [d, nb, na] if nb != d else ops
                        if p != ops:
                            y = I('mul', p)
                elif [d, na, nb] != ops and not sw:
                    y = I(base, [d, na, nb])
            return self.give(y, d, v, rw)
        if base in VF3 or base in VF2:
            srcs = [g(o) for o in ops[1:]]
            vs = [self.of(o) for o in ops[1:]]
            v = self.key((base,) + tuple(vs))
            y = I(base, [ops[0]] + srcs) if srcs != ops[1:] else x
            return self.give(y, ops[0], v, rw)
        raise Unknown(x.mn)

    def give(self, x, d, v, rw):
        if not rw:
            self.put(d, v)
            return x
        if self.reg.get(d) == v:
            return None
        pool = SREG if d in SSET else GPR
        h = self.holder(v, pool, (d,))
        if h and x.mn != 'mov':
            self.put(d, v)
            return I('vmov.f32' if d in SSET else 'mov', [d, h])
        c = self.const(v)
        self.put(d, v)
        if c is not None and d in GSET and not (x.kind == 'lit' or x.mn == 'mov'):
            return I('mov', [d, '#%d' % c]) if enc(c) else I('ldr', [d, '=0x%x' % c])
        return x


pending = {}


def one(job):
    name, body, sym, uid = job
    try:
        f = Fn(name, body, sym, uid)
        pending.clear()
        f.run()
        return f.lines(), None
    except Unknown as e:
        return body, str(e)


def numbers(src):
    """Static data that is one number and that the code only ever reads as
    `ldr r12, =name; vldr sN, [r12]`: name -> '=number'. (Level files have
    `add r12, r12, r10` in between.)"""
    val, out, bad = {}, {}, set()
    name = None
    ref = re.compile(r'\bgk_static_\d+\b')
    for k, ln in enumerate(src):
        if ln[0] not in '\t.\n':
            m = re.match(r'^(gk_static_\d+):$', ln.rstrip())
            name = m.group(1) if m else None
            if name:
                val[name] = []
        elif ln.startswith('\t.word'):
            w = ln.split(None, 1)[1].strip()
            if name:
                val[name].append(w)
            bad.update(ref.findall(w))
        elif 'gk_static_' in ln and not ln.startswith(('\t.global', '\t.type', '\t.size')):
            m = re.match(r'^\tldr r12, =(gk_static_\d+)$', ln.rstrip())
            j = k + 1
            while src[j].startswith('.L') or src[j].strip() in ('nop', ''):
                j += 1
            if src[j].rstrip() == '\tadd r12, r12, r10':     # a level file's: from r10
                j += 1
                while src[j].startswith('.L') or src[j].strip() in ('nop', ''):
                    j += 1
            if not m or not re.match(r'^\tvldr s\d+, \[r12\]$', src[j].rstrip()):
                bad.update(ref.findall(ln))
        elif ln.strip() and ln.split()[0] not in ('.balign', '.global') and ln[0] == '\t' and ln[1] == '.':
            if name and val.get(name) is not None and ln.split()[0] in ('.byte', '.short', '.hword', '.ascii', '.asciz', '.space', '.zero', '.skip', '.long', '.quad'):
                bad.add(name)
    for n, w in val.items():
        if n not in bad and len(w) == 1 and re.match(r'^0x[0-9a-f]+$', w[0]):
            out[n] = '=' + w[0]
    return out


def shorten(src, jobs=1):
    """lines -> lines"""
    sym = {}
    for ln in src:
        if ln.startswith('\t.set __gk_symoff_'):
            a, b = ln.split(None, 1)[1].split(',')
            sym[a.strip()] = int(b, 0)
    sym.update(numbers(src))
    out, k, n = [], 0, len(src)
    stats = {'functions': 0, 'left': {}, 'before': 0, 'after': 0}
    types = set()
    for ln in src:
        if ln.startswith('\t.type ') and ln.rstrip().endswith('%function'):
            types.add(ln.split()[1].rstrip(','))
    todo = []

    def count(lines):
        return sum(1 for b in lines if b[0] == '\t' and b.strip() and b.strip()[0] not in '.@')
    while k < n:
        ln = src[k]
        out.append(ln)
        k += 1
        if ln[0] not in '.\t\n @' and ln.rstrip().endswith(':') and ln.rstrip()[:-1] in types:
            j = k
            while j < n and not src[j].startswith('\t.size'):
                j += 1
            body, tail = src[k:j], []
            # the pool behind the last instruction stays where it is
            while body and body[-1].strip() in ('.ltorg', ''):
                tail.insert(0, body.pop())
            todo.append((ln.rstrip()[:-1], body, sym, len(todo) + 1))
            out.append(len(todo) - 1)
            out += tail
            k = j
    if jobs > 1:
        import multiprocessing
        with multiprocessing.Pool(jobs) as p:
            done = p.map(one, todo, 16)
    else:
        done = [one(t) for t in todo]
    for (name, body, _, _), (new, why) in zip(todo, done):
        stats['functions'] += 1
        stats['before'] += count(body)
        stats['after'] += count(new)
        if why:
            stats['left'].setdefault(why, []).append(name)
    res = []
    for x in out:
        if type(x) is int:
            res += done[x][0]
        else:
            res.append(x)
    return res, stats


def main():
    args = sys.argv[1:]
    keep = args[:1] == ['--keep']
    if len(args) != 2 + keep:
        sys.exit(__doc__)
    path, dst = args[-2:]
    data = open(path, 'rb').read()
    # from which file, by which version of this tool
    mark = '@ steps that do nothing taken out (shorten_slice.py %s) from %s\n' % (
        hashlib.sha256(open(os.path.abspath(__file__), 'rb').read()).hexdigest()[:16], hashlib.sha256(data).hexdigest()[:16])
    if keep and os.path.exists(dst):
        with open(dst) as f:
            if mark in [f.readline() for _ in range(4)]:
                return
    src = data.decode().replace('\r\n', '\n').splitlines(True)
    out, st = shorten(src, os.cpu_count() or 1)
    out.insert(1, mark)
    with open(dst + '.new', 'w', newline='\n') as f:
        f.writelines(out)
    os.replace(dst + '.new', dst)
    print('%d functions, %d left as they were: %d instructions, now %d (%.1f%% fewer)' %
          (st['functions'], sum(map(len, st['left'].values())), st['before'], st['after'],
           100 - 100.0 * st['after'] / max(st['before'], 1)))
    for why, names in sorted(st['left'].items(), key=lambda t: -len(t[1]))[:20]:
        print('  left (%s): %s%s' % (why, ', '.join(names[:3]), ' and %d more' % (len(names) - 3) if len(names) > 3 else ''))


if __name__ == '__main__':
    main()
