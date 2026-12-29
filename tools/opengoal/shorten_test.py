#!/usr/bin/env python3
"""Runs every function of the game code before and after shorten_slice.py and
compares what it does. Needs arm-none-eabi binutils and the Python package
unicorn (an ARM processor in software); no game data and no console.

    shorten_test.py BEFORE.s AFTER.s [seeds] [jobs] [name part]

Both are put at the same addresses, function by function. Each function is
started at its beginning and at every place in it that a jump goes to, with
made-up registers and memory, so nearly all of the code is reached. Compared:
every read and write of memory in order (address, size, value), every call with
r0-r11, s0-s31, sp and the function's stack, and at the end what the caller
gets back. A call gives made-up results and changes some of the stack.
"""
import bisect, collections, concurrent.futures, ctypes, mmap, os, random, re, struct, subprocess, sys, tempfile
import unicorn as U
from unicorn import arm_const as A

EE, EESZ = 0x20000000, 0x2000000
STACK, STSZ = 0x60000000, 0x40000
TEXT = 0x70000000
R11 = 0x1000
BIG = 0x1000000
BACK = int(os.environ.get("BACK", 1))
RREG = [getattr(A, 'UC_ARM_REG_R%d' % i) for i in range(13)]
SR = [getattr(A, 'UC_ARM_REG_S%d' % i) for i in range(32)]
SP, LR, PC, CPSR = A.UC_ARM_REG_SP, A.UC_ARM_REG_LR, A.UC_ARM_REG_PC, A.UC_ARM_REG_CPSR


FLOATS = [0.0]


def word(r):
    q = r.random()
    if q < FLOATS[0]:       # some seeds: mostly numbers a level is made of
        return struct.unpack('<I', struct.pack('<f', r.choice((r.uniform(-2, 2), r.uniform(-9999, 9999), r.uniform(-1e6, 1e6)))))[0]
    q = r.random()
    if q < .22:
        return R11
    if q < .30:
        return R11 + 8
    if q < .55:
        return r.randrange(0, 12)
    if q < .60:
        return (-r.randrange(1, 40)) & 0xffffffff
    if q < .85:
        return r.randrange(0x100, EESZ >> 4) * 16 + r.choice((0, 0, 4, 2))
    if q < .95:
        return struct.unpack('<I', struct.pack('<f', r.choice((0., 1., -1., .5, r.uniform(-9, 9), r.uniform(-9999, 9999)))))[0]
    return r.getrandbits(32)


def build(path, d, tag, place):
    """assemble; place: function -> offset, or None to use the file's own"""
    src = open(path).read()
    src = re.sub(r'\.Lgk', 'Lgk', src)
    if place is not None:
        parts = []
        for ln in src.splitlines(True):
            if ln[0] == 'g' and ln.rstrip()[:-1] in place:
                parts.append('\t.org 0x%x\n' % place[ln.rstrip()[:-1]])
            parts.append(ln)
        src = ''.join(parts)
    s, o = d + '/%s.s' % tag, d + '/%s.o' % tag
    open(s, 'w').write(src)
    subprocess.check_call(['arm-none-eabi-as', '-o', o, s])
    return o


def nm(f):
    out = {}
    for ln in subprocess.check_output(['arm-none-eabi-nm', f], text=True).splitlines():
        p = ln.split()
        if len(p) == 3:
            out[p[2]] = (int(p[0], 16), p[1])
    return out


def link(o, d, tag, und, level):
    ld = d + '/l.ld'
    open(ld, 'w').write('SECTIONS { .text 0x%x : { *(.text) } .data 0x%x : { *(.data) *(.bss) } }\n' %
                        (TEXT, TEXT + BIG - (EE if level else 0)) +     # a level file adds r10 to it
                       
                        ''.join('%s = 0x%x;\n' % (u, 0x78000000 + 16 * i) for i, u in enumerate(und)))
    e = d + '/%s.elf' % tag
    subprocess.check_call(['arm-none-eabi-ld', '-T', ld, '-o', e, o], stderr=subprocess.DEVNULL)
    b = []
    for sec in ('.text', '.data'):
        subprocess.check_call(['arm-none-eabi-objcopy', '-O', 'binary', '-j', sec, e, d + '/x.bin'])
        b.append(bytearray(open(d + '/x.bin', 'rb').read()))
    return e, b


