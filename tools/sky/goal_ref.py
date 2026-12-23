#!/usr/bin/env python3
"""Runs the game's own source of render-sky-tng and close-sky-buffer
(goal_src/jak1/engine/gfx/sky/sky-tng.gc of a jak-project checkout) in a
small interpreter of the GOAL those two functions use, and prints every call
and every byte they put in the DMA buffer. sky_tng_test.c prints the same for
the port's C version. Bitfield layouts and enums are read from the game's
gs.gc and dma-h.gc, not written here."""
import re, sys
G = sys.argv[1] + '/goal_src/jak1/engine/'

def read(path):
    text = re.sub(r'#\|.*?\|#', ' ', open(path).read(), flags=re.S)
    toks = re.findall(r'"(?:\\.|[^"\\])*"|;[^\n]*|[()\']|[^\s()\'";]+', text)
    out, stack = [], []
    cur = out
    quote = 0
    for t in toks:
        if t[0] == ';': continue
        if t == "'": continue          # quotes carry no meaning here
        if t == '(':
            stack.append(cur); new = []; cur.append(new); cur = new
        elif t == ')': cur = stack.pop()
        else: cur.append(t)
    return out

def num(t):
    if re.fullmatch(r'-?\d+', t): return int(t)
    m = re.fullmatch(r'#x([0-9a-fA-F]+)', t)
    if m: return int(m.group(1), 16)
    m = re.fullmatch(r'#b([01]+)', t)
    return int(m.group(1), 2) if m else None

bits, enums, consts, etype = {}, {}, {}, {}
SIZE = {'uint8': 8, 'int8': 8, 'uint16': 16, 'int16': 16, 'uint32': 32, 'int32': 32, 'uint64': 64, 'int64': 64}
for f in ('gfx/hw/gs.gc', 'dma/dma-h.gc'):
    for form in read(G + f):
        if form[0] == 'defenum':
            e, nxt = {}, 0
            for x in form[2:]:
                if isinstance(x, list):
                    if len(x) > 1: nxt = num(x[1])
                    e[x[0]] = nxt; nxt += 1
            if ':copy-entries' in form: e = dict(enums[form[form.index(':copy-entries') + 1]], **e)
            enums[form[1]] = e
            etype[form[1]] = form[form.index(':type') + 1]
        elif form[0] == 'deftype' and form[2] in (['uint64'], ['uint32'], ['uint128']):
            bits[form[1]] = {x[0]: (num(x[x.index(':offset') + 1]) if ':offset' in x else 0,
                                    num(x[x.index(':size') + 1]) if ':size' in x else SIZE.get(x[1], 64))
                             for x in form[3] if isinstance(x, list)}
        elif form[0] == 'defconstant': consts[form[1]] = form[2]

# where things are in the port's memory (a basic's fields are 4 less than
# in the type definition); (offset, type, inline?)
FIELDS = {
    'dma-buffer': {'base': (4, 'pointer', 0)},
    'dma-packet': {'dma': (0, 'uint64', 0), 'vif0': (8, 'uint32', 0), 'vif1': (12, 'uint32', 0)},
    'gs-gif-tag': {'tag': (0, 'uint64', 0), 'regs': (8, 'uint64', 0), 'qword': (0, 'qword', 1)},
    'sky-tng-data': {'giftag-base': (12, 'gs-gif-tag', 1), 'giftag-roof': (28, 'gs-gif-tag', 1),
                     'off-s-0': (112, 'uint16', 0), 'off-t-0': (114, 'uint16', 0),
                     'off-s-1': (116, 'uint16', 0), 'off-t-1': (118, 'uint16', 0)},
    'display': {'on-screen': (556, 'int32', 0), 'frames': (564, ['inline-array', 'virtual-frame'], 1)},
    'virtual-frame': {'frame': (16, 'display-frame', 0)},
    'display-frame': {'global-buf': (36, 'dma-buffer', 0), 'bucket-group': (40, 'pointer', 0)},
}
STRIDE = {'virtual-frame': 32, 'sky-vertex': 48}
BYTES = {'uint16': 2, 'int32': 4, 'uint32': 4, 'uint64': 8, 'int64': 8, 'int128': 16, 'pointer': 4}
F = 0x1000   # #f, the symbol table

