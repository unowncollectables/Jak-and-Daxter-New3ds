#!/usr/bin/env python3
"""Build 57 corpus: PROPER corpus-b40 + KERNEL.CGO GOAL sources that
the ARMv6 slice already compiled (boot_inventory). Skips gap forms and
names the PROPER corpus already defines."""
import json, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from perform import forms  # noqa

JP = os.environ.get('JAK_PROJECT', os.path.expanduser('~/jak-toolchain/jak-project'))
ROOT = os.path.join(HERE, '..', '..')
TREE = os.environ.get('CORPUS_TREE', os.path.join(ROOT, 'phase1', 'spike2-b57'))
# Boot inventory lives under out/rung3-boot (hostgate's RUNG3_OUT is
# out/rung3 for the math inventory — do not confuse the two).
INV_CANDIDATES = [
    os.environ.get('BOOT_INV'),
    os.path.join(os.environ.get('RUNG3_BOOT_OUT', os.path.expanduser('~/jak-toolchain/out/rung3-boot')),
                 'boot_inventory.json'),
    os.path.expanduser('~/jak-toolchain/out/rung3-boot/boot_inventory.json'),
    os.path.join(HERE, 'boot_inventory.json'),
]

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

inv_path = next((p for p in INV_CANDIDATES if p and os.path.isfile(p)), None)
if not inv_path:
    raise SystemExit('boot_inventory.json not found (run tools/rung3/boot_inventory.py / boot-compile-files.sh first)')
inv = json.load(open(inv_path))
print('boot inventory:', inv_path)
# support both shapes: list of gap entries, or {gaps:[...]}
if isinstance(inv, dict):
    gaps = inv.get('gaps', [])
else:
    gaps = [r for r in inv if r.get('err')]
bad = {(r['file'], r['name']) for r in gaps}

# Runtime symbols the gk-lite / PROPER harness owns. KERNEL sources
# redefine these for the real EE (e.g. gcommon's `(define format
# _format)`); binding them here yanks the bridge out from under the
# host gate and segfaults at PROPER2 format-tilde.
HOST_OWNED = {
    'format',       # bridge: gk-format / gk_format_real_wrap
    'gk-format',
    'gk-kmalloc',
    'gk-kfree',
    'gk-new',
    'gk-suspend',
    'gk-throw',
    'gk-exit-process',
    'gk-pool-alloc',
    'gk-pool-free',
    'gk-catch-begin',
    'gk-catch-end',
    'gk-catch-arm',
}

# Top-level forms we keep. Everything else in KERNEL sources is
# load-time executable (inspect, set!, change-parent, pool `new`s)
# and crashes gk-lite before the host gate finishes.
DEF_HEADS = {
    'defun', 'defun-debug', 'defun-recursive', 'defmethod', 'defmacro',
    'defglobalconstant', 'defconstant', 'define', 'define-extern',
    'deftype', 'declare-type', 'defenum', 'defbehavior', 'defstate',
    'seval', 'desfun',  # Build 63: compile-time GOOS state (defstate/defpart need it)
}

base = open(os.path.join(TREE, 'gklite', 'corpus-b40.gc'), encoding='utf-8').read()
cnames = set()
declared_only = set()  # Build 61: names seen only via define-extern
for fm in forms(base):
    t = fm.split()
    if not t:
        continue
    if t[0] in ('(defun', '(define', '(deftype', '(defmacro', '(defglobalconstant',
                '(defun-debug', '(define-extern'):
        if len(t) > 1:
            if t[0] == '(define-extern':
                if t[1] not in cnames:
                    declared_only.add(t[1])
            else:
                declared_only.discard(t[1])
            cnames.add(t[1])

