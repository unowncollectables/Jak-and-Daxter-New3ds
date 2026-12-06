#!/usr/bin/env python3
"""Validator for Jak B31 LOD bundles + J3TT/J3TL tree tables.
For each level: tree counts equal across 3 geos; categories identical
in order; shrub chunk_counts identical across geos; tie rollback
(chunk_count==0 / tris==0) consistency across geos; per geo, tree
[first_chunk, +chunk_count) ranges partition [0, bundle chunk count)
exactly. Bundle chunk count parsed from the J3DL body and cross-checked
against the J3DV trailer's own chunk count. Prints per-bundle totals
(chunks, verts, tris, draws, file bytes) and full per-geo tree tables.
usage: validate_trees.py  (paths are fixed to this directory layout)
exit 0 = all PASS, 1 = any FAIL.
"""
import os, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
CAT = {0: 'tfrag', 1: 'tie', 2: 'shrub'}
fails = []

def parse_j3tt(p):
    d = open(p, 'rb').read()
    assert d[:4] == b'J3TT', p
    ver, n = struct.unpack_from('<II', d, 4)
    assert ver == 1 and len(d) == 12 + n * 16
    out = []
    for i in range(n):
        cat, fc, cc, tris = struct.unpack_from('<B3xIII', d, 12 + i * 16)
        out.append((cat, fc, cc, tris))
    return out

def parse_j3tl(p, expect):
    d = open(p, 'rb').read()
    assert d[:4] == b'J3TL', p
    ver, ngeo = struct.unpack_from('<II', d, 4)
    assert ver == 1 and ngeo == 3
    off = 12
    geos = []
    for _ in range(ngeo):
        (n,) = struct.unpack_from('<I', d, off); off += 4
        recs = []
        for i in range(n):
            cat, fc, cc, tris = struct.unpack_from('<B3xIII', d, off); off += 16
            recs.append((cat, fc, cc, tris))
        geos.append(recs)
    assert off == len(d), (off, len(d))
    if geos != expect:
        fails.append(f"{os.path.basename(p)}: J3TL content != J3TT inputs")
    return geos

def parse_bundle(p):
    d = open(p, 'rb').read()
    assert d[:4] == b'J3DL'
    ver, ntex = struct.unpack_from('<II', d, 4)
    assert ver == 3, ver
    off = 12
    for _ in range(ntex):
        (tb,) = struct.unpack_from('<I', d, off + 6)
        off += 10 + tb
    (nch,) = struct.unpack_from('<I', d, off); off += 4
    verts = tris = draws = 0
    for _ in range(nch):
        vc, ic, dc = struct.unpack_from('<III', d, off); off += 12
        off += vc * 32 + ic * 2 + dc * 16
        verts += vc; tris += ic // 3; draws += dc
    body_end = off
    trailer_nch = None
    if d[off:off + 4] == b'J3DV':
        off += 4
        (vver,) = struct.unpack_from('<I', d, off); off += 4
        assert vver == 1
        (nsph,) = struct.unpack_from('<I', d, off); off += 4 + nsph * 16
        (trailer_nch,) = struct.unpack_from('<I', d, off); off += 4
    return dict(ntex=ntex, nchunks=nch, verts=verts, tris=tris, draws=draws,
                bytes=len(d), body_end=body_end, trailer_nchunks=trailer_nch)

LEVELS = {
    'village1': [('geo0', 'village1-geo0-gate.bin', 'village1-trees-geo0.j3tt'),
                 ('geo1/lod1', 'village1-lod1.bin', 'village1-trees-geo1.j3tt'),
                 ('geo2/lod2', 'village1-lod2.bin', 'village1-trees-geo2.j3tt')],
    'citadel': [('geo0', 'citadel-geo0-gate.bin', 'citadel-trees-geo0.j3tt'),
                ('geo1/lod1', 'citadel-lod1.bin', 'citadel-trees-geo1.j3tt'),
                ('geo2/lod2', 'citadel-lod2.bin', 'citadel-trees-geo2.j3tt')],
}

for level, geos in LEVELS.items():
    print(f"== {level} ==")
    tables = []
    for label, binname, ttname in geos:
        b = parse_bundle(os.path.join(HERE, binname))
        t = parse_j3tt(os.path.join(HERE, ttname))
        tables.append(t)
        # partition check
        expect = 0
        for idx, (cat, fc, cc, tris) in enumerate(t):
            if fc != expect:
                fails.append(f"{level} {label} tree {idx}: first_chunk {fc} != expected {expect} (gap/overlap)")
            expect = fc + cc
        status = 'OK'
        if expect != b['nchunks']:
            fails.append(f"{level} {label}: partition ends {expect} != bundle chunks {b['nchunks']}")
            status = 'FAIL'
        if b['trailer_nchunks'] != b['nchunks']:
            fails.append(f"{level} {label}: VIS trailer chunks {b['trailer_nchunks']} != body chunks {b['nchunks']}")
            status = 'FAIL'
        tris_sum = sum(r[3] for r in t)
        if tris_sum != b['tris']:
            fails.append(f"{level} {label}: tree tris sum {tris_sum} != bundle tris {b['tris']}")
            status = 'FAIL'
        print(f"  {label}: {binname}: chunks={b['nchunks']} (trailer={b['trailer_nchunks']}) "
              f"verts={b['verts']} tris={b['tris']} draws={b['draws']} bytes={b['bytes']} "
              f"ntex={b['ntex']} trees={len(t)} tree_tris_sum={tris_sum} partition={status}")
        for idx, (cat, fc, cc, tris) in enumerate(t):
            print(f"    tree {idx}: cat={cat}({CAT[cat]}) first_chunk={fc} chunk_count={cc} tris={tris}")
    parse_j3tl(os.path.join(HERE, f"{level}-trees.bin"), tables)
    counts = [len(t) for t in tables]
    if len(set(counts)) != 1:
        fails.append(f"{level}: tree counts differ across geos: {counts}")
    cats = [[r[0] for r in t] for t in tables]
    if not (cats[0] == cats[1] == cats[2]):
        fails.append(f"{level}: category order differs across geos: {cats}")
    for idx in range(counts[0]):
        if cats[0][idx] == 2:
            ccs = [tables[g][idx][2] for g in range(3)]
            if len(set(ccs)) != 1:
                fails.append(f"{level} shrub tree {idx}: chunk_counts differ across geos: {ccs}")
        if cats[0][idx] == 1:
            rolled = [(tables[g][idx][2] == 0 and tables[g][idx][3] == 0) for g in range(3)]
            if len(set(rolled)) != 1:
                fails.append(f"{level} tie tree {idx}: ROLLBACK DIFFERS across geos: rolled_back={rolled} "
                             f"chunk_counts={[tables[g][idx][2] for g in range(3)]} tris={[tables[g][idx][3] for g in range(3)]}")
            else:
                print(f"  tie tree {idx}: rollback consistent across geos (rolled_back={rolled[0]})")
    print(f"  tree counts per geo: {counts}; categories per geo identical: {cats[0] == cats[1] == cats[2]}")

print()
if fails:
    for f in fails:
        print("FAIL:", f)
    sys.exit(1)
print("VALIDATION PASS")
