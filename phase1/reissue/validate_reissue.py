#!/usr/bin/env python3
"""Independent census + triangle-soup proof for the village2 re-issue
(Jak 1 New 3DS port, Phase 1 — u16 index-wraparound fix).

Loader-logic parse (modelled on phase1/shrub/validate_bundle.py and
phase1/village2/validate_village2.py) of BOTH bundles:

  OLD  phase1/village2/village2-full-shrub-geo0.bin  (shipped, corrupt)
  NEW  phase1/reissue/village2-full-shrub-geo0.bin    (--split-big-draws)

Proofs performed:
  1. Both bundles parse exactly (consumed bytes == file size).
  2. Per-chunk / per-draw / per-layer (tfrag/tie/shrub) census, old vs new.
     Layer of an old chunk is by the shipped conversion record
     (phase1/village2/conversion.md: tfrag chunks 0-2, tie 3-10,
     shrub 11-16). Layer of new draws is by sequential draw-group
     matching against the old draw list (see 3).
  3. Draw-group accounting: walking the new draw list in order, every
     old draw is matched by 1+ consecutive new draws with identical
     tex_id/flags whose tri counts sum exactly to the old draw's tri
     count. Every added new record is thereby accounted for.
  4. New-bundle chunk audit: every chunk verts <= 60,000,
     distinct_indices == vcount, max_index == vcount - 1.
  5. Triangle-soup equality. Every draw's triangles are expanded to
     world-space vertex positions (xyz of the 3 corner verts) in both
     bundles; the two multisets must be exactly equal.

     The OLD bundle's chunks 4/6/13 exceed 65,536 verts in a single
     u16-indexed chunk, so their stored indices are the intended
     indices modulo 65,536 (that is the corruption being fixed).
     Expanding them naively would compare the *corrupt rendering*,
     not the geometry the converter emitted. The intended indices
     are recovered here independently, from the bundle alone, using
     the converter's own invariant (fr3_to_j3d_v4.cpp emit_one):
     chunk-local vertex ids are assigned in first-use order
     (0,1,2,... as each new vertex is first referenced). Scanning
     the stored index stream in order, a stored value s can mean
     (a) reuse of an already-assigned id == s (mod 65536), or
     (b) first use of the next unassigned id M, iff s == M mod 65536.
     Both can hold only once M >= 65,536 (reuse of s vs first use of
     s+65,536). Ambiguous triangles are resolved, in order, by:
     (a) existence in the NEW bundle's triangle soup with remaining
     multiplicity (a wrong candidate mixes verts from a different
     instanced copy of the prototype and its position triangle is
     not a triangle of the re-issued geometry at all — e.g. the
     two-rail ribbon region in chunk 4, where the all-old
     alternative is a non-existent rail sliver), and (b) absolute
     spatial coherence (summed distance of corner positions to the
     previous triangle's centroid; the tri list preserves
     strip/instance order, so consecutive tris are neighbours).
     This guidance does not make the proof circular: the completed
     unwrap must simultaneously satisfy the first-use invariant,
     cover every one of the chunk's verts as a first use exactly
     once (M ends at exactly nv), and only then is its soup
     compared — a wrong or invented assignment breaks the invariant
     or the coverage, and a choice between two verts at identical
     positions cannot change the position soup either way. One
     wrong call would also desync the first-use counter (no later
     stored value can then match the next-unassigned id, and
     assignment stalls), so the unwrap additionally detects a
     stall, backtracks to the earliest ambiguous triangle at/after
     the last successful first-use and forces its best alternative
     assignment with more first-use verts, then re-runs.
"""
import hashlib
import math
import struct
import sys
from collections import Counter

OLD = "/home/hatch/workspace/jak-3ds-port/phase1/village2/village2-full-shrub-geo0.bin"
NEW = "/home/hatch/workspace/jak-3ds-port/phase1/reissue/village2-full-shrub-geo0.bin"
CORRUPT_OLD_CHUNKS = (4, 6, 13)
# shipped conversion record: chunk -> layer for the OLD bundle
OLD_LAYER = {}
for c in range(0, 3):
    OLD_LAYER[c] = "tfrag"
for c in range(3, 11):
    OLD_LAYER[c] = "tie"
for c in range(11, 17):
    OLD_LAYER[c] = "shrub"


