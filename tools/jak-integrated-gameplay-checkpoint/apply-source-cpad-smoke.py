"""Add the opt-in cpad and progress logging smoke to the private source trial."""
import argparse
from pathlib import Path


def apply(s):
    def one(key,value):
        nonlocal s
        if s.count(key)!=1:
            raise ValueError("Requires the source-level Beach startup witness")
        s=s.replace(key,value)
    key='#include "gk-native-boundaries.h"'
    one(key,key+'\n#include "gk-native-cpad.h"')
    key='    const bool rope=gk_bind_rope_foreground_cache();'
    one(key,'    logLine(gk_install_native_cpad()?"SOURCE replacement pad service installed\\n": '
        '"SOURCE native pad service retained or unavailable\\n");\n'+key)
    return s


if __name__=='__main__':
    a=argparse.ArgumentParser(description=__doc__)
    a.add_argument('source_smoke',type=Path)
    a.add_argument('source_output',type=Path)
    v=a.parse_args()
    out=apply(v.source_smoke.read_text())
    with v.source_output.open('x') as f:
        f.write(out)
