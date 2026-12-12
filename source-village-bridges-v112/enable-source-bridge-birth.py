from pathlib import Path
import sys
p=Path(sys.argv[1]);s=p.read_text()
k='#include "native-source-world.inc"'
t='        if(title_presented)source_commit_native_level_event();'
assert s.count(k)==s.count(t)==1 and 'source_bridge_birth_tick' not in s
p.write_text(s.replace(k,k+'\n#include "native-source-bridge-birth.inc"').replace(t,
            '        if(title_presented)source_bridge_birth_tick();\n'+t))
