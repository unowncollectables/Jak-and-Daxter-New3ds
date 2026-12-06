#!/usr/bin/env python3
"""Merge per-geo J3TT files into one J3TL sidecar per level.
J3TT: 'J3TT' u32 ver=1 u32 tree_count, per tree 16B record:
  u8 category, u8 reserved[3], u32 first_chunk, u32 chunk_count, u32 tris
J3TL: 'J3TL' u32 ver=1 u32 ngeo=3, then per geo: u32 tree_count + records.
usage: merge_trees.py <out.j3tl> <geo0.j3tt> <geo1.j3tt> <geo2.j3tt>
"""
import struct, sys

def read_j3tt(p):
    d = open(p, 'rb').read()
    assert d[:4] == b'J3TT', p
    ver, n = struct.unpack_from('<II', d, 4)
    assert ver == 1 and len(d) == 12 + n * 16, (p, ver, n, len(d))
    return d[12:]

def main():
    out, ins = sys.argv[1], sys.argv[2:]
    assert len(ins) == 3
    recs = [read_j3tt(p) for p in ins]
    with open(out, 'wb') as f:
        f.write(b'J3TL')
        f.write(struct.pack('<II', 1, 3))
        for r in recs:
            f.write(struct.pack('<I', len(r) // 16))
            f.write(r)
    print(f"wrote {out}: geos=3 trees={[len(r)//16 for r in recs]} bytes={12 + sum(4+len(r) for r in recs)}")

if __name__ == '__main__':
    main()
