#!/usr/bin/env python3
"""Expose the original title pose renderer only on the active stock clock."""
import argparse
from pathlib import Path

def wire(s):
    anchors=(
        ('#include "native-frame-window.h"', '#include "native-frame-window.h"\n#include "native-startup-picture.inc"'),
        ('if(source_render_opening_a(native_time))perf_path=1;',
         'if(source_render_startup_picture())perf_path=4;\n        else if(source_render_opening_a(native_time))perf_path=1;'),
        ('(unsigned)source_world_id*4u+perf_path','(unsigned)source_world_id*8u+perf_path'),
    )
    for old,new in anchors:
        if s.count(old)!=1:
            raise ValueError(f"Absent/ambiguous title renderer anchor {old}")
        s=s.replace(old,new,1)
    return s

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("old",type=Path)
    p.add_argument("new",type=Path)
    a=p.parse_args()
    result=wire(a.old.read_text())
    with a.new.open("x",newline="\n") as f:
        f.write(result)
