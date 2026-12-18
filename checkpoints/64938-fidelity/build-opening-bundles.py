#!/usr/bin/env python3
"""Owner-local J3OP clip bundler; use only with your own extracted Jak assets."""
import argparse
import hashlib
import json
import math
from pathlib import Path
import struct
from zipfile import ZipFile

TOKENS = ("b", "c", "d1", "d2", "e")
CAST = (
    ("bonelurker", "eichar", "evilbro", "evilsis", "sidekick-human"),
    ("bonelurker", "eichar", "sidekick", "darkecocan", "sidekick-human"),
    ("eichar", "sidekick", "sage", "fishermans-boat", None),
    ("eichar", "sidekick", "sage", "fishermans-boat", "assistant"),
    ("eichar", "sidekick", "sage", "fishermans-boat", None),
)
CAMERAS = (
    ("sihis-b-camera", 1286, 11, 11), ("sihis-c-camera", 2601, 31, 22),
    ("saisd1-camera", 2031, 17, 17), ("saisd2-camera", 2371, 25, 20),
    ("saise-camera", 1531, 7, 13),
)
EYES = {
    "eichar": (11, 12), "sidekick": (2, 3), "sidekick-human": (11, 12),
    "evilbro": (13, 12), "evilsis": (0, 1), "sage": (24, 25), "assistant": (19, 20),
}
HEADER = struct.Struct("<4s13I")
MAX_BUNDLE = 8 * 1024 * 1024
MAX_CLIP = 4 * 1024 * 1024

def check(test, why):
    if not test:
        raise ValueError(why)

def sha(data):
    return hashlib.sha256(data).hexdigest()

class Reader:
    def __init__(self, data, name):
        self.data, self.name, self.offset = data, name, 0
    def take(self, n):
        off = self.offset
        check(n >= 0 and n <= len(self.data) - off, f"{self.name}: truncated at {off}")
        self.offset += n
        return self.data[off:self.offset]
    def skip(self, n):
        check(n >= 0 and n <= len(self.data) - self.offset, f"{self.name}: truncated at {self.offset}")
        self.offset += n
    def get(self, fmt):
        return struct.unpack(fmt, self.take(struct.calcsize(fmt)))
    def string(self):
        (n,) = self.get("<I")
        check(n < 128, f"{self.name}: oversized string")
        result = self.take(n)
        check(b"\0" not in result, f"{self.name}: null in name")
        return result.decode("ascii")

def camera_spans(data, part):
    name, count, cuts, spans = CAMERAS[part]
    r = Reader(data, name)
    head = r.get("<4s6I3f")
    check(head[:7] == (b"J3CA", 1, count, 30, 1024, cuts, spans), f"{name}: bad camera header")
    check(all(math.isfinite(x) for x in head[7:]), f"{name}: bad camera anchor")
    cut_rows = [r.get("<2I") for _ in range(cuts)]
    rows = [r.get("<2I") for _ in range(spans)]
    check(cut_rows[0][0] == rows[0][0] == 0 and
          all(start < count and channel < 2 and (i == 0 or start > cut_rows[i-1][0])
              for i, (start, channel) in enumerate(cut_rows)), f"{name}: invalid camera cuts")
    check(all(0 < span <= 250 and start + span <= count and
              (i == 0 or rows[i-1][0] < start <= sum(rows[i-1]))
              for i, (start, span) in enumerate(rows)), f"{name}: invalid camera spans")
    r.skip(80 * count)
    check(r.offset == len(data), f"{name}: trailing bytes")
    return rows

def check_anim(data, name, expected, span):
    r = Reader(data, name)
    head = r.get("<4s3I")
    check(head[:2] == (b"J3DA", 1) and 0 < head[2] <= 96 and head[3] == 1, f"{name}: bad animation header")
    for _ in range(3):
        r.string()
    for _ in range(head[2]):
        r.string()
        r.skip(68)
    check(r.string() == expected, f"{name}: wrong authored clip")
    speed, frames, _, _, channels, matrix = r.get("<f5I")
    check(speed == .5 and frames == span and 0 < channels <= 96 and matrix <= 3, f"{name}: invalid animation metadata")
    r.skip(14 * 4)
    for _ in range(3 * (frames + 1)):
        (length,) = r.get("<Q")
        r.skip(length)
    (length,) = r.get("<I")
    r.skip(length)
    check(r.get("<II") == (channels, frames), f"{name}: transform metadata mismatch")
    r.skip(frames * channels * 40)
    check(r.offset == len(data), f"{name}: trailing bytes")