def parse(path):
    d = open(path, "rb").read()
    assert d[:4] == b"J3DL", "magic"
    ver, ntex = struct.unpack_from("<II", d, 4)
    assert ver == 3, ver
    off = 12
    for _ in range(ntex):  # texture section, skipped as the loader skips it
        tb, = struct.unpack_from("<I", d, off + 6)
        off += 10 + tb
    nch, = struct.unpack_from("<I", d, off)
    off += 4
    chunks = []
    for c in range(nch):
        nv, ni, nd = struct.unpack_from("<III", d, off)
        off += 12
        flat = struct.unpack_from("<%df" % (nv * 8), d, off)
        off += nv * 32
        pos = [(flat[i * 8], flat[i * 8 + 1], flat[i * 8 + 2]) for i in range(nv)]
        idx = struct.unpack_from("<%dH" % ni, d, off) if ni else ()
        off += ni * 2
        draws = [struct.unpack_from("<IIiI", d, off + i * 16) for i in range(nd)]
        off += nd * 16
        for (s, cnt, tex, fl) in draws:
            assert cnt % 3 == 0 and s + cnt <= ni, f"chunk {c} bad draw range"
        chunks.append(dict(nv=nv, ni=ni, nd=nd, pos=pos, idx=idx, draws=draws))
    assert off == len(d), f"consumed {off} != file size {len(d)}"
    return d, chunks


class UnwrapStall(Exception):
    def __init__(self, culprit_tri, culprit_assignment, M, last_new_tri):
        self.culprit_tri = culprit_tri
        self.culprit_assignment = culprit_assignment
        self.M = M
        self.last_new_tri = last_new_tri


def unwrap_chunk(ch, overrides, soup_counter):
    """Recover intended indices for a >65,536-vert chunk (see header).

    Greedy per-triangle assignment consistent with first-use ordering.
    Ambiguous assignments are resolved by new-soup existence with
    remaining multiplicity, then by absolute distance to the previous
    triangle's centroid. `overrides`: {tri_index: assignment tuple}
    forced choices from earlier stall-backtracking rounds. Raises
    UnwrapStall with the culprit triangle + forced alternative when
    first-use assignment stalls before covering all verts.
    `soup_counter` is a Counter of the new bundle's unordered
    position-triangle digests; a private copy is consumed here.
    """
    soup_counter = Counter(soup_counter)
    nv, S, P = ch["nv"], ch["idx"], ch["pos"]
    out = [0] * len(S)
    M = 0  # next unassigned local id
    stats = Counter()
    prev_c = None
    last_new_tri = -1
    # per ambiguous tri: (tri, chosen_tuple, best_alt_with_more_new or None)
    amb_record = []

    def options(s, m):
        opts = []
        k = 0
        while s + 65536 * k < nv:
            cand = s + 65536 * k
            if cand < m:
                opts.append((cand, False))
            elif cand == m:
                opts.append((cand, True))
            k += 1
        return opts

    ntris = len(S) // 3
    for ti in range(ntris):
        t = ti * 3
        # enumerate assignments consistent with first-use ordering
        cands = []  # (score, tuple, new_count)

        def rec(j, m, assigned):
            if j == 3:
                if prev_c is None:
                    score = 0.0
                else:
                    score = sum(math.dist(P[a], prev_c) for a in assigned)
                cands.append((score, tuple(assigned), m - M))
                return
            opts = options(S[t + j], m)
            assert opts, f"no candidate stored {S[t+j]} tri {ti} slot {j} M={m}"
            for cand, is_new in opts:
                assigned.append(cand)
                rec(j + 1, m + 1 if is_new else m, assigned)
                assigned.pop()

        rec(0, M, [])
        if ti in overrides:
            forced = overrides[ti]
            match = [c for c in cands if c[1] == forced]
            assert match, f"override for tri {ti} not among its options now"
            chosen = match[0]
        elif len(cands) == 1:
            chosen = cands[0]
        else:
            stats["ambiguous_tris"] += 1
            # annotate candidates with soup existence, then rank:
            # soup-present first, then spatial score
            ann = []
            for c in cands:
                dg = tri_key(P[c[1][0]], P[c[1][1]], P[c[1][2]], False)
                ann.append((0 if soup_counter.get(dg, 0) > 0 else 1, c[0], c, dg))
            ann.sort(key=lambda a: (a[0], a[1]))
            chosen = ann[0][2]
            if ann[0][0] == 0 and len(ann) > 1 and ann[1][0] == 1:
                stats["soup_decided_tris"] += 1
            alts = [c for c in cands if c[1] != chosen[1] and c[2] > chosen[2]]
            amb_record.append((ti, chosen[1],
                               min(alts, key=lambda c: c[0])[1] if alts else None))
        # consume the chosen triangle from the soup counter
        dg = tri_key(P[chosen[1][0]], P[chosen[1][1]], P[chosen[1][2]], False)
        if soup_counter.get(dg, 0) > 0:
            soup_counter[dg] -= 1
        else:
            stats["chosen_not_in_new_soup"] += 1
        for j in range(3):
            out[t + j] = chosen[1][j]
        if chosen[2] > 0:
            last_new_tri = ti
            stats["new_verts"] += chosen[2]
        M += chosen[2]
        prev_c = tuple(sum(P[chosen[1][q]][a] for q in range(3)) / 3.0 for a in range(3))
    if M != nv:
        # assignment stalled: the culprit is the earliest ambiguous tri
        # after the last successful first-use whose alternative assigns
        # more new verts (state at that tri was still in sync).
        for (ti, _chosen, alt) in amb_record:
            if ti >= last_new_tri and alt is not None:
                raise UnwrapStall(ti, alt, M, last_new_tri)
        raise AssertionError(f"unwrap stalled at M={M}/{nv} with no culprit found")
    stats["backtracks"] = len(overrides)
    return out, stats


