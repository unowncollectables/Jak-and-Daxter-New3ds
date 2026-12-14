#!/usr/bin/env python3
"""Rebuild the checked original opening cast from local STRs and OpenGOAL models."""
import argparse
import hashlib
from contextlib import contextmanager
from importlib.util import module_from_spec, spec_from_file_location
import json
import os
from pathlib import Path
import sys


HERE = Path(__file__).resolve().parent
MISTY_MESHES = {'bonelurker', 'darkecocan', 'evilbro', 'evilsis', 'sidekick-human'}
SCENES = {
    'a': ('SAISA.STR', 'sage-intro-sequence-a', 2579, 22, ('sage',)),
    'b': ('SIHISB.STR', 'sidekick-human-intro-sequence-b', 1286, 11,
          ('bonelurker', 'eichar', 'evilbro', 'evilsis', 'sidekick-human')),
    'c': ('SIHISC.STR', 'sidekick-human-intro-sequence-c', 2601, 22,
          ('bonelurker', 'darkecocan', 'eichar', 'sidekick', 'sidekick-human')),
    'd1': ('SAISD1.STR', 'sage-intro-sequence-d1', 2031, 17,
           ('eichar', 'fishermans-boat', 'sage', 'sidekick')),
    'd2': ('SAISD2.STR', 'sage-intro-sequence-d2', 2371, 20,
           ('assistant', 'eichar', 'fishermans-boat', 'sage', 'sidekick')),
    'e': ('SAISE.STR', 'sage-intro-sequence-e', 1531, 13,
          ('eichar', 'fishermans-boat', 'sage', 'sidekick')),
}


def _source(label, path):
    spec = spec_from_file_location(label, path)
    m = module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


def names_for(selections):
    names = set()
    cast = set()
    for scene in selections:
        _, _, _, chunks, actors = SCENES[scene]
        cast.update(actors)
        for actor in actors:
            for i in range(chunks):
                names.add(f'{actor}-live-{scene}-{i}.j3da')
                if scene == 'a':
                    names.add(f'sage-intro-a-chunk{i}.j3da')
    for actor in cast & (MISTY_MESHES | {'fishermans-boat'}):
        suffix = 'opening' if actor == 'fishermans-boat' else 'opening-bc'
        names.update(f'{actor}-{suffix}.{ext}' for ext in ('j3dm', 'j3dl'))
    return frozenset(names), cast


def baked_assets(disc, export, checkpoint, scenes, all_cast):
    misty = checkpoint / 'source-authored-misty-cinematics'
    for path in (misty, checkpoint / 'source-authored-geyser-background',
                 checkpoint / 'tools/sage-native-eye-overlay-checkpoint'):
        sys.path.insert(0, str(path))
    models = _source('original_cast_models', misty / 'port-original-opening-cast.py')
    timing = _source('original_str_timing', HERE / 'runtime-packers' /
                     'pack-authored-opening-eye-tracks.py')
    rt = models.raw
    rigs = {}
    for actor in sorted(all_cast):
        name = actor + '-lod0'
        glbs = list((export / 'levels').glob(f'*/{name}.glb'))
        if len(glbs) != 1:
            raise ValueError(f'missing or ambiguous original model: {name}')
        glb = models.Background(glbs[0])
        rigs[actor] = models.read_rig(glb, name)
        if actor in (MISTY_MESHES | {'fishermans-boat'}):
            mesh, atlas, *_ = models.read_model(glb, name)
            suffix = 'opening' if actor == 'fishermans-boat' else 'opening-bc'
            yield f'{actor}-{suffix}.j3dm', mesh
            yield f'{actor}-{suffix}.j3dl', atlas
    for scene in scenes:
        filename, rt.SCENE, duration, count, actors = SCENES[scene]
        raw = (disc / filename).read_bytes()
        if len(raw) < 2048 or len(raw) % 2048:
            raise ValueError(f'invalid original stream: {filename}')
        prev, end, first = 0, 2048, 0
        for index in range(count):
            chunk, prev, end = timing.original_chunk(raw, index, prev, end)
            data, kinds, _ = rt.load_annotation(timing.annotation(export / f'{rt.SCENE}+{index}-ag.asm'), chunk)
            found = {}
            for off, label in kinds.items():
                if label != 'art-joint-anim':
                    continue
                pos = off + 4
                actor = rt.read_string(data, kinds, rt.word(data, pos + 28))
                if actor not in actors:
                    continue
                at, span = timing.track_header(data, pos)
                if at != first or actor in found:
                    raise ValueError(f'invalid original animation span: {scene}:{index}:{actor}')
                info = rt.unpack_clip(data, kinds, pos)
                if (info['nf'], info['base']) != (span, at):
                    raise ValueError('original compressed track duration is inconsistent')
                found[actor] = span
                payload = rt.emit_j3da(info, rigs[actor])
                yield f'{actor}-live-{scene}-{index}.j3da', payload
                if scene == 'a':
                    yield f'sage-intro-a-chunk{index}.j3da', payload
            if found.keys() != set(actors) or len(set(found.values())) != 1:
                raise ValueError(f'incomplete original cast: {scene}:{index}')
            first += next(iter(found.values())) - 1
        if first + 1 != duration:
            raise ValueError(f'original total duration mismatch: {scene}')
        print(f'Original {scene} skeletal clips: {count * len(actors)}', flush=True)


