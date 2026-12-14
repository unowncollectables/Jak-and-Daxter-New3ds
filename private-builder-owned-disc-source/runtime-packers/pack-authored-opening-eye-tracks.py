#!/usr/bin/env python3
"""Bake local eye animation from original STR joint timing plus original textures."""
from argparse import ArgumentParser
import gzip
from pathlib import Path

import numpy as np
from PIL import Image

from export_scene_e_eyes import bake
from inspect_sage_animation import load_annotation, read_string, unpack, word


IRIS = 'eichar/bam-iris-16x16'
PUPIL = 'common/autoeye-pupil'
SPECS = {
    'eichar': (11, 12, IRIS, 'common/autoeye-lid'),
    'sidekick': (2, 3, IRIS, 'sidekick-lod0/sk-eye-lid'),
    'sidekick-human': (11, 12, IRIS, 'misty-vis-pris/hudax-eyelid'),
    'evilbro': (13, 12, 'intro-vis-pris/eseye', 'intro-vis-pris/evilbro-eyelid'),
    'evilsis': (0, 1, 'intro-vis-pris/eseye', 'intro-vis-pris/es-eyelid'),
    'sage': (24, 25, 'village1-vis-pris/mentoreye', 'village1-vis-pris/mentoreyelid'),
    'assistant': (19, 20, 'village1-vis-pris/assis-iris-16x16',
                  'village1-vis-pris/assis-eyelid'),
}
# Scene labels are original linked asset names. Counts are validation
# bounds, not replacements for the original segment timings.
MOVIES = {
    'b': ('SIHISB.STR', 'sidekick-human-intro-sequence-b', 1286, 11,
          ('eichar', 'sidekick-human', 'evilbro', 'evilsis')),
    'c': ('SIHISC.STR', 'sidekick-human-intro-sequence-c', 2601, 22,
          ('eichar', 'sidekick', 'sidekick-human')),
    'd1': ('SAISD1.STR', 'sage-intro-sequence-d1', 2031, 17, ('eichar', 'sidekick', 'sage')),
    'd2': ('SAISD2.STR', 'sage-intro-sequence-d2', 2371, 20,
           ('assistant', 'eichar', 'sidekick', 'sage')),
    'e': ('SAISE.STR', 'sage-intro-sequence-e', 1531, 13, ('eichar', 'sidekick', 'sage')),
}
GROUPS = {'misty': ('b', 'c'), 'sage': ('d1', 'd2', 'e')}


def track_header(data, body):
    _, base, step = unpack(data, body + 16, '3f')
    control = word(data, body + 40)
    if control % 4 or not 0 < control <= len(data) - 4:
        raise ValueError('invalid original joint timing pointer')
    frames = word(data, control)
    if not 1 <= frames <= 250 or not 0 <= base < 5000 or base != int(base) or step != 1:
        raise ValueError('invalid original artist-frame timing')
    return int(base), frames


def original_chunk(data, part, previous, cursor):
    off = word(data, part * 4) * 2048
    size = word(data, 256 + part * 4)
    if not cursor <= off < len(data) or not 16 <= size <= len(data) - off or off <= previous:
        raise ValueError('invalid or overlapping original STR segment')
    return data[off:off + size], off, off + size


def annotation(path):
    if path.is_file():
        return path.read_text()
    return gzip.decompress(path.with_suffix(path.suffix + '.gz').read_bytes()).decode('utf-8')


def texture(root, name):
    with Image.open(root / (name + '.png')) as img:
        if not all(1 <= dimension <= 32 for dimension in img.size):
            raise ValueError(f'invalid original eye texture: {name}')
        return np.array(img.convert('RGBA'))


def exact_records(movie, disc, source):
    filename, scene, duration, chunks, actors = MOVIES[movie]
    str_bytes = (disc / filename).read_bytes()
    if len(str_bytes) < 2048 or len(str_bytes) % 2048:
        raise ValueError(f'invalid original stream: {filename}')
    expected_base = 0
    previous = 0
    cursor = 2048
    for index in range(chunks):
        raw, previous, cursor = original_chunk(str_bytes, index, previous, cursor)
        data, kinds, _ = load_annotation(annotation(source / f'{scene}+{index}-ag.asm'), raw)
        seen = {}
        for at, kind in kinds.items():
            if kind != 'art-joint-anim':
                continue
            body = at + 4
            actor = read_string(data, kinds, word(data, body + 28))
            if actor not in actors:
                continue
            if actor in seen:
                raise ValueError(f'duplicate original actor: {movie}:{index}:{actor}')
            base, frames = track_header(data, body)
            if base != expected_base:
                raise ValueError(f'noncontiguous original artist frames: {movie}:{index}')
            pos = word(data, body)
            if pos % 4 or not 0 < pos <= len(data) - 24:
                raise ValueError(f'invalid original eye track: {movie}:{index}:{actor}')
            count = 1 + unpack(data, pos, 'h')[0]
            if not 1 <= count <= 250 or pos + 8 + 16 * count > len(data):
                raise ValueError(f'invalid original eye frame count: {movie}:{index}:{actor}')
            track = [data[pos + 8 + 16 * min(f, count - 1):pos + 24 + 16 * min(f, count - 1)]
                     for f in range(frames)]
            seen[actor] = frames, track
        if seen.keys() != set(actors) or len({n for n, _ in seen.values()}) != 1:
            raise ValueError(f'incomplete or inconsistent original actor group: {movie}:{index}')
        for actor, (frames, track) in sorted(seen.items()):
            yield actor, index, expected_base, track
        # Each consecutive joint clip repeats the boundary frame.
        expected_base += frames - 1
    if expected_base + 1 != duration:
        raise ValueError(f'original scene duration mismatch: {movie}')


def build(disc, source, output, group):
    output.mkdir(exist_ok=False)
    textures = {}
    for movie in GROUPS[group]:
        count = 0
        for actor, index, base, track in exact_records(movie, disc, source):
            left, right, iris, lid = SPECS[actor]
            if actor not in textures:
                textures[actor] = [texture(source / 'textures', n) for n in (iris, PUPIL, lid)]
            data = bake(track, textures[actor], left, right, first=base)
            with (output / f'{actor}-live-{movie}-{index}.j3ey').open('xb') as stream:
                stream.write(data)
            count += 1
        print(f'Original {movie} eye tracks: {count}', flush=True)


if __name__ == '__main__':
    p = ArgumentParser(description=__doc__)
    p.add_argument('local_disc_files', type=Path)
    p.add_argument('local_linked_str_annotations', type=Path)
    p.add_argument('output', type=Path)
    p.add_argument('group', choices=GROUPS)
    a = p.parse_args()
    build(a.local_disc_files, a.local_linked_str_annotations, a.output, a.group)
