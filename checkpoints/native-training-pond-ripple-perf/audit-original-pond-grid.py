#!/usr/bin/env python3
"""Read-only audit of the stock pond's packed 16 x 16 visual lookup.

Run on a local TRA.DGO from the matching original Jak 1 build. Prints only
structural statistics by default. Optional builder output stays owner-local.
The visual byte lookup is not the separate ripple-find-height physics query.
"""
import argparse
import collections
import json
import math
from pathlib import Path
import struct


def check(condition, message):
    if not condition:
        raise ValueError(message)


def span(data, offset, length, label):
    check(offset >= 0 and length >= 0 and offset + length <= len(data),
          f"{label}: outside original data bounds")
    return data[offset:offset + length]


def u16(data, offset, label):
    return struct.unpack("<H", span(data, offset, 2, label))[0]


def u32(data, offset, label):
    return struct.unpack("<I", span(data, offset, 4, label))[0]


def align16(val):
    return (val + 15) & ~15


def original_effect(data):
    pos, entries = 64, u32(data, 0, "DGO entry count")
    check(1 <= entries <= 4096, "unexpected DGO entry count")
    for _ in range(entries):
        size = u32(data, pos, "DGO object size")
        name = span(data, pos + 4, 60, "DGO object name").split(b"\x00", 1)[0]
        obj = span(data, pos + 64, size, "DGO object")
        pos += 64 + align16(size)
        if name != b"water-anim-training":
            continue
        tag, link_size, version, data_size = struct.unpack("<4I", span(obj, 0, 16, "V4 header"))
        check(tag == 0xFFFFFFFF and version == 4 and 16 + data_size + link_size <= len(obj),
              "unexpected V4 layout for water art")
        contents = span(obj, 16, data_size, "original water data")
        model = u32(contents, 36, "pond art entry")
        check(model >= 4 and u32(contents, model + 52, "effect count") == 1,
              "expected a single original pond effect")
        effect = model + 108
        check(span(contents, effect + 17, 1, "effect bits")[0] & 4 != 0,
              "expected the original ripple effect bit")
        return contents, effect
    raise ValueError("original training-water art not found")


def read_packed_pond(data):
    tag, version, tex_count = struct.unpack("<4sII", span(data, 0, 12, "J3DL header"))
    check(tag == b"J3DL" and version == 3 and tex_count <= 4096,
          "unexpected packed terrain format")
    offset = 12
    for _ in range(tex_count):
        size = u32(data, offset + 6, "texture payload length")
        offset += 10 + size
        check(offset <= len(data), "truncated texture payload")
    chunks = u32(data, offset, "chunk count")
    check(chunks == 51, "expected canonical Geyser terrain with 51 chunks")
    offset += 4
    for _ in range(chunks):
        verts, indices, draws = struct.unpack("<III", span(data, offset, 12, "chunk"))
        vertex_start = offset + 12
        offset = vertex_start + 32 * verts + 2 * indices + 16 * draws
        check(offset <= len(data), "truncated chunk")
    check((verts, indices, draws) == (1271, 4560, 1) and offset == len(data),
          "unexpected final pond chunk shape")
    rows = [struct.unpack_from("<3f", data, vertex_start + 32 * i) for i in range(verts)]
    check(all(y == 16.0 and math.isfinite(x) and math.isfinite(z) for x, y, z in rows),
          "unexpected packed pond positions")
    return rows


