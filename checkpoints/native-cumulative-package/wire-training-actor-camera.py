from pathlib import Path
import sys
p=Path(sys.argv[1]);s=p.read_text()
before='''\tstr r0, [sp, #136]
.Lgk2441_2:
'''
after='''\tstr r0, [sp, #136]
\tbl gk_source_training_actor_camera_begin
.Lgk2441_2:
'''
end0='''.Lgk2441_904:
\tadd sp, sp, #176'''
end1='''.Lgk2441_904:
\tbl gk_source_training_actor_camera_end
\tmov r0, #0
\tadd sp, sp, #176'''
i=s.index('gkfn__x28method_x20actors_update_x20level_group_x29:\n')
j=s.index('\n\t.size gkfn__x28method_x20actors_update_x20level_group_x29,',i)
body=s[i:j]
assert body.count(before)==1 and body.count(end0)==1
p.write_text(s[:i]+body.replace(before,after).replace(end0,end1)+s[j:])
