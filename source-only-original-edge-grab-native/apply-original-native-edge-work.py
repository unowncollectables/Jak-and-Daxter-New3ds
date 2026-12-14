"""Copy authored ledge-search leaves into a new Jak New 3DS source checkout."""
from pathlib import Path
import argparse, shutil

p=argparse.ArgumentParser()
p.add_argument("source",type=Path)
p.add_argument("--authored", type=Path, default=Path(__file__).parent)
a=p.parse_args()
g=a.source/"gklite.c"
if not g.is_file() or g.is_symlink():
    p.error("Use a dedicated working copy of gklite.c, not a linked baseline")
text=g.read_text()
changes=[
    ('#include "gklite.h"','#include "gklite.h"\n#include "gk-native-edge-work.h"'),
    ('static void source_link_money_states(void)','#include "link-original-native-edge-work.inc"\nstatic void source_link_money_states(void)'),
    ('    else\n        gk_logf("SOURCE Blue projectile state inheritance failed validation");\n\tsource_link_money_states();',
      '    else {\n        gk_logf("SOURCE Blue projectile state inheritance failed validation");\n    }\n\tsource_restore_original_edge_search();\n\tsource_link_money_states();')]
for old,new in changes:
    if text.count(old)!=1 or new in text:p.error(f"Missing or duplicate integration anchor {old!r}")
    text=text.replace(old,new,1)
for name in ("gk-native-edge-work.h","gk-native-edge-work.c","link-original-native-edge-work.inc"):
    dst=a.source/name
    if dst.exists() or dst.is_symlink():p.error(f"Will not overwrite {dst}")
    shutil.copyfile(a.authored/name,dst)
g.write_text(text)
