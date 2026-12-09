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
    # Build 66: (import "goal_src/jak1/engine/data/*.gc") in texture-h /
    # art-h: compile-time constant tables (def-tex texture ids, art
    # elements, part groups). Pulled from the jak-project checkout at
    # compile time; never copied into this repo.
    'import',
}
NAMED = ('defun', 'defun-debug', 'define', 'deftype', 'defmacro', 'defglobalconstant',
         'defconstant', 'defenum', 'defbehavior')

order = re.findall(r'"([^"]+)\.o"', open(f'{SRC}/dgos/game.gd').read())
# Build 64: records are index-based (position in the object's expanded
# form list), so a replay reproduces the corpus byte-for-byte. Legacy
# (B61-B63) name-keyed records are bootstrapped from the exact corpus
# text they produced (LADDER_BOOTSTRAP=corpus file).
REPLAY = os.environ.get('LADDER_REPLAY')
_rj = json.load(open(REPLAY)) if REPLAY else None
replay = {e['obj']: e for e in _rj['objs']} if REPLAY else None
replay_retried = [tuple(x) for x in _rj.get('retried_idx', [])] if REPLAY else []
# Build 71 (Ghost): LADDER_ADDENDUM names a .gc file of load-time global
# defines admitted by name (see the addendum pass below). A replayed
# record carries its addendum forms verbatim ('addendum' key) so a pure
# replay reproduces the corpus byte-for-byte; a live run reads them
# from the file instead.
ADDENDUM_ENV = os.environ.get('LADDER_ADDENDUM')
addendum_forms = []
addendum_live = False
addendum_new_from = None
if _rj and _rj.get('addendum'):
    addendum_forms = list(_rj['addendum'])
    # Build 72 (Ghost): LADDER_ADDENDUM_APPEND=1 -- a replayed record
    # already carrying an addendum used to make LADDER_ADDENDUM a
    # no-op, so a later build could never admit NEW defines alongside
    # the recorded ones. With APPEND, the env file's forms that are
    # not already recorded (exact-text match) are appended and only
    # those go through the live pass; recorded forms keep their
    # recorded admission state (e.g. the 5 DEFER_DENY forms stay
    # unadmitted -- they are in the list but hold no retried entry).
    if ADDENDUM_ENV and os.environ.get('LADDER_ADDENDUM_APPEND'):
        _extra = [fm for fm in forms(open(ADDENDUM_ENV, encoding='utf-8').read())
                  if fm.startswith('(')]
        _have = set(addendum_forms)
        addendum_new_from = len(addendum_forms)
        for fm in _extra:
            if fm not in _have:
                addendum_forms.append(fm)
        if len(addendum_forms) == addendum_new_from:
            addendum_new_from = None
elif ADDENDUM_ENV:
    addendum_forms = [fm for fm in forms(open(ADDENDUM_ENV, encoding='utf-8').read())
                      if fm.startswith('(')]
    addendum_live = True
