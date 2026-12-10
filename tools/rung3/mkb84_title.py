#!/usr/bin/env python3
"""Build 84: layer the title level's own code (static-screen.gc +
title-obs.gc, from the jak-project checkout -- open-source OpenGOAL
sources, never disc data) on top of the ladder corpus (corpus-b61.gc).

game_ladder.py only walks game.gd objects; TIT.DGO's two code objects
are not in game.gd, so B83's ARM corpus has no target-title state at
all. This script admits every compilable top-level define-form of the
two files, using the ladder's own classify/split discipline: whole
object first, recursive halving on failure, gaps recorded by name with
their first compile error. Load-time exec forms are skipped (same as
the ladder); (new 'static/'global) defines and one-time alloc guards
are admitted in a tail pass, after the plain defines.

Usage: mkb84_title.py BASE_CORPUS OUT_CORPUS OUT_RECORD_JSON
Env: JAK_PROJECT (jak-project checkout), LADDER_GOALC.
"""
import json, os, re, subprocess, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from perform import forms  # noqa

JP = os.environ.get('JAK_PROJECT', os.path.expanduser('~/jak-toolchain/jak-project'))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
SEED = f'{ROOT}/tools/opengoal/seed-symbols-b35.txt'
SRC = f'{JP}/goal_src/jak1'
OUTDIR = os.path.dirname(os.path.abspath(sys.argv[2])) if len(sys.argv) > 2 else '.'
os.makedirs(OUTDIR, exist_ok=True)
TRY = os.path.join(OUTDIR, 'b84-title-try')

DEF_HEADS = {
    'defun', 'defun-debug', 'defun-recursive', 'defmethod', 'defmacro',
    'defglobalconstant', 'defconstant', 'define', 'define-extern',
    'deftype', 'declare-type', 'defenum', 'defbehavior', 'defstate',
    'defpartgroup', 'defpart', 'defskelgroup', 'seval', 'desfun', 'import',
}
NAMED = ('defun', 'defun-debug', 'define', 'deftype', 'defmacro',
         'defglobalconstant', 'defconstant', 'defenum', 'defbehavior')
HOST_OWNED = {
    'format', 'gk-format', 'gk-kmalloc', 'gk-kfree', 'gk-new', 'gk-suspend',
    'gk-throw', 'gk-exit-process', 'gk-pool-alloc', 'gk-pool-free',
    'gk-catch-begin', 'gk-catch-end', 'gk-catch-arm',
}
DEFER_DENY = {'*texture-pool*', '*sp-particle-system-2d*', '*sp-particle-system-3d*',
              '*matrix-engine*', '*backup-load-state*'}
INLINE_GLOBAL = {'*part-id-table*', '*part-group-id-table*'}
ZINIT_RE = re.compile(r'\((when|if)\s+\(zero\?\s+\*[\w-]+\*\)|\(define-perm\s+\*[\w-]+\*\s')


def compile_text(t):
    p = f'{TRY}.gc'
    open(p, 'w', encoding='utf-8').write(t)
    r = subprocess.run([os.environ.get('LADDER_GOALC', './armv6-bin/goalc-armv6-slice'),
                        '--corpus', p, '--out-slice', f'{TRY}.s',
                        '--out-manifest', f'{TRY}.h', '--seed-symbols', SEED],
                       cwd=JP, capture_output=True, text=True)
    if r.returncode == 0:
        return None
    log = re.sub(r'\x1b\[[0-9;]*m', '', r.stdout + r.stderr)
    m = re.search(r'-- Compilation Error! --\n(.*?)\n', log)
    if m:
        return m.group(1).strip()
    m = re.search(r'error: (.*)', log)
    return (m.group(1) if m else log[-300:]).strip().replace('\n', ' ')


def mkey(fm):
    t = fm.split()
    if len(t) < 3:
        return None
    if t[2].startswith('(('):
        return f"{t[1]} {t[3].rstrip(')')}" if len(t) > 3 else None
    return f"{t[1]} {t[2]}"


def form_name(fm):
    t = fm.split()
    head = t[0][1:] if t else ''
    name = t[1] if len(t) > 1 else ''
    if head == 'defmethod':
        name = mkey(fm) or name
    return head, name


def expand(text):
    out = []
    for top, fm in enumerate(forms(text)):
        if re.match(r'\(when\s+\*debug-segment\*\s', fm) or \
           re.match(r'\(unless\s+\*[\w-]+-alloced\*\s', fm):
            for k, sub in enumerate(forms(fm[1:-1])):
                out.append((top * 1000 + k + 1, sub, True))
        else:
            out.append((top * 1000, fm, False))
    return out


