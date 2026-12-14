#!/usr/bin/env python3
"""Rebuild Build 64864 Geyser Rock scenery without the older preview assets.

Input: locally owned OpenGOAL Training extraction, exact earlier verified
water-anim-training-lake.j3dl and rebuilt beach-original-sky-roof.j3dl.
Source is read-only. The output is only one private asset, not an installer.
"""
import argparse
from hashlib import sha256
import importlib
import json
from pathlib import Path
from struct import pack
import sys

import numpy as np
from PIL import Image

EXACT = "3cde1231a0bf87d92a341f5c5e9076ec31f4213380919aa034197616129f6043"
EXACT_SKY_ROOF = "568d1cbf567df428e75d9e392a59153849a045267843cb47c6f4cc2c29f69123"


def rgba(path, dimensions):
    with Image.open(path) as image:
        if image.size != dimensions:
            raise ValueError("invalid original Training sky texture dimensions")
        return np.array(image.convert("RGBA"), dtype=np.uint16)


def original_sky(textures, roof, decode, swizzle, cloud_geometry):
    if sha256(roof).hexdigest() != EXACT_SKY_ROOF:
        raise ValueError("expected the exact original Village sky roof")
    p0 = rgba(textures / "vil1-sky-00.png", (32, 32))
    p1 = rgba(textures / "vil1-sky-01.png", (32, 32))
    if not np.all(p0[:, :, 3] == 128) or not np.all(p1[:, :, 3] == 128):
        raise ValueError("unexpected original sky alpha")
    # Original 07:24:04 sample, GS 7-bit per-source blend.
    hour = 7 + (24 * 60 + 4) / 3600
    m = (hour - 7) * .5
    w0, w1 = int(.5 + 128 * (1 - m)), int(.5 + 128 * m)
    image = np.empty((32, 32, 4), dtype=np.uint8)
    image[:, :, :3] = np.minimum(((p0[:, :, :3] * w0) >> 7) + ((p1[:, :, :3] * w1) >> 7), 255)
    image[:, :, 3] = 255
    skytex = pack("<HHBBI", 32, 32, 4, 0, 4096) + swizzle(image)

    _, roof_verts, roof_indices, _ = decode(roof)
    roof_positioned = roof_verts.copy()
    roof_positioned[:, :3] = roof_positioned[:, :3] * 6 + np.array((-1305., -12., 1044.), dtype=np.float32)
    roof_positioned[roof_verts[:, 1] == 0., 1] -= 50.
    pos, uv, colors, cloud_image = cloud_geometry(textures / "vil1-clouds.png")
    clouds = np.empty((72, 8), dtype="<f4")
    clouds[:, :3] = pos.reshape(-1, 3) * np.array([13., 106., 13.], dtype=np.float32)
    clouds[:, :3] += np.array([-1305., 13., 1044.], dtype=np.float32)
    clouds[:, 3:5] = uv.reshape(-1, 2)
    c = colors.reshape(-1, 4).astype("f4")
    clouds[:, 5:] = c[:, :3] * (c[:, 3:] / (256. * 128.))
    cloudtex = pack("<HHBBI", 64, 64, 4, 0, 16384) + swizzle(cloud_image)
    unit_triangles = np.array([0, 1, 2, 0, 2, 3], dtype=np.int32)
    cloud_indices = ((np.arange(18)[:, None] * 4 + unit_triangles) + 12).astype("<u2").ravel()
    geometry = (pack("<III", 84, 120, 3) + roof_positioned.tobytes() + clouds.tobytes()
                + roof_indices.tobytes() + cloud_indices.tobytes()
                + pack("<IIiI", 0, 12, 0, 0x30000)
                + pack("<IIiI", 12, 54, 1, 0) + pack("<IIiI", 66, 54, 1, 0))
    return skytex, cloudtex, geometry


def original_lake(actors, raw, decode):
    water = [a for a in actors if a.get("etype") == "training-water"]
    if len(water) != 1 or water[0].get("aid") != 20816:
        raise ValueError("expected the original Geyser Rock pond actor")
    actor = water[0]
    origin = np.asarray(actor["trans"][:3], dtype="<f4")
    if actor["quat"] != [0., 0., 0., 1.] or float(origin[1]) * 4096 != actor["lump"]["water-height"][0]:
        raise ValueError("unsupported original lake placement")
    textures, vert, indices, draw = decode(raw)
    if len(textures) != 1 or len(draw) != 1 or draw[0][1:3] != (4560, 0) or not np.all(vert[:, 1] == 0):
        raise ValueError("expected the verified original lake surface")
    new_vert = vert.copy()
    new_vert[:, :3] += origin
    start, n, _, flags = draw[0]
    used, compact = np.unique(indices[start:start + n], return_inverse=True)
    geometry = (pack("<III", len(used), len(compact), 1) + new_vert[used].tobytes()
                + compact.astype("<u2").tobytes() + pack("<IIiI", 0, len(compact), 2, flags))
    return textures[0], geometry


def build(checkout, export, roof, lake):
    for path in ("source-authored-geyser-background", "source-authored-misty-cinematics",
                 "tools/jak-integrated-gameplay-checkpoint", "native-training-shrub-row-origin"):
        sys.path.insert(0, str(checkout / path))
    from pack_village_sector import Background
    from original_training_cloud_geometry import stage
    from live_ocean_archive import decode
    swizzle = importlib.import_module("pack-misty-native-sky").swizzle_rgba
    repair = importlib.import_module("repair-original-training-shrub-origin")
    terrain = importlib.import_module("pack-authored-geyser-background")
    textures = export / "textures/training-vis-alpha"
    actors = json.loads((export / "entities/training-actors.json").read_text(encoding="utf-8"))
    skytex, cloudtex, sky_geometry = original_sky(textures, roof.read_bytes(), decode, swizzle, stage)
    laketex, lake_geometry = original_lake(actors, lake.read_bytes(), decode)
    seed = (pack("<4sII", b"J3DL", 3, 3) + skytex + cloudtex + laketex
            + pack("<I", 2) + sky_geometry + lake_geometry)
    bg = Background(export / "levels/training/training-background.glb")
    raw = terrain.make(bg, seed, 2048, seed_layers_only=True)
    i, = {bg.material(i)[0] for i, mat in enumerate(bg.g["materials"]) if mat.get("name") == repair.TEX_NAME}
    out, _ = repair.flip_matching(raw, bg.texture(i, 128))
    if sha256(out).hexdigest() != EXACT:
        raise ValueError("local Geyser scenery does not match Build 64864; not written")
    return out


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ("packer_checkout", "opengoal_jak1_export", "sky_roof", "lake_mesh", "new_output"):
        cli.add_argument(name, type=Path)
    cli.add_argument("--check-only", action="store_true")
    a = cli.parse_args()
    out = build(a.packer_checkout.resolve(), a.opengoal_jak1_export, a.sky_roof, a.lake_mesh)
    if not a.check_only:
        with a.new_output.open("xb") as f:
            f.write(out)
    print(f"Build 64864 exact Geyser Rock scenery: {len(out)} bytes, SHA-256 {EXACT}")


if __name__ == "__main__":
    main()
