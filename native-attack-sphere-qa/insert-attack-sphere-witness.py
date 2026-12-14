"""Read-only probes of stock integrate, sphere/mesh path, and pair write."""
from pathlib import Path
import sys
inp,out=map(Path,sys.argv[1:])
s=inp.read_text()
marks={
    'gkfn__x28method_x20integrate_and_collide_bang_x20control_info_x29':'qa_attack_integrate_control',
    'gkfn__x28method_x20collide_with_collide_cache_prim_mesh_x20collide_shape_prim_sphere_x29':'qa_attack_narrow_mesh',
    'gkfn__x28method_x20add_touching_prims_x20touching_list_x29':'qa_attack_pair_entry',
}
for entry,hook in marks.items():
    line=entry+':\n'
    assert s.count(line)==1,entry
    s=s.replace(line,line+f'''\tpush {{r0-r5,r12,lr}}
\tvpush {{d0-d7}}
\tbl {hook}
\tvpop {{d0-d7}}
\tpop {{r0-r5,r12,lr}}
''',1)
out.write_text(s)
