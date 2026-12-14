#!/usr/bin/env python3
"""Recover the 16 original legacy opening poses used by Build 64864.

Use the matched modern local J3DA outputs, original disc STRs, and the
independently linked OpenGOAL annotations. This tool attaches the original
facial-control byte block to the otherwise identical skeletal pose. No
game data is embedded. Final output is not an installer or a complete ZIP.
"""
import argparse
from hashlib import sha256
from pathlib import Path
from struct import pack, unpack_from
import sys

FACE_COUNTS = {"assistant": 29, "eichar": 14, "sage": 30, "sidekick": 30, "sidekick-human": 26}
STAGES = {
    "b": ("SIHISB.STR", "sidekick-human-intro-sequence-b", 11),
    "c": ("SIHISC.STR", "sidekick-human-intro-sequence-c", 22),
    "d1": ("SAISD1.STR", "sage-intro-sequence-d1", 17),
    "d2": ("SAISD2.STR", "sage-intro-sequence-d2", 20),
}
JOBS = [(a, s, i) for a, s, frames in (
    ("assistant", "d2", (3,)), ("eichar", "d2", (3,)), ("sidekick", "d2", (3,)),
    ("sage", "d1", (0,)), ("sage", "d2", range(8)),
    ("sidekick-human", "b", (1, 3)), ("sidekick-human", "c", (1, 3)),
) for i in frames]


def legacy_name(actor, stage, chunk):
    suffix = "" if actor == "sidekick-human" else "-opening"
    return f"{actor}{suffix}-{stage}-{chunk}.j3da"


def seek_face_block(animation):
    if animation[:8] != b"J3DA\x01\0\0\0":
        raise ValueError("unsupported local J3DA format")
    joints, clips = unpack_from("<II", animation, 8)
    if not 1 <= joints <= 200 or clips != 1:
        raise ValueError("not a normal individual opening clip")
    pos = 16

    def string():
        nonlocal pos
        size, = unpack_from("<I", animation, pos)
        if not 0 < size <= 128 or pos + 4 + size > len(animation):
            raise ValueError("unsupported J3DA name")
        pos += 4 + size

    string()
    string()
    old_source_name = pos
    string()
    joint_start = pos
    for _ in range(joints):
        string()
        pos += 68
    string()
    frames, = unpack_from("<I", animation, pos + 4)
    if not 1 <= frames <= 250:
        raise ValueError("unsupported original clip frame count")
    pos += 80
    for _ in range(3 + frames * 3):
        length, = unpack_from("<Q", animation, pos)
        pos += 8 + length
        if pos + 4 > len(animation):
            raise ValueError("truncated modern clip stream")
    block_size, = unpack_from("<I", animation, pos)
    if block_size != 0:
        raise ValueError("modern fixture already has a facial control block")
    return old_source_name, joint_start, pos, frames


