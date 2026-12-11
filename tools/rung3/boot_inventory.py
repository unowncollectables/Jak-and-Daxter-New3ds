#!/usr/bin/env python3
"""Inventory KERNEL + boot-adjacent GOAL forms through goalc-armv6-slice.

Compiles top-level forms one at a time on top of a growing prelude
(same shape as perform.py for engine/math). Targets the KERNEL.CGO
sources first, then a short list of boot/title landmarks.
"""
import json, os, re, subprocess, sys

JP = os.environ.get('JAK_PROJECT', os.path.expanduser('~/jak-toolchain/jak-project'))
O = os.environ.get('RUNG3_OUT', os.path.expanduser('~/jak-toolchain/out/rung3-boot'))
os.makedirs(O, exist_ok=True)

# KERNEL.CGO object order (OpenGOAL jak1 kernel), then boot landmarks.
KERNEL = [
    'kernel/gcommon',
    'kernel/gkernel-h',
    'kernel/gstring-h',
    'kernel/gkernel',
    'kernel/gstring',
    'kernel/gstate',
    'kernel/dgo-h',
    'kernel/pskernel',
]
# Stop early on huge files after N gaps in a row? No — full inventory.
BOOT_EXTRA = [
    'engine/util/types-h',
    'engine/math/math',  # already known from rung3; useful as sanity
]

def forms(text):
    out = []; d = 0; i = 0; start = None; L = text; n = len(L)
    while i < n:
        c = L[i]
        if c == ';':
            while i < n and L[i] != '\n':
                i += 1
            continue
        if c == '#' and i + 1 < n and L[i + 1] == '|':
            j = L.index('|#', i); i = j + 2; continue
        if c == '#' and i + 1 < n and L[i + 1] == '\\':
            i += 3; continue
        if c == '"':
            i += 1
            while L[i] != '"':
                if L[i] == '\\':
                    i += 1
                i += 1
        elif c == '(':
            if d == 0:
                start = i
            d += 1
        elif c == ')':
            d -= 1
            if d == 0:
                out.append(L[start:i + 1])
        i += 1
    return out

def rd_rel(rel):
    return open(f'{JP}/goal_src/jak1/{rel}.gc', encoding='utf-8', errors='replace').read()

def compile_text(t, tag):
    p = f'{O}/boot_{tag}.gc'
    open(p, 'w', encoding='utf-8').write(t)
    r = subprocess.run(
        f'./armv6-bin/goalc-armv6-slice --corpus {p} --out-slice {O}/boot_{tag}.s --out-manifest {O}/boot_{tag}.h',
        shell=True, cwd=JP, capture_output=True, text=True)
    log = re.sub(r'\x1b\[[0-9;]*m', '', r.stdout + r.stderr)
    if r.returncode == 0:
        return None
    m = re.search(r'-- Compilation Error! --\n(.*?)\n', log)
    if m:
        return m.group(1).strip()
    m = re.search(r'error: (.*)', log)
    return (m.group(1) if m else log[-400:]).strip()

def main():
    targets = KERNEL
    if len(sys.argv) > 1:
        targets = sys.argv[1].split(',')
    # Soft cap: if a file has >N forms, still do them all but flush often.
    ctx = ''
    results = []
    ok = 0
    bad = 0
    for rel in targets:
        print(f'==== {rel} ====', flush=True)
        try:
            text = rd_rel(rel)
        except FileNotFoundError as e:
            print('MISSING', rel, e, flush=True)
            continue
        for fm in forms(text):
            t = fm.split()
            head = t[0][1:] if t else ''
            name = t[1] if len(t) > 1 else ''
            if head == 'defmethod' and len(t) > 2:
                name = f'{t[1]} {t[2]}'
            if head == 'in-package':
                continue
            err = compile_text(ctx + fm + '\n', 'one')
            entry = {'file': rel, 'kind': head, 'name': name, 'err': err}
            results.append(entry)
            if err is None:
                ctx += fm + '\n'
                ok += 1
                print(f'  OK  {head} {name}', flush=True)
            else:
                bad += 1
                short = err.replace('\n', ' ')[:120]
                print(f'  GAP {head} {name} -> {short}', flush=True)
        # checkpoint after each file
        json.dump(results, open(f'{O}/boot_inventory.json', 'w'), indent=1)
        open(f'{O}/boot_ctx.gc', 'w', encoding='utf-8').write(ctx)
        print(f'-- checkpoint {rel}: ok={ok} gap={bad} ctx_bytes={len(ctx)}', flush=True)
    json.dump(results, open(f'{O}/boot_inventory.json', 'w'), indent=1)
    open(f'{O}/boot_ctx.gc', 'w', encoding='utf-8').write(ctx)
    print(f'DONE ok={ok} gap={bad} results={len(results)}', flush=True)
    # summary by file
    by = {}
    for r in results:
        by.setdefault(r['file'], {'ok': 0, 'gap': 0})
        if r['err']:
            by[r['file']]['gap'] += 1
        else:
            by[r['file']]['ok'] += 1
    for f, s in by.items():
        print(f'  {f}: ok={s["ok"]} gap={s["gap"]}', flush=True)

if __name__ == '__main__':
    main()
