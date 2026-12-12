#!/usr/bin/env python3
"""Keep Jak's authored floor anchor in live gameplay, not the cinema fold."""
from pathlib import Path
import sys

src,out=map(Path,sys.argv[1:])
text=src.read_text()
before="""    jak->name="eichar-lod0";jak->apply_mtx=true;
    dax->name="sidekick-lod0";"""
after="""    jak->name="eichar-lod0";jak->apply_mtx=true;
    /* The native target root is already at the floor anchor. The full
       original stance matrices put Jak's soles there. The cinema's inverse
       pelvis transform removes ~1.03 m of authored height a second time. */
    jak->fold_invmain=false;
    dax->name="sidekick-lod0";"""
if text.count(before)!=1:
    raise ValueError("expected exact live hero setup")
with out.open("x") as f:
    f.write(text.replace(before,after))
