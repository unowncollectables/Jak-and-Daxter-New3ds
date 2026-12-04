#!/usr/bin/env python3
"""Host validator for J3DM v1 bundles (loader-logic parse).
Mirrors what the device loader will do: walk the file, check every
count, index range, weight sum and tex id, and report per-model stats.
Usage: validate_j3dm.py <file.j3dm> [level-texture-count]
"""
import struct
import sys
from collections import Counter

path = sys.argv[1]
tex_count = int(sys.argv[2]) if len(sys.argv) > 2 else 667
data = open(path, "rb").read()
off = 0
magic, version, nmodels = struct.unpack_from("<4sII", data, off)
off += 12
assert magic == b"J3DM", magic
assert version == 1, version
print(f"J3DM v{version}: {nmodels} models, {len(data)} bytes")

tot_v = tot_i = tot_d = tot_t = 0
for mi in range(nmodels):
    (name_len,) = struct.unpack_from("<H", data, off)
    off += 2
    name = data[off : off + name_len].decode()
    off += name_len
    max_bones, vc, ic, dc = struct.unpack_from("<IIII", data, off)
    off += 16
    verts = []
    for i in range(vc):
        vals = struct.unpack_from("<3f3f2f4B3Bx3f", data, off)
        off += 52
        pos, nrm, uv = vals[0:3], vals[3:6], vals[6:8]
        rgba, mats, weights = vals[8:12], vals[12:15], vals[15:18]
        verts.append((pos, mats, weights))
    idx = struct.unpack_from("<%dH" % ic, data, off)
    off += ic * 2
    draws = []
    for d in range(dc):
        istart, icount, tex, flags, eye = struct.unpack_from("<IIiIi", data, off)
        off += 20
        draws.append((istart, icount, tex, flags, eye))
    assert ic % 3 == 0, (name, ic)
    assert max(idx) < vc, (name, max(idx), vc)
    for istart, icount, tex, flags, eye in draws:
        assert istart + icount <= ic, (name, istart, icount, ic)
        assert -1 <= tex < tex_count, (name, tex)
    mats_used = set()
    werr = 0.0
    infl = Counter()
    for pos, mats, weights in verts:
        mats_used.update(mats)
        s = sum(weights)
        if s > 0.001:
            werr = max(werr, abs(s - 1.0))
            infl[sum(1 for w in weights if w > 0.001)] += 1
    assert max(mats_used) <= max_bones, (name, max(mats_used), max_bones)
    assert werr < 0.01, (name, werr)
    tot_v += vc
    tot_i += ic
    tot_d += dc
    tot_t += ic // 3
    if name == "sage-lod0":
        print(f"  {name}: bones={max_bones} verts={vc} tris={ic//3} draws={dc} "
              f"mats_used={len(mats_used)} influence histogram={dict(sorted(infl.items()))}")
print(f"TOTAL: verts={tot_v} indices={tot_i} draws={tot_d} tris={tot_t}")
assert off == len(data), (off, len(data))
print("consumed == file size: OK")