SVC = 0xEF000000


def calls(elf, text):
    """turn every call into a stop"""
    kinds, pool, stack = {}, set(), set()
    for ln in subprocess.check_output(['arm-none-eabi-objdump', '-d', '-j', '.text', elf], text=True).splitlines():
        m = re.match(r'^\s*([0-9a-f]+):\t[0-9a-f]{8} \t\.word', ln)
        if m:
            pool.add(int(m.group(1), 16))
        elif re.search(r'\bsp\b|\t(v?push|v?pop)\t', ln):
            stack.add(int(ln.split(':')[0], 16))
        m = re.match(r'^\s*([0-9a-f]+):\t([0-9a-f]{8}) \t(blx|bl)\t(\S+)(?: <([^>]*)>)?', ln)
        if m:
            a = int(m.group(1), 16)
            kinds[a] = 'r12' if m.group(3) == 'blx' else m.group(5)
            struct.pack_into('<I', text, a - TEXT, SVC)
    return kinds, pool, stack


class Machine:
    def __init__(self, text, data, kinds):
        self.kinds, self.pool, self.bysp = kinds
        self.data = bytes(data) + bytes(-len(data) % 4096 or (0 if data else 4096))
        u = self.u = U.Uc(U.UC_ARCH_ARM, U.UC_MODE_ARM)
        u.ctl_set_cpu_model(A.UC_CPU_ARM_1176)
        t = bytes(text) + bytes(-len(text) % 4096)
        u.mem_map(TEXT, len(t), U.UC_PROT_READ | U.UC_PROT_EXEC)
        u.mem_write(TEXT, t)
        u.mem_map(TEXT + 0x1000000, len(self.data), 3)
        u.mem_write(TEXT + 0x1000000, self.data)
        u.mem_map(EE, EESZ, 3)
        u.mem_map(STACK, STSZ, 3)
        # every other address: the same 16 MB again and again
        self.rest = mmap.mmap(-1, BIG)
        p = ctypes.addressof(ctypes.c_char.from_buffer(self.rest))
        taken = [(EE, EESZ), (STACK, BIG), (TEXT, BIG * 2)]
        for a in range(0, 1 << 32, BIG):
            if not any(b <= a < b + n for b, n in taken):
                u.mem_map_ptr(a, BIG, 3, p)
        # let it use the floating point unit
        u.reg_write(A.UC_ARM_REG_C1_C0_2, u.reg_read(A.UC_ARM_REG_C1_C0_2) | (0xf << 20))
        u.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
        self.dirty = set()
        u.hook_add(U.UC_HOOK_MEM_WRITE, self.wr)
        u.hook_add(U.UC_HOOK_MEM_READ, self.rdm)
        u.hook_add(U.UC_HOOK_INTR, self.intr)
        self.steps = self.strays = 0
        self.blocks = set()
        u.hook_add(U.UC_HOOK_BLOCK, self.block)

    def fill(self, pool, stack):
        self.page = pool
        self.ee = b''.join(pool[(i * 7919 + (i >> 5)) % len(pool)] for i in range(EESZ >> 12))
        self.st = stack
        self.u.mem_write(EE, self.ee)
        self.rest[:] = self.ee[:BIG]
        self.u.mem_write(STACK, self.st)

    def block(self, u, a, size, _):
        self.steps += size >> 2
        self.blocks.add((a, size))

    def wr(self, u, acc, a, size, v, _):
        self.dirty.add(a >> 12)
        self.dirty.add((a + size - 1) >> 12)
        if self.private and STACK <= a < STACK + STSZ and u.reg_read(PC) not in self.bysp:
            return self.stray()
        if not STACK <= a < STACK + STSZ:
            self.ev.append(('w', a, size, v & ((1 << 8 * size) - 1)))
            if len(self.ev) > self.cap:
                u.emu_stop()

    def stray(self):
        """a made-up address that happens to lie in the function's code or in a
        frame it never gives away: the run says nothing from here on"""
        self.cap = len(self.ev) - 1
        self.strays += 1
        self.u.emu_stop()

    def rdm(self, u, acc, a, size, v, _):
        # a literal pool is part of the function; any other code read as if it
        # were data ends the run, since code is what differs
        if TEXT <= a < TEXT + 0x1000000 and a not in self.words:
            return self.stray()
        if self.private and STACK <= a < STACK + STSZ and u.reg_read(PC) not in self.bysp:
            return self.stray()
        # numbers from the static data may come with the code instead
        if not STACK <= a < STACK + STSZ and not TEXT <= a < TEXT + BIG * 2:
            self.ev.append(('r', a, size))
            if len(self.ev) > self.cap:
                u.emu_stop()

    def state(self):
        u = self.u
        sp = u.reg_read(SP)
        # a frame no address is ever taken of is private: what the function
        # reads from it shows in the registers
        n = 0 if self.private else max(0, min(self.sp0 + 64 - sp, 0x8000))
        try:
            st = bytes(u.mem_read(sp, n))
        except U.UcError:
            st = b''
        return (tuple(u.reg_read(r) for r in RREG[:12]), sp, tuple(u.reg_read(r) for r in SR), st)

    def intr(self, u, no, _):
        pc = u.reg_read(PC)
        k = self.kinds.get(pc - 4) or self.kinds.get(pc)
        if k is None:
            self.ev.append(('stop', no) + self.state())
            u.emu_stop()
            return
        self.ev.append(('call', k, u.reg_read(A.UC_ARM_REG_R12) if k == 'r12' else 0) + self.state())
        r = random.Random(self.seed * 1000003 + self.ncall)
        self.ncall += 1
        for i in (0, 1, 2, 3, 12):
            u.reg_write(RREG[i], word(r))
        u.reg_write(LR, r.getrandbits(32))
        for i in range(16):
            u.reg_write(SR[i], word(r))
        sp = u.reg_read(SP)
        for i in range(3):
            a = sp + 4 * r.randrange(0, 24)
            if a + 40 < self.sp0:
                u.mem_write(a, struct.pack('<I', word(r)))
                self.dirty.add(a >> 12)
        if len(self.ev) > self.cap:
            u.emu_stop()

    def go(self, pc, regs, seed, cap, inside):
        u = self.u
        self.ev, self.cap, self.seed, self.ncall = [], cap, seed, 0
        g, f, cp, spv = regs
        u.reg_write(CPSR, 0x10 | cp << 28)
        for i in range(13):
            u.reg_write(RREG[i], g[i])
        u.reg_write(LR, g[13])
        for i in range(32):
            u.reg_write(SR[i], f[i])
        u.reg_write(SP, spv)
        self.sp0 = spv + (inside and 0x400)
        end = 'full'
        try:
            u.emu_start(pc, 0xfffffff0, 0, 3000)
        except U.UcError as e:
            end = 'left' if e.errno in (U.UC_ERR_FETCH_UNMAPPED, U.UC_ERR_FETCH_PROT) else 'error %d' % e.errno
        if u.reg_read(PC) & ~1 == 0xfffffff0:
            end = 'left'
        if len(self.ev) > cap:
            end = 'full'
        if end == 'left':
            s = self.state()
            self.ev.append(('ret', s[0][0], s[0][1], s[0][4:], s[1], s[2][:4], s[2][16:]))
        elif end != 'full' :
            self.ev.append((end,))
        ev = self.ev
        for p in self.dirty:
            a = p << 12
            if EE <= a < EE + EESZ:
                u.mem_write(a, self.ee[a - EE:a - EE + 4096])
            elif STACK <= a < STACK + STSZ:
                u.mem_write(a, self.st[a - STACK:a - STACK + 4096])
            elif TEXT + 0x1000000 <= a < TEXT + 0x1000000 + len(self.data):
                u.mem_write(a, self.data[a - TEXT - 0x1000000:a - TEXT - 0x1000000 + 4096])
            else:
                a &= BIG - 1
                self.rest[a:a + 4096] = self.ee[a:a + 4096]
        self.dirty.clear()
        return ev, end