class Mem:
    def __init__(s): s.b = {}
    def get(s, a, n): return sum(s.b.get(a + i, 0xCD) << (8 * i) for i in range(n))
    def put(s, a, n, v):
        for i in range(n): s.b[a + i] = (v >> (8 * i)) & 255

def size_of(t):
    t = etype.get(t, t)
    return BYTES.get(t, 8 if t in bits and t != 'vif-tag' else 4)

class Run:
    def __init__(s, mem, syms, funcs, log):
        s.m, s.syms, s.funcs, s.log = mem, syms, funcs, log
    def place(s, path, env):
        """address, type of (-> a b c) without loading the last step"""
        v, t = s.ev(path[0], env)
        if len(path) == 1:
            assert t[0] == 'pointer'
            return v, t[1]
        loaded = True
        for i, k in enumerate(path[1:]):
            if not loaded:                      # follow the reference before
                v = s.m.get(v, 4); loaded = True
            if isinstance(t, list):
                idx = s.ev(k, env)[0]
                if t[0] == 'inline-array': v, t = v + STRIDE[t[1]] * idx, t[1]
                else: v, t, loaded = v + size_of(t[1]) * idx, t[1], False
            else:
                off, ft, inl = FIELDS[t][k]
                v, t, loaded = v + off, ft, bool(inl)
        s.is_value = not loaded
        return v, t
    def ev(s, x, env):
        if not isinstance(x, list):
            n = num(x)
            if n is not None: return n, 'int'
            if x == '#f': return F, 'symbol'
            if x == '#t': return F + 8, 'symbol'
            if x in env: return env[x]
            if x in consts: return s.ev(consts[x], env)
            return s.syms[x]
        op = x[0]
        if op in ('let', 'let*'):
            new = dict(env) if op == 'let' else env.copy()
            for name, val in x[1]: new[name] = s.ev(val, env if op == 'let' else new)
            # assignments inside reach outer variables of the same name
            r = s.body(x[2:], new)
            for k in env:
                if k not in [b[0] for b in x[1]]: env[k] = new[k]
            return r
        if op == 'rlet': return s.body(x[2:], env)
        if op in ('local-vars', 'nop!', 'none'): return 0, 'none'
        if op == 'when': return s.body(x[2:], env) if s.true(x[1], env) else (F, 'symbol')
        if op == 'if': return s.ev(x[2], env) if s.true(x[1], env) else (F, 'symbol')
        if op == 'nonzero?': return (F + 8 if s.ev(x[1], env)[0] else F), 'symbol'
        if op == 'dotimes':
            for i in range(num(x[1][1])): env[x[1][0]] = (i, 'int'); s.body(x[2:], env)
            return 0, 'none'
        if op == 'the-as': return s.ev(x[2], env)[0], x[1]
        if op == 'the': return s.ev(x[2], env)[0], x[1]
        if op == '->':
            a, t = s.place(x[1:], env)
            if len(x) > 2 and not s.is_value: return a, t      # inline: the address itself
            return s.m.get(a, size_of(t)), t
        if op == '&->': return s.place(x[1:], env)[0], 'pointer'
        if op in ('+', '-', '*', '/', '&+', '&-'):
            v = [s.ev(k, env) for k in x[1:]]
            a, b = v[0][0], v[1][0]
            q = {'+': a + b, '&+': a + b, '-': a - b, '&-': a - b, '*': a * b}
            if op == '/': return abs(a) // b * (1 if a >= 0 else -1), 'int'
            return q[op], v[0][1]
        if op in ('&+!', '+!'): return s.set(x[1], s.ev(x[1], env)[0] + s.ev(x[2], env)[0], env)
        if op == 'set!': return s.set(x[1], s.ev(x[2], env)[0], env, s.last)
        if op == 'log2': return s.ev(x[1], env)[0].bit_length() - 1, 'int'
        if op == 'new':
            v = 0
            for k, val in zip(x[3::2], x[4::2]):
                off, n = bits[x[2]][k[1:]]
                f = s.ev(val, env)[0]
                assert 0 <= f < 1 << n, (x[2], k)
                v |= f << off
            return v, x[2]
        if op in enums: return enums[op][x[1]], 'int'
        if op == 'let-none': return 0, 'none'
        args = [s.ev(k, env)[0] for k in x[1:]]
        return s.call(op, args), 'int'
    last = None
    def true(s, x, env): return s.ev(x, env)[0] != F
    def body(s, forms, env):
        r = (0, 'none')
        for f in forms: r = s.ev(f, env)
        return r
    def set(s, where, v, env, _=None):
        if isinstance(where, list):
            a, t = s.place(where[1:], env)
            s.m.put(a, size_of(t), v & ((1 << 8 * size_of(t)) - 1))
        else: env[where] = (v, env[where][1])
        return v, 'int'
    def call(s, name, a):
        s.log.append(name + ' ' + ' '.join('%x' % (k & 0xffffffff) for k in a))
        if name in s.funcs:
            f = s.funcs[name]
            s.log.pop()
            s.body(f[1], {p[0]: (v, p[1]) for p, v in zip(f[0], a)})
        elif name in ('render-sky-tri', 'render-sky-quad'):
            # stand-in: some quadwords that depend on the polygon
            base, n = s.m.get(a[1] + 4, 4), 1 + a[0] // 48 % 5
            for i in range(4 * n): s.m.put(base + 4 * i, 4, a[0] + i)
            s.m.put(a[1] + 4, 4, base + 16 * n)
        return 0

