#!/usr/bin/env python3
"""Generate 14 exact Build 64864 model/atlas files from local MERC tables.

Use Extract-Original-Merc-Tables on locally owned OpenGOAL GAME.fr3,
village1.fr3 and misty.fr3. No game payload or dependency data is embedded.
Requires Pillow. Existing output paths are not overwritten.
"""
import argparse
from hashlib import sha256
from pathlib import Path
from struct import pack, unpack_from

from PIL import Image

RESTART = (1 << 32) - 1
MAX_TABLE = 8 * 1024 * 1024
INPUTS = {
    "GAME": ("eichar", "sidekick", "money", "buzzer", "crate-iron", "crate-wood", "fuel-cell"),
    "village1": ("sage", "assistant"),
    "misty": ("sidekick-human",),
}


class Reader:
    def __init__(self, path):
        with path.open("rb") as f:
            self.data = f.read(MAX_TABLE + 1)
        if len(self.data) > MAX_TABLE:
            raise ValueError("original table exceeds size limit")
        self.at = 0

    def read(self, n):
        end = self.at + n
        if end > len(self.data):
            raise ValueError("short local MERC table")
        val = self.data[self.at:end]
        self.at = end
        return val

    def ints(self, n):
        n = int(n)
        if not 0 <= n < 1 << 20:
            raise ValueError("invalid local MERC count")
        return unpack_from(f"<{n}I", self.read(4 * n))

    def u32(self):
        return self.ints(1)[0]


def read_table(path):
    r = Reader(path)
    if r.read(4) != b"J3MR" or r.u32() != 1:
        raise ValueError("wrong local MERC table format")
    count = r.u32()
    if not 0 < count < 65536:
        raise ValueError("bad original vertex table count")
    vertices = {}
    for _ in range(count):
        index = r.u32()
        if index in vertices:
            raise ValueError("duplicate original vertex")
        vertices[index] = r.read(52)
    count = r.u32()
    if not 0 < count < 4096:
        raise ValueError("bad original texture table count")
    textures = {}
    for _ in range(count):
        index, combo, width, height, pixels = r.ints(5)
        if (index in textures or not 1 <= width <= 1024 or not 1 <= height <= 1024 or
                width & (width - 1) or height & (height - 1) or pixels != width * height):
            raise ValueError("unsupported original texture layout")
        textures[index] = (combo, width, height, r.read(4 * pixels))
    count = r.u32()
    if not 0 < count <= 10:
        raise ValueError("wrong original model table count")
    models = {}
    for _ in range(count):
        size = r.u32()
        if not 1 <= size <= 64:
            raise ValueError("bad original model name size")
        name = r.read(size).decode("ascii")
        bones, nd = r.ints(2)
        if name in models or not 0 < nd <= 128:
            raise ValueError("invalid original draw table")
        draws = []
        for _ in range(nd):
            t, eye, flags, n = r.ints(4)
            if t not in textures or not 0 <= eye <= 255 or flags & ~0x30000:
                raise ValueError("bad original model material or eye binding")
            draws.append((t, eye, flags, r.ints(n)))
        models[name] = bones, draws
    if r.at != len(r.data):
        raise ValueError("bytes remain after local table")
    return vertices, textures, models


