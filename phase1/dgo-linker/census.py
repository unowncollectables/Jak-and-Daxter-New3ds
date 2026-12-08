#!/usr/bin/env python3
"""DGO container + object census (read-only measurement).

Parses the DGO container exactly as gk-lite's bootWalkCgo does
(u32 count, 60-byte name; per object u32 size, 60-byte name, payload,
16-byte alignment), then classifies each object payload:
  - first word 0xFFFFFFFF -> link-header-first; read LinkHeaderV4
    fields (length, version, code_size) per common/link_types.h.
  - otherwise -> code/data-first; scan the payload tail for a
    0xFFFFFFFF tag (v2/v4 link block at end) and report its offset.
"""
import struct, sys

def parse(path):
    data = open(path, 'rb').read()
    count, = struct.unpack_from('<I', data, 0)
    name = data[4:64].split(b'\0')[0].decode('ascii', 'replace')
    print(f"== {path}: container name={name} objs={count} file={len(data)}")
    off = 64
    tot_payload = 0
    classes = {}
    for i in range(count):
        size, = struct.unpack_from('<I', data, off)
        oname = data[off+4:off+64].split(b'\0')[0].decode('ascii', 'replace')
        payload = data[off+64:off+64+size]
        tot_payload += size
        w0, = struct.unpack_from('<I', payload, 0) if size >= 4 else (0,)
        extra = ""
        if w0 == 0xFFFFFFFF and size >= 16:
            ln, ver, cs = struct.unpack_from('<III', payload, 4)
            extra = f" linkhdr len={ln} version={ver} code_size={cs}"
            cls = f"linkfirst-v{ver}"
        elif w0 == 0xFFFFFFFF:
            cls = "linkfirst-short"; extra = ""
        else:
            # scan last 64KB for a link tag at end-side
            tail = payload[max(0, size-65536):]
            idx = tail.rfind(struct.pack('<I', 0xFFFFFFFF))
            cls = "codefirst"
            if idx >= 0:
                absidx = max(0, size-65536) + idx
                extra = f" tail_tag_at={absidx} (payload_end-{(size-absidx)})"
            else:
                extra = " no-tail-tag-in-64k"
        classes[cls] = classes.get(cls, 0) + 1
        print(f"  [{i:2d}] {oname:28s} size={size:8d} first={w0:08x}{extra}")
        off += 64 + size
        off += (-size) % 16  # payload padded to 16 (walk skips pad after payload)
        # NOTE: container stride per bootWalkCgo: header 64 + size + pad(size)
    print(f"  TOTAL payload={tot_payload} classes={classes} end_off={off} file={len(data)}")

for p in sys.argv[1:]:
    parse(p)