@contextmanager
def stage_new_folder(output, dry):
    if os.path.lexists(output):
        raise FileExistsError(f'output must not already exist: {output}')
    if not dry:
        output.mkdir(exist_ok=False)
    written = []
    try:
        yield written
    except BaseException:
        if not dry:
            for path in reversed(written):
                path.unlink()
            output.rmdir()
        raise


def finish(assets, pins, output, dry, dependency):
    missing = set(pins)
    total = 0
    with stage_new_folder(output, dry) as written:
        for name, data in assets:
            if name not in missing:
                raise ValueError(f'unexpected or duplicate original asset: {name}')
            pin = pins[name]
            if (len(data), hashlib.sha256(data).hexdigest()) != pin:
                raise ValueError(f'generated original cast does not match tested candidate: {name}')
            if not dry:
                target = output / name
                with target.open('xb') as stream:
                    written.append(target)
                    stream.write(data)
                if (target.stat().st_size, dependency.digest(target)) != pin:
                    raise ValueError(f'output verification failed: {name}')
            missing.remove(name)
            total += len(data)
        if missing:
            raise ValueError(f'missing {len(missing)} verified original assets')
    return total


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for arg in ('local_original_str_files', 'opengoal_export_and_annotations', 'packer_checkout',
                'private_asset_index', 'output'):
        parser.add_argument(arg, type=Path)
    parser.add_argument('--index-sha256', required=True)
    parser.add_argument('--scene', choices=SCENES, action='append')
    parser.add_argument('--check-only', action='store_true')
    a = parser.parse_args()
    if not __debug__:
        parser.error('run without Python optimization; the original link checks are required')
    scenes = tuple(dict.fromkeys(a.scene or SCENES))
    names, actors = names_for(scenes)
    dependency = _source('local_asset_pins', HERE / 'rebuild-jak-opening-eyes.py')
    pins = dependency.verify_pins(a.private_asset_index, a.index_sha256, names)
    inputs = (p.resolve(strict=True) for p in (a.local_original_str_files,
              a.opengoal_export_and_annotations, a.packer_checkout))
    assets = baked_assets(*inputs, scenes, actors)
    count = finish(assets, pins, a.output.absolute(), a.check_only, dependency)
    print(json.dumps({'verified_cast_assets': len(pins), 'bytes': count, 'scenes': scenes,
                      'wrote_local_output': not a.check_only, 'complete_game_input_set': False}, indent=2))


if __name__ == '__main__':
    main()
