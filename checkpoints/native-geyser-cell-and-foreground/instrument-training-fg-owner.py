"""Record base foreground cache calls, in QA guest only; no table writes."""
from pathlib import Path
import sys
src,out=map(Path,sys.argv[1:])
data=src.read_text()
for action,slot in (('box',12),('y_probe',14)):
    target=f'gkfn__x28method_x20add_fg_prim_using_{action}_x20collide_shape_prim_x29:\n'
    assert data.count(target)==1
    data=data.replace(target,target+f'''\tpush {{r0-r5,r12,lr}}
\tvpush {{d0-d7}}
\tmov r1, #{slot}
\tbl qa_training_unsupported_fg_primitive
\tvpop {{d0-d7}}
\tpop {{r0-r5,r12,lr}}
''',1)
out.write_text(data)
