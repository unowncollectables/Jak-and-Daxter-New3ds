#!/usr/bin/env python3
"""Build 58 corpus: corpus-b57 (KERNEL) + early GAME.CGO sources from
game_inventory. Same skip rules as mkcorpus_boot."""
import json, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from perform import forms  # noqa

JP = os.environ.get('JAK_PROJECT', os.path.expanduser('~/jak-toolchain/jak-project'))
ROOT = os.path.join(HERE, '..', '..')
TREE = os.environ.get('CORPUS_TREE', os.path.join(ROOT, 'phase1', 'spike2-b58'))

from game_inventory import GAME_B58, GAME_B59  # noqa
GAME = GAME_B58 + GAME_B59

HOST_OWNED = {
    'format', 'gk-format', 'gk-kmalloc', 'gk-kfree', 'gk-new', 'gk-suspend',
    'gk-throw', 'gk-exit-process', 'gk-pool-alloc', 'gk-pool-free',
    'gk-catch-begin', 'gk-catch-end', 'gk-catch-arm',
}
DEF_HEADS = {
    'defun', 'defun-debug', 'defun-recursive', 'defmethod', 'defmacro',
    'defglobalconstant', 'defconstant', 'define', 'define-extern',
    'deftype', 'declare-type', 'defenum', 'defbehavior', 'defstate',
    'seval', 'desfun',  # Build 63: compile-time GOOS state (defstate/defpart need it)
}

inv_cands = [
    os.environ.get('GAME_INV'),
    os.path.expanduser('~/jak-toolchain/out/rung3-game/game_inventory.json'),
    os.path.join(HERE, 'game_inventory.json'),
]
inv_path = next((p for p in inv_cands if p and os.path.isfile(p)), None)
if not inv_path:
    raise SystemExit('game_inventory.json missing — run game_inventory.py first')
inv = json.load(open(inv_path))
gaps = inv.get('gaps', []) if isinstance(inv, dict) else [r for r in inv if r.get('err')]
bad = {(r['file'], r['name']) for r in gaps if not str(r.get('err', '')).startswith('SKIP:')}
# Build 77: the inventory pre-dates Build 65 wide mode. Codegen gaps from
# 64-bit shifts / 64-bit constants now compile (verified one by one against the
# b59 base), so only symbol-missing gaps stay out. GAME_REGAP=0 restores the
# old behaviour.
if os.environ.get('GAME_REGAP', '1') != '0':
    bad = {(r['file'], r['name']) for r in gaps
           if not str(r.get('err', '')).startswith('SKIP:')
           and 'do_codegen_armv6' not in str(r.get('err', ''))}

# Prefer KERNEL+b58 game base; fall back to KERNEL-only.
_base = os.path.join(TREE, 'gklite', 'corpus-b57.gc')
base = open(_base, encoding='utf-8').read()
cnames = set()
# Build 77: a define-extern is a forward declaration, not a definition: the
# real defun that follows it must still be admitted (set-display was lost).
externs = set()
for fm in forms(base):
    t = fm.split()
    if t and t[0] in ('(defun', '(define', '(deftype', '(defmacro', '(defglobalconstant',
                      '(defun-debug', '(define-extern', '(defconstant', '(defenum') and len(t) > 1:
        (externs if t[0] == '(define-extern' else cnames).add(t[1])

out = [base, '\n;; ==== Build 58: early GAME.CGO ARMv6 objects ====\n']
# scratchpad stubs already in b57 corpus
skipped = []
added = 0
# Build 77: PS2 retail value (display.gc's non-PC branch)
CONST_OVERRIDE = {'DMA_BUFFER_GLOBAL_SIZE': '(* 1712 1024)'}

for rel in GAME:
    out.append(f'\n;; ---- goal_src/jak1/{rel}.gc ----\n')
    text = open(f'{JP}/goal_src/jak1/{rel}.gc', encoding='utf-8').read()
    for fm in forms(text):
        t = fm.split()
        head = t[0][1:] if t else ''
        name = t[1] if len(t) > 1 else ''
        if head == 'defmethod' and len(t) > 2:
            name = f'{t[1]} {t[2]}'
        if head in ('in-package', 'bundles', 'require') or 'CGO' in name or name.endswith('.gc'):
            continue
        if head not in DEF_HEADS and not head.startswith('#'):
            out.append(f';; SKIP (load-time exec): {head} {name}\n')
            skipped.append((rel, f'exec:{head}'))
            continue
        if head.startswith('#') and ('(new ' in fm or "(new '" in fm):
            out.append(f';; SKIP (reader-cond new): {head} {name}\n')
            skipped.append((rel, f'cond-new:{head}'))
            continue
        if head == 'define' and ('(new ' in fm or "(new '" in fm):
            out.append(f';; SKIP (top-level new): {head} {name}\n')
            skipped.append((rel, f'new:{name}'))
            continue
        key = (rel, name)
        if key in bad:
            out.append(f';; SKIP (game gap): {head} {name}\n')
            skipped.append(key)
            continue
        if head in ('defun', 'defun-debug', 'define', 'define-extern', 'defmacro',
                    'defglobalconstant', 'deftype', 'defconstant', 'defenum') and (
                        name in cnames or (head == 'define-extern' and name in externs)):
            out.append(f';; SKIP (already defined): {head} {name}\n')
            skipped.append(key)
            continue
        if head in ('define', 'defun', 'defun-debug', 'define-extern') and name in HOST_OWNED:
            out.append(f';; SKIP (host-owned): {head} {name}\n')
            skipped.append(key)
            continue
        # Build 77: ARMv6 sizes for PC-port constants that do not fit the
        # 3DS EE block (the PC port triples the per-frame DMA buffers)
        if head == 'defconstant' and name in CONST_OVERRIDE:
            fm = f'(defconstant {name} {CONST_OVERRIDE[name]}) ;; Build 77 ARMv6 override'
        out.append(fm + '\n')
        added += 1
        if head == 'define-extern':
            externs.add(name)
        elif head in ('defun', 'defun-debug', 'define', 'deftype', 'defmacro',
                      'defglobalconstant', 'defconstant', 'defenum'):
            cnames.add(name)

# Write both the legacy b58 name (hostgate may look for it) and b59.
for name in ('corpus-b58.gc', 'corpus-b59.gc'):
    dst = os.path.join(TREE, 'gklite', name)
    open(dst, 'w', encoding='utf-8').write(''.join(out))
    print(f'wrote {dst} added={added} skipped={len(skipped)} inv={inv_path}')