def audit(contents, effect, mesh=None, selectors=None):
    geo = u32(contents, effect, "geo")
    control = u32(contents, effect + 4, "controls")
    coords = u32(contents, effect + 8, "raw visual selectors")
    counts = u32(contents, effect + 12, "selector counts")
    groups = u16(contents, effect + 18, "fragment count")
    check(1 <= groups <= 256 and min(geo, control, coords, counts) >= 4,
          "invalid original effect pointers or fragment count")
    scale = struct.unpack("<f", span(contents, effect - 80, 4, "model position scale"))[0]
    check(math.isfinite(scale) and scale > 0, "invalid model position scale")
    check(selectors is None or mesh is not None, "output requires verified terrain")
    stored = bytearray() if selectors is not None else None
    taken = 0
    max_error_m = 0.0
    cells, high_bits = collections.Counter(), collections.Counter()
    raw_min = [255, 255]
    raw_max = [0, 0]
    for fragment in range(groups):
        unsigned_four, lump_four, fp_quads, xfers = span(contents, control, 4, "control")
        span(contents, control + 4, 2 * xfers, "matrix transfers")
        count = span(contents, counts, 1, "fragment selector count")[0]
        check(1 <= count and count * 12 <= lump_four * 4, "invalid selector count for vertex payload")
        table = span(contents, coords, align16(2 * count), "padded selector table")
        header = span(contents, geo, 16, "packet header")
        vertex_start = geo + 16 * ((unsigned_four + 3) // 4)
        float_start = vertex_start + 16 * ((lump_four + 3) // 4)
        check(header[10] * 16 == float_start - geo,
              "control and packet floating offset differ")
        check(header[11] * 16 == float_start - geo + 16 * fp_quads,
              "control and packet total size differ")
        # ripple-apply-wave-table writes into the vertex payload following
        # the unsigned-four bytes. Each selector pair supplies two nibbles.
        span(contents, vertex_start, count * 12, "packed visual vertex payload")
        additions = struct.unpack("<3f", span(contents, float_start, 12, "position additions"))
        for j in range(count):
            x, z = table[2 * j:2 * (j + 1)]
            if mesh is not None:
                check(taken < len(mesh), "more original vertices than packed vertices")
                # VIF unsigned-byte unpack with the original position row.
                # The terrain pack applied the authored actor's XYZ translation.
                packed = span(contents, vertex_start + 12 * j, 12, "original vertex")
                local = tuple((struct.unpack("<f", struct.pack("<I", 0x4B010000 + packed[3 + 4 * i]))[0]
                               + additions[i]) * scale / 4096.0 for i in range(3))
                world = (local[0] - 1240.0, local[1] + 16.0, local[2] + 936.0)
                component_error = tuple(abs(a - b) for a, b in zip(world, mesh[taken]))
                check(all(math.isfinite(e) and e <= 0.0002 for e in component_error),
                      "packed vertex order or original position differs")
                max_error_m = max(max_error_m, *component_error)
                taken += 1
            cell = ((z & 15) << 4) | (x & 15)
            cells[cell] += 1
            if stored is not None:
                stored.append(cell)
            high_bits[(bool(x & 0xF0), bool(z & 0xF0))] += 1
            raw_min = [min(raw_min[0], x), min(raw_min[1], z)]
            raw_max = [max(raw_max[0], x), max(raw_max[1], z)]
        geo = float_start + 16 * fp_quads
        control += 4 + 2 * xfers
        counts += 2
        coords += align16(2 * count)
    check(mesh is None or taken == len(mesh), "fewer original vertices than packed vertices")
    if selectors is not None:
        selectors.extend(stored)
    # The ignored high nibbles are informative but not render choices.
    return {
        "fragments": groups,
        "packed_vertex_occurrences": sum(cells.values()),
        "used_cells_in_16_by_16_table": len(cells),
        "selectors_with_ignored_high_nibble": sum(v for k, v in high_bits.items() if any(k)),
        "raw_selector_min": raw_min,
        "raw_selector_max": raw_max,
        "stock_table_cell_min": min(cells),
        "stock_table_cell_max": max(cells),
        "vertices_verified_in_pack_order": taken,
        "max_packed_position_error_m": max_error_m if mesh is not None else None,
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("tra_dgo", type=Path)
    parser.add_argument("--terrain", type=Path, help="verify exact canonical local packed pond ordering")
    parser.add_argument("--local-selector-output", type=Path,
                        help="optional private builder output; requires matching --terrain")
    args = parser.parse_args()
    if args.local_selector_output and not args.terrain:
        parser.error("--local-selector-output requires --terrain")
    try:
        mesh = read_packed_pond(args.terrain.read_bytes()) if args.terrain else None
        selectors = bytearray() if args.local_selector_output else None
        report = audit(*original_effect(args.tra_dgo.read_bytes()), mesh=mesh, selectors=selectors)
        if selectors is not None:
            with args.local_selector_output.open("xb") as output:
                tag = 0x811C9DC5
                for x, _, z in mesh:
                    for word in struct.unpack("<II", struct.pack("<ff", x, z)):
                        tag = ((tag ^ word) * 0x01000193) & 0xFFFFFFFF
                output.write(b"JRP1" + struct.pack("<HHI", 1, len(selectors), tag) + selectors)
    except (OSError, ValueError) as error:
        parser.exit(1, f"audit failed: {error}\n")
    print(json.dumps(report, indent=2))


if __name__ == "__main__":
    main()