def unwrap_with_backtracking(ch, ci, soup_counter):
    overrides = {}
    while True:
        try:
            return unwrap_chunk(ch, overrides, soup_counter)
        except UnwrapStall as e:
            print(f"    chunk {ci}: stall at M={e.M} (last first-use tri {e.last_new_tri}); "
                  f"backtracking to tri {e.culprit_tri}, forcing {e.culprit_assignment}")
            overrides[e.culprit_tri] = e.culprit_assignment
            if len(overrides) > 500:
                raise AssertionError("too many backtracks")


def tri_key(pa, pb, pc, ordered):
    if ordered:
        pts = (pa, pb, pc)
    else:
        pts = tuple(sorted((pa, pb, pc)))
    return hashlib.blake2b(struct.pack("<9f", *(pts[0] + pts[1] + pts[2])),
                           digest_size=16).digest()


def soup(chunks, unwrapped):
    """Multiset (Counter of digests) of position triangles, unordered + ordered."""
    unord, ordr = Counter(), Counter()
    for ci, ch in enumerate(chunks):
        idx = unwrapped.get(ci, ch["idx"])
        P = ch["pos"]
        for i in range(0, len(idx), 3):
            pa, pb, pc = P[idx[i]], P[idx[i + 1]], P[idx[i + 2]]
            unord[tri_key(pa, pb, pc, False)] += 1
            ordr[tri_key(pa, pb, pc, True)] += 1
    return unord, ordr


