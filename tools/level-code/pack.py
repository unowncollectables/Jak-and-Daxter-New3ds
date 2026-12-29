#!/usr/bin/env python3
"""Pack the assembled level objects into one LEVELS.GKM file.

  pack.py --objects <objects.txt> --dir <folder of .o and .meta> --out LEVELS.GKM

Each object (one source file of the game, as the disc's DGO files hold one
code object per file) becomes one record the port loads into the level heap
where the DGO names it. Format, little endian (gk-level-code.h reads it):

  file     'GKLC' version count flags, then count entries of
           (flags: 1 = compiled with GOALC_WIDE_ARGS, for a JAK_WIDE_ARGS build;
           the port takes only the kind its engine code is)
           name[48] offset size body_words type_count
  record   'GKLM' body_bytes top_word nnames ntypes ncode nstat ntyperef nbase
           nhost names_bytes, then
           body      code, float constants, static data (16-byte multiple)
           names     zero-terminated, padded to 4
           ntypes    {name parent size u32, heap_base methods u16}, methods | 0x8000:
                     an engine type, made only if the port has none
           ncode     word << 12 | name: the symbol's offset from the table (r11)
           nstat     word << 12 | name: the symbol
           ntyperef  word << 12 | name: the type
           nhost     word << 12 | index in HOST: the routine's address
           nbase     word: add the body's own address (its EE offset)
"""
import argparse, struct, sys

VERSION = 3  # 3: the code keeps the numbers it rounds down (../opengoal/repair_lanes.py)
R_ARM_ABS32 = 2
SYMTAB = 0x1000    # GK_SYMTAB_OFF in gklite.h: what r11 holds
R_ARM_CALL, R_ARM_JUMP24 = 28, 29
# integer division: the compiler's runtime routines, in the port's own program
USE_ONLY = 0x8000    # in a type row's method count: make it only if there is none
HOST = ('__aeabi_idiv', '__aeabi_idivmod', '__aeabi_uidiv', '__aeabi_uidivmod')


def read_elf(path):
    b = open(path, 'rb').read()
    if b[:4] != b'\x7fELF' or b[4] != 1:
        raise SystemExit(f'{path}: not a 32-bit ELF object')
    shoff, = struct.unpack_from('<I', b, 32)
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', b, 46)
    secs = [list(struct.unpack_from('<10I', b, shoff + i * shentsize)) for i in range(shnum)]
    stroff = secs[shstrndx][4]
    cstr = lambda o: b[o:b.index(0, o)].decode()
    for s in secs:
        s.append(cstr(stroff + s[0]))
    return b, secs, cstr


