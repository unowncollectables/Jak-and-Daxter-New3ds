"""Link just the two original ledge leave callbacks in an isolated checkout."""
from argparse import ArgumentParser
from pathlib import Path
from shutil import copyfile
p=ArgumentParser(__doc__)
p.add_argument('source',type=Path)
a=p.parse_args()
g=a.source/'gklite.c'; inc=a.source/'link-original-ledge-exit-inheritance.inc'
if not g.is_file() or g.is_symlink() or inc.exists() or inc.is_symlink():
    p.error('Use an unmodified, private working copy of gklite.c')
text=g.read_text()
before='#include "link-original-native-edge-work.inc"'
call='\tsource_restore_original_edge_search();'
if text.count(before)!=1 or text.count(call)!=1 or 'source_link_original_ledge_exit_inheritance' in text:
    p.error('Missing the expected authored ledge integration')
copyfile(Path(__file__).with_name(inc.name),inc)
g.write_text(text.replace(before,before+'\n#include "link-original-ledge-exit-inheritance.inc"')
    .replace(call,call+'\n\tif (source_link_original_ledge_exit_inheritance())\n'
        '\t\tgk_logf("SOURCE original ledge jump/off exits linked after parent");\n'
        '\telse gk_logf("SOURCE original ledge jump/off exit linkage failed");'))