def work(a):
    names, seeds, d = a
    import pickle
    A0, B0, sa, sb, labels, private = pickle.load(open(d + '/both.pkl', 'rb'))
    starts = sorted(v for n, v in sa.items() if not n.startswith('Lgk') and v < TEXT + 0x1000000) + [TEXT + 0x1000000]
    ma, mb = Machine(*A0), Machine(*B0)
    bad, runs, events, nret = [], 0, 0, 0
    steps = [0, 0]
    for seed in seeds:
        r = random.Random(seed)
        FLOATS[0] = (0, .75, .3)[seed % 3]
        pool = [b''.join(struct.pack('<I', word(r)) for _ in range(1024)) for _ in range(61)]
        stack = b''.join(r.choice(pool) for _ in range(STSZ >> 12))
        ma.fill(pool, stack)
        mb.fill(pool, stack)
        for name in names:
            ma.private = mb.private = name in private
            own = range(sa[name], starts[bisect.bisect_right(starts, sa[name])], 4)
            ma.words, mb.words = ma.pool.intersection(own), mb.pool.intersection(own)
            for lab in [name] + labels.get(name, []):
                q = random.Random('%s %s %d' % (name, lab, seed))
                g = [word(q) for _ in range(14)]
                g[9], g[10], g[11] = q.randrange(0x1000, EESZ >> 5) * 16 + 4, EE, R11
                if q.random() < .5:      # pointers more often
                    for i in range(9):
                        if q.random() < .5:
                            g[i] = q.randrange(0x1000, EESZ >> 5) * 16 + q.choice((0, 4))
                if lab == name:
                    g[13] = 0xfffffff0
                regs = (g, [word(q) for _ in range(32)], q.randrange(16), STACK + 0x20000)
                ma.steps = mb.steps = 0
                ea, xa = ma.go(sa[lab], regs, seed, 160, lab != name)
                eb, xb = mb.go(sb[lab], regs, seed, 160, lab != name)
                runs += 1
                n = min(len(ea), len(eb))
                events += n
                nret += xa == 'left'
                if xa == xb == 'left' and len(ea) == len(eb):
                    steps[0] += ma.steps
                    steps[1] += mb.steps
                same = ea[:n] == eb[:n] and (len(ea) == len(eb) or 'full' in (xa, xb))
                if not same:
                    k = next((i for i in range(n) if ea[i] != eb[i]), n)
                    bad.append((name, lab, seed, k, xa, xb, ea[max(0, k - BACK):k + 1], eb[max(0, k - BACK):k + 1]))
    seen = set()
    for a, n in mb.blocks:
        seen.update(range(a, a + n, 4))
    return bad, runs, events, nret, steps + [ma.strays], len(seen)


