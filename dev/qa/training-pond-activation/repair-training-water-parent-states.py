#!/usr/bin/env python3
"""Restore the finished native parent states of the exact Training pond."""
from argparse import ArgumentParser
from pathlib import Path
import hashlib
import os
import shutil

BASE='aa231bd77bb6e67ae6ce62725f391d957b33ad57c8cf41a5d44112230189c3c1'

def runtime(old):
    anchor='\nvoid gk_run_top_level(void)\n'
    call='''        gk_logf("SOURCE original Training water definitions initialized");'''
    if old.count(anchor)!=1 or old.count(call)!=1 or 'source_link_training_water_parent_states' in old:
        raise ValueError('unexpected integrated water activation source')
    new=old.replace(anchor,'\n#include "link-stock-training-water-parent-states.inc"\n'+anchor,1)
    return new.replace(call,call+'''
        if(source_link_training_water_parent_states())
            gk_logf("SOURCE original Training water startup and idle linked");
        else
            gk_logf("SOURCE original Training water inherited state validation failed");''',1)

def stage(base,out):
    with (base/'candidate.3dsx').open('rb') as f:
        if hashlib.file_digest(f,'sha256').hexdigest()!=BASE:
            raise ValueError('wrong integrated visibility fix base')
    src=out/'source';src.mkdir(parents=True,exist_ok=False)
    for f in (base/'source').iterdir():
        if f.is_file() and f.name!='gklite.c':
            (src/f.name).symlink_to(f.resolve(strict=True))
    (src/'gklite.c').write_text(runtime((base/'source/gklite.c').read_text()))
    shutil.copy2(Path(__file__).with_name('link-stock-training-water-parent-states.inc'),src)
    (out/'build').mkdir()
    for f in (base/'build').iterdir():
        if not f.is_file() or f.name=='gklite.o' or f.suffix in {'.lst','.map','.gz','.txt'}:
            continue
        q=out/'build'/f.name
        if f.suffix=='.d':
            q.write_text(f.read_text().replace(str(base),str(out)))
        elif f.suffix in {'.o','.shbin','.h'}:
            os.link(f,q)
    for n in ('Makefile','patch_linear_heap.py','jak-icon.png'):
        if (base/n).is_file():shutil.copy2(base/n,out/n)

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    p.add_argument('base',type=Path);p.add_argument('output',type=Path)
    a=p.parse_args();stage(a.base,a.output)
