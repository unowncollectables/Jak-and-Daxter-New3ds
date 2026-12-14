#!/usr/bin/env python3
"""Assemble a checked local Jak training preview using your existing Ports Builder.

This does not start the installed 3DS title, change your card, or download
anything. You must supply the converted assets made from your own PS2 game.
"""
from __future__ import annotations
import argparse
import importlib.util
import json
from pathlib import Path
import sys

ASSETS_SHA="2e97536849eabcc9cebe59ca862e329ffd8fa5cc3b0b0bf1734942113396de62"
CIA_SHA="3938ce2f7f4f395fc8502f89f44921df9104581f9e63ddce6864aa11b82853ed"
CIA_VERSION=64864

def load_engine(here: Path):
    spec=importlib.util.spec_from_file_location("local_test_builder",here/"build-jak-training-test.py")
    mod=importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod

def run(args, here=None):
    if here is None:
        here=Path(__file__).resolve().parent
    if args.owned_folder.suffix.casefold()==".iso":
        raise ValueError("The PS2 ISO first needs local conversion. Select the converted asset folder, not the ISO.")
    if args.new_folder is not None:
        if not args.new_folder.name.strip() or args.new_folder.name in (".",".."):
            raise ValueError("Use a new named output folder rather than a disk root.")
    engine=load_engine(here)
    checker=engine.load_checker(args.builder)
    return engine.build(checker, root=args.owned_folder,
                        manifest=here/"game-file-checklist.json", manifest_sha=ASSETS_SHA,
                        parts=here/"payload", cia_sha=CIA_SHA, version=CIA_VERSION,
                        target=args.new_folder, overlays=args.overlay_folder)

def main(argv=None):
    if sys.version_info < (3,11):
        print("Use Python 3.11 or newer to run the existing Ports Builder engine.",file=sys.stderr)
        return 1
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--builder",type=Path,required=True,help="Ports Builder source folder, containing pb/")
    p.add_argument("--owned-folder",type=Path,required=True,help="The matching converted Jak files from your own PS2 copy")
    p.add_argument("--overlay-folder",type=Path,action="append",default=[],help="An additional folder from the local converter. May be repeated.")
    p.add_argument("--new-folder",type=Path,help="Create this new PC folder. Omit for a checks-only run.")
    args=p.parse_args(argv)
    try:
        report=run(args)
    except (OSError,RuntimeError,ValueError,ImportError,KeyError,TypeError) as e:
        print(f"Jak training preview: {e}",file=sys.stderr)
        return 1
    print(json.dumps(report,indent=2))
    return 0

if __name__=="__main__":
    raise SystemExit(main())
