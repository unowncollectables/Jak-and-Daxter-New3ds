#!/usr/bin/env python3
# Build 32, item 4 host check: vertex-colour carriage across the
# three geometry paths that can put a village1 triangle on screen:
#   preload (B30 path)  -- reads village1-full-shrub-geo0.bin
#   vstream (B31 path)  -- reads THE SAME village1-full-shrub-geo0.bin
#   LOD geo1 / geo2     -- village1-lod1.bin / village1-lod2.bin
# Device-side, both geo0 readers move the file bytes verbatim
# (loadRealData: fread into ch->verts; vsFinalizeChunk: memcpy from
# the staged file bytes) -- no colour transform exists in either
# loader, so the geo0 leg of the comparison is this file's own
# colour stream, read once. The LOD legs are separate converter
# outputs: if their colour streams differ in distribution from
# geo0's (in particular, if they carry white/unbaked colours),
# carriage is convicted on the converter's LOD path.
import struct, sys, math

VD = 32  # vertex: pos[3] uv[2] color[3], all f32

def parse(path):
    d = open(path, 'rb').read()
    assert d[:4] == b'J3DL', path
    ver, ntex = struct.unpack_from('<II', d, 4)
    assert ver == 3, (path, ver)
    off = 12
    for _ in range(ntex):
        w, h, fmt, ml, tb = struct.unpack_from('<HHBBI', d, off)
        off += 10 + tb
    nch, = struct.unpack_from('<I', d, off); off += 4
    chunks = []
    for _ in range(nch):
        vc, ic, dc = struct.unpack_from('<III', d, off); off += 12
        verts = d[off:off + vc * VD]; off += vc * VD
        off += ic * 2 + dc * 16
        cols = []
        xs, ys, zs = [], [], []
        for v in range(vc):
            b = v * VD
            x, y, z = struct.unpack_from('<fff', verts, b)
            r, g, bl = struct.unpack_from('<fff', verts, b + 20)
            xs.append(x); ys.append(y); zs.append(z)
            cols.append((r, g, bl))
        chunks.append(dict(vc=vc, ic=ic, cols=cols,
                           cen=(sum(xs)/vc, sum(ys)/vc, sum(zs)/vc)))
    return chunks

def stats(chunks, label):
    n = 0; sr = sg = sb = 0.0; white = 0; hot = 0
    mn = [1e9]*3; mx = [-1e9]*3
    for ch in chunks:
        for (r, g, b) in ch['cols']:
            n += 1; sr += r; sg += g; sb += b
            if r == 1.0 and g == 1.0 and b == 1.0: white += 1
            if r >= 0.999 and g >= 0.999 and b >= 0.999: hot += 1
            for i, v in enumerate((r, g, b)):
                mn[i] = min(mn[i], v); mx[i] = max(mx[i], v)
    print(f"{label}: chunks={len(chunks)} verts={n} "
          f"mean=({sr/n:.4f},{sg/n:.4f},{sb/n:.4f}) "
          f"min=({mn[0]:.3f},{mn[1]:.3f},{mn[2]:.3f}) "
          f"max=({mx[0]:.3f},{mx[1]:.3f},{mx[2]:.3f}) "
          f"white_exact={white} ({100.0*white/n:.2f}%) "
          f">=0.999={hot} ({100.0*hot/n:.2f}%)")
    return chunks

def chunk_mean(ch):
    n = len(ch['cols'])
    return tuple(sum(c[i] for c in ch['cols'])/n for i in range(3))

base = sys.argv[1] if len(sys.argv) > 1 else '.'
g0 = stats(parse(f"{base}/village1-full-shrub-geo0.bin"), "geo0 (preload==vstream source)")
g1 = stats(parse(f"{base}/village1-lod1.bin"), "lod1")
g2 = stats(parse(f"{base}/village1-lod2.bin"), "lod2")

# Matched-chunk comparison: pair each LOD chunk with the geo0 chunk
# whose centre is nearest (LOD chunking re-partitions space, so
# pairs are spatial neighbours, not the same triangles); compare
# mean colours. A carriage gap (white/unbaked LOD colours) shows
# as a systematic +delta toward 1.0.
for name, lod in (("lod1", g1), ("lod2", g2)):
    ds = []
    for ch in lod:
        best, bd = None, 1e18
        for c0 in g0:
            dd = sum((ch['cen'][i]-c0['cen'][i])**2 for i in range(3))
            if dd < bd: bd, best = dd, c0
        m_l, m_0 = chunk_mean(ch), chunk_mean(best)
        ds.append(tuple(m_l[i]-m_0[i] for i in range(3)))
    n = len(ds)
    print(f"{name} vs geo0 matched-chunk mean-colour delta: "
          f"({sum(d[0] for d in ds)/n:+.4f},{sum(d[1] for d in ds)/n:+.4f},"
          f"{sum(d[2] for d in ds)/n:+.4f}) over {n} chunks; "
          f"max |delta| channel = {max(abs(d[i]) for d in ds for i in range(3)):.4f}")