def short(e):
    out = []
    for x in e:
        if x[0] == 'call':
            out.append(('call', x[1], hex(x[2]), [hex(v) for v in x[3]], hex(x[4]), hash(x[5]) & 0xffff, hash(x[6]) & 0xffff))
        else:
            out.append(tuple(hex(v) if type(v) is int else v for v in x))
    return out


def main():
    before, after = sys.argv[1:3]
    nseed = int(sys.argv[3]) if len(sys.argv) > 3 else 4
    jobs = int(sys.argv[4]) if len(sys.argv) > 4 else os.cpu_count()
    part = sys.argv[5] if len(sys.argv) > 5 else ''
    with tempfile.TemporaryDirectory() as d:
        oa = build(before, d, 'a', None)
        na = nm(oa)
        fns = sorted((v[0], n) for n, v in na.items() if v[1] in 'tT' and not n.startswith('Lgk') and n[0] != '$')
        # a little room behind each, should one have grown
        place = {n: v + 64 * i for i, (v, n) in enumerate(fns)}
        oa = build(before, d, 'a', place)
        ob = build(after, d, 'b', place)
        und = [ln.split()[-1] for ln in subprocess.check_output(['arm-none-eabi-nm', '-u', oa], text=True).splitlines()]
        level = re.search(r'=gk_static_\d+\n(\.L\w+:\n)*\tadd r12, r12, r10\n', open(before).read()) is not None
        ea, ba = link(oa, d, 'a', und, level)
        eb, bb = link(ob, d, 'b', und, level)
        assert ba[1] == bb[1], 'the data differs'
        ka, kb = calls(ea, ba[0]), calls(eb, bb[0])
        sa = {n: v[0] for n, v in nm(ea).items()}
        sb = {n: v[0] for n, v in nm(eb).items()}
        labels = collections.defaultdict(list)
        # which function a label is in
        name = None
        for ln in open(before):
            t = ln.rstrip()
            if t.endswith(':'):
                t = t[:-1].replace('.Lgk', 'Lgk')
                if t in sa and not t.startswith('Lgk'):
                    name = t
                elif t in sb and t in sa and name:
                    labels[name].append(t)
        private = set(n for v, n in fns)
        for ln in open(after):
            t = ln.rstrip()
            if t.endswith(':') and t[:-1] in place:
                name = t[:-1]
            if '\t' == ln[0] and re.search(r'\bsp\b', t) and not re.match(
                    r'^\t((push|pop|vpush|vpop) |(add|sub) sp, sp, #|v?(ldr|str)[a-z]* \w+, \[sp(, #\d+)?\]|v(ldm|stm)ia sp, )', t):
                private.discard(name)
        import pickle
        pickle.dump(((ba[0], ba[1], ka), (bb[0], bb[1], kb), sa, sb, dict(labels), private), open(d + '/both.pkl', 'wb'))
        names = [n for v, n in fns if part in n]
        random.Random(1).shuffle(names)
        cut = [names[i::jobs * 4] for i in range(jobs * 4)]
        bad, runs, events, nret, steps, seen = [], 0, 0, 0, [0, 0, 0], 0
        todo = [(c, range(1, nseed + 1), d) for c in cut if c]
        # a crashed worker is an error here, where multiprocessing.Pool would wait for ever
        with concurrent.futures.ProcessPoolExecutor(jobs) as p:
            for b, r, e, t, c, h in (p.map(work, todo) if jobs > 1 else map(work, todo)):
                bad += b
                runs, events, nret, seen = runs + r, events + e, nret + t, seen + h
                steps = [p + q for p, q in zip(steps, c)]
        print('%d functions, %d starts, %d runs, %d reads, writes and calls the same, %d runs to the end; %d differ in %d functions' %
              (len(names), sum(len(labels.get(n, [])) + 1 for n in names), runs, events, nret, len(bad), len({b[0] for b in bad})))
        print('instructions run by the runs that came to the end: %d before, %d after (%.1f%% fewer); %d instructions of the new code reached; %d runs cut short by a stray address' %
              (steps[0], steps[1], 100 - 100. * steps[1] / max(1, steps[0]), seen, steps[2]))
        for b in sorted(bad, key=lambda b: (b[0], b[3]))[:int(os.environ.get('SHOW', 6))]:
            print(b[:6], '\n  before', short(b[6]), '\n  after ', short(b[7]))
        print('RESULT:', 'FAIL' if bad else 'ALL PASS')
        sys.exit(bool(bad))


if __name__ == '__main__':
    main()
