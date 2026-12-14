#!/usr/bin/env python3
"""Rebuild the five original Village/Beach sky files used by Build 64864.

Read the original eight Village textures from a locally owned disc extraction
and supply mood-tables.gc and sky-tng.gc from the pinned Jak 1 source.
Requires Pillow. No game data is embedded and no existing output is replaced.
"""
import argparse
from decimal import Decimal, ROUND_HALF_UP
from hashlib import sha256
from pathlib import Path
import re
from struct import pack

from PIL import Image

EXPECTED = {
    "beach-original-sky-curve.j3sk": "63bbb4461716a283c77cb8b843032efc65bcfbb39a84a181319bcf839a550237",
    "beach-original-sky-roof.j3dl": "568d1cbf567df428e75d9e392a59153849a045267843cb47c6f4cc2c29f69123",
    "vi1-sky-h7.j3dl": "568d1cbf567df428e75d9e392a59153849a045267843cb47c6f4cc2c29f69123",
    "vi1-sky-h18.j3dl": "8e5e4fd5fc78e9ded5168c8e1690caf10542befb9dab9d98dd7e353625d6c6ca",
    "vi1-sky-h23.j3dl": "c0f3e08e97cea54f2e1d601bb9eb3f5d630c538bcb1e3608aecb5e81c95d3628",
}


def one_definition(text, name):
    label = f"(define {name}\n"
    if text.count(label) != 1:
        raise ValueError(f"expected one original {name} definition")
    return text.split(label, 1)[1].split("\n(define ", 1)[0]


def original_snapshots(text):
    day = one_definition(text, "*default-interp-table*")
    rows = []
    for row in re.findall(r"\(new 'static 'sky-color-hour\b([^()]*)\)", day):
        d = {k: Decimal(v) for k, v in re.findall(r":([a-z12-]+)\s+(\d+(?:\.\d+)?)", row)}
        times = [d.get(k, Decimal(0)) for k in ("morph-start", "morph-end")]
        snaps = [d.get(k, Decimal(0)) for k in ("snapshot1", "snapshot2")]
        if (any(not 0 <= t <= 1 for t in times) or
                any(not 0 <= x < 8 or x != int(x) for x in snaps)):
            raise ValueError("invalid original sky snapshots")
        quant = [int((t * 65535).to_integral_value(rounding=ROUND_HALF_UP)) for t in times]
        rows.append((int(snaps[0]), int(snaps[1]), *quant))
    if len(rows) != 24:
        raise ValueError("original day must have 24 rows")
    return rows


def original_roof(text):
    block = one_definition(text, "sky-roof-polygons")
    vectors = re.findall(r":(pos|stq|col)\s*\(new 'static 'vector\b([^()]*)\)", block)
    if [k for k, _ in vectors] != ["pos", "stq", "col"] * 12:
        raise ValueError("expected four original roof triangles")
    points = []
    for i in range(0, len(vectors), 3):
        pos, stq, col = [
            {k: float(v) for k, v in re.findall(r":([xyzw])\s+(-?\d+(?:\.\d+)?)", attrs)}
            for _, attrs in vectors[i:i + 3]
        ]
        if stq.get("z") != 1.0 or col.get("w") != 128.0:
            raise ValueError("invalid original roof vertex")
        # Preserve source shape and UV; bring original sky distances inside
        # the portable renderer's near/far plane and use its 8-bit tint scale.
        points.append(pack("<8f", *(pos.get(k, 0.0) / 409600.0 for k in "xyz"),
                           *(stq.get(k, 0.0) for k in "xy"),
                           *(col.get(k, 0.0) / 256.0 for k in "xyz")))
    return b"".join(points)


def snapshot(path):
    with Image.open(path) as image:
        if image.size != (32, 32):
            raise ValueError("original snapshot must be 32 by 32")
        data = image.convert("RGBA").tobytes()
    out = bytearray(4096)
    for y in range(32):
        for x in range(32):
            tile = 64 * ((x // 8) + 4 * (y // 8))
            morton = sum(((x >> bit) & 1) << (2 * bit) | ((y >> bit) & 1) << (2 * bit + 1)
                         for bit in range(3))
            source = (x + y * 32) * 4
            dest = (tile + morton) * 4
            r, g, b, a = data[source:source + 4]
            out[dest:dest + 4] = bytes((min(255, a * 2), b, g, r))
    return out


def convert(original_textures, mood, sky):
    hours = original_snapshots(mood)
    verts = original_roof(sky)
    images = [snapshot(original_textures / f"vil1-sky-{i:02}.png") for i in range(8)]
    result = {"beach-original-sky-curve.j3sk": (
        pack("<4s5I", b"J3SK", 1, 32, 32, 8, 24)
        + b"".join(pack("<BBHH", *entry) for entry in hours)
        + b"".join(images)
    )}
    for hour in (7, 18, 23):
        snap, _, start, _ = hours[hour]
        if start != 0:
            raise ValueError("original start of hour does not select a single snapshot")
        result[f"vi1-sky-h{hour}.j3dl"] = (
            pack("<4sII", b"J3DL", 3, 1) + pack("<HHBBI", 32, 32, 4, 0, 4096)
            + images[snap] + pack("<4I", 1, 12, 12, 1) + verts
            + pack("<12H", *range(12)) + pack("<IIiI", 0, 12, 0, 0x30000)
        )
    result["beach-original-sky-roof.j3dl"] = result["vi1-sky-h7.j3dl"]
    for name, data in result.items():
        if sha256(data).hexdigest() != EXPECTED[name]:
            raise ValueError(f"local conversion does not match Build 64864: {name}")
    return result


def source(path):
    with path.open("rb") as f:
        data = f.read(2_000_001)
    if len(data) > 2_000_000:
        raise ValueError("source table exceeds limit")
    return data.decode("utf-8")


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    for arg in ("original_textures", "mood_tables", "sky_tng", "new_output_dir"):
        cli.add_argument(arg, type=Path)
    cli.add_argument("--check-only", action="store_true")
    a = cli.parse_args()
    files = convert(a.original_textures, source(a.mood_tables), source(a.sky_tng))
    if not a.check_only:
        a.new_output_dir.mkdir(exist_ok=False)
        written = []
        try:
            for name, data in sorted(files.items()):
                target = a.new_output_dir / name
                with target.open("xb") as f:
                    written.append(target)
                    f.write(data)
        except BaseException:
            for p in reversed(written):
                p.unlink()
            a.new_output_dir.rmdir()
            raise
    for name, data in sorted(files.items()):
        print(f"{name}: {len(data)} bytes, SHA-256 {EXPECTED[name]}")


if __name__ == "__main__":
    main()
