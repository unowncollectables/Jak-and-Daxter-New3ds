#!/usr/bin/env python3
"""Independent census proof for the village1 (Sandover) J3DL re-issue.

Loader-logic parse (modelled on phase1/shrub/validate_bundle.py, which
mirrors loadRealData() in the harness): J3DL v3 header, texture section
skipped as the loader skips it, then per chunk: u32 vcount/icount/dcount,
vcount * 32-byte verts (8 x f32: xyz, uv, rgb), icount * u16 indices,
dcount * 16-byte draw records (u32 index_start, u32 index_count,
i32 tex_id, u32 flags). Consumed bytes must == file size exactly.

Proves, old (shipped) bundle vs new (--split-big-draws) bundle:
  1. total tris identical, per-layer (tfrag/tie/shrub) tris + draws;
  2. the full triangle soup (every draw's triangles expanded to
     world-space vertex positions, raw f32 bytes) is the SAME multiset;
  3. every chunk in the NEW bundle: verts <= 60,000,
     distinct_indices == vcount, max_index == vcount - 1;
  4. old chunk 8's draws, and the records they correspond to after.

Layer assignment is by chunk index, from the converter's emission
order (fr3_to_j3d_v4 main: tfrag trees, then tie trees, then shrub
tree; each tree starts a fresh chunk) and is cross-checked in this
script against the converter's own per-tree tri totals:
  tfrag trees 62,284 + 80 + 1,900 + 140 = 64,404
  tie tree 0 = 258,282 ; tie tree 1 = 84,590 ; tie total = 342,872
  shrub tree 0 = 101,419
Old bundle:  tfrag chunks 0-4, tie chunks 5-12, shrub chunks 13-15.
New bundle:  tfrag chunks 0-4, tie chunks 5-13, shrub chunks 14-16
(the split adds exactly one chunk, inside tie tree 0).
"""
import hashlib
import struct
import sys
from collections import Counter

OLD_PATH = "/home/hatch/workspace/jak-3ds-port/phase1/shrub/village1-full-shrub-geo0.bin"
NEW_PATH = "/home/hatch/workspace/jak-3ds-port/phase1/reissue/village1-full-shrub-geo0.bin"

# chunk-index -> layer, per bundle (see docstring)
LAYERS_OLD = (["tfrag"] * 5 + ["tie"] * 8 + ["shrub"] * 3)
LAYERS_NEW = (["tfrag"] * 5 + ["tie"] * 9 + ["shrub"] * 3)
EXPECTED_LAYER_TRIS = {"tfrag": 64404, "tie": 342872, "shrub": 101419}


def parse(path):
    d = open(path, "rb").read()
    assert d[:4] == b"J3DL", "magic"
    ver, ntex = struct.unpack_from("<II", d, 4)
    assert ver == 3, ver
    off = 12
    for _ in range(ntex):
        tb, = struct.unpack_from("<I", d, off + 6)
        off += 10 + tb
    nch, = struct.unpack_from("<I", d, off)
    off += 4
    chunks = []
    for c in range(nch):
        nv, ni, nd = struct.unpack_from("<III", d, off)
        off += 12
        vbytes = d[off:off + nv * 32]
        off += nv * 32
        verts = struct.unpack("<%df" % (nv * 8), vbytes)
        idx = struct.unpack_from("<%dH" % ni, d, off)
        off += ni * 2
        draws = [struct.unpack_from("<IIiI", d, off + i * 16) for i in range(nd)]
        off += nd * 16
        for (s, cnt, tex, fl) in draws:
            assert cnt % 3 == 0 and s + cnt <= ni, f"chunk {c} bad draw range"
            assert 0 <= tex < 667, f"chunk {c} tex {tex} out of range"
        if ni:
            assert max(idx) < nv, f"chunk {c} index out of range (stored u16)"
        chunks.append(dict(nv=nv, ni=ni, nd=nd, verts=verts, vbytes=vbytes,
                           idx=idx, draws=draws))
    assert off == len(d), f"consumed {off} != file size {len(d)}"
    return d, chunks


