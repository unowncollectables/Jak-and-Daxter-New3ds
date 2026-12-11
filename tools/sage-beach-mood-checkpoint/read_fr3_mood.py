"""Read original FR3 v43 background palette rows, without writing game assets.

64-bit serialized OpenGOAL v0.3.6 data. Cross-check every output vertex against
the pinned export's COLOR_0 before relying on row order (see bind_color).
"""
from dataclasses import dataclass
from pathlib import Path
from struct import unpack_from
import subprocess

import numpy as np


@dataclass
class Palette:
    ids: np.ndarray
    # Stored in groups of four colors, eight snapshots, four RGBA channels.
    rows: np.ndarray

    def rgb(self, snapshot):
        if not 0 <= snapshot < 8:
            raise ValueError("snapshot out of range")
        return self.rows[self.ids >> 2, snapshot, self.ids & 3, :3]

    def bind_color(self, color):
        rgb = np.asarray(color)[:, :3]
        if rgb.shape != (len(self.ids), 3) or not np.array_equal(
            rgb, self.rgb(0).astype("f4") / np.float32(255)
        ):
            raise ValueError("palette ID order does not reproduce exported GLB COLOR_0")


class Reader:
    def __init__(self, data):
        self.data = memoryview(data)
        self.at = 0

    def take(self, size):
        if not 0 <= size <= len(self.data)-self.at:
            raise ValueError(f"FR3 field outside payload at {self.at:#x}, size {size:#x}")
        start = self.at
        self.at += size
        return self.data[start:self.at]

    def value(self, fmt):
        from struct import calcsize, unpack
        return unpack("<"+fmt, self.take(calcsize("<"+fmt)))[0]

    def count(self):
        return self.value("Q")

    def vector(self, unit):
        return self.take(self.count()*unit)

    def string(self):
        return bytes(self.vector(1)).decode("utf-8")

    def many(self, method, limit=100000):
        n = self.count()
        if n > limit:
            raise ValueError(f"unexpected FR3 array count {n} at {self.at:#x}")
        return [method() for _ in range(n)]

    def texture(self):
        self.take(8)
        self.vector(4)
        self.string()
        self.string()
        self.take(1)

    def index_texture(self):
        self.take(8)
        self.vector(1)
        self.take(1024)
        self.string()
        self.string()
        self.many(self.string)

    def draw(self, instanced=False):
        self.take(8)
        self.vector(4 if instanced else 8)
        self.vector(12 if instanced else 4)
        if not instanced:
            self.vector(12)
        self.take(4)

    def bvh(self):
        self.take(9)
        self.vector(24)

    def palette(self, ids):
        data = np.frombuffer(self.vector(1), dtype="u1").reshape(-1, 8, 4, 4)
        n = self.value("I")
        if (n+3)//4 != len(data) or (len(ids) and ids.max() >= n):
            raise ValueError("FR3 palette count or index out of range")
        return Palette(ids, data)

    def tfrag(self):
        kind = self.value("I")
        if kind >= 8:
            raise ValueError("invalid TFrag kind")
        self.many(self.draw)
        ids = np.frombuffer(self.vector(14), dtype="<u2").reshape(-1,7)[:,6]
        self.vector(6)
        palette = self.palette(ids)
        self.bvh()
        self.take(1)
        return kind, palette

    def tie(self):
        self.many(self.draw)
        self.take(40)
        self.many(lambda: self.draw(True))
        self.take(self.count()*70)
        ids = np.frombuffer(self.vector(2), dtype="<u2")
        self.vector(64)
        self.vector(16)
        self.vector(28)
        palette = self.palette(ids)
        self.bvh()
        self.take(2)
        self.many(self.string)
        return palette


def load_fr3(path):
    packed = Path(path).read_bytes()
    if len(packed) < 14 or packed[8:12] != b"\x28\xb5\x2f\xfd":
        raise ValueError("expected FR3 with 64-bit size prefix and Zstd payload")
    raw_size = unpack_from("<Q", packed)[0]
    if not 8 <= raw_size < 128*2**20:
        raise ValueError("unexpected FR3 decompressed size")
    data = subprocess.run(["zstd","-dcq","--memory=128MB"], input=packed[8:],
                          stdout=subprocess.PIPE, check=True).stdout
    if len(data) != raw_size or data[:2] != b"\x2b\x00" or data[-2:] != data[:2]:
        raise ValueError("FR3 size or v43 version mismatch")
    r = Reader(data)
    r.take(2)
    name = r.string()
    r.many(r.texture)
    r.many(r.index_texture)
    terrain = [r.many(r.tfrag, 32) for _ in range(3)]
    ties = [r.many(r.tie, 32) for _ in range(4)]
    return name, terrain, ties


if __name__ == "__main__":
    import argparse
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("fr3")
    a = p.parse_args()
    name, terrain, ties = load_fr3(a.fr3)
    print(name, "terrain", [[(k,len(p.ids),len(p.rows)) for k,p in x] for x in terrain],
          "ties", [[(len(p.ids),len(p.rows)) for p in x] for x in ties])