def to_gpu(texture):
    _, w, h, raw = texture
    width, height = max(w, 8), max(h, 8)
    v = Image.frombytes("RGBA", (w, h), raw).resize((width, height), Image.Resampling.NEAREST).tobytes()
    buf = bytearray(width * height * 4)
    for y in range(height):
        for x in range(width):
            tile = 64 * (x // 8 + (y // 8) * (width // 8))
            morton = sum(((x >> bit) & 1) << (2 * bit) | ((y >> bit) & 1) << (2 * bit + 1)
                         for bit in range(3))
            a, b = (y * width + x) * 4, (tile + morton) * 4
            r, g, b0, alpha = v[a:a + 4]
            buf[b:b + 4] = bytes((min(alpha * 2, 255), b0, g, r))
    return pack("<HHBBI", width, height, 4, 0, len(buf)) + buf


def triangles(strip):
    out = []
    odd = False
    for i in range(2, len(strip)):
        a, b, c = strip[i - 2:i + 1]
        if RESTART in (a, b, c):
            odd = False
            continue
        if a != b and a != c and b != c:
            out.extend((a, c, b) if odd else (a, b, c))
        odd = not odd
    return out


def with_slots(vertices, textures, model, slot_for):
    bones, draws = model
    pieces = [triangles(d[3]) for d in draws]
    ids = sorted({i for p in pieces for i in p})
    if not 1 <= len(ids) <= 65535:
        raise ValueError("bad original used-vertex count")
    local = {i: j for j, i in enumerate(ids)}
    verts = [vertices[i] for i in ids]
    indices = []
    metadata = []
    for (tid, eye, flags, _), indices_part in zip(draws, pieces, strict=True):
        metadata.append((len(indices), len(indices_part), slot_for(textures[tid][0]), flags, eye))
        indices.extend(local[i] for i in indices_part)
    return bones, verts, indices, metadata


def pack_mesh(models):
    parts = [pack("<4sII", b"J3DM", 1, len(models))]
    for name, (bones, vertices, indices, draws) in models:
        label = name.encode("ascii")
        parts += [pack("<H", len(label)), label, pack("<4I", bones, len(vertices), len(indices), len(draws)),
                  b"".join(vertices), pack(f"<{len(indices)}H", *indices)]
        parts.extend(pack("<IIiIi", start, count, t, 0x0f04, -1 if eye == 255 else eye % 2)
                     for start, count, t, _, eye in draws)
    return b"".join(parts)


def pack_static(model, palette):
    _, vertices, indices, draws = model
    parts = [pack("<4sII", b"J3DL", 3, len(palette)), *palette,
             pack("<4I", 1, len(vertices), len(indices), len(draws))]
    for v in vertices:
        tint = (min(.5, .11 + value / 256) for value in v[32:35])
        parts.append(v[:12] + v[24:32] + pack("<3f", *tint))
    parts.append(pack(f"<{len(indices)}H", *indices))
    parts.extend(pack("<IIiI", start, count, t, flags) for start, count, t, flags, _ in draws)
    return b"".join(parts)


def slots(textures, models):
    palette = {textures[t][0]: t for model in models for t, _, _, _ in model[1]}
    slots_by_combo = {combo: index for index, combo in enumerate(sorted(palette))}
    return palette, slots_by_combo


def build(tables):
    out = {}
    for label, names in INPUTS.items():
        vertices, textures, models = read_table(tables / f"{label}.j3mr")
        for name in names:
            key = f"{name}-lod0"
            model = models[key]
            palette, use = slots(textures, (model,))
            v = with_slots(vertices, textures, model, use.__getitem__)
            stage_name = "assistant-opening" if name == "assistant" else name
            out[stage_name + ".j3dl"] = pack_static(v, [to_gpu(textures[palette[c]]) for c in sorted(palette)])
            if label != "GAME":
                mesh_name = "sage-intro" if name == "sage" else stage_name
                out[mesh_name + ".j3dm"] = pack_mesh(((key, v),))
        if label == "GAME":
            names = ("eichar-lod0", "sidekick-lod0")
            _, use = slots(textures, [models[k] for k in names])
            out["game-merc.j3dm"] = pack_mesh([(k, with_slots(vertices, textures, models[k], use.__getitem__))
                                               for k in names])
    if out.keys() != EXPECTED.keys():
        raise ValueError("unexpected legacy output set")
    for name, data in out.items():
        if sha256(data).hexdigest() != EXPECTED[name]:
            raise ValueError(f"local geometry does not match Build 64864: {name}")
    return out


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("private_original_tables", type=Path)
    cli.add_argument("new_output_dir", type=Path)
    cli.add_argument("--check-only", action="store_true")
    a = cli.parse_args()
    if a.new_output_dir.exists() or a.new_output_dir.is_symlink():
        raise FileExistsError("choose a new local output folder")
    outputs = build(a.private_original_tables)
    if not a.check_only:
        a.new_output_dir.mkdir(exist_ok=False)
        added = []
        try:
            for name, data in sorted(outputs.items()):
                path = a.new_output_dir / name
                with path.open("xb") as f:
                    added.append(path)
                    f.write(data)
        except BaseException:
            for path in reversed(added):
                path.unlink()
            a.new_output_dir.rmdir()
            raise
    for name, data in sorted(outputs.items()):
        print(f"{name}: {len(data)} bytes, SHA-256 {EXPECTED[name]}")
    print(f"Build 64864: {len(outputs)} exact legacy models and atlases.")


# Frozen build verification only.
EXPECTED = {
    'assistant-opening.j3dl': '47ad1c381f27f2b10cdaa86ed08b9398afe357772d41ba52932a95fd786e08a1',
    'assistant-opening.j3dm': '8f4e6902c7e14c200942ca6cbcc4293798fc51259b23a342892182757996e421',
    'buzzer.j3dl': '8079481daf3860ea21695f8ce4651c6392be186052b802ad3c4fa92c93898ace',
    'crate-iron.j3dl': 'f2aecf8d19f21c13a9d8fcd2488044d2d4b05d0e8a181c1b48b02f787c58d9ad',
    'crate-wood.j3dl': '279bd5cac03e180f7875a159eaf12d1299d77b669534b3f5cd9312d83dab5a44',
    'eichar.j3dl': '766916aeb371f1b818c7642f569dc94e8a0ee0546446bf92f8d912f3a32cd372',
    'fuel-cell.j3dl': '3093a9ca1324a25331e15932b8d9286e405388fe3c9e6387ce7f7c6a5d2c45d2',
    'game-merc.j3dm': '966bae78f804320480cb651eec2aadea91ba2f8419f89c5d147864efcdbbffae',
    'money.j3dl': 'fab0dd5538c133289aed6b25f72b1c504abb58fa66b084e77ecc10f7562b3acd',
    'sage-intro.j3dm': '76a66a62215df14cf26c7f09ecfbd0d23c9a21d7cc5684c1c33c97397a9655d1',
    'sage.j3dl': 'c1ddb233219dad9aecee3d15c5d0c2ca617e568d077b7d0b7b60109e19cba97f',
    'sidekick-human.j3dl': '43d6eebb311c2840cfe543a8349abe97db50d45039423e8e4b72875368aff1e2',
    'sidekick-human.j3dm': 'ae1f56a0a0a6b79f41077d3f5f6ff38dce24541da7e091a5888685f4fdba9ff2',
    'sidekick.j3dl': '794b0c859a71aa308c0a239388159a1025f4fd285a45bfd9aadeda7bc76ff01c',
}


if __name__ == "__main__":
    main()
