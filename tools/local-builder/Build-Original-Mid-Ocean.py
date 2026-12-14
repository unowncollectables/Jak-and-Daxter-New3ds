#!/usr/bin/env python3
"""Convert a locally available original Village1 ocean table to Build 64864 J3DL.

Supply the Jak 1 ocean-tables.gc from the pinned OpenGOAL source checkout.
That input and the resulting scenery file remain local. This converter does
not install a game or modify existing files. Python 3.11+; no dependencies.
"""
import argparse
from hashlib import sha256
from pathlib import Path
import re
from struct import pack

EXPECTED = "f3fc2a4e6d81be21e2d407ae37848bd8fde044bab74970029ce6a9d20abb4b7e"
SOURCE_LIMIT = 4_000_000


def declaration(text, name):
    head = f"(define *{name}*"
    if text.count(head) != 1:
        raise ValueError(f"expected one definition of {name}")
    return text.split(head, 1)[1].split("\n(define ", 1)[0]


def number(s):
    return int(s[2:], 16) if s.startswith("#x") else int(s)


def parse(text):
    colors, ids, masks, start = (declaration(text, f"ocean-{stem}-village1")
                                 for stem in ("colors", "mid-indices", "mid-masks", "map"))
    number_pattern = r"(-?\d+|#x[0-9a-f]+)"
    rgba = []
    for stanza in re.findall(r"\(new 'static 'rgba\b([^()]*)\)", colors):
        c = {k: number(v) for k, v in re.findall(r":([rgba])\s+" + number_pattern, stanza)}
        if not set(c).issubset("rgba") or any(not 0 <= n <= 255 for n in c.values()):
            raise ValueError("invalid original RGBA entry")
        rgba.append(tuple(c.get(x, 0) for x in "rgb"))
    tile_entry = [int(n, 16) for n in re.findall(r"#x([0-9a-f]+)\b", ids)]
    mask_entry = []
    for line in re.findall(r"\(new 'static 'ocean-mid-mask\b([^()]*)\)", masks):
        got = re.fullmatch(r"\s*(?::dword\s+" + number_pattern + r")?\s*", line)
        if got is None:
            raise ValueError("invalid original mid mask syntax")
        mask_entry.append(number(got.group(1)) if got.group(1) is not None else 0)
    if (len(rgba), len(tile_entry), len(mask_entry)) != (49 * 52, 36, 322):
        raise ValueError("unexpected color, tile, or mask table length")
    if any(m >= len(mask_entry) and m != 0xFFFF for m in tile_entry):
        raise ValueError("tile points outside the mask table")
    if any(not 0 <= m < 1 << 64 for m in mask_entry):
        raise ValueError("mid mask is not a uint64")
    frame = re.search(r":start-corner\s*\(new 'static 'vector\b([^()]*)\)", start)
    if frame is None:
        raise ValueError("missing mid-water start corner")
    coords = {k: float(v) / 4096.0
              for k, v in re.findall(r":([xyz])\s+(-?\d+(?:\.\d+)?)", frame.group(1))}
    if coords != {"x": -2304.0, "z": -2304.0}:
        raise ValueError("this is not the verified Village1 ocean map")
    return rgba, tile_entry, mask_entry, coords


def convert(text):
    colors, tiles, masks, corner = parse(text)
    vertices, indices, vertex_ids = [], [], {}
    for tz in range(6):
        for tx in range(6):
            tile = tiles[tz * 6 + tx]
            if tile == 0xFFFF:
                continue
            for dz in range(8):
                for dx in range(8):
                    if masks[tile] & (1 << (dz * 8 + dx)):
                        continue
                    x, z = tx * 8 + dx, tz * 8 + dz
                    quad = []
                    for vx, vz in ((x, z), (x + 1, z), (x, z + 1), (x + 1, z + 1)):
                        v = vertex_ids.get((vx, vz))
                        if v is None:
                            v = vertex_ids[vx, vz] = len(vertices)
                            r, g, b = colors[vz * 52 + vx]
                            vertices.append(pack("<8f", corner["x"] + vx * 96, 0,
                                                 corner["z"] + vz * 96, 0, 0,
                                                 r / 255, g / 255, b / 255))
                        quad.append(v)
                    a, b, c, d = quad
                    indices.extend((a, c, b, d, b, c))
    if (len(vertices), len(indices)) != (2133, 12012):
        raise ValueError("unexpected original ocean mesh dimensions")
    out = (pack("<4s6I", b"J3DL", 3, 0, 1, len(vertices), len(indices), 1)
           + b"".join(vertices)
           + pack(f"<{len(indices)}H", *indices)
           + pack("<IIiI", 0, len(indices), -1, 0))
    if sha256(out).hexdigest() != EXPECTED:
        raise ValueError("local ocean bytes do not match Build 64864; not written")
    return out


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("ocean_tables", type=Path)
    cli.add_argument("new_output", type=Path)
    cli.add_argument("--check-only", action="store_true")
    a = cli.parse_args()
    with a.ocean_tables.open("rb") as src:
        data = src.read(SOURCE_LIMIT + 1)
    if len(data) > SOURCE_LIMIT:
        raise ValueError("local table exceeds size limit")
    out = convert(data.decode("utf-8"))
    if not a.check_only:
        with a.new_output.open("xb") as f:
            f.write(out)
    print(f"Build 64864: {len(out)} bytes, SHA-256 {EXPECTED}")


if __name__ == "__main__":
    main()
