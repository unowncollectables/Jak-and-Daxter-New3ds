#!/usr/bin/env python3
"""merge_j3dt.py — Lane A: merge two J3DT texture bundles into one.

Usage: merge_j3dt.py <base.j3dt> <add.j3dt> <out.j3dt>

Layout of the output follows TEXTURE-SPEC.md: 24 B header, then ALL
records (base's first, then add's), then the payload regions (base's
payload span copied verbatim, then add's). Every record field is
preserved byte-for-byte except data_offset, which is shifted so each
payload keeps its original relative position inside its own span:

  shift_base = new_payload_base - base_payload_base
  shift_add  = new_payload_base + base_payload_span - add_payload_base

where new_payload_base = align8(24 + (n_base + n_add) * 76) and each
file's payload base/span is [min(data_offset), file_size).

NOTE on the base file's records: a literal zero-shift merge is
impossible in this layout — the record array grows by n_add records
*before* the payload region, so the base payloads (and therefore
their data_offsets) must move by exactly the record-array growth.
Payload BYTES are byte-identical; all other record fields are
identical. Header: tex_count = n_base + n_add; index_tex_count is
taken from the ADD file (the device loader in spike2-b11 never reads
header offset 12 — it reads count@8 and per-record fields only — so
this field is bookkeeping only); total_bytes = new file size.

After writing, the merged file is verified with a parse mirroring
the device loader's checks (count <= 1024, record bounds, per-level
size math vs data_bytes) plus an equivalence check that each half
parses to the same records (modulo data_offset) and payload bytes as
its source file.
"""
import struct
import sys

HDR = struct.Struct("<4sIIIII")  # magic, version, tex_count, index_tex_count, total_bytes, reserved
REC = 76


def parse(path):
    data = open(path, "rb").read()
    magic, version, count, idx_count, total, reserved = HDR.unpack_from(data, 0)
    assert magic == b"J3DT" and version == 1, (path, magic, version)
    assert total == len(data), (path, total, len(data))
    recs = []
    for i in range(count):
        rec = data[24 + i * REC : 24 + (i + 1) * REC]
        (data_offset,) = struct.unpack_from("<I", rec, 28)
        recs.append((rec, data_offset))
    base = min(o for _, o in recs)
    return data, count, idx_count, recs, base


def level_bytes(fmt, sw, sh):
    if fmt == 0:  # ETC1
        return (sw // 4) * (sh // 4) * 8
    if fmt == 1:  # ETC1A4
        return (sw // 4) * (sh // 4) * 16
    if fmt in (2, 3):  # RGB565 / RGBA5551
        return sw * sh * 2
    return sw * sh * 4  # RGBA8


def check_bundle(data, count, label):
    """Mirror of spike2-b11 loadTextureBundle's checks + spec size math."""
    assert count > 0 and count <= 1024, (label, count)  # MAX_TEXTURES in main.c
    assert 24 + count * REC <= len(data), label
    for i in range(count):
        rec = data[24 + i * REC : 24 + (i + 1) * REC]
        src_w, src_h, pad_w, pad_h, fmt, flags, mips, doff, dbytes = struct.unpack_from(
            "<IIIIIIIII", rec, 0)
        assert fmt <= 4, (label, i, fmt)
        assert pad_w and pad_h and mips >= 1, (label, i)
        assert doff % 8 == 0, (label, i, doff)
        assert doff + dbytes <= len(data), (label, i, doff, dbytes)
        # per-level size math (TEXTURE-SPEC): dims halve until both <= 8;
        # each level stored padded to max(8, dim) rounded up to a multiple of 8.
        w, h, total = pad_w, pad_h, 0
        for _ in range(mips):
            sw = max(8, (w + 7) & ~7)
            sh = max(8, (h + 7) & ~7)
            total += level_bytes(fmt, sw, sh)
            w, h = max(1, w // 2), max(1, h // 2)
        assert total == dbytes, (label, i, total, dbytes)
    print(f"  {label}: loader-mirror checks PASS ({count} records)")


def main():
    base_path, add_path, out_path = sys.argv[1], sys.argv[2], sys.argv[3]
    b_data, b_count, b_idx, b_recs, b_base = parse(base_path)
    a_data, a_count, a_idx, a_recs, a_base = parse(add_path)
    b_span = len(b_data) - b_base
    a_span = len(a_data) - a_base

    total_count = b_count + a_count
    new_base = (24 + total_count * REC + 7) & ~7
    shift_b = new_base - b_base
    shift_a = new_base + b_span - a_base
    new_size = new_base + b_span + a_span
    print(f"base: {b_count} tex, payload base {b_base}, span {b_span}, shift +{shift_b}")
    print(f"add : {a_count} tex, payload base {a_base}, span {a_span}, shift +{shift_a}")
    print(f"merged: {total_count} tex, payload base {new_base}, size {new_size}")

    out = bytearray()
    out += HDR.pack(b"J3DT", 1, total_count, a_idx, new_size, 0)
    for recs, shift in ((b_recs, shift_b), (a_recs, shift_a)):
        for rec, old_off in recs:
            r = bytearray(rec)
            struct.pack_into("<I", r, 28, old_off + shift)
            out += r
    assert len(out) <= new_base
    out += b"\0" * (new_base - len(out))
    out += b_data[b_base:]
    out += a_data[a_base:]
    assert len(out) == new_size, (len(out), new_size)
    open(out_path, "wb").write(out)
    print(f"wrote {out_path}: {new_size} bytes")

    # ---- host verification of the merged file ----
    print("verify merged:")
    m_data, m_count, m_idx, m_recs, _ = parse(out_path)
    assert m_count == total_count and m_idx == a_idx
    check_bundle(m_data, m_count, out_path)
    # equivalence: each half = source records modulo data_offset, payloads identical
    for label, src_data, src_recs, shift, start in (
        ("base", b_data, b_recs, shift_b, 0),
        ("add", a_data, a_recs, shift_a, b_count),
    ):
        for j, (rec, old_off) in enumerate(src_recs):
            m_rec, m_off = m_recs[start + j]
            assert m_off == old_off + shift, (label, j, m_off, old_off + shift)
            assert m_rec[:28] == rec[:28] and m_rec[32:] == rec[32:], (label, j)
            (dbytes,) = struct.unpack_from("<I", rec, 32)
            assert m_data[m_off : m_off + dbytes] == src_data[old_off : old_off + dbytes], (
                label, j)
        print(f"  {label} half: {len(src_recs)} records + payloads identical to source "
              f"(data_offset +{shift} only)")
    print("MERGE VERIFY: PASS")


if __name__ == "__main__":
    main()