out = [base, '\n;; ==== Build 57: KERNEL.CGO ARMv6 objects (boot inventory) ====\n',
       ';; PC_PORT scratchpad stubs (real #cond block does (new \'global) — skipped)\n',
       # Build 77: a real 64 KiB-aligned region at the top of the EE block
       # (gklite.h GK_SCRATCH_OFF). At 0, every (scratchpad-object ...)
       # wrote into low EE and the symbol table above it.
       '(define *fake-scratchpad-data* (the pointer #x3fe0000))\n',
       # *dram-stack* is a (new 'global ...) skipped below; the dispatcher's
       # post/trans temp threads sit at (*kernel-dram-stack* - #x6000), so
       # at 0 they landed on the symbol table (*sound-loader-rpc*).
       '(define *dram-stack* (the-as (pointer uint8) #x3ff0000))\n',
       '(define *fake-scratchpad-stack* *fake-scratchpad-data*)\n',
       '(defmacro scratchpad-start () \'*fake-scratchpad-data*)\n']
cnames.add('*fake-scratchpad-data*')
cnames.add('*fake-scratchpad-stack*')
cnames.add('*dram-stack*')
skipped = []
added = 0
for rel in KERNEL:
    out.append(f'\n;; ---- goal_src/jak1/{rel}.gc ----\n')
    text = open(f'{JP}/goal_src/jak1/{rel}.gc', encoding='utf-8').read()
    for fm in forms(text):
        t = fm.split()
        head = t[0][1:] if t else ''
        name = t[1] if len(t) > 1 else ''
        if head == 'defmethod' and len(t) > 2:
            name = f'{t[1]} {t[2]}'
        if head in ('in-package',):
            continue
        # skip #|...|# debris the form splitter may emit as fake top-levels
        if head in ('bundles', 'require') or name.endswith('.gc') or 'CGO' in name:
            continue
        key = (rel, name)
        if key in bad:
            out.append(f';; SKIP (boot gap): {head} {name}\n')
            skipped.append(key)
            continue
        if head not in DEF_HEADS and not head.startswith('#'):
            out.append(f';; SKIP (load-time exec): {head} {name}\n')
            skipped.append((rel, f'exec:{head}'))
            continue
        # Reader conditionals (#when/#cond) often wrap (new ...) pool
        # construction. Any such block is load-time alloc — skip it.
        if head.startswith('#') and ('(new ' in fm or "(new '" in fm):
            out.append(f';; SKIP (reader-cond new): {head} {name}\n')
            skipped.append((rel, f'cond-new:{head}'))
            continue
        if head in ('define',) and ('(new ' in fm or "(new '" in fm):
            # Pool / process / context construction needs a fuller
            # runtime (and several asm gaps). Leave the symbol unbound
            # for now — defuns still compile against the extern.
            out.append(f';; SKIP (top-level new): {head} {name}\n')
            skipped.append((rel, f'new:{name}'))
            continue
        # Build 61: a prior `define-extern` only declares the name -- it must
        # not suppress the real defun (B60 shipped execute-process-tree as
        # sym-without-func because gkernel-h's define-extern blocked it).
        if head == 'define-extern' and name in cnames:
            out.append(f';; SKIP (already declared): {head} {name}\n')
            skipped.append(key)
            continue
        if head in ('defun', 'defun-debug', 'define', 'defmacro',
                    'defglobalconstant', 'deftype', 'defconstant') and name in cnames \
                and name not in declared_only:
            out.append(f';; SKIP (PROPER corpus defines it): {head} {name}\n')
            skipped.append(key)
            continue
        if head in ('define', 'defun', 'defun-debug', 'define-extern') and name in HOST_OWNED:
            out.append(f';; SKIP (host-owned bridge): {head} {name}\n')
            skipped.append(key)
            continue
        out.append(fm + '\n')
        added += 1
        if head in ('defun', 'defun-debug', 'define', 'deftype', 'defmacro',
                    'defglobalconstant', 'define-extern', 'defconstant'):
            if head == 'define-extern' and name not in cnames:
                declared_only.add(name)
            elif head != 'define-extern':
                declared_only.discard(name)
            cnames.add(name)

dst = os.path.join(TREE, 'gklite', 'corpus-b57.gc')
open(dst, 'w', encoding='utf-8').write(''.join(out))
print(f'wrote {dst} added={added} skipped={len(skipped)}')
