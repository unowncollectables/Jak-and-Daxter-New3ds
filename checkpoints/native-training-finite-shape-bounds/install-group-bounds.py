from pathlib import Path
import sys
p=Path(sys.argv[1])
s=p.read_text()
entry='gkfn__x28method_x20add_to_bounding_box_x20collide_shape_prim_group_x29:\n'
new=entry+'\tb gk_native_group_shape_bounds_arm\n\t.global gk_arm_original_group_shape_bounds\ngk_arm_original_group_shape_bounds:\n'
if s.count(entry)!=1 or new in s: raise SystemExit('Unexpected shape bounds method')
p.write_text(s.replace(entry,new))
