"""Wire the read-only source test to the native Load Game screen only."""
import argparse
from pathlib import Path


def apply(s):
    def one(a,b):
        nonlocal s
        if s.count(a)!=1:
            raise ValueError("Expected the exact cpad-enabled source smoke")
        s=s.replace(a,b)
    k='#include "gk-native-cpad.h"'
    one(k,k+'\n#include "gk-native-card-reader.h"')
    k='static int source_boundary_installed;'
    one(k,k+'\nstatic bool source_card_installed;')
    k='        if (source_boundary_installed && title_presented)'
    one(k,'''        if (!source_card_installed && title_presented && gk_install_native_card_reader())
        {
            source_card_installed=true;
            logLine("SOURCE native card reader installed in the original Load Game screen\\n");
        }
'''+k)
    return s

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('input_source',type=Path)
    p.add_argument('output_source',type=Path)
    a=p.parse_args()
    s=apply(a.input_source.read_text())
    with a.output_source.open('x') as f:
        f.write(s)