def tri_soup(chunks):
    """Every draw's triangles expanded to world-space vertex positions.
    Key = raw 12-byte xyz of each of the 3 corners, in index order."""
    soup = []
    for ch in chunks:
        vb = ch["vbytes"]
        pos = [vb[i * 32:i * 32 + 12] for i in range(ch["nv"])]
        idx = ch["idx"]
        for (s, cnt, tex, fl) in ch["draws"]:
            for t in range(s, s + cnt, 3):
                soup.append(pos[idx[t]] + pos[idx[t + 1]] + pos[idx[t + 2]])
    return soup


def layer_stats(chunks, layers):
    stats = {}
    for ch, layer in zip(chunks, layers):
        st = stats.setdefault(layer, dict(tris=0, draws=0, verts=0, chunks=0))
        st["tris"] += ch["ni"] // 3
        st["draws"] += ch["nd"]
        st["verts"] += ch["nv"]
        st["chunks"] += 1
    return stats


def chunk_audit(chunks, label):
    print(f"--- chunk audit: {label} ---")
    ok = True
    for i, ch in enumerate(chunks):
        distinct = len(set(ch["idx"]))
        mx = max(ch["idx"]) if ch["ni"] else -1
        good = ch["nv"] <= 60000 and distinct == ch["nv"] and mx == ch["nv"] - 1
        if label == "NEW":
            ok = ok and good
        print(f"  chunk {i:2d}: verts={ch['nv']:6d} tris={ch['ni'] // 3:6d} "
              f"draws={ch['nd']:3d} distinct_idx={distinct:6d} max_idx={mx:6d} "
              f"{'OK' if good else 'WRAP/OVER-CAP'}")
    return ok


