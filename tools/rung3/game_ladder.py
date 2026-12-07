#!/usr/bin/env python3
"""Build 61: GAME.CGO ladder. Walk goal_src/jak1/dgos/game.gd in load
order (open-source OpenGOAL sources only -- nothing from the disc), and
add every compilable top-level form of each object on top of the active
corpus (KERNEL + B58/B59 GAME). Whole object first; on failure split in
halves recursively so one bad form only costs log2(n) compiles. Writes
corpus-b61.gc into the tree plus ladder.json (per-object ok/gap/skip,
first hard blocker). Usage: game_ladder.py [STOP_INDEX] (default: main.o)."""
import json, os, re, subprocess, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from perform import forms  # noqa
from game_inventory import GAME_B58, GAME_B59  # noqa

JP = os.environ.get('JAK_PROJECT', os.path.expanduser('~/jak-toolchain/jak-project'))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
TREE = os.environ['CORPUS_TREE']
O = os.environ.get('LADDER_OUT', os.path.expanduser('~/jak-toolchain/out/ladder'))
os.makedirs(O, exist_ok=True)
SEED = f'{ROOT}/tools/opengoal/seed-symbols-b35.txt'
SRC = f'{JP}/goal_src/jak1'

HOST_OWNED = {
    'format', 'gk-format', 'gk-kmalloc', 'gk-kfree', 'gk-new', 'gk-suspend',
    'gk-throw', 'gk-exit-process', 'gk-pool-alloc', 'gk-pool-free',
    'gk-catch-begin', 'gk-catch-end', 'gk-catch-arm',
}
DEF_HEADS = {
    'defun', 'defun-debug', 'defun-recursive', 'defmethod', 'defmacro',
    'defglobalconstant', 'defconstant', 'define', 'define-extern',
    'deftype', 'declare-type', 'defenum', 'defbehavior', 'defstate',
    'defpartgroup', 'defpart', 'defskelgroup',
    # Build 63: compile-time-only GOOS forms. B62 skipped them as
    # load-time exec, so *last-field-id* (defpart, 125 gaps) and
    # *defstate-type-stack* (defstate, 122 gaps) were never defined.
    'seval', 'desfun',
}
NAMED = ('defun', 'defun-debug', 'define', 'deftype', 'defmacro', 'defglobalconstant',
         'defconstant', 'defenum', 'defbehavior')

order = re.findall(r'"([^"]+)\.o"', open(f'{SRC}/dgos/game.gd').read())
REPLAY = os.environ.get('LADDER_REPLAY')  # Build 61: rebuild from a saved ladder.json
_rj = json.load(open(REPLAY)) if REPLAY else None
replay = {e['obj']: e for e in _rj['objs']} if REPLAY else None
replay_retried = [tuple(x) for x in _rj.get('retried', [])] if REPLAY else []
held = {}  # (obj, head, name) -> form text, appended after the walk
stop = int(sys.argv[1]) if len(sys.argv) > 1 else order.index('main')
done_rel = set(GAME_B58 + GAME_B59)
paths = {}
for dp, _, fs in os.walk(SRC):
    for f in fs:
        if f.endswith('.gc'):
            paths.setdefault(f[:-3], os.path.relpath(os.path.join(dp, f), SRC)[:-3])

def compile_text(t):
    p = f'{O}/try.gc'
    open(p, 'w', encoding='utf-8').write(t)
    r = subprocess.run(['./armv6-bin/goalc-armv6-slice', '--corpus', p,
                        '--out-slice', f'{O}/try.s', '--out-manifest', f'{O}/try.h',
                        '--seed-symbols', SEED], cwd=JP, capture_output=True, text=True)
    if r.returncode == 0:
        return None
    log = re.sub(r'\x1b\[[0-9;]*m', '', r.stdout + r.stderr)
    m = re.search(r'-- Compilation Error! --\n(.*?)\n', log)
    if m:
        return m.group(1).strip()
    m = re.search(r'error: (.*)', log)
    return (m.group(1) if m else log[-300:]).strip().replace('\n', ' ')