def build(original, annotations, modern, checkout):
    sys.path.insert(0, str(checkout / "source-authored-misty-cinematics"))
    import inspect_sage_animation as raw
    source = {}
    parsed = {}
    outputs = {}
    for actor, stage, index in JOBS:
        stream, scene, n = STAGES[stage]
        if not 0 <= index < n:
            raise ValueError("clip index outside original stream")
        if stage not in source:
            source[stage] = (original / stream).read_bytes()
        if (stage, index) not in parsed:
            s = source[stage]
            off, size = raw.word(s, 4 * index) * 2048, raw.word(s, 256 + 4 * index)
            if off < 2048 or size < 16 or off + size > len(s):
                raise ValueError("bad original disc clip bounds")
            annotation = annotations / f"{scene}+{index}-ag.asm"
            parsed[stage, index] = raw.load_annotation(annotation.read_text(encoding="utf-8"), s[off:off + size])[:2]
        data, kinds = parsed[stage, index]
        group, = [p + 4 for p, kind in kinds.items() if kind == "art-joint-anim"
                  and raw.read_string(data, kinds, raw.word(data, p + 32)) == actor]
        a = (modern / f"{actor}-live-{stage}-{index}.j3da").read_bytes()
        label, joints, face_block, frames = seek_face_block(a)
        original_frames = raw.word(data, raw.word(data, group + 40))
        off = raw.word(data, group + 36)
        size = (frames * FACE_COUNTS[actor] + 15) & ~15
        if frames != original_frames or off % 4 or not 0 < off < off + size <= len(data):
            raise ValueError("legacy face track is not in the matched original clip")
        payload = (a[:label] + raw.j3da_string(f"{stream} chunk {index}") + a[joints:face_block]
                   + pack("<I", size) + data[off:off + size] + a[face_block + 4:])
        name = legacy_name(actor, stage, index)
        if sha256(payload).hexdigest() != EXPECTED[name]:
            raise ValueError(f"legacy pose hash did not match Build 64864: {name}")
        outputs[name] = payload
    return outputs


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ("original_streams", "annotations", "modern_local_poses", "packer_checkout", "new_output_dir"):
        cli.add_argument(name, type=Path)
    cli.add_argument("--check-only", action="store_true")
    a = cli.parse_args()
    if a.new_output_dir.exists() or a.new_output_dir.is_symlink():
        raise FileExistsError("choose a new local output folder")
    files = build(a.original_streams, a.annotations, a.modern_local_poses, a.packer_checkout)
    if not a.check_only:
        a.new_output_dir.mkdir(exist_ok=False)
        written = []
        try:
            for name, payload in sorted(files.items()):
                target = a.new_output_dir / name
                with target.open("xb") as f:
                    written.append(target)
                    f.write(payload)
        except BaseException:
            for p in reversed(written):
                p.unlink()
            a.new_output_dir.rmdir()
            raise
    for name, payload in sorted(files.items()):
        print(f"{name}: {len(payload)} bytes, SHA-256 {EXPECTED[name]}")
    print(f"Build 64864: {len(files)} exact original legacy pose files.")


# Frozen test hashes. They cannot substitute for any original input.
EXPECTED = {
    'assistant-opening-d2-3.j3da': '37011f68ccd91880f4d66e2a5f134b43d17559c0de73a08256b8cb91cce2ac88',
    'eichar-opening-d2-3.j3da': '22077bd284ef4760b2bfa3bba9e7a37c53584e8bcc2ab9c8ddfd56fc5c13ddb5',
    'sage-opening-d1-0.j3da': 'bd7c0348c9da31817d7b40631b122744327c4820a5f2c59f948caf598f0ac198',
    'sage-opening-d2-0.j3da': '3677078d4a8fdd8fd4083e9fc7f0c635a33be9651126357f35b5648b8f334b80',
    'sage-opening-d2-1.j3da': '0b0ff62f9b91dc970e2d8a89c689214b8bc7b10f55be5d1a0a22eee8ecb25f19',
    'sage-opening-d2-2.j3da': '0cf72396b820803d6678433d038a08d06a7a7621821b64cd219ba12e91914121',
    'sage-opening-d2-3.j3da': '1dd3e8f11da3dd5ce9323e019ae699f5bc90c81bebfc6db4cfa0e54d1980051d',
    'sage-opening-d2-4.j3da': '4dd29a2581a5110157a3eb0d0ab8f691208e6524c0791b6100be6ebc80aba8af',
    'sage-opening-d2-5.j3da': 'c78046f20526517bdcc1d7b6b672cfb1edefadafc2fc6da5cba348071bab1914',
    'sage-opening-d2-6.j3da': '77bfb95e8ce85a2f51c7b47f23dff89f22b634eb2ee4ce0dcebee68df1d3f4ac',
    'sage-opening-d2-7.j3da': '368319e48014f575af9272fea8ca3f94bb3979a1de9a6e2d88bb76c7617a4ccd',
    'sidekick-human-b-1.j3da': 'a122ae9acbd58b9faf573c870cf8082d6d33bfb87cc117b19582bf235aac3482',
    'sidekick-human-b-3.j3da': '1146793e24495fc7d95758c88d1267dd2917f85e89fabb855c5dc1ee491e85a8',
    'sidekick-human-c-1.j3da': 'c0b41d2ded51403434f5d7955128e54d3a87dabd551c4488fb3d3def4154d10e',
    'sidekick-human-c-3.j3da': '00ac8eee53e3c5577881b9eb41a43a0d0e238935b2c81535800514ddc35f6b4e',
    'sidekick-opening-d2-3.j3da': '7cd68114b4f772f6c456d47f4e958e50c4fc971297a57afac53ae2b13356d185',
}


if __name__ == "__main__":
    main()