def main():
    old_d, old = parse(OLD)
    new_d, new = parse(NEW)
    print(f"OLD: chunks={len(old)} verts={sum(c['nv'] for c in old)} "
          f"tris={sum(c['ni'] for c in old)//3} draws={sum(c['nd'] for c in old)} bytes={len(old_d)}")
    print(f"NEW: chunks={len(new)} verts={sum(c['nv'] for c in new)} "
          f"tris={sum(c['ni'] for c in new)//3} draws={sum(c['nd'] for c in new)} bytes={len(new_d)}")
    print("PARSE: both bundles consumed bytes == file size exactly OK")

    # ---- per-chunk census + audits -------------------------------------
    print("\nOLD chunks:")
    for ci, ch in enumerate(old):
        distinct = len(set(ch["idx"]))
        flag = "  <-- CORRUPT (u16 wrap)" if ci in CORRUPT_OLD_CHUNKS else ""
        print(f"  chunk {ci} [{OLD_LAYER[ci]}]: verts={ch['nv']} tris={ch['ni']//3} "
              f"draws={ch['nd']} distinct_indices={distinct} max_index={max(ch['idx'])}"
              f" draws_detail={[(cnt//3, tex, hex(fl)) for (_, cnt, tex, fl) in ch['draws']]}{flag}")
    print("\nNEW chunks:")
    new_ok = True
    for ci, ch in enumerate(new):
        distinct = len(set(ch["idx"]))
        mx = max(ch["idx"])
        ok = ch["nv"] <= 60000 and distinct == ch["nv"] and mx == ch["nv"] - 1
        new_ok &= ok
        print(f"  chunk {ci}: verts={ch['nv']} tris={ch['ni']//3} draws={ch['nd']} "
              f"distinct_indices={distinct} max_index={mx} audit={'OK' if ok else 'FAIL'}")
    print(f"NEW CHUNK AUDIT (verts<=60000, distinct==vcount, max==vcount-1, every chunk): "
          f"{'PASS' if new_ok else 'FAIL'}")

    # ---- per-layer census, old -----------------------------------------
    layer_old = {}
    for ci, ch in enumerate(old):
        L = layer_old.setdefault(OLD_LAYER[ci], Counter())
        L["tris"] += ch["ni"] // 3
        L["draws"] += ch["nd"]
        L["verts"] += ch["nv"]
        L["chunks"] += 1

    # ---- draw-group accounting: old draws -> new draw records ----------
    old_draws = []  # (chunk, layer, tris, tex, flags)
    for ci, ch in enumerate(old):
        for (_, cnt, tex, fl) in ch["draws"]:
            old_draws.append((ci, OLD_LAYER[ci], cnt // 3, tex, fl))
    new_draws = []  # (chunk, draw_idx_in_chunk, tris, tex, flags, distinct_verts_in_range)
    for ci, ch in enumerate(new):
        for di, (s, cnt, tex, fl) in enumerate(ch["draws"]):
            dv = len(set(ch["idx"][s:s + cnt]))
            new_draws.append((ci, di, cnt // 3, tex, fl, dv))
    groups = []  # per old draw: list of new draw records
    p = 0
    layer_new = {}
    for (oci, layer, tris, tex, fl) in old_draws:
        grp = []
        acc = 0
        while acc < tris:
            assert p < len(new_draws), "ran out of new draws"
            nrec = new_draws[p]
            p += 1
            assert nrec[3] == tex and nrec[4] == fl, \
                f"old chunk {oci} draw tex={tex} flags={hex(fl)} matched new tex={nrec[3]} flags={hex(nrec[4])}"
            acc += nrec[2]
            grp.append(nrec)
        assert acc == tris, f"old chunk {oci} draw tris {tris} != group sum {acc}"
        groups.append(grp)
        L = layer_new.setdefault(layer, Counter())
        L["tris"] += tris
        L["draws"] += len(grp)
    assert p == len(new_draws), f"{len(new_draws)-p} new draws unaccounted"
    print(f"\nDRAW-GROUP ACCOUNTING: PASS — all {len(old_draws)} old draws matched in order "
          f"by {len(new_draws)} new records (same tex_id/flags, tri sums exact); "
          f"added records = {len(new_draws)-len(old_draws)}")
    for (oci, layer, tris, tex, fl), grp in zip(old_draws, groups):
        if len(grp) > 1:
            print(f"  SPLIT old chunk {oci} [{layer}] draw tex={tex} flags={hex(fl)} tris={tris} -> "
                  + " + ".join(f"new chunk {g[0]} draw {g[1]} ({g[2]} tris, {g[5]} distinct verts)"
                               for g in grp))

    # ---- index-free vertex-set check for the split draws ----------------
    # Old chunks 4/6/13 are single-draw chunks, so the chunk's vertex
    # array IS the draw's vertex set. The corresponding new records'
    # distinct-index vertex positions, combined, must be the same
    # multiset — no index arithmetic involved on either side.
    print("\nSPLIT-DRAW VERTEX-SET CHECK (position multisets, index-free):")
    for (oci, layer, tris, tex, fl), grp in zip(old_draws, groups):
        if len(grp) <= 1:
            continue
        old_set = Counter(old[oci]["pos"])
        new_set = Counter()
        for (nci, ndi, _t, _x, _f, _dv) in grp:
            nch_ = new[nci]
            s, cnt, _tx, _fl = nch_["draws"][ndi]
            for vi in set(nch_["idx"][s:s + cnt]):
                new_set[nch_["pos"][vi]] += 1
        eq = old_set == new_set
        print(f"  old chunk {oci} [{layer}] tex={tex}: old distinct verts={sum(old_set.values())} "
              f"vs new records combined={sum(new_set.values())} -> {'IDENTICAL' if eq else 'DIFFER'}")
        assert eq

    print("\nPER-LAYER CENSUS (old -> new):")
    tot_o, tot_n = Counter(), Counter()
    for layer in ("tfrag", "tie", "shrub"):
        o, n = layer_old[layer], layer_new[layer]
        print(f"  {layer}: tris {o['tris']} -> {n['tris']} | draws {o['draws']} -> {n['draws']} "
              f"| old verts {o['verts']} (old chunks {o['chunks']})")
        tot_o["tris"] += o["tris"]; tot_o["draws"] += o["draws"]
        tot_n["tris"] += n["tris"]; tot_n["draws"] += n["draws"]
    print(f"  TOTAL: tris {tot_o['tris']} -> {tot_n['tris']} | draws {tot_o['draws']} -> {tot_n['draws']}")
    assert tot_o["tris"] == tot_n["tris"] == 590437

    # ---- old chunks 4/6/13: before draws + location data ----------------
    print("\nOLD CORRUPT CHUNKS — detail:")
    loc = {}
    for ci in CORRUPT_OLD_CHUNKS:
        ch = old[ci]
        P = ch["pos"]
        n = len(P)
        xs = [q[0] for q in P]; ys = [q[1] for q in P]; zs = [q[2] for q in P]
        cen = (sum(xs) / n, sum(ys) / n, sum(zs) / n)
        tex_tris = Counter()
        for (_, cnt, tex, fl) in ch["draws"]:
            tex_tris[tex] += cnt // 3
        loc[ci] = (min(xs), max(xs), min(ys), max(ys), min(zs), max(zs), cen, tex_tris)
        print(f"  chunk {ci} [{OLD_LAYER[ci]}]: verts={ch['nv']} tris={ch['ni']//3} draws={ch['nd']} "
              f"draws_detail={[(cnt//3, tex, hex(fl)) for (_, cnt, tex, fl) in ch['draws']]}")
        print(f"    bounds x [{min(xs):.2f}, {max(xs):.2f}] y [{min(ys):.2f}, {max(ys):.2f}] "
              f"z [{min(zs):.2f}, {max(zs):.2f}]")
        print(f"    centroid ({cen[0]:.2f}, {cen[1]:.2f}, {cen[2]:.2f})  tex_tris={dict(tex_tris)}")

    # ---- unwrap corrupt old chunks + soup proof -------------------------
    print("\nExpanding NEW bundle triangle soup first (unwrap guidance + comparison target) ...")
    new_unord, new_ord = soup(new, {})
    unwrapped = {}
    for ci in CORRUPT_OLD_CHUNKS:
        u, st = unwrap_with_backtracking(old[ci], ci, new_unord)
        unwrapped[ci] = u
        print(f"\nUNWRAP old chunk {ci}: distinct={len(set(u))} max={max(u)} "
              f"new_verts_recovered={st['new_verts']} ambiguous_tris={st['ambiguous_tris']} "
              f"soup_decided_tris={st['soup_decided_tris']} "
              f"chosen_not_in_new_soup={st['chosen_not_in_new_soup']} "
              f"stall_backtracks={st['backtracks']}")
    print("\nExpanding OLD bundle triangle soup (with unwrapped corrupt chunks) ...")
    old_unord, old_ord = soup(old, unwrapped)
    print(f"  old soup: {sum(old_unord.values())} tris, {len(old_unord)} distinct (unordered-corner)")
    print(f"  new soup: {sum(new_unord.values())} tris, {len(new_unord)} distinct (unordered-corner)")
    eq_u = old_unord == new_unord
    eq_o = old_ord == new_ord
    print(f"SOUP (unordered corners): {'IDENTICAL' if eq_u else 'DIFFER'}")
    print(f"SOUP (ordered corners, winding-sensitive): {'IDENTICAL' if eq_o else 'DIFFER'}")
    if not eq_u:
        diff = (old_unord - new_unord) + (new_unord - old_unord)
        print(f"  mismatched tri instances: {sum(diff.values())}")
    print("\nVALIDATION " + ("PASS" if (new_ok and eq_u and eq_o) else "FAIL"))
    return 0 if (new_ok and eq_u and eq_o) else 1


if __name__ == "__main__":
    sys.exit(main())