base_path = os.path.join(TREE, 'gklite', 'corpus-b59.gc')
ctx = open(base_path, encoding='utf-8').read()
assert compile_text(ctx) is None, 'base corpus does not compile'
defined, declared = set(), set()
for fm in forms(ctx):
    t = fm.split()
    if len(t) > 1 and t[0][1:] in NAMED + ('define-extern',):
        (declared if t[0] == '(define-extern' else defined).add(t[1])
declared -= defined
parts = [ctx, '\n;; ==== Build 61: GAME.CGO ladder (game.gd load order) ====\n']
report = []
t0 = time.time()

def mkey(fm):
    """defmethod identity 'method type' for both old and new syntax."""
    t = fm.split()
    if len(t) < 3:
        return None
    if t[2].startswith('(('):
        return f"{t[1]} {t[3].rstrip(')')}" if len(t) > 3 else None
    return f"{t[1]} {t[2]}"

methods = set()
for fm in forms(ctx):
    if fm.startswith('(defmethod'):
        methods.add(mkey(fm))

def classify(head, name, fm):
    if head in ('in-package', 'bundles', 'require') or 'CGO' in name or name.endswith('.gc'):
        return 'debris'
    if head not in DEF_HEADS and not head.startswith('#'):
        return 'exec'
    if head.startswith('#') and ('(new ' in fm or "(new '" in fm):
        return 'cond-new'
    if head == 'define' and ('(new ' in fm or "(new '" in fm):
        return 'new'
    if name in HOST_OWNED and head in ('define', 'defun', 'defun-debug', 'define-extern'):
        return 'host'
    if head == 'define-extern' and (name in defined or name in declared):
        return 'dup'
    if head in NAMED and name in defined:
        return 'dup'
    if head == 'defmethod' and mkey(fm) in methods:
        return 'dup-method'  # Build 61: duplicate labels broke the assembler
    return None

for idx, obj in enumerate(order[:stop + 1]):
    rel = paths.get(obj)
    ent = {'i': idx, 'obj': obj, 'rel': rel, 'ok': 0, 'gap': 0, 'skip': {}, 'gaps': [], 'defuns': []}
    report.append(ent)
    if rel is None:
        ent['note'] = 'no source in goal_src (skipped)'
        continue
    if rel in done_rel:
        ent['note'] = 'already in corpus-b59 (B58/B59)'
        continue
    text = open(f'{SRC}/{rel}.gc', encoding='utf-8').read()
    cand = []
    for fm in forms(text):
        t = fm.split()
        head = t[0][1:] if t else ''
        name = t[1] if len(t) > 1 else ''
        if head == 'defmethod' and len(t) > 2:
            name = f'{t[1]} {t[2]}'
        why = classify(head, name, fm)
        if why:
            ent['skip'][why] = ent['skip'].get(why, 0) + 1
            continue
        cand.append((head, name, fm))
    cur = ''.join(parts)
    acc = []

    def add(chunk):
        global cur
        if not chunk:
            return
        txt = ''.join(fm + '\n' for _, _, fm in chunk)
        err = compile_text(cur + txt)
        if err is None:
            cur += txt
            acc.extend(chunk)
            return
        if len(chunk) == 1:
            h, n, _ = chunk[0]
            ent['gaps'].append({'kind': h, 'name': n, 'err': err[:240]})
            return
        mid = len(chunk) // 2
        add(chunk[:mid])
        add(chunk[mid:])
    if replay is not None and obj in replay:
        if 'note' in replay[obj]:
            continue
        badk = {(g['kind'], g['name']) for g in replay[obj]['gaps']}
        ent['gaps'] = replay[obj]['gaps']
        rset = {(h, n) for o, h, n in replay_retried if o == obj}
        for c in cand:
            if (c[0], c[1]) in rset:
                held[(obj, c[0], c[1])] = c[2]
        acc = [c for c in cand if (c[0], c[1]) not in badk and (c[0], c[1]) not in rset]
        if any(c[0] in ('seval', 'desfun') for c in acc):
            # new since the saved run: verify once, drop them if they break
            txt = ''.join(fm + '\n' for _, _, fm in acc)
            if compile_text(cur + txt) is not None:
                acc = [c for c in acc if c[0] not in ('seval', 'desfun')]
                ent['note_goos'] = 'seval/desfun dropped (compile error)'
    else:
        add(cand)
    parts.append(f'\n;; ---- goal_src/jak1/{rel}.gc (GAME idx {idx}) ----\n')
    for h, n, fm in acc:
        parts.append(fm + '\n')
        if h in NAMED:
            defined.add(n); declared.discard(n)
        elif h == 'define-extern':
            declared.add(n)
        if h == 'defmethod':
            methods.add(mkey(fm))
        if h in ('defun', 'defun-debug', 'defbehavior'):
            ent['defuns'].append(n)
    ent['ok'], ent['gap'] = len(acc), len(ent['gaps'])
    if replay is None or obj not in replay: print(f'[{idx:3d}] {obj:28s} ok={ent["ok"]:4d} gap={ent["gap"]:3d} skip={sum(ent["skip"].values()):3d} '
          f't={time.time()-t0:6.0f}s', flush=True)
    json.dump({'stop': stop, 'objs': report}, open(f'{O}/ladder.json', 'w'), indent=1)

