#!/usr/bin/env python3
"""Rebuild the four original D2 facial vertex tracks for Build 64864.

Requires NumPy and the source-only model and roster tools. Feed in locally
owned GLB/STR originals and the exact locally rebuilt models/atlases.
Keeps original game data local and does not replace an existing output.
"""
import argparse
from hashlib import sha256
import importlib
import importlib.util
from pathlib import Path
from struct import pack
import sys

import numpy as np

CAST = {
    "eichar": ("GAME", "eichar", 14),
    "sidekick": ("GAME", "sidekick", 30),
    "sage": ("village1", "sage", 30),
    "assistant": ("village1", "assistant-opening", 29),
}


def pack_frames(original, annotations, tables, opengoal_export, checkout):
    sys.path.insert(0, str(checkout / "source-authored-misty-cinematics"))
    sys.path.insert(0, str(checkout / "source-authored-geyser-background"))
    from inspect_sage_animation import load_annotation, read_string, word, f32
    from pack_village_sector import Background

    p = Path(__file__).resolve().with_name("Build-Original-Legacy-Models.py")
    mod = importlib.util.spec_from_file_location("local_legacy_models", p)
    mr = importlib.util.module_from_spec(mod)
    mod.loader.exec_module(mr)
    static_models = mr.build(tables)

    music = (original / "SAISD2.STR").read_bytes()
    sector = word(music, 12) * 2048
    size = word(music, 268)
    if sector < 2048 or size < 16 or sector + size > len(music):
        raise ValueError("bad local original D2 stream bounds")
    anno = annotations / "sage-intro-sequence-d2+3-ag.asm"
    data, kinds, _ = load_annotation(anno.read_text(encoding="utf-8"), music[sector:sector + size])
    table = {name: mr.read_table(tables / f"{name}.j3mr") for name in {"GAME", "village1"}}
    output = {}
    for actor, (collection, model, targets) in CAST.items():
        label = f"{actor}-lod0"
        vertices, _, models = table[collection]
        _, draws = models[label]
        indices = sorted({j for d in draws for j in mr.triangles(d[3])})
        source_paths = list((opengoal_export / "levels").rglob(f"{label}.glb"))
        if len(source_paths) != 1:
            raise ValueError(f"expected one original actor GLB: {actor}")
        bg = Background(source_paths[0])
        mesh = bg.g["meshes"][0]["primitives"][0]
        positions = bg.array(mesh["attributes"]["POSITION"])
        expected_positions = np.array([np.frombuffer(vertices[i][:12], dtype="<f4") for i in indices])
        if not np.array_equal(positions[indices], expected_positions):
            raise ValueError(f"local native and GLB original vertex order differs: {actor}")
        vectors = np.stack([bg.array(t["POSITION"]) for t in mesh["targets"]])
        roster = tables / f"{actor}-face-roster.txt"
        points = [int(i) for i in roster.read_text(encoding="utf-8").splitlines()]
        if not points or not points == sorted(set(points)) or points[0] < 0 or points[-1] >= len(positions):
            raise ValueError(f"bad exact local original morph roster: {actor}")
        known = set(points)
        chosen = [n for n, j in enumerate(indices) if j in known]
        absolute = [indices[n] for n in chosen]
        if not absolute or vectors.shape[0] != targets:
            raise ValueError("bad original face vertex or target count")
        piece, = [k + 4 for k, kind in kinds.items() if kind == "art-joint-anim"
                  and read_string(data, kinds, word(data, k + 32)) == actor]
        face = word(data, piece + 36)
        nframes = word(data, word(data, piece + 40))
        first = f32(data, piece + 20)
        if first != 356 or nframes != 119 or not 0 < face <= len(data) - nframes * targets:
            raise ValueError(f"wrong original D2 facial controls: {actor}")
        weights = np.frombuffer(data, "u1", nframes * targets, face).reshape(nframes, targets)
        weights = (weights.astype(np.float32) - 64) / 128
        # The verified format accumulates each contribution directly onto
        # f32 base coordinates, not onto a separately accumulated delta.
        result = np.broadcast_to(positions[absolute], (nframes, len(absolute), 3)).copy()
        for target in range(targets):
            result += weights[:, target, None, None] * vectors[target, absolute][None, :, :]
        packed = (pack("<4s5I", b"J3BF", 1, int(first), nframes, len(indices), len(chosen))
                  + sha256(static_models[f"{model}.j3dl"]).digest()
                  + pack(f"<{len(chosen)}I", *chosen) + result.astype("<f4").tobytes())
        name = f"{actor}-d2-3.j3bf"
        if sha256(packed).hexdigest() != EXPECTED[name]:
            raise ValueError(f"face track hash did not match Build 64864: {name}")
        output[name] = packed
    return output


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ("original_streams", "annotations", "tables", "opengoal_jak1_export",
                 "packer_checkout", "new_output_dir"):
        cli.add_argument(name, type=Path)
    cli.add_argument("--check-only", action="store_true")
    a = cli.parse_args()
    if a.new_output_dir.exists() or a.new_output_dir.is_symlink():
        raise FileExistsError("choose a new local output folder")
    files = pack_frames(a.original_streams, a.annotations, a.tables, a.opengoal_jak1_export, a.packer_checkout)
    if not a.check_only:
        a.new_output_dir.mkdir(exist_ok=False)
        written = []
        try:
            for name, data in sorted(files.items()):
                dest = a.new_output_dir / name
                with dest.open("xb") as f:
                    written.append(dest)
                    f.write(data)
        except BaseException:
            for item in reversed(written):
                item.unlink()
            a.new_output_dir.rmdir()
            raise
    for name, data in sorted(files.items()):
        print(f"{name}: {len(data)} bytes, SHA-256 {EXPECTED[name]}")
    print(f"Build 64864: {len(files)} exact legacy face tracks.")


# Frozen build digest verification only.
EXPECTED = {
    'assistant-d2-3.j3bf': 'fbbd517bc6f6749e28ef5c1ec93dfff7a1edad0167154d138279cdf42c5480f6',
    'eichar-d2-3.j3bf': 'f621aab6ba8a75258f83b57300a61f7662491d00adc2304eb5ababf72667a669',
    'sage-d2-3.j3bf': '750709d23846c86687a910c8cee3b8980407c547138b611a44e393a7c139d6d4',
    'sidekick-d2-3.j3bf': '2d80579c361d76937931d22be06b7703bb6a7f5314da0fe7d076fa8d1c455b98',
}


if __name__ == "__main__":
    main()
