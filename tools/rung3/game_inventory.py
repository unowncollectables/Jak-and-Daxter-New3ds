#!/usr/bin/env python3
"""Inventory early GAME.CGO GOAL sources (post-math) through goalc-armv6-slice.

Starts from the Build 57 boot corpus context (KERNEL + math) and adds
GAME objects in retail CGO order, skipping known boot gaps / host-owned
/ load-time new+exec the same way mkcorpus_boot does.
"""
import json, os, re, subprocess, sys

JP = os.environ.get('JAK_PROJECT', os.path.expanduser('~/jak-toolchain/jak-project'))
O = os.environ.get('RUNG3_GAME_OUT', os.path.expanduser('~/jak-toolchain/out/rung3-game'))
ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')
os.makedirs(O, exist_ok=True)

# Retail GAME.CGO order after the math block already in corpus-b40.
GAME_B58 = [
    'engine/util/types-h',
    'engine/ps2/vu1-macros',
    'engine/physics/gravity-h',
    'engine/geometry/bounding-box-h',
    'engine/math/euler-h',
    'engine/math/transform-h',
    'engine/geometry/geometry-h',
    'engine/math/transformq-h',
    'engine/geometry/bounding-box',
    'engine/math/transform',
    'engine/math/euler',
    'engine/geometry/geometry',
    'engine/sound/gsound-h',
    'engine/ps2/timer-h',
    'engine/ps2/timer',
    'engine/ps2/vif-h',
]
# Build 59: continue toward level/play (CGO i=24..)
GAME_B59 = [
    'engine/dma/dma-h',
    'engine/gfx/hw/video-h',
    'engine/gfx/vu1-user-h',
    'engine/dma/dma',
    'engine/dma/dma-buffer',
    'engine/dma/dma-bucket',
    'engine/dma/dma-disasm',
    'engine/ps2/pad',
    'engine/gfx/hw/gs',
    'engine/gfx/hw/display-h',
    'engine/load/file-io',
    'engine/load/loader-h',
    'engine/gfx/texture/texture-h',
    'engine/level/level-h',
    'engine/gfx/math-camera-h',
    'engine/gfx/math-camera',
    'engine/gfx/font-h',
    'engine/gfx/hw/display',
    'engine/engine/connect',
    'engine/game/settings-h',
    'engine/game/main-h',
    'engine/game/game-info-h',
]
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
}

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

def compile_text(t, tag):
    p = f'{O}/g_{tag}.gc'
    open(p, 'w', encoding='utf-8').write(t)
    seed = f'{ROOT}/tools/opengoal/seed-symbols-b35.txt'
    r = subprocess.run(
        ['./armv6-bin/goalc-armv6-slice', '--corpus', p,
         '--out-slice', f'{O}/g_{tag}.s', '--out-manifest', f'{O}/g_{tag}.h',
         '--seed-symbols', seed],
        cwd=JP, capture_output=True, text=True)
    log = re.sub(r'\x1b\[[0-9;]*m', '', r.stdout + r.stderr)
    if r.returncode == 0:
        return None
    m = re.search(r'-- Compilation Error! --\n(.*?)\n', log)
    if m:
        return m.group(1).strip()
    m = re.search(r'error: (.*)', log)
    return (m.group(1) if m else log[-400:]).strip()

def keep(rel, head, name, fm):
    if head in ('in-package', 'bundles', 'require') or 'CGO' in name or name.endswith('.gc'):
        return False, 'debris'
    if head not in DEF_HEADS and not head.startswith('#'):
        return False, 'exec'
    if head.startswith('#') and ('(new ' in fm or "(new '" in fm):
        return False, 'cond-new'
    if head == 'define' and ('(new ' in fm or "(new '" in fm):
        return False, 'new'
    if head in ('define', 'defun', 'defun-debug', 'define-extern') and name in HOST_OWNED:
        return False, 'host'
    return True, None

def main():
    # Seed ctx: prefer latest merged corpus in the active tree.
    tree = os.environ.get('CORPUS_TREE', os.path.join(ROOT, 'phase1', 'spike2-b59'))
    base_path = None
    for cand in ('corpus-b58.gc', 'corpus-b57.gc'):
        p = os.path.join(tree, 'gklite', cand)
        if os.path.isfile(p):
            base_path = p
            break
    if not base_path:
        base_path = os.path.join(ROOT, 'phase1', 'spike2-b58', 'gklite', 'corpus-b58.gc')
    ctx = open(base_path, encoding='utf-8').read()
    print('base', base_path, 'bytes', len(ctx), flush=True)
    # Ensure base compiles
    err = compile_text(ctx, 'base')
    if err:
        print('BASE FAIL', err[:200], flush=True)
        sys.exit(1)
    print('base OK', flush=True)

    boot_inv = json.load(open(os.path.join(ROOT, 'tools', 'rung3', 'boot_inventory.json')))
    boot_bad = {(r['file'], r['name']) for r in (boot_inv.get('gaps') if isinstance(boot_inv, dict) else [x for x in boot_inv if x.get('err')])}

    results = []
    ok = gap = 0
    if len(sys.argv) > 1 and sys.argv[1] == 'b59':
        targets = GAME_B59
    elif len(sys.argv) > 1:
        targets = sys.argv[1].split(',')
    else:
        targets = GAME
    for rel in targets:
        print(f'==== {rel} ====', flush=True)
        text = open(f'{JP}/goal_src/jak1/{rel}.gc', encoding='utf-8').read()
        file_ok = file_gap = 0
        for fm in forms(text):
            t = fm.split()
            head = t[0][1:] if t else ''
            name = t[1] if len(t) > 1 else ''
            if head == 'defmethod' and len(t) > 2:
                name = f'{t[1]} {t[2]}'
            keep_it, why = keep(rel, head, name, fm)
            if not keep_it:
                if why in ('new', 'exec', 'cond-new', 'host'):
                    results.append({'file': rel, 'kind': head, 'name': name, 'err': f'SKIP:{why}'})
                continue
            if (rel, name) in boot_bad:
                continue
            err = compile_text(ctx + fm + '\n', 'one')
            if err is None:
                ctx += fm + '\n'
                ok += 1
                file_ok += 1
                if head in ('defun', 'defmethod', 'deftype') or file_ok <= 2:
                    print(f'  OK  {head} {name}', flush=True)
            else:
                gap += 1
                file_gap += 1
                results.append({'file': rel, 'kind': head, 'name': name, 'err': err})
                print(f'  GAP {head} {name} -> {err[:100]}', flush=True)
        print(f'-- {rel}: ok={file_ok} gap={file_gap}', flush=True)
        open(f'{O}/game_ctx.gc', 'w', encoding='utf-8').write(ctx)
        json.dump({'ok': ok, 'gap': gap, 'gaps': results}, open(f'{O}/game_inventory.json', 'w'), indent=1)
    open(f'{O}/game_ctx.gc', 'w', encoding='utf-8').write(ctx)
    json.dump({'ok': ok, 'gap': gap, 'gaps': results}, open(f'{O}/game_inventory.json', 'w'), indent=1)
    print(f'DONE ok={ok} gap={gap} ctx_bytes={len(ctx)}', flush=True)

if __name__ == '__main__':
    main()
