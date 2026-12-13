#!/usr/bin/env python3
from argparse import ArgumentParser
from pathlib import Path
from shutil import copyfile
from importlib.machinery import SourceFileLoader
from importlib.util import module_from_spec, spec_from_loader

loader=SourceFileLoader("_eye_abi",str(Path(__file__).with_name("restore-live-eye-control-arguments.py")))
module=module_from_spec(spec_from_loader(loader.name,loader))
loader.exec_module(module)
native_eye_fix=module.fix

def replace_once(s,old,new):
    if s.count(old)!=1:raise ValueError(f'not exact cumulative data: {old}')
    return s.replace(old,new,1)

def overlay(dest, root):
    p=dest/'native-source-world.inc'
    s=p.read_text()
    for old,new in (
        ('static unsigned source_hero_count;', '#include "native-source-original-live-eyes.inc"\nstatic unsigned source_hero_count;'),
        ('        source_load_heroes();','        source_load_heroes();\n        source_live_eye_stage();'),
        ('    unsigned show=source_hero_state(actor);','    unsigned show=source_hero_state(actor);\n    source_live_eye_frame(actor,show);'),
    ):
        s=replace_once(s,old,new)
    a=dest/'gkslice.s'
    expected=native_eye_fix(a.read_text())
    p.write_text(s)
    a.write_text(expected)
    for name in ('stock-live-eye.h','stock-live-eye.c','native-source-original-live-eyes.inc'):
        copyfile(root/name,dest/name)

if __name__=='__main__':
    p=ArgumentParser(description='Apply only the original live hero eye path')
    p.add_argument('candidate_source_dir',type=Path)
    args=p.parse_args()
    overlay(args.candidate_source_dir,Path(__file__).resolve().parent)