UNWRAP = not os.environ.get('LADDER_NO_UNWRAP')
RETRY = os.environ.get('LADDER_RETRY', '')          # '1' = all objects, else comma list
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
    r = subprocess.run([os.environ.get('LADDER_GOALC', './armv6-bin/goalc-armv6-slice'), '--corpus', p,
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

def mkey(fm):
    """defmethod identity 'method type' for both old and new syntax."""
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
        name = mkey(fm) or name   # Build 64: was "m ((this" (collided)
    return head, name

def expand(text):
    """Top-level forms; Build 64 unwraps (when *debug-segment* ...) blocks
    (debug segment assumed ON, as on a debug build) into their inner forms,
    marked so (new 'debug X) defines inside them are allowed."""
    out = []  # (stable idx = top*1000 + sub, form, in_debug_block)
    for top, fm in enumerate(forms(text)):
        # Build 67: (unless *X-alloced* ...) one-time allocation blocks
        # (progress-pc *temp-options*) unwrap the same way
        if UNWRAP and (re.match(r'\(when\s+\*debug-segment\*\s', fm) or
                       re.match(r'\(unless\s+\*[\w-]+-alloced\*\s', fm)):
            for k, sub in enumerate(forms(fm[1:-1])):
                out.append((top * 1000 + k + 1, sub, True))
        else:
            out.append((top * 1000, fm, False))
    return out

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
methods = set()
for fm in forms(ctx):
    if fm.startswith('(defmethod'):
        methods.add(mkey(fm))

# Build 67: deferred 'global defines whose new method calls a gap method
# or a non-runtime element type; each crashed the qemu boot (gdb-traced)
ZINIT_RE = re.compile(r'\((when|if)\s+\(zero\?\s+\*[\w-]+\*\)|\(define-perm\s+\*[\w-]+\*\s')
zinit = {}      # Build 77: obj -> [(idx, head, name, form)] classified 'zinit'
gameexec = {}   # Build 77: obj -> load-time exec forms, for LADDER_GAMEINIT
# compile-time declarations, PC-port C++ hooks, IOP/RPC calls: not load-time init
GAMEINIT_SKIP = {'defun-extern', 'def-mips2c', 'defmethod-mips2c', 'declare-file',
                 'sound-bank-load', 'defun-debug-recursive', 'define-perm'}
INLINE_GLOBAL = {'*part-id-table*', '*part-group-id-table*'}
DEFER_DENY = {'*texture-pool*', '*sp-particle-system-2d*', '*sp-particle-system-3d*',
              '*matrix-engine*', '*backup-load-state*'}

def classify(head, name, fm, dbg):
    if head == 'import':
        return None if 'goal_src/jak1/engine/data/' in fm else 'exec'
    if head in ('in-package', 'bundles', 'require') or 'CGO' in name or name.endswith('.gc'):
        return 'debris'
    if head not in DEF_HEADS and not head.startswith('#'):
        # Build 77: one-time global allocation guards,
        # (when (zero? *x*) (set! *x* (new ...))) -- *setting-control*,
        # *level* style. Held for the LADDER_ZINIT pass.
        if ZINIT_RE.match(fm):
            return 'zinit'
        return 'exec'
    if head.startswith('#') and ('(new ' in fm or "(new '" in fm):
        return 'cond-new'
    if head == 'define' and name in defined and ('(new ' in fm or "(new '" in fm):
        # Build 67: a base-corpus (B59) global such as *random-generator*
        # must not be re-allocated by the deferred pass (G5 gate)
        return 'dup'
    if head == 'define' and ('(new ' in fm or "(new '" in fm):
        # Build 64: inside an unwrapped debug-segment block, a static-heap
        # (new 'debug X) / (new 'global X) define is allowed (G5 path:
        # the type's new method -> bridge_new_method -> global heap).
        if not (dbg and re.search(r"\(new\s+'(debug|global)\s+'", fm)):
            # Build 67: static-data / global-heap defines are deferred to
            # one end pass (LADDER_DEFER=1) instead of dropped
            # LADDER_DEFER=static: only static-data defines. A 'global
            # define runs the type's new method at load time (texture-pool
            # -> initialize!, a gap) and can crash the boot.
            kinds = 'static' if os.environ.get('LADDER_DEFER') == 'static' else 'static|global'
            if name in DEFER_DENY:
                return 'new'
            # Build 77: tables that later objects' top-level fills
            # (defpart / defpartgroup store into them at load). Deferred
            # to the end pass they did not exist yet, and every defpart
            # wrote through 0 -- into the symbol table (mem-copy!'s cell).
            if name in INLINE_GLOBAL:
                return None
            if re.search(r"\(new\s+'(" + kinds + r")\s+'", fm):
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

# legacy bootstrap: map exact corpus text back to indices
boot = {}       # obj -> set(idx) accepted inline
boot_retry = [] # [(obj, idx)]
BOOT = os.environ.get('LADDER_BOOTSTRAP')
if BOOT:
    ref = open(BOOT, encoding='utf-8').read()
    secs = re.split(r'\n;; ---- (goal_src/jak1/\S+\.gc \(GAME idx \d+\)|Build 63 retry \(forward ref / GOOS\) from \S+) ----\n', ref)
    srcidx = {}
    def idxmap(obj):
        if obj not in srcidx:
            rel = paths[obj]
            m = {}
            for i, fm, _ in expand(open(f'{SRC}/{rel}.gc', encoding='utf-8').read()):
                m.setdefault(fm, []).append(i)
            srcidx[obj] = m
        return srcidx[obj]
    for k in range(1, len(secs), 2):
        hdr, txt = secs[k], secs[k + 1]
        if hdr.startswith('goal_src'):
            obj = order[int(re.search(r'GAME idx (\d+)', hdr).group(1))]
            m = idxmap(obj); s_ = boot.setdefault(obj, set())
            for fm in forms(txt):
                s_.add(m[fm].pop(0))
        else:
            obj = hdr.split()[-1]
            m = idxmap(obj)
            for fm in forms(txt):
                boot_retry.append((obj, m[fm].pop(0)))

held = {}
deferred = {}   # Build 67: obj -> [(idx, head, name, form)] classified 'defer'
DEFER = os.environ.get('LADDER_DEFER', '')
OBJ_TIMEOUT = float(os.environ.get('LADDER_OBJ_TIMEOUT', '0'))
for idx, obj in enumerate(order[:stop + 1]):
    rel = paths.get(obj)
    ent = {'i': idx, 'obj': obj, 'rel': rel, 'ok': 0, 'gap': 0, 'skip': {}, 'gaps': [],
           'defuns': [], 'acc_idx': []}
    report.append(ent)
    if rel is None:
        ent['note'] = 'no source in goal_src (skipped)'
        continue
    only_import = False
    if rel in done_rel:
        # Build 66: B58/B59 objects (texture-h) still contribute their
        # engine/data imports (def-tex texture ids)
        if not re.search(r'\(import "goal_src/jak1/engine/data/', open(f'{SRC}/{rel}.gc', encoding='utf-8').read()):
            ent['note'] = 'already in corpus-b59 (B58/B59)'
            continue
        only_import = True
    cand = []
    for i, fm, dbg in expand(open(f'{SRC}/{rel}.gc', encoding='utf-8').read()):
        head, name = form_name(fm)
        if only_import and head != 'import':
            continue
        why = classify(head, name, fm, dbg)
        if why == 'defer':
            deferred.setdefault(obj, []).append((i, head, name, fm))
        if why == 'zinit':
            zinit.setdefault(obj, []).append((i, head, name, fm))
        # (dbg: unwrapped (when *debug-segment* ...) blocks -- retail runs
        # with *debug-segment* #f, so their load-time code never runs)
        if why == 'exec' and head not in GAMEINIT_SKIP and not only_import and not dbg:
            gameexec.setdefault(obj, []).append((i, head, name, fm))
        if why:
            ent['skip'][why] = ent['skip'].get(why, 0) + 1
            continue
        cand.append((i, head, name, fm))
    cur = ''.join(parts)
    acc = []

    obj_t0 = time.time()

    def add(chunk):
        global cur
        if not chunk:
            return
        # Build 68: LADDER_OBJ_TIMEOUT (s) caps one object's bisection; the
        # rest of its forms become 'ladder-timeout' gaps (retry later)
        if OBJ_TIMEOUT and time.time() - obj_t0 > OBJ_TIMEOUT:
            for i, h, n, _ in chunk:
                ent['gaps'].append({'idx': i, 'kind': h, 'name': n, 'err': 'ladder-timeout'})
            return
        txt = ''.join(c[3] + '\n' for c in chunk)
        err = compile_text(cur + txt)
        if err is None:
            cur += txt
            acc.extend(chunk)
            return
        if len(chunk) == 1:
            i, h, n, _ = chunk[0]
            ent['gaps'].append({'idx': i, 'kind': h, 'name': n, 'err': err[:240]})
            return
        mid = len(chunk) // 2
        add(chunk[:mid])
        add(chunk[mid:])

    rec = replay.get(obj) if replay is not None else None
    if obj in boot or (rec is not None and 'acc_idx' in rec):
        if obj in boot:
            okset = boot[obj]
            rset = {i for o, i in boot_retry if o == obj}
            gapset = {c[0] for c in cand} - okset - rset
            # legacy gap list: keep the recorded errors, re-keyed
            ent['gaps'] = [{'idx': c[0], 'kind': c[1], 'name': c[2], 'err': 'legacy-gap'}
                           for c in cand if c[0] in gapset]
            fresh = []
        else:
            okset = set(rec['acc_idx'])
            rset = {i for o, i in replay_retried if o == obj}
            gapset = {g['idx'] for g in rec['gaps']}
            ent['gaps'] = list(rec['gaps'])
            fresh = [c for c in cand if c[0] not in okset | rset | gapset]
        for c in cand + deferred.get(obj, []) + zinit.get(obj, []) + gameexec.get(obj, []):
            if c[0] in rset:
                held[(obj, c[0])] = c
        acc = [c for c in cand if c[0] in okset or
               (c[0] in rset and c[1] == 'define' and c[2] in INLINE_GLOBAL)]
        if obj in boot:
            # forms the legacy run never saw (Build 64 unwrap) are fresh
            seen = okset | rset
            fresh = [c for c in cand if c[0] not in seen and c[0] in gapset
                     and c[0] in {i for i, _, d in expand(open(f'{SRC}/{rel}.gc', encoding='utf-8').read()) if d}]
            ent['gaps'] = [g for g in ent['gaps'] if g['idx'] not in {c[0] for c in fresh}]
        if fresh:
            cur = ''.join(parts) + ''.join(c[3] + '\n' for c in acc)
            add(fresh)
            acc.sort(key=lambda c: c[0])
            print(f'[{idx:3d}] {obj:28s} fresh={len(fresh)} accepted={len([c for c in fresh if c in acc])}', flush=True)
    else:
        add(cand)
        print(f'[{idx:3d}] {obj:28s} ok={len(acc):4d} gap={len(ent["gaps"]):3d} '
              f'skip={sum(ent["skip"].values()):3d} t={time.time()-t0:6.0f}s', flush=True)
    parts.append(f'\n;; ---- goal_src/jak1/{rel}.gc (GAME idx {idx}) ----\n')
    for i, h, n, fm in acc:
        parts.append(fm + '\n')
        ent['acc_idx'].append(i)
        if h in NAMED:
            defined.add(n); declared.discard(n)
        elif h == 'define-extern':
            declared.add(n)
        if h == 'defmethod':
            methods.add(mkey(fm))
        if h in ('defun', 'defun-debug', 'defbehavior'):
            ent['defuns'].append(n)
    ent['ok'], ent['gap'] = len(acc), len(ent['gaps'])
    json.dump({'stop': stop, 'idxver': 2, 'objs': report, 'addendum': addendum_forms,
               'retried_idx': [list(x) for x in (boot_retry if BOOT else replay_retried)]},
              open(f'{O}/ladder.json', 'w'), indent=1)  # partial record replays too

# Build 77: load-time init forms of the B58/B59 base objects (their
# corpus skipped every top-level new/exec form: *display*,
# *video-parms*, *math-camera*, ...). Recorded as (obj, idx) retries.
BASEINIT_HEADS = {'define', 'set!', 'when', 'if', 'unless', 'define-perm',
                  'allocate-dma-buffers', 'default-buffer-init', 'dma-initialize'}
base_forms = {}
for _obj in order[:stop + 1]:
    _rel = paths.get(_obj)
    if _rel in done_rel:
        base_forms[_obj] = {i: (i,) + form_name(fm) + (fm,)
                            for i, fm, _d in expand(open(f'{SRC}/{_rel}.gc', encoding='utf-8').read())}
for o, i in replay_retried:
    if o in base_forms and i in base_forms[o]:
        held[(o, i)] = base_forms[o][i]

retried_idx = []
order_r = boot_retry if BOOT else list(replay_retried)
# Build 71 (Ghost): addendum forms ride retried_idx as ('ADDENDUM', k);
# pre-populate held so the replay loop emits them at their recorded
# position (after the deferred defines, before any retry sections).
for k, fm in enumerate(addendum_forms):
    held[('ADDENDUM', k)] = (k,) + form_name(fm) + (fm,)
last = None
for o, i in order_r:
    if (o, i) in held:
        c = held[(o, i)]
        if o != 'ADDENDUM' and c[1] == 'define' and c[2] in INLINE_GLOBAL:
            continue  # Build 77: now admitted inline, in load order
        key = 'DEFER' if c in deferred.get(o, []) else o
        if key != last:
            if key == 'DEFER':
                parts.append('\n;; ---- Build 67 deferred static/global defines ----\n')
            elif key == 'ADDENDUM':
                parts.append('\n;; ---- Build 71 addendum (global defines) ----\n')
            else:
                parts.append(f'\n;; ---- Build 63 retry (forward ref / GOOS) from {o} ----\n')
            last = key
        parts.append(c[3] + '\n')
        retried_idx.append([o, i])
        if o != 'ADDENDUM':
            e = next(x for x in report if x['obj'] == o)
            e['ok'] += 1
            if c[1] in ('defun', 'defun-debug', 'defbehavior'):
                e['defuns'].append(c[2])

if DEFER:
    done = {tuple(x) for x in retried_idx}
    chunk = [(o, c) for o in deferred for c in deferred[o] if (o, c[0]) not in done]
    got = []
    def dadd(ch):
        global cur
        if not ch:
            return
        txt = ''.join(c[3] + '\n' for _, c in ch)
        if compile_text(cur + txt) is None:
            cur += txt; got.extend(ch); return
        if len(ch) > 1:
            m = len(ch) // 2; dadd(ch[:m]); dadd(ch[m:])
    cur = ''.join(parts)
    dadd(chunk)
    if got:
        parts.append('\n;; ---- Build 67 deferred static/global defines ----\n')
    for o, c in got:
        parts.append(c[3] + '\n')
        retried_idx.append([o, c[0]])
        e = next(x for x in report if x['obj'] == o)
        e['ok'] += 1
    print(f'defer: {len(got)}/{len(chunk)}', flush=True)

if addendum_live or addendum_new_from is not None:
    # Build 71 (Ghost): admit the addendum's load-time global defines
    # one by one against the corpus-so-far. Landed forms join
    # retried_idx as ('ADDENDUM', k) so the record replays them at this
    # exact position -- after the deferred defines, before the retry
    # pass whose forms may reference them (the target/target2 defstates
    # reference *cpad-history-list*).
    # Build 72 (Ghost): in APPEND mode only the appended indices are
    # candidates; the recorded forms were already placed (or not) by
    # the replay above.
    todo = list(range(len(addendum_forms))) if addendum_live \
        else list(range(addendum_new_from, len(addendum_forms)))
    cur = ''.join(parts)
    landed = []
    for k in todo:
        fm = addendum_forms[k]
        if compile_text(cur + fm + '\n') is None:
            cur += fm + '\n'
            landed.append(k)
    if landed:
        parts.append('\n;; ---- Build 71 addendum (global defines) ----\n')
        for k in landed:
            parts.append(addendum_forms[k] + '\n')
            retried_idx.append(['ADDENDUM', k])
    print(f'addendum: {len(landed)}/{len(todo)}', flush=True)

if os.environ.get('LADDER_BASEINIT'):
    done = {tuple(x) for x in retried_idx}
    cur = ''.join(parts)
    got, tried, front = 0, 0, []
    # skip init forms that call a function the base corpus lost to a gap
    # (default-buffer-init: its symbol holds 0 and the call jumps to EE+0)
    gapfns = set(re.findall(r'^;; SKIP \(game gap\): (?:defun|defun-debug) (\S+)', ctx, re.M))
    for ent in report:
        for g in ent['gaps']:
            if g['kind'] in ('defun', 'defun-debug', 'defbehavior'):
                gapfns.add(g['name'])
    gap_call = re.compile(r'\((' + '|'.join(re.escape(n) for n in sorted(gapfns)) + r')[\s)]') if gapfns else None
    for o in base_forms:
        for i in sorted(base_forms[o]):
            c = base_forms[o][i]
            head, name, fm = c[1], c[2], c[3]
            if (o, i) in done or head not in BASEINIT_HEADS or name in DEFER_DENY:
                continue
            why = classify(head, name, fm, False)
            if why not in ('new', 'exec', 'cond-new', 'zinit', 'defer'):
                continue
            if gap_call and gap_call.search(fm):
                print(f'baseinit skip (calls a gap function): {o} {i} {head} {name}', flush=True)
                continue
            tried += 1
            if compile_text(cur + fm + '\n') is None:
                cur += fm + '\n'
                front.append([o, i])
                got += 1
            else:
                print(f'baseinit gap: {o} {i} {head} {name}', flush=True)
    # they run first in the retry section, ahead of the deferred defines
    if front:
        parts.append('\n;; ---- Build 77 base-object load-time init ----\n')
        for o, i in front:
            parts.append(base_forms[o][i][3] + '\n')
    retried_idx[:0] = front
    print(f'baseinit: {got}/{tried}', flush=True)

if os.environ.get('LADDER_ZINIT'):
    # Build 77: admit the zero-guard global allocations one by one, in
    # load order, after the addendum. Recorded as (obj, idx) retries.
    done = {tuple(x) for x in retried_idx}
    cur = ''.join(parts)
    got = 0
    tried = 0
    for ent in report:
        o = ent['obj']
        for c in zinit.get(o, []):
            if (o, c[0]) in done:
                continue
            tried += 1
            if compile_text(cur + c[3] + '\n') is None:
                cur += c[3] + '\n'
                parts.append(f'\n;; ---- Build 77 zero-guard init from {o} ----\n')
                parts.append(c[3] + '\n')
                retried_idx.append([o, c[0]])
                ent['ok'] += 1
                got += 1
            else:
                print(f'zinit gap: {o} {c[0]}', flush=True)
    print(f'zinit: {got}/{tried}', flush=True)

if RETRY:
    retry_methods = {}
    want = None if RETRY == '1' else set(RETRY.split(','))
    cur = ''.join(parts)
    for ent in report:
        if not ent.get('rel') or 'note' in ent or (want and ent['obj'] not in want):
            continue
        gi = {g['idx'] for g in ent['gaps']}
        chunk = [c for i, fm, dbg in expand(open(f'{SRC}/{ent["rel"]}.gc', encoding='utf-8').read())
                 if i in gi for c in [(i,) + form_name(fm) + (fm,)]]
        got = []
        def radd(ch):
            global cur
            if not ch:
                return
            txt = ''.join(c[3] + '\n' for c in ch)
            err = compile_text(cur + txt)
            if err is None:
                cur += txt; got.extend(ch); return
            if len(ch) == 1:
                # Build 69 (Ghost): error-writeback. NEW work written for
                # the B69 gap-retry sweep -- not Grok's uncommitted edit
                # (never transferred). The committed radd discarded the
                # compiler's error, so a still-failing gap kept its stale
                # err string (the failure mode that left 253 B61-era gaps
                # recorded as the literal 'legacy-gap'). Write the fresh
                # error back so the record states why each survivor fails
                # today.
                for g in ent['gaps']:
                    if g['idx'] == ch[0][0]:
                        g['err'] = err[:240]
                return
            m = len(ch) // 2; radd(ch[:m]); radd(ch[m:])
        radd(chunk)
        if got:
            parts.append(f'\n;; ---- Build 63 retry (forward ref / GOOS) from {ent["obj"]} ----\n')
        for c in got:
            if c[1] == 'defmethod':
                # Build 68: two retried objects can both define a method
                # (progress-draw and progress-pc draw-progress); the later
                # one wins, as at load time, and the earlier becomes a gap
                mk = mkey(c[3])
                if mk in retry_methods:
                    pi, pent, pc = retry_methods[mk]
                    parts[pi] = ''
                    retried_idx.remove([pent['obj'], pc[0]])
                    pent['ok'] -= 1; pent['gap'] += 1
                    pent['gaps'].append({'idx': pc[0], 'kind': pc[1], 'name': pc[2],
                                         'err': 'superseded by a later retried defmethod'})
                retry_methods[mk] = (len(parts), ent, c)
            parts.append(c[3] + '\n')
            retried_idx.append([ent['obj'], c[0]])
            ent['gaps'] = [g for g in ent['gaps'] if g['idx'] != c[0]]
            ent['ok'] += 1; ent['gap'] -= 1
            if c[1] in ('defun', 'defun-debug', 'defbehavior'):
                ent['defuns'].append(c[2])
        print(f'retry {ent["obj"]}: {len(got)}/{len(chunk)} {[c[2] for c in got][:8]}', flush=True)

if os.environ.get('LADDER_BASEGAP'):
    # Build 77: base-object (B58/B59) functions that failed only because a
    # symbol they use comes from a later object (update-math-camera needs
    # pckernel's ASPECT_4X3 and *pc-settings*). Retried here, after every
    # ladder object, so the names exist. Its gap stub returned #f, which
    # math-camera's new method returned too: *math-camera* was #f and the
    # camera wrote 1.0 into the symbol table.
    done = {tuple(x) for x in retried_idx}
    want = set(re.findall(r'^;; SKIP \(game gap\): (defun|defmethod) (\S+)', ctx, re.M))
    cur = ''.join(parts)
    got = []
    for o in base_forms:
        for i in sorted(base_forms[o]):
            c = base_forms[o][i]
            t = c[3].split()
            if (o, i) in done or len(t) < 2 or (c[1], t[1]) not in want:
                continue
            if compile_text(cur + c[3] + '\n') is None:
                cur += c[3] + '\n'
                got.append((o, c))
            else:
                print(f'basegap still a gap: {o} {c[1]} {t[1]}', flush=True)
    if got:
        parts.append('\n;; ---- Build 77 base-object gap retry ----\n')
    for o, c in got:
        parts.append(c[3] + '\n')
        retried_idx.append([o, c[0]])
        held[(o, c[0])] = c
    print(f'basegap: {len(got)} {[c[2] for _, c in got]}', flush=True)

if os.environ.get('LADDER_GAMEINIT'):
    # Build 77: the ladder objects' own load-time exec forms -- 260 set!s
    # plus table builders (mood tables, sky, identity matrix). Without
    # them *matrix-engine* kept length 1024*3 from its new method (the
    # (set! (-> *matrix-engine* length) 0) right after it was dropped) and
    # display-loop's execute-math-engine walked 3072 empty handles.
    # Admitted in load order after every define/defun/retry, so each runs
    # with the functions it calls already bound. Batched with bisection.
    done = {tuple(x) for x in retried_idx}
    gapfns = set(re.findall(r'^;; SKIP \((?:game gap|boot gap)\): (?:defun|defun-debug|defbehavior) (\S+)', ctx, re.M))
    for ent in report:
        for g in ent['gaps']:
            if g['kind'] in ('defun', 'defun-debug', 'defbehavior'):
                gapfns.add(g['name'])
    for _root, _ds, _fs in os.walk(SRC):
        for _fn in _fs:
            if _fn.endswith('.gc'):
                with open(os.path.join(_root, _fn), encoding='utf-8', errors='replace') as _src:
                    gapfns.update(re.findall(r'^\(def-mips2c (\S+)', _src.read(), re.M))
    gap_call = re.compile(r'\((' + '|'.join(re.escape(n) for n in sorted(gapfns)) + r')[\s)]')
    chunk = []
    for ent in report:
        for c in gameexec.get(ent['obj'], []):
            if (ent['obj'], c[0]) in done:
                continue
            if 'debug-menu' in c[3] or 'popup-menu' in c[3] or ent['obj'].startswith('default-menu'):
                # debug menus (default-menu-pc adds its own at load): a
                # dev-kit feature; their templates are quoted lists too
                print(f'gameinit skip (debug menu): {ent["obj"]} {c[0]}', flush=True)
                continue
            if '(activate-hud-pc' in c[3]:
                # spawns HUD processes whose skeletons need GAME.CGO art;
                # no DGO is loaded yet (the next rung)
                print(f'gameinit skip (needs art): {ent["obj"]} {c[0]}', flush=True)
                continue
            if 'load-boundary-from-template' in c[3]:
                # static boundary templates hold quoted lists whose static
                # pairs read back as garbage on ARMv6 (open: B78). Level
                # boundaries only matter once levels load.
                print(f'gameinit skip (static load boundaries): {ent["obj"]} {c[0]}', flush=True)
                continue
            if gap_call.search(c[3]):
                print(f'gameinit skip (calls a gap function): {ent["obj"]} {c[0]} {c[1]}', flush=True)
                continue
            chunk.append((ent['obj'], c))
    cur = ''.join(parts)
    got = []
    def gadd(ch):
        global cur
        if not ch:
            return
        txt = ''.join(c[3] + '\n' for _, c in ch)
        if compile_text(cur + txt) is None:
            cur += txt; got.extend(ch); return
        if len(ch) > 1:
            m = len(ch) // 2; gadd(ch[:m]); gadd(ch[m:])
        else:
            print(f'gameinit gap: {ch[0][0]} {ch[0][1][0]} {ch[0][1][1]}', flush=True)
    gadd(chunk)
    if got:
        parts.append('\n;; ---- Build 77 ladder-object load-time init ----\n')
    for o, c in got:
        parts.append(c[3] + '\n')
        retried_idx.append([o, c[0]])
        next(x for x in report if x['obj'] == o)['ok'] += 1
    print(f'gameinit: {len(got)}/{len(chunk)}', flush=True)

out = ''.join(parts)
assert compile_text(out) is None
open(os.path.join(TREE, 'gklite', 'corpus-b61.gc'), 'w', encoding='utf-8').write(out)
json.dump({'stop': stop, 'idxver': 2, 'objs': report, 'addendum': addendum_forms,
           'retried_idx': retried_idx},
          open(f'{O}/ladder.json', 'w'), indent=1)
print('DONE', sum(e['ok'] for e in report), 'forms', round(time.time() - t0), 's')

# Build 77: gk_gapfns.h -- every function the corpus lost to a gap (base
# corpus SKIP lines + ladder gaps). gk-lite binds each one still unbound
# at boot to a logging stub, so a call reports the name instead of
# jumping to EE+0 (update-math-camera from math-camera's new method).
_gap = set(re.findall(r'^;; SKIP \((?:game gap|boot gap)\): (?:defun|defun-debug|defbehavior) (\S+)', ctx, re.M))
for _e in report:
    for _g in _e['gaps']:
        if _g['kind'] in ('defun', 'defun-debug', 'defbehavior'):
            _gap.add(_g['name'])
# Build 77: def-mips2c functions are hand-ported C++ in the PC port and do
# not exist here at all (ripple-execute-init from display-loop's first
# frame). Stub them too, by name from the checkout.
_JP = os.path.expanduser('~/jak-toolchain/jak-project/goal_src/jak1')
for _root, _ds, _fs in os.walk(_JP):
    for _fn in _fs:
        if _fn.endswith('.gc'):
            with open(os.path.join(_root, _fn), encoding='utf-8', errors='replace') as _src:
                _gap.update(re.findall(r'^\(def-mips2c (\S+)', _src.read(), re.M))
_gap = sorted(n for n in _gap if '"' not in n and '\\' not in n)
with open(os.path.join(TREE, 'source', 'gk_gapfns.h'), 'w', encoding='utf-8') as _f:
    _f.write('/* generated by tools/rung3/game_ladder.py -- gap functions */\n')
    _f.write('#define GK_GAPFN_COUNT %d\n' % len(_gap))
    _f.write('static const char* const gk_gapfn_names[GK_GAPFN_COUNT + 1] = {\n')
    for n in _gap:
        _f.write('\t"%s",\n' % n)
    _f.write('\t0\n};\n')
    _f.write('#define GK_GAPFN_STUBS(X) \\\n')
    for k in range(len(_gap)):
        _f.write('\tX(%d) \\\n' % k)
    _f.write('\n')
print(f'gapfns: {len(_gap)}', flush=True)

