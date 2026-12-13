"""Build-only instrumentation; use on an isolated game QA executable only."""
from pathlib import Path
import sys
src,out=map(Path,sys.argv[1:])
data=src.read_text()
hooks={
 "gkfn__x28method_x20send_events_for_touching_shapes_x20touching_list_x29:":
      ("qa_training_crate_touch",""),
 "gkfn_target_send_attack:":("qa_training_crate_attack","\tmov r2, r9\n"),
}
for at,(fn,setup) in hooks.items():
    line=at+"\n"
    assert data.count(line)==1
    probe=("\tpush {r0-r5,r12,lr}\n\tvpush {d0-d7}\n"+setup+"\tbl "+fn+
            "\n\tvpop {d0-d7}\n\tpop {r0-r5,r12,lr}\n")
    data=data.replace(line,line+probe,1)
out.write_text(data)
