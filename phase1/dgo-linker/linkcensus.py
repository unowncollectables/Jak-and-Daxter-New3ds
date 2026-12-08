#!/usr/bin/env python3
"""Parse V2 link tables inside V4 objects of a DGO; cross-check the
referenced symbol/type names against gk-lite's B68 manifest tables."""
import struct, sys, re

# --- manifest name sets (read as text) ---
mh = open('/home/hatch/workspace/jak-3ds-port/returned/phase1/spike2-b68/source/gkmanifest.h').read()
def names(block_start, text):
    i = text.index(block_start)
    j = text.index('};', i)
    return set(re.findall(r'"((?:[^"\\]|\\.)*)"', text[i:j]))
SYMS = names('gk_sym_names[GK_SYM_COUNT]', mh)
TYPES = names('gk_type_names[GK_TYPE_COUNT]', mh)
print(f"manifest: {len(SYMS)} syms, {len(TYPES)} types")

def parse_offsets(data, p):
    """Upstream jak1_work_v2 OFFSETS state. Returns (end_ptr, n_fixups)."""
    fixups = 0
    if data[p] == 0:
        return p + 1, 0
    toggle = 0  # 0=seek, 1=fix
    while True:  # outer
        while True:  # inner
            count = data[p]; p += 1
            if toggle == 1:
                fixups += count
            if count != 0xFF:
                break
            if data[p] == 0:
                p += 1; toggle ^= 1
        toggle ^= 1
        if data[p] == 0:
            break
    return p + 1, fixups

def parse_symlink2(data, p):
    """c_symlink2 delta chain. Returns (end_ptr, n_links)."""
    n = 0
    while True:
        v = data[p]; nxt = p + 1; result = v
        if result & 3:
            result = (data[p+1] << 8) | v; nxt = p + 2
            if result & 2:
                result = (data[p+2] << 16) | result; nxt = p + 3
                if result & 1:
                    result = (data[p+3] << 24) | result; nxt = p + 4
        p = nxt; n += 1
        if data[p] == 0:
            return p + 1, n

def parse_link_table(data, link_at, link_len):
    """Returns dict with fixups, symrefs{name:links}, typerefs{name:links}."""
    out = {'fixups': 0, 'syms': {}, 'types': {}}
    tag, ln, ver = struct.unpack_from('<III', data, link_at)
    assert tag == 0xFFFFFFFF and ver == 2, (hex(tag), ver)
    p, out['fixups'] = parse_offsets(data, link_at + 12)
    end = link_at + 12 + ln  # link data total = hdr(12) + length? length counts from after tag? measured: len=128 for tpage-416 incl 12-byte hdr? verify by end bound
    while p < link_at + ln + 4 and data[p] != 0:
        flag = data[p]; p += 1
        is_type = bool(flag & 0x80)
        if not is_type and flag > 9:
            p -= 1  # upstream quirk: byte was the name's first char
        e = data.index(b'\0', p)
        name = data[p:e].decode('ascii', 'replace'); p = e + 1
        p, n = parse_symlink2(data, p)
        tgt = out['types'] if is_type else out['syms']
        tgt[name] = tgt.get(name, 0) + n
    out['end'] = p
    out['link_len_field'] = ln
    return out

def census(path):
    data = open(path, 'rb').read()
    count, = struct.unpack_from('<I', data, 0)
    off = 64
    agg = {'fixups': 0, 'syms': {}, 'types': {}, 'objs': 0, 'bad': []}
    for i in range(count):
        size, = struct.unpack_from('<I', data, off)
        oname = data[off+4:off+64].split(b'\0')[0].decode('ascii', 'replace')
        p = off + 64
        w0, = struct.unpack_from('<I', data, p)
        if w0 == 0xFFFFFFFF and size >= 16:
            ln, ver, cs = struct.unpack_from('<III', data, p+4)
            if ver == 4:
                try:
                    r = parse_link_table(data, p + 16 + cs, ln)
                    agg['fixups'] += r['fixups']
                    for k, v in r['syms'].items(): agg['syms'][k] = agg['syms'].get(k, 0) + v
                    for k, v in r['types'].items(): agg['types'][k] = agg['types'].get(k, 0) + v
                    agg['objs'] += 1
                except Exception as ex:
                    agg['bad'].append((oname, repr(ex)))
        off += 64 + size + ((-size) % 16)
    print(f"== {path}: V4 objs parsed={agg['objs']} ptr_fixups={agg['fixups']} bad={agg['bad']}")
    us = {k: v for k, v in agg['syms'].items() if k not in SYMS}
    ut = {k: v for k, v in agg['types'].items() if k not in TYPES}
    print(f"   sym names referenced={len(agg['syms'])} links={sum(agg['syms'].values())} unresolved_names={len(us)} unresolved_links={sum(us.values())}")
    for k, v in sorted(us.items()): print(f"     MISS sym {k} x{v}")
    print(f"   type names referenced={len(agg['types'])} links={sum(agg['types'].values())} unresolved_names={len(ut)} unresolved_links={sum(ut.values())}")
    for k, v in sorted(ut.items()): print(f"     MISS type {k} x{v}")

for p in sys.argv[1:]:
    census(p)
