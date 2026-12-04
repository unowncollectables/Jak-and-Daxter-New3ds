#!/usr/bin/env python3
"""Independent host validation for the village2 bundles (Lane A, Dec 4 2026).
Mirrors validate_bundle.py's loader-logic parse but parameterised for
village2 (737 textures), plus a J3DT re-parse. No prefix check (there is
no earlier village2 bundle to be a prefix of)."""
import struct, sys
from collections import Counter

GEO = "village2-full-shrub-geo0.bin"
TEX = "village2.j3dt"
NTEX = 737

d = open(GEO, "rb").read()
assert d[:4] == b"J3DL", "geo magic"
ver, ntex = struct.unpack_from("<II", d, 4)
assert ver == 3 and ntex == 0, (ver, ntex)  # geometry-only bundle
off = 12
nch, = struct.unpack_from("<I", d, off); off += 4
tot_v = tot_i = tot_d = 0
tex_used = Counter()
chunk_rows = []
for c in range(nch):
    nv, ni, nd = struct.unpack_from("<III", d, off); off += 12
    off += nv * 32  # verts (32 B each)
    idx = struct.unpack_from("<%dH" % ni, d, off); off += ni * 2
    assert ni == 0 or max(idx) < nv, f"chunk {c} index out of range"
    draws = [struct.unpack_from("<IIiI", d, off + i * 16) for i in range(nd)]
    off += nd * 16
    for (s, cnt, tex, fl) in draws:
        assert cnt % 3 == 0 and s + cnt <= ni, f"chunk {c} bad draw range"
        assert 0 <= tex < NTEX, f"chunk {c} tex {tex} out of range"
        tex_used[tex] += 1
    tot_v += nv; tot_i += ni; tot_d += nd
    chunk_rows.append((c, nv, ni // 3, nd))
assert off == len(d), f"geo consumed {off} != file size {len(d)}"
print(f"GEO PASS: chunks={nch} verts={tot_v} tris={tot_i//3} draws={tot_d} bytes={len(d)}")
for r in chunk_rows: print(f"  chunk {r[0]}: verts={r[1]} tris={r[2]} draws={r[3]}")
print(f"  distinct tex_ids referenced by geometry: {len(tex_used)} "
      f"(min {min(tex_used)}, max {max(tex_used)})")

t = open(TEX, "rb").read()
magic, tver, count, idx_count, total, _res = struct.unpack_from("<4sIIIII", t, 0)
assert magic == b"J3DT" and tver == 1 and total == len(t), (magic, tver, total, len(t))
assert count == NTEX and idx_count == 0, (count, idx_count)
fmts = Counter(); payload = 0; prev_end = None
for i in range(count):
    rec = t[24 + i * 76: 24 + (i + 1) * 76]
    src_w, src_h, pad_w, pad_h, fmt, flags, mips, doff, dbytes = struct.unpack_from("<IIIIIIIII", rec, 0)
    assert fmt <= 4 and doff % 8 == 0 and doff + dbytes <= len(t), (i, fmt, doff, dbytes)
    if prev_end is not None: assert doff >= prev_end, f"record {i} payload overlaps"
    prev_end = doff + dbytes
    fmts[fmt] += 1; payload += dbytes
names = {0: "ETC1", 1: "ETC1A4", 2: "RGB565", 3: "RGBA5551", 4: "RGBA8"}
print(f"TEX PASS: count={count} index_tex={idx_count} payload={payload} file={len(t)}")
for f in sorted(fmts): print(f"  {names[f]}: {fmts[f]}")
print("VALIDATION PASS")
