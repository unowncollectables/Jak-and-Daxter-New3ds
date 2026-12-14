"""Install a narrow fallback when the existing stock AABB would take a NaN."""
from pathlib import Path
import sys
a,b=map(Path,sys.argv[1:])
s=a.read_text()
name="gkfn__x28method_x20build_bounding_box_for_shape_x20collide_shape_x29:"
assert s.count(name+"\n")==1
s=s.replace(name+"\n",name+'''\n\tpush {r0-r5,r12,lr}
\tvpush {d0-d7}
\tbl gk_valid_shape_aabb
\tcmp r0, #0
\tvpop {d0-d7}
\tpop {r0-r5,r12,lr}
\tbeq .Lgk_shape_bbox_stock_path
\tadd r0, r11, #8
\tbx lr
.Lgk_shape_bbox_stock_path:
''',1)
b.write_text(s)
