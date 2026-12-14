#!/usr/bin/env python3
"""Rebuild the four original D2 eye palettes used by Build 64864.

Use original SAISD2.STR, linked annotation, and owner-local texture export.
Legacy tiles use the 8-bit-expanded PS2 alpha convention and float32
bilinear interpolation. The newer multi-scene eye tracks are unaffected.
"""
import argparse
from hashlib import sha256
from pathlib import Path
import sys

import numpy as np

IRIS = "eichar/bam-iris-16x16"
PUPIL = "common/autoeye-pupil"
CAST = {
    "assistant": (19, 20, "village1-vis-pris/assis-iris-16x16", "village1-vis-pris/assis-eyelid"),
    "eichar": (11, 12, IRIS, "common/autoeye-lid"),
    "sage": (24, 25, "village1-vis-pris/mentoreye", "village1-vis-pris/mentoreyelid"),
    "sidekick": (2, 3, IRIS, "sidekick-lod0/sk-eye-lid"),
}
Y, X = np.meshgrid(np.arange(32, dtype=np.float32) + .5,
                    np.arange(32, dtype=np.float32) + .5, indexing="ij")


def sample(pixels, x0, y0, width, height):
    if width <= 0 or height <= 0:
        return np.zeros((32, 32, 4), dtype=np.float32), np.zeros((32, 32), dtype=bool)
    x, y = X - x0, Y - y0
    mask = (x >= 0) & (y >= 0) & (x < width) & (y < height)
    h, w, _ = pixels.shape
    u = (x / np.float32(width)) * np.float32(w) - .5
    v = (y / np.float32(height)) * np.float32(h) - .5
    i, j = np.floor(u).astype(int), np.floor(v).astype(int)
    fx, fy = (u - i).astype(np.float32)[..., None], (v - j).astype(np.float32)[..., None]
    a, b = i.clip(0, w - 1), (i + 1).clip(0, w - 1)
    c, d = j.clip(0, h - 1), (j + 1).clip(0, h - 1)
    p00, p10, p01, p11 = (pixels[cy, cx].astype(np.float32)
                           for cy, cx in ((c, a), (c, b), (d, a), (d, b)))
    t = p00 + (p10 - p00) * fx
    g = p01 + (p11 - p01) * fx
    return t + (g - t) * fy, mask


def exact_bake(maps, controls, unpack):
    iris, pupil, lid = maps
    x, y, blink, _, ir, pup, lid_scale, _ = unpack(controls, 0, "4b4B")
    xx, yy = 16 + x / 4, 16 + y / 4
    a, b = ir / 4, pup / 4
    base, i = sample(iris, xx - a, yy - a, 2 * a, 2 * a)
    blend, j = sample(pupil, xx - b, yy - b, 2 * b, 2 * b)
    cover, k = sample(lid, 0, -32 + (blink % 128) / 4, 32, lid_scale / 2)
    back = np.where(i[..., None], base[..., :3], iris[0, 0, :3])
    alpha = blend[..., 3:4].clip(0, 255) / 255
    mixed = blend[..., :3] * alpha + back * (1 - alpha)
    rgb = np.where(k[..., None], cover[..., :3], np.where(j[..., None], mixed, back))
    out = np.full((32, 32, 4), 255, dtype=np.uint8)
    out[..., :3] = np.rint(rgb).clip(0, 255).astype(np.uint8)
    return out


def build(original, annotations, textures, checkout):
    sys.path.insert(0, str(checkout / "source-authored-misty-cinematics"))
    sys.path.insert(0, str(checkout / "tools/sage-native-eye-overlay-checkpoint"))
    from inspect_sage_animation import load_annotation, read_string, word, f32, unpack
    from export_scene_e_eyes import bake
    from PIL import Image
    import export_scene_e_eyes as baker

    def read_tex(name):
        with Image.open(textures / (name + ".png")) as im:
            if not all(1 <= extent <= 32 for extent in im.size):
                raise ValueError("unexpected original eye image dimensions")
            return np.array(im.convert("RGBA"))

    s = (original / "SAISD2.STR").read_bytes()
    start, count = word(s, 12) * 2048, word(s, 268)
    if start < 2048 or count < 16 or start + count > len(s):
        raise ValueError("bad original D2 stream bounds")
    anno = annotations / "sage-intro-sequence-d2+3-ag.asm"
    data, kinds, _ = load_annotation(anno.read_text(encoding="utf-8"), s[start:start + count])
    result = {}
    for actor, (left, right, iris, lid) in CAST.items():
        p, = [k + 4 for k, kind in kinds.items() if kind == "art-joint-anim"
              and read_string(data, kinds, word(data, k + 32)) == actor]
        start = f32(data, p + 20)
        n = word(data, word(data, p + 40))
        q = word(data, p)
        if n != 119 or start != 356 or not 0 < q < len(data) - 8:
            raise ValueError("wrong original eye animation segment")
        authored = 1 + unpack(data, q, "h")[0]
        if not 0 < authored <= 250 or q + 8 + 16 * authored > len(data):
            raise ValueError("bad original eye track bounds")
        track = [data[q + 8 + 16 * min(i, authored - 1):q + 24 + 16 * min(i, authored - 1)]
                 for i in range(n)]
        maps = [read_tex(name) for name in (iris, PUPIL, lid)]
        maps[1][..., 3] = np.minimum(maps[1][..., 3].astype(np.uint16) * 2, 255)
        modern = baker.compose
        baker.compose = lambda m, c: exact_bake(m, c, unpack)
        try:
            out = bake(track, maps, left, right, first=int(start), version=1)
        finally:
            baker.compose = modern
        name = f"{actor}-d2-3.j3ey"
        if sha256(out).hexdigest() != EXPECTED[name]:
            raise ValueError(f"local eye track did not match Build 64864: {name}")
        result[name] = out
    return result


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ("original_streams", "annotations", "textures", "packer_checkout", "new_output_dir"):
        cli.add_argument(name, type=Path)
    cli.add_argument("--check-only", action="store_true")
    a = cli.parse_args()
    if a.new_output_dir.exists() or a.new_output_dir.is_symlink():
        raise FileExistsError("choose a new local output folder")
    outputs = build(a.original_streams, a.annotations, a.textures, a.packer_checkout)
    if not a.check_only:
        a.new_output_dir.mkdir(exist_ok=False)
        written = []
        try:
            for name, data in sorted(outputs.items()):
                p = a.new_output_dir / name
                with p.open("xb") as f:
                    written.append(p)
                    f.write(data)
        except BaseException:
            for p in reversed(written):
                p.unlink()
            a.new_output_dir.rmdir()
            raise
    for name, data in sorted(outputs.items()):
        print(f"{name}: {len(data)} bytes, SHA-256 {EXPECTED[name]}")
    print(f"Build 64864: {len(outputs)} exact legacy eye tracks.")


# Frozen build digest verification only.
EXPECTED = {
    'assistant-d2-3.j3ey': '5e272ef116c8117e4d05847848e0b2fa94f2956458a1e308c128e171ed09db17',
    'eichar-d2-3.j3ey': 'ad070e00364840b94b8de84402da6bb4b400676d546bc1434fef499d39cd7437',
    'sage-d2-3.j3ey': '511034c733d769dcf7a2d38f26d0ddb695b3e9ed10c1224f42fcd0511802b481',
    'sidekick-d2-3.j3ey': '4941f3dc57fa37f5680f873f63fcf6cb2b229819fae64a6b719197f55b781efb',
}


if __name__ == "__main__":
    main()