def far_calls(b, secs, cstr, text, by):
    symtab = secs[by['.symtab']]
    strtab = secs[symtab[6]][4]
    calls = []
    for s in secs:
        if s[1] != 9 or s[7] != text:
            continue
        for i in range(s[5] // 8):
            off, info = struct.unpack_from('<II', b, s[4] + 8 * i)
            if info & 0xff in (R_ARM_CALL, R_ARM_JUMP24):
                n, = struct.unpack_from('<I', b, symtab[4] + 16 * (info >> 8))
                name = cstr(strtab + n)
                if name not in HOST:
                    raise SystemExit(f'call to {name}')
                calls.append((off, name))
    return calls, {}


def load_object(path):
    b, secs, cstr = read_elf(path)
    by = {s[10]: i for i, s in enumerate(secs)}
    text, data = by['.text'], by.get('.data')
    body = bytearray(b[secs[text][4]:secs[text][4] + secs[text][5]])
    calls, host = far_calls(b, secs, cstr, text, by)
    for off, name in calls:
        if name not in host:
            # the level heap is out of a branch's reach of the program:
            # ldr pc, [pc, #-4] and the routine's address
            host[name] = len(body) + 4
            body += struct.pack('<II', 0xe51ff004, 0)
        insn, = struct.unpack_from('<I', body, off)
        dist = (host[name] - 4 - off - 8) >> 2
        struct.pack_into('<I', body, off, (insn & 0xff000000) | (dist & 0xffffff))
    while len(body) % 16:
        body.append(0)
    base = {text: 0}
    if data is not None:
        base[data] = len(body)
        body += b[secs[data][4]:secs[data][4] + secs[data][5]]
        while len(body) % 16:
            body.append(0)
    symtab = secs[by['.symtab']]
    strtab = secs[symtab[6]][4]
    syms = []
    for i in range(symtab[5] // 16):
        n, v, _sz, _info, _oth, shndx = struct.unpack_from('<IIIBBH', b, symtab[4] + 16 * i)
        syms.append((cstr(strtab + n), v, shndx))
    rel = []
    for s in secs:
        if s[1] == 4:
            raise SystemExit(f'{path}: RELA section')
        if s[1] != 9 or s[7] not in base:
            continue
        for i in range(s[5] // 8):
            off, info = struct.unpack_from('<II', b, s[4] + 8 * i)
            if info & 0xff in (40, R_ARM_CALL, R_ARM_JUMP24):   # V4BX: nothing to do; calls: done
                continue
            if info & 0xff != R_ARM_ABS32 or off & 3:
                raise SystemExit(f'{path}: relocation type {info & 0xff} at {off:#x}')
            rel.append((base[s[7]] + off, syms[info >> 8]))
    labels = {n: base[sh] + v for n, v, sh in syms if n and sh in base}
    return body, base, rel, labels, host


def pack_object(name, d, own):
    body, base, rel, labels, host = load_object(f'{d}/{name}.o')
    symname, types, uses, fixes, top = {}, [], [], [], None
    for line in open(f'{d}/{name}.meta', encoding='utf-8'):
        f = line.rstrip('\n').split(' ')
        if f[0] == 'sym':
            if symname.setdefault(f[1], f[2]) != f[2]:
                raise SystemExit(f'{name}: {f[2]} and {symname[f[1]]} have one assembler name')
        elif f[0] == 'type':
            types.append((f[1], f[2], int(f[3]), int(f[4]), int(f[5])))
        elif f[0] == 'use':
            uses.append((f[1], f[2], int(f[3]), int(f[4]), int(f[5])))
        elif f[0] == 'fix':
            fixes.append((int(f[1]), int(f[2]), f[3]))
        elif f[0] == 'top':
            top = labels[f[1]]
    names, index = [], {}

    def idx(n):
        if n not in index:
            index[n] = len(names)
            names.append(n)
        return index[n]
    hostw = [(o // 4, HOST.index(n)) for n, o in host.items()]
    code, stat, tref, based = [], [], [], []
    get = lambda o: struct.unpack_from('<I', body, o)[0]
    put = lambda o, v: struct.pack_into('<I', body, o, v & 0xffffffff)
    for off, (sn, sv, sh) in rel:
        if sh in base:
            put(off, get(off) + base[sh] + sv)
            based.append(off // 4)
        elif sn == '__gk_type_function':
            put(off, 0)
            tref.append((off // 4, idx('function')))
        elif sn in symname:
            if get(off) == SYMTAB:   # shorten_slice.py: the symbol's own place
                put(off, 0)
                stat.append((off // 4, idx(symname[sn])))
            elif get(off):
                raise SystemExit(f'{name}: {sn} with an addend')
            else:
                code.append((off // 4, idx(symname[sn])))
        else:
            raise SystemExit(f'{name}: undefined {sn}')
    if fixes:
        image = labels['gk_module_image']
        for w, kind, target in fixes:
            o = image + 4 * w
            if kind == 1:
                stat.append((o // 4, idx(target)))
            elif kind == 3:
                tref.append((o // 4, idx(target)))
            elif kind == 2:
                put(o, labels[target])
                based.append(o // 4)
            elif kind == 4:
                put(o, get(o) + image)
                based.append(o // 4)
            else:
                raise SystemExit(f'{name}: fixup kind {kind}')
    if len(set(based)) != len(based):
        raise SystemExit(f'{name}: a word relocated twice')
    # a type of another level file is not made here: until its own file has
    # loaded the game must see that symbol empty, as on the PS2
    uses = [u for u in uses if u[0] not in own]
    trows = [(idx(t), idx(p), s, h, m | USE_ONLY) for t, p, s, h, m in uses]
    trows += [(idx(t), idx(p), s, h, m) for t, p, s, h, m in types]
    if len(names) > 4096 or len(body) // 4 > 1 << 20:
        raise SystemExit(f'{name}: too large for the format')
    blob = b''.join(n.encode() + b'\0' for n in names)
    blob += b'\0' * (-len(blob) % 4)
    pair = lambda rows: b''.join(struct.pack('<I', w << 12 | i) for w, i in sorted(rows))
    rec = struct.pack('<4s10I', b'GKLM', len(body), top // 4, len(names), len(trows), len(code),
                      len(stat), len(tref), len(based), len(hostw), len(blob))
    rec += bytes(body) + blob
    rec += b''.join(struct.pack('<IIIHH', t, p, s, h, m) for t, p, s, h, m in trows)
    rec += pair(code) + pair(stat) + pair(tref) + pair(hostw)
    rec += b''.join(struct.pack('<I', w) for w in sorted(based))
    return rec, len(body), len(types), names


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--objects', required=True)
    ap.add_argument('--dir', required=True)
    ap.add_argument('--out', required=True)
    a = ap.parse_args()
    order = [l.split()[0] for l in open(a.objects) if l.strip()]
    own = {l.split()[1] for n in order for l in open(f'{a.dir}/{n}.meta', encoding='utf-8')
           if l.startswith('type ')}
    # the driver writes a "wide" row when GOALC_WIDE_ARGS was set
    wide = {any(l.split() == ['wide'] for l in open(f'{a.dir}/{n}.meta', encoding='utf-8')) for n in order}
    if len(wide) != 1:
        raise SystemExit(f'{a.dir}: some objects were compiled with GOALC_WIDE_ARGS and some without')
    recs = [(n,) + pack_object(n, a.dir, own) for n in order]
    head = struct.pack('<4sIII', b'GKLC', VERSION, len(recs), int(wide.pop()))
    off = len(head) + 64 * len(recs)
    table, data = b'', b''
    for n, rec, body, nt, _ in recs:
        if len(n) > 47:
            raise SystemExit(f'{n}: name too long')
        table += struct.pack('<48sIIII', n.encode(), off, len(rec), body, nt)
        data += rec
        off += len(rec)
    open(a.out, 'wb').write(head + table + data)
    print(f'{a.out}: {len(recs)} objects, {off} bytes, {sum(r[2] for r in recs)} bytes of code and '
          f'data, largest {max(r[2] for r in recs)}, {len(set().union(*[r[4] for r in recs]))} names')


main()