def main():
    base_path, out_path, rec_path = sys.argv[1], sys.argv[2], sys.argv[3]
    ctx = open(base_path, encoding='utf-8').read()
    assert compile_text(ctx) is None, 'base corpus does not compile'
    defined, declared, methods = set(), set(), set()
    for fm in forms(ctx):
        t = fm.split()
        if len(t) > 1 and t[0][1:] in NAMED + ('define-extern',):
            (declared if t[0] == '(define-extern' else defined).add(t[1])
        if fm.startswith('(defmethod'):
            methods.add(mkey(fm))
    declared -= defined

    def classify(head, name, fm, dbg):
        if head == 'import':
            return None if 'goal_src/jak1/engine/data/' in fm else 'exec'
        if head in ('in-package', 'bundles', 'require') or 'CGO' in name or name.endswith('.gc'):
            return 'debris'
        if head not in DEF_HEADS and not head.startswith('#'):
            if ZINIT_RE.match(fm):
                return 'defer'
            return 'exec'
        if head.startswith('#') and ('(new ' in fm or "(new '" in fm):
            return 'exec'
        if head == 'define' and name in defined and ('(new ' in fm or "(new '" in fm):
            return 'dup'
        if head == 'define' and ('(new ' in fm or "(new '" in fm):
            if not (dbg and re.search(r"\(new\s+'(debug|global)\s+'", fm)):
                if name in DEFER_DENY:
                    return 'new'
                if name in INLINE_GLOBAL:
                    return None
                if re.search(r"\(new\s+'(static|global)\s+'", fm):
                    return 'defer'
                return 'new'
        if name in HOST_OWNED and head in ('define', 'defun', 'defun-debug', 'define-extern'):
            return 'host'
        if head == 'define-extern' and (name in defined or name in declared):
            return 'dup'
        if head in NAMED and name in defined:
            return 'dup'
        if head == 'defmethod' and mkey(fm) in methods:
            return 'dup-method'
        return None

    parts = []
    cur = ctx
    record = {'files': []}
    t0 = time.time()
    for rel in ('levels/demo/static-screen.gc', 'levels/title/title-obs.gc'):
        ent = {'rel': rel, 'ok': 0, 'gap': 0, 'skip': {}, 'gaps': [], 'defuns': []}
        record['files'].append(ent)
        cand, deferred = [], []
        for i, fm, dbg in expand(open(f'{SRC}/{rel}', encoding='utf-8').read()):
            head, name = form_name(fm)
            why = classify(head, name, fm, dbg)
            if why == 'defer':
                deferred.append((i, head, name, fm))
                continue
            if why:
                ent['skip'][why] = ent['skip'].get(why, 0) + 1
                continue
            cand.append((i, head, name, fm))
        acc = []

        def add(chunk, acc=acc, ent=ent):
            nonlocal cur
            if not chunk:
                return
            txt = ''.join(c[3] + '\n' for c in chunk)
            err = compile_text(cur + txt)
            if err is None:
                cur += txt
                acc.extend(chunk)
                return
            if len(chunk) == 1:
                ent['gaps'].append({'idx': chunk[0][0], 'head': chunk[0][1],
                                    'name': chunk[0][2], 'err': err[:200]})
                return
            mid = len(chunk) // 2
            add(chunk[:mid])
            add(chunk[mid:])

        add(cand)
        # tail pass: deferred (new 'static/'global) defines + alloc guards,
        # one at a time so one bad define costs only itself
        for c in deferred:
            add([c])
        parts.append(f'\n;; ---- Build 84 title corpus: goal_src/jak1/{rel} ----\n')
        for i, h, n, fm in acc:
            parts.append(fm + '\n')
            if h in NAMED:
                defined.add(n)
            if h in ('defun', 'defun-debug', 'defbehavior'):
                ent['defuns'].append(n)
        ent['ok'] = len(acc)
        ent['gap'] = len(ent['gaps'])
        print(f'B84 title {rel}: ok={ent["ok"]} gap={ent["gap"]} '
              f'skip={ent["skip"]} t={time.time()-t0:.0f}s', flush=True)
    open(out_path, 'w', encoding='utf-8').write(''.join(parts))
    json.dump(record, open(rec_path, 'w'), indent=1)
    tot_ok = sum(e['ok'] for e in record['files'])
    tot_gap = sum(e['gap'] for e in record['files'])
    print(f'B84 title corpus total ok={tot_ok} gap={tot_gap}')


if __name__ == '__main__':
    main()
