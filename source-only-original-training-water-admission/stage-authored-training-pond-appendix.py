#!/usr/bin/env python3
"""Append the original Training water type without changing another game path."""
import argparse, gzip, hashlib, json, os, re
from pathlib import Path
from types import ModuleType
import shutil

BASE = '4396c0c49e0ca3ff01afaf42aebd6655f6d4cadf2bc1837f65b19e989747e249'


def helper(path):
    raw = path.read_text()
    substitutions = {
        'gk_crab_appendix_': 'gk_pond_appendix_',
        'gkfn_|gk_appendix_': 'gkfn_|gk_appendix_|gk_iris_appendix_',
        'beach-crab::': 'training-water::',
    }
    for before, after in substitutions.items():
        if raw.count(before) != 1:
            raise ValueError('append-only stage helper does not match known source')
        raw = raw.replace(before, after)
    m = ModuleType('training_water_native_layout')
    exec(compile(raw, str(path), 'exec'), m.__dict__)
    return m


def stage(base, work, helper_path, output):
    if hashlib.sha256((base / 'candidate.3dsx').read_bytes()).hexdigest() != BASE:
        raise ValueError('unexpected integrated 3DSX before Training water restoration')
    if output.exists():
        raise FileExistsError(output)
    m = helper(helper_path)
    from_src = base / 'source'
    original = (from_src / 'gkslice.s').read_text()
    old_head = (from_src / 'gkmanifest.h').read_text()
    block, length = m.get_here(original)
    numeric = 0xc000 + length
    aligned = (numeric + 15) & ~15
    if (numeric, aligned) != (0xf4c18, 0xf4c20):
        raise ValueError('unexpected static source layout before padding')
    base_padded = original[:block.end(1)] + '\t.word 0x0\n' * ((aligned - numeric) // 4) + original[block.end(1):]
    head, merged, isolate, report = m.prepare(
        old_head, base_padded, (work / 'water-appendix.h').read_text(),
        (work / 'water-appendix.s').read_text(), aligned)
    if report['type_names'] != ['training-water'] or report['new_function_count'] != 2 or report['entry'] != 'training-water::top-level':
        raise ValueError(f'unexpected author-owned Training water addition: {report}')
    if m.get_here(merged)[0][1][:len(block[1])] != block[1]:
        raise ValueError('original static bytes changed before the appended type')
    with gzip.open(work / 'merged-gkslice.s.gz', 'xb', compresslevel=1) as out:
        out.write(merged.encode())
    with (work / 'training-pond-distinct.s').open('x') as f:
        f.write(isolate)
    new_src = output / 'source'
    new_src.mkdir(parents=True, exist_ok=False)
    (output / 'build').mkdir()
    for f in from_src.iterdir():
        if f.is_file() and f.name not in ('gklite.c', 'gkmanifest.h'):
            (new_src / f.name).symlink_to(f.resolve(strict=True))
    (new_src / 'gkmanifest.h').write_text(head)
    c = (from_src / 'gklite.c').read_text()
    marker = '    if (source_link_blue_projectile_states())'
    if c.count(marker) != 1:
        raise ValueError('expected original Blue inheritance setup')
    call = '''    const uint32_t authored_pond = gk_func_value("training-water::top-level");
    if (authored_pond) {
        gk_call1((const void*)(gk_ee_base + authored_pond),
                 gk_ee_base, 0, GK_SYMTAB_OFF, 0);
        gk_logf("SOURCE original Training water definitions initialized");
    }
'''
    (new_src / 'gklite.c').write_text(c.replace(marker, call + marker, 1))
    for f in (base / 'build').iterdir():
        if f.suffix in ('.lst', '.map') or f.name in ('gkslice.o', 'gklite.o'):
            continue
        dest = (output / 'build') / f.name
        if f.suffix == '.d':
            dest.write_text(f.read_text().replace(str(base), str(output)))
        elif f.is_file():
            os.link(f, dest)
    for name in ('Makefile', 'patch_linear_heap.py', 'jak-icon.png'):
        if (base / name).is_file():
            shutil.copy2(base / name, output / name)
    print(json.dumps(report | {'base_padding_bytes': aligned-numeric, 'aligned_base': hex(aligned),
                               'existing_static_prefix_unchanged': True,
                               'new_input_game_media_written': False}, indent=2))


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    for key in ('base','work','helper','output'):
        p.add_argument(key,type=Path)
    a=p.parse_args()
    stage(a.base,a.work,a.helper,a.output)