if replay_retried:
    last = None
    for o, h, n in replay_retried:
        if (o, h, n) in held:
            if o != last:
                parts.append(f'\n;; ---- Build 63 retry (forward ref / GOOS) from {o} ----\n')
                last = o
            parts.append(held[(o, h, n)] + '\n')
retried_record = list(replay_retried)

# Build 63: retry pass -- forms that failed only because a symbol was
# defined later in load order (e.g. main's display-loop needs entity's
# *entity-debug-inspect*) get one more try on top of the full corpus.
if os.environ.get('LADDER_RETRY'):
    cur = ''.join(parts)
    retried = []
    for ent in report:
        if not ent.get('rel') or 'note' in ent:
            continue
        keep_gaps = []
        bad = {(g['kind'], g['name']) for g in ent['gaps']
               if 'does not exist' in g['err'] or 'looked up' in g['err']
               or 'not defined' in g['err'] or 'No method or function' in g['err']}
        if not bad:
            continue
        text = open(f'{SRC}/{ent["rel"]}.gc', encoding='utf-8').read()
        chunk = []
        for fm in forms(text):
            t = fm.split()
            head = t[0][1:] if t else ''
            name = t[1] if len(t) > 1 else ''
            if head == 'defmethod' and len(t) > 2:
                name = f'{t[1]} {t[2]}'
            if (head, name) in bad:
                chunk.append((head, name, fm))
        got = []
        def radd(ch):
            global cur
            if not ch:
                return
            txt = ''.join(f + '\n' for _, _, f in ch)
            if compile_text(cur + txt) is None:
                cur += txt; got.extend(ch); return
            if len(ch) > 1:
                m = len(ch) // 2; radd(ch[:m]); radd(ch[m:])
        radd(chunk)
        if got:
            parts.append(f'\n;; ---- Build 63 retry (forward ref / GOOS) from {ent["obj"]} ----\n')
        for head, name, fm in got:
            parts.append(fm + '\n')
            retried.append(f'{ent["obj"]}:{name}')
            retried_record.append([ent['obj'], head, name])
            ent['gaps'] = [g for g in ent['gaps'] if (g['kind'], g['name']) != (head, name)]
            ent['ok'] += 1; ent['gap'] -= 1
            if head in ('defun', 'defun-debug', 'defbehavior'):
                ent['defuns'].append(name)
        print(f'retry {ent["obj"]}: {len(got)}/{len(chunk)}', flush=True)
    print('RETRY accepted', len(retried), retried[:40], flush=True)

out = ''.join(parts)
assert compile_text(out) is None
open(os.path.join(TREE, 'gklite', 'corpus-b61.gc'), 'w', encoding='utf-8').write(out)
json.dump({'stop': stop, 'objs': report, 'retried': retried_record}, open(f'{O}/ladder.json', 'w'), indent=1)
print('DONE', sum(e['ok'] for e in report), 'forms', time.time() - t0, 's')