def check_eyes(data, name, actor, start, span):
    r = Reader(data, name)
    magic, version, first, frames, tiles, tile_bytes, left, right = r.get("<4s5I2H")
    check((magic, version, first, frames, tile_bytes) == (b"J3EY", 2, start, span, 4096)
          and 0 < tiles <= 512 and EYES.get(actor) == (left, right), f"{name}: bad eye header/material")
    check(all(i < tiles for (i,) in struct.iter_unpack("<H", r.take(span * 4))), f"{name}: bad tile index")
    r.skip(tiles * tile_bytes)
    check(r.offset == len(data), f"{name}: trailing bytes")

def build(read, out, verify):
    inventory = {}
    for part in (0, 3, 1, 2, 4):  # Early B / D2 I/O A/B.
        token = TOKENS[part]
        cname = CAMERAS[part][0] + ".j3ca"
        cdata = read(cname)
        for segment, (start, span) in enumerate(camera_spans(cdata, part)):
            fields, payload, names = [], [], []
            for kind in ("j3da", "j3ey"):
                for actor in CAST[part]:
                    name = f"{actor}-live-{token}-{segment}.{kind}" if actor else None
                    data = read(name, optional=kind == "j3ey") if name else None
                    if data is not None:
                        if kind == "j3da":
                            expected = f"{actor}-{'sidekick-human' if part < 2 else 'sage'}-intro-sequence-{token}"
                            check_anim(data, name, expected, span)
                        else:
                            check_eyes(data, name, actor, start, span)
                    fields.append(len(data) if data is not None else 0)
                    names.append({"file": name, "sha256": sha(data)} if data is not None else None)
                    payload.append(data if data is not None else b"")
            leaf = f"opening-{token}-{segment}.j3op"
            check(HEADER.size + sum(fields) <= MAX_BUNDLE, f"{leaf}: exceeds bundle limit")
            target = out / leaf
            hdr = HEADER.pack(b"J3OP", 1, part, segment, *fields)
            if not verify:
                with target.open("xb") as f:
                    f.write(hdr)
                    for data in payload:
                        f.write(data)
            actual = target.read_bytes()
            check(len(actual) == HEADER.size + sum(fields) and actual[:HEADER.size] == hdr, f"{leaf}: invalid header/size")
            off = HEADER.size
            for size, data in zip(fields, payload):
                check(actual[off:off+size] == data, f"{leaf}: source-byte mismatch")
                off += size
            inventory[leaf] = {"sha256": sha(actual), "size": len(actual), "lengths": fields,
                               "camera": cname, "camera_sha256": sha(cdata), "start": start, "frames": span,
                               "members": names}
    report = json.dumps(inventory, indent=2, sort_keys=True) + "\n"
    path = out / "j3op-inventory.json"
    if not verify:
        with path.open("x", encoding="utf-8", newline="\n") as f:
            f.write(report)
    check(path.read_bytes() == report.encode(), "inventory mismatch")
    print(f"Verified {len(inventory)} bundles; max {max(v['size'] for v in inventory.values())} bytes; inventory {sha(report.encode())}")

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("assets", type=Path, help="owner's jak3ds directory or original private asset ZIP")
    parser.add_argument("output", type=Path, help="fresh separate destination for bundles")
    parser.add_argument("--verify", action="store_true", help="verify existing bundles, write nothing")
    a = parser.parse_args()
    src, out = a.assets.resolve(), a.output.resolve()
    check(out != src and not out.is_relative_to(src) and not src.is_relative_to(out), "keep input and output trees separate")
    if not a.verify:
        out.mkdir(parents=True)
    if src.is_dir():
        def read(name, optional=False):
            path = src / name
            if optional and not path.exists():
                return None
            check(not path.is_symlink() and path.is_file() and 0 < path.stat().st_size <= MAX_CLIP, f"{name}: invalid source")
            return path.read_bytes()
        build(read, out, a.verify)
    else:
        with ZipFile(src) as z:
            names = z.namelist()
            check(len(names) == len(set(names)), "duplicate ZIP path")
            def read(name, optional=False):
                member = f"jak3ds/{name}"
                if optional and member not in names:
                    return None
                info = z.getinfo(member)
                check(0 < info.file_size <= MAX_CLIP, f"{name}: invalid ZIP source size")
                return z.read(info)
            build(read, out, a.verify)

if __name__ == "__main__":
    main()