forms = read(G + 'gfx/sky/sky-tng.gc')
def fun(name):
    f = next(f for f in forms if f[:2] == ['defun', name])
    return f[2], f[3:]
FUNCS = {'close-sky-buffer': fun('close-sky-buffer')}
DISP, DATA, BUF, GROUP, START = 0x20004, 0x21004, 0x22004, 0x23000, 0x40000
for case in range(8):
    m, log = Mem(), []
    on = case >> 2
    m.put(DISP + 556, 4, on)
    m.put(DISP + 564 + 32 * on + 16, 4, 0x24004)
    m.put(0x24004 + 36, 4, BUF); m.put(0x24004 + 40, 4, GROUP)
    m.put(BUF + 4, 4, START)
    for i, v in enumerate((0x10, 0xffe0, 0xffeb, 0x2a)): m.put(DATA + 112 + 2 * i, 2, v)
    vtx = ['inline-array', 'sky-vertex']
    r = Run(m, {'*display*': (DISP, 'display'), '*sky-tng-data*': (DATA, 'sky-tng-data'),
                '*debug-segment*': (F, 'symbol'), '*dma-mem-usage*': (0, 'int'),
                '*sky-drawn*': (F + 8 * (case & 1), 'symbol'), '*cloud-drawn*': (F + 8 * (case >> 1 & 1), 'symbol'),
                '*sky-base-block*': (0x2fc0 + case, 'int'), 'sky-roof-polygons': (0x30000, vtx),
                'sky-cloud-polygons': (0x31000, vtx), 'sky-base-polygons': (0x33000, vtx)}, FUNCS, log)
    args, body = fun('render-sky-tng')
    r.body(body, {args[0][0]: (0, 'pointer')})
    end = m.get(BUF + 4, 4)
    print('\n'.join(log))
    print('case', case, 'end %x' % end)
    for a in range(START, end, 16): print('%x:' % a, ' '.join('%08x' % m.get(a + 4 * i, 4) for i in range(4)))