def main():
    old_d, old = parse(OLD_PATH)
    new_d, new = parse(NEW_PATH)
    print(f"OLD: md5={hashlib.md5(old_d).hexdigest()} bytes={len(old_d)} "
          f"chunks={len(old)} verts={sum(c['nv'] for c in old)} "
          f"tris={sum(c['ni'] for c in old) // 3} draws={sum(c['nd'] for c in old)}")
    print(f"NEW: md5={hashlib.md5(new_d).hexdigest()} bytes={len(new_d)} "
          f"chunks={len(new)} verts={sum(c['nv'] for c in new)} "
          f"tris={sum(c['ni'] for c in new) // 3} draws={sum(c['nd'] for c in new)}")

    # ---- 1. per-layer census ----
    so = layer_stats(old, LAYERS_OLD)
    sn = layer_stats(new, LAYERS_NEW)
    print("--- per-layer ---")
    for layer in ("tfrag", "tie", "shrub"):
        print(f"  {layer:6s} OLD tris={so[layer]['tris']} draws={so[layer]['draws']} "
              f"verts={so[layer]['verts']} chunks={so[layer]['chunks']} | "
              f"NEW tris={sn[layer]['tris']} draws={sn[layer]['draws']} "
              f"verts={sn[layer]['verts']} chunks={sn[layer]['chunks']}")
        assert so[layer]["tris"] == EXPECTED_LAYER_TRIS[layer], layer
        assert sn[layer]["tris"] == EXPECTED_LAYER_TRIS[layer], layer
    total_old = sum(c["ni"] for c in old) // 3
    total_new = sum(c["ni"] for c in new) // 3
    assert total_old == total_new == 508695, (total_old, total_new)
    print(f"PROOF 1 PASS: total tris identical = {total_new}; per-layer tris "
          f"identical and match converter per-tree totals.")

    # ---- draw-sequence alignment: account for every added record ----
    def flat_draws(chunks):
        out = []
        for ci, ch in enumerate(chunks):
            for di, (s, cnt, tex, fl) in enumerate(ch["draws"]):
                out.append((ci, di, cnt // 3, tex, fl))
        return out
    fo, fn = flat_draws(old), flat_draws(new)
    splits = []
    i = j = 0
    while i < len(fo):
        oci, odi, otris, otex, ofl = fo[i]
        nci, ndi, ntris, ntex, nfl = fn[j]
        if (otris, otex, ofl) == (ntris, ntex, nfl):
            i += 1
            j += 1
        else:
            # old draw must equal the sum of the next two new records
            nci2, ndi2, ntris2, ntex2, nfl2 = fn[j + 1]
            assert otex == ntex == ntex2 and ofl == nfl == nfl2, (fo[i], fn[j], fn[j + 1])
            assert otris == ntris + ntris2, (fo[i], fn[j], fn[j + 1])
            splits.append((fo[i], fn[j], fn[j + 1]))
            i += 1
            j += 2
    assert j == len(fn), (j, len(fn))
    print(f"--- draw-sequence alignment: old {len(fo)} draws -> new {len(fn)} draws; "
          f"{len(splits)} split(s) ---")
    for o, a, b in splits:
        print(f"  SPLIT: old chunk {o[0]} draw {o[1]}: {o[2]} tris tex={o[3]} "
              f"flags=0x{o[4]:x}  ->  new chunk {a[0]} draw {a[1]}: {a[2]} tris "
              f"+ new chunk {b[0]} draw {b[1]}: {b[2]} tris (same tex/flags)")
    assert len(fn) - len(fo) == len(splits)
    print(f"PROOF 1b PASS: every added record accounted for "
          f"(+{len(fn) - len(fo)} record(s) = {len(splits)} split(s) x +1).")

    # ---- 2. triangle-soup equality ----
    # NOTE (measured, see village1-census.md): a naive whole-bundle soup
    # equality CANNOT hold, by construction of the bug being fixed. The
    # old chunk 8's indices are stored u16 in the file itself, already
    # wrapped at write time: its expanded soup IS the corruption
    # (25,862 of its 79,672 tris point at wrong verts). The provable
    # statements, both checked here, are:
    #   2a. soup of every draw EXCEPT the split draw: same multiset;
    #   2b. the split draw, in original tri order: every new tri equals
    #       the old tri at the same sequence position after unwrapping
    #       each stored index i to a vert in {i, i+65536} (the only two
    #       pre-wrap locals that write as i, chunk verts = 97,586).
    soup_old = tri_soup(old)
    soup_new = tri_soup(new)
    assert len(soup_old) == len(soup_new) == 508695
    s_old, s_new = sorted(soup_old), sorted(soup_new)
    print(f"--- triangle soup: {len(soup_old)} tris each ---")
    print(f"  sorted-soup sha256 OLD={hashlib.sha256(b''.join(s_old)).hexdigest()}")
    print(f"  sorted-soup sha256 NEW={hashlib.sha256(b''.join(s_new)).hexdigest()}")
    print(f"  whole-soup multisets equal: {s_old == s_new} "
          f"(expected False: old chunk 8 soup is the wrapped corruption)")

    def flat_draw_soups(chunks):
        out = []
        for ch in chunks:
            pos = [ch["vbytes"][i * 32:i * 32 + 12] for i in range(ch["nv"])]
            for (s, cnt, tex, fl) in ch["draws"]:
                out.append([pos[ch["idx"][t]] + pos[ch["idx"][t + 1]] +
                            pos[ch["idx"][t + 2]]
                            for t in range(s, s + cnt, 3)])
        return out
    dso, dsn = flat_draw_soups(old), flat_draw_soups(new)
    (o_rec, a_rec, b_rec) = splits[0]
    si = sum(c["nd"] for c in old[:o_rec[0]]) + o_rec[1]  # flat index of split draw
    rest_old = [t for i, ds in enumerate(dso) if i != si for t in ds]
    rest_new = [t for i, ds in enumerate(dsn) if i not in (si, si + 1) for t in ds]
    assert len(rest_old) == len(rest_new) == 508695 - 79672
    assert sorted(rest_old) == sorted(rest_new)
    print(f"PROOF 2a PASS: soup excluding the split draw ({len(rest_old)} tris, "
          f"{len(dso) - 1} draws) is exactly the same multiset in both bundles.")

    c8o = old[o_rec[0]]
    pos8 = [c8o["vbytes"][i * 32:i * 32 + 12] for i in range(c8o["nv"])]
    s0, cnt0, _, _ = c8o["draws"][o_rec[1]]
    stored = c8o["idx"][s0:s0 + cnt0]
    new_tris = dsn[si] + dsn[si + 1]
    old_tris = dso[si]
    assert len(new_tris) == len(old_tris) == 79672
    seq_same = 0
    first_diff = None
    for ti in range(len(new_tris)):
        if new_tris[ti] == old_tris[ti]:
            seq_same += 1
            continue
        if first_diff is None:
            first_diff = ti
        for k in range(3):
            st = stored[ti * 3 + k]
            cand = {pos8[st]}
            if st + 65536 < c8o["nv"]:
                cand.add(pos8[st + 65536])
            assert new_tris[ti][k * 12:(k + 1) * 12] in cand, (ti, k)
    print(f"  split draw in-order: {seq_same} tris byte-identical to old; "
          f"first wrapped tri at sequence index {first_diff}; "
          f"{len(new_tris) - seq_same} tris differ from old stored soup "
          f"(the wrapped ones).")
    print("PROOF 2b PASS: all 79,672 new split-draw tris match the old draw "
          "at the same sequence position under per-corner unwrapping "
          "{stored, stored+65536} — the new geometry is exactly the old "
          "draw unwrapped: no tri lost, duplicated, or moved relative to "
          "the source; the 25,862 differing tris are precisely the old "
          "file's corruption.")

    # ---- 3. new-bundle chunk invariants ----
    ok_new = chunk_audit(new, "NEW")
    assert ok_new
    print("PROOF 3 PASS: every NEW chunk verts<=60000, "
          "distinct_indices==vcount, max_index==vcount-1.")
    chunk_audit(old, "OLD (for contrast)")

    # ---- 4. old chunk 8 detail + location data ----
    c8 = old[8]
    print("--- OLD chunk 8 ---")
    for di, (s, cnt, tex, fl) in enumerate(c8["draws"]):
        print(f"  draw {di}: index_start={s} index_count={cnt} tris={cnt // 3} "
              f"tex={tex} flags=0x{fl:x}")
    v = c8["verts"]
    xs = v[0::8]; ys = v[1::8]; zs = v[2::8]
    n = c8["nv"]
    bounds = (min(xs), max(xs), min(ys), max(ys), min(zs), max(zs))
    centroid = (sum(xs) / n, sum(ys) / n, sum(zs) / n)
    tex_counts = Counter(tex for (_, _, tex, _) in
                         [(s, c, t, f) for (s, c, t, f) in c8["draws"]])
    draw_tex_tris = Counter()
    for (s, cnt, tex, fl) in c8["draws"]:
        draw_tex_tris[tex] += cnt // 3
    print(f"  verts={n} tris={c8['ni'] // 3} distinct_idx={len(set(c8['idx']))} "
          f"max_idx={max(c8['idx'])}")
    print(f"  bounds x[{bounds[0]:.2f},{bounds[1]:.2f}] y[{bounds[2]:.2f},{bounds[3]:.2f}] "
          f"z[{bounds[4]:.2f},{bounds[5]:.2f}]")
    print(f"  centroid=({centroid[0]:.2f},{centroid[1]:.2f},{centroid[2]:.2f})")
    print(f"  per-vertex y: min={min(ys):.2f} max={max(ys):.2f}; "
          f"frac verts y<0: {sum(1 for y in ys if y < 0) / n:.3f}; "
          f"y in [0,30): {sum(1 for y in ys if 0 <= y < 30) / n:.3f}; "
          f"y in [30,80): {sum(1 for y in ys if 30 <= y < 80) / n:.3f}; "
          f"y>=80: {sum(1 for y in ys if y >= 80) / n:.3f}")
    print(f"  draw tex tris: {dict(draw_tex_tris)}")
    # tri-area-weighted centroid + tex share by tri (position soup per tex not
    # needed: chunk 8 has the draws listed above)
    print("CENSUS PASS")


if __name__ == "__main__":
    main()
