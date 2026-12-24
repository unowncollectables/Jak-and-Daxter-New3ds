#!/usr/bin/env python3
"""Put the functions that GOALC_WIDE_ARGS changes into the port's gkslice.s.

  merge_slice.py --plain PLAIN.s --wide WIDE.s --slice gkslice.s --out gkslice-wide.s

PLAIN.s and WIDE.s are the same source compiled without and with
GOALC_WIDE_ARGS=1. The port's own gkslice.s is an older output of the same
compiler with hand patches on top, so it can't simply be made again. Every
function that differs between PLAIN and WIDE is replaced, if the port's copy is
the PLAIN one (labels and addresses of static data may differ).

A function somebody patched by hand stays as it is and is listed: the patches
known so far (HAND) carry the process id their own way, as native calls. Read
the list: a patch that is there for another reason leaves its function with the
old fault. The functions in MUST have no other way; if one of those is patched,
or anything else is unexpected, the script writes nothing.
"""
import argparse
import os
import re
import sys

HAND = {
    'gkfn__x28method_x20pickup_collectable_bang_x20fact_info_target_x29',  # Orb counts
    'gkfn__x28method_x20adjust_x20game_info_x29',                          # Orb counts
    'gkfn_convert_to_hud_object',                                          # a pickup's flight to the HUD
    'gkfn_anon_function_707',                                              # and the state it goes to
}
MUST = {
    'gkfn__x28method_x20lookup_tag_idx_x20res_lump_x29',
    'gkfn__x28method_x20make_property_data_x20res_lump_x29',
}
FUNC = re.compile(r'^(gkfn_\S+):$')
IR = re.compile(r'\.Lgk(\d+)_(\d+)\b')
POOL = re.compile(r'\.Lgkpool_\d+')
ADDRESS = re.compile(r'^(\s*ldr\s+\w+,\s*=)(0x[0-9a-f]+)\s*$')


def functions(lines):
    """name -> (first line of the body, line after it)"""
    out, name, start = {}, None, 0
    for i, line in enumerate(lines):
        m = FUNC.match(line)
        if m:
            name, start = m[1], i + 1
        elif name and line.startswith('\t.size'):
            out[name] = (start, i)
            name = None
    return out


def plain_form(line):
    return POOL.sub('.Lgkpool', IR.sub(r'.Lgk_\2', line)).rstrip()


def number(body):
    n = {m[1] for line in body for m in IR.finditer(line)}
    if len(n) != 1:
        raise SystemExit(f'expected one function number, found {sorted(n)}')
    return n.pop()


def same(a, b):
    """The addresses that differ (a's -> b's) if b is a compiled elsewhere, else None"""
    if len(a) != len(b):
        return None
    moved, kept = {}, set()
    for x, y in zip(a, b):
        x, y = plain_form(x), plain_form(y)
        p, q = ADDRESS.match(x), ADDRESS.match(y)
        if p and q and p[1] == q[1]:
            if p[2] == q[2]:
                kept.add(p[2])
            elif moved.setdefault(p[2], q[2]) != q[2]:
                return None
        elif x != y:
            return None
    return None if kept & set(moved) else moved


def by_hand(a, b):
    """The port's own names (gk_...) in the lines somebody added to a"""
    old = {plain_form(l) for l in a}
    return sorted({w for l in b if plain_form(l) not in old for w in re.findall(r'\bgk_(?!symoff)\w+', l)})


def merge(plain, wide, port, hand=HAND, log=print):
    fp, fw, ft = functions(plain), functions(wide), functions(port)
    if set(fp) != set(fw):
        raise SystemExit('PLAIN and WIDE do not hold the same functions')
    changed = [n for n in fp
               if [plain_form(l) for l in plain[slice(*fp[n])]] != [plain_form(l) for l in wide[slice(*fw[n])]]]
    if not changed:
        raise SystemExit('WIDE is no different: was it compiled with GOALC_WIDE_ARGS=1?')
    named = {m[1] for l in port for m in [re.match(r'\s*\.set\s+(__gk_symoff_\w+),', l)] if m}
    replace, left, wrong = {}, [], []
    for n in changed:
        if n not in ft:
            wrong.append(f'{n}: not in the port\'s slice')
            continue
        a, w, t = plain[slice(*fp[n])], wide[slice(*fw[n])], port[slice(*ft[n])]
        moved = same(a, t)
        if moved is None:
            if n in MUST:
                wrong.append(f'{n}: the port\'s copy is another version')
            else:
                left.append((n, by_hand(a, t)))
            continue
        known = {m[2] for l in a for m in [ADDRESS.match(plain_form(l))] if m}
        num, tag, body = number(t), n[5:], []
        for l in w:
            m = ADDRESS.match(l)
            if m and m[2] in moved:
                l = m[1] + moved[m[2]]
            elif m and moved and m[2] not in known:
                wrong.append(f'{n}: new constant {m[2]}')
            l = IR.sub(lambda k: f'.Lgk{num}_{k[2]}', l)
            l = POOL.sub(lambda k: f'{k[0]}_wide_{tag}', l)
            for s in re.findall(r'__gk_symoff_\w+', l):
                if s not in named:
                    wrong.append(f'{n}: symbol {s} is not in the port\'s slice')
            body.append(l)
        replace[ft[n]] = body
    if wrong:
        raise SystemExit('nothing written:\n  ' + '\n  '.join(wrong))
    out, at = [], 0
    for (a, b), body in sorted(replace.items()):
        out += port[at:a] + body
        at = b
    out += port[at:]
    log(f'{len(changed)} functions lose a high word: {len(replace)} replaced, {len(left)} patched by hand and left')
    for n, calls in left:
        log(f'  left{"" if n in hand else ", NOT KNOWN"}: {n} calls {", ".join(calls) or "nothing of the port"}')
    return out


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for a in ('plain', 'wide', 'slice', 'out'):
        p.add_argument('--' + a, required=True)
    o = p.parse_args()
    read = lambda f: open(f, encoding='utf-8', newline='').read().replace('\r\n', '\n').split('\n')
    out = merge(read(o.plain), read(o.wide), read(o.slice))
    with open(o.out + '.tmp', 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(out))
    os.replace(o.out + '.tmp', o.out)


if __name__ == '__main__':
    sys.exit(main())
