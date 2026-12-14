#!/usr/bin/env python3
"""Rebuild 280 original opening eye-animation assets from local original inputs."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

MISTY = 'source-authored-misty-cinematics'
EYE_BAKER = 'tools/sage-native-eye-overlay-checkpoint'
SOURCE_GROUPS = {
    'b': (11, ('eichar', 'sidekick-human', 'evilbro', 'evilsis')),
    'c': (22, ('eichar', 'sidekick', 'sidekick-human')),
    'd1': (17, ('eichar', 'sidekick', 'sage')),
    'd2': (20, ('assistant', 'eichar', 'sidekick', 'sage')),
    'e': (13, ('eichar', 'sidekick', 'sage')),
}
NAMES = {
    part: frozenset(f'{actor}-live-{part}-{i}.j3ey'
                    for actor in actors for i in range(count))
    for part, (count, actors) in SOURCE_GROUPS.items()
}
SET_NAMES = {
    'misty': NAMES['b'] | NAMES['c'],
    'sage': NAMES['d1'] | NAMES['d2'] | NAMES['e'],
}
SHA = re.compile(r'[0-9a-f]{64}')


def digest(path):
    with path.open('rb') as f:
        return hashlib.file_digest(f, 'sha256').hexdigest()


def verify_pins(manifest, expected, names):
    raw = manifest.read_bytes()
    if not SHA.fullmatch(expected) or hashlib.sha256(raw).hexdigest() != expected:
        raise ValueError('candidate private asset index digest does not match')
    pins = {}
    for row in json.loads(raw)['files']:
        name = row['src']
        if name not in names:
            continue
        size, hexd = row['size'], row['sha256']
        if (name in pins or type(size) is not int or size <= 0
                or not isinstance(hexd, str) or not SHA.fullmatch(hexd)):
            raise ValueError(f'invalid or duplicate input pin: {name}')
        pins[name] = size, hexd
    if pins.keys() != names:
        raise ValueError(f'candidate asset index is missing {len(names-pins.keys())} required files')
    return pins


def check_files(folder, pins):
    files = {p.name: p for p in folder.iterdir()}
    if files.keys() != pins.keys():
        raise ValueError('generated eye tracks do not match the selected original groups')
    for name, path in files.items():
        if path.is_symlink() or not path.is_file() or (path.stat().st_size, digest(path)) != pins[name]:
            raise ValueError(f'generated eye track does not match the tested candidate: {name}')
    return files


def run(game, source, checkpoint, manifest, manifest_sha, output, groups, check_only=False):
    for p in (game, source, checkpoint):
        if not p.is_dir():
            raise ValueError(f'local input must be a directory: {p}')
    if not output.is_absolute() or os.path.lexists(output):
        raise ValueError('provide a new output folder; never overwrite local inputs')
    pins = verify_pins(manifest, manifest_sha, frozenset.union(*(SET_NAMES[g] for g in groups)))
    env = dict(os.environ, PYTHONDONTWRITEBYTECODE='1', OMP_NUM_THREADS='1', OPENBLAS_NUM_THREADS='1')
    env['PYTHONPATH'] = os.pathsep.join(str(checkpoint / n) for n in (MISTY, EYE_BAKER))
    packers = {
        'misty': checkpoint / MISTY / 'pack-original-misty-eyes.py',
        'sage': Path(__file__).resolve().parent / 'runtime-packers' / 'pack-original-sage-eyes.py',
    }
    with tempfile.TemporaryDirectory(prefix='.jak-opening-derivation-', dir=output.parent) as root:
        scratch = Path(root)
        files = {}
        for group in groups:
            argv = [sys.executable, str(packers[group]), str(game), str(source),
                    str(source / 'textures'), str(scratch / group)]
            if group == 'sage':
                argv.append(str(packers['misty']))
            subprocess.run(argv, check=True, env=env, cwd=scratch)
            files.update(check_files(scratch / group, {key: pins[key] for key in SET_NAMES[group]}))
        if not check_only:
            output.mkdir(exist_ok=False)
            written = []
            try:
                for name, src in sorted(files.items()):
                    dst = output / name
                    # Copy one checked file at a time, never replacing
                    # any existing destination.
                    with src.open('rb') as available, dst.open('xb') as created:
                        written.append(dst)
                        while block := available.read(1024 * 1024):
                            created.write(block)
                    if (dst.stat().st_size, digest(dst)) != pins[name]:
                        raise ValueError(f'new output failed verification: {name}')
                    src.unlink()
            except BaseException:
                for p in reversed(written):
                    p.unlink()
                output.rmdir()
                raise
    return {'verified_eye_assets': len(pins), 'bytes': sum(size for size, _ in pins.values()),
            'source_groups': list(groups), 'wrote_local_output': not check_only,
            'complete_game_input_set': False}


def main():
    a = argparse.ArgumentParser(description=__doc__)
    for n in ('disc_and_camera_assets', 'opengoal_export_and_annotations', 'packer_checkout',
              'private_asset_index', 'output'):
        a.add_argument(n, type=Path)
    a.add_argument('--index-sha256', required=True)
    a.add_argument('--group', choices=tuple(SET_NAMES), action='append')
    a.add_argument('--check-only', action='store_true')
    j = a.parse_args()
    groups = tuple(dict.fromkeys(j.group or SET_NAMES))
    print(json.dumps(run(j.disc_and_camera_assets.resolve(strict=True),
                         j.opengoal_export_and_annotations.resolve(strict=True),
                         j.packer_checkout.resolve(strict=True),
                         j.private_asset_index, j.index_sha256, j.output.absolute(), groups,
                         check_only=j.check_only), indent=2))


if __name__ == '__main__':
    main()
