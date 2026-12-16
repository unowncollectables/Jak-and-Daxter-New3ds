from pathlib import Path
import sys
p=Path(sys.argv[1])
s=p.read_text()
for label,hook,extra in (
    ("gkfn_mem_copy_bang","gk_qa_orb_copy","mov r3, lr"),
    ("gkfn_qmem_copy_lt__bang","gk_qa_orb_copy","mov r3, lr"),
    ("gkfn_qmem_copy__gt_bang","gk_qa_orb_copy","mov r3, lr"),
    ("gkfn__x28method_x20relocate_x20process_x29","gk_qa_orb_relocate","mov r2, lr"),
):
    key="\n"+label+":\n"
    assert s.count(key)==1 and key+"\tpush {r0-r3,r12,lr}\n" not in s
    s=s.replace(key,key+f"\tpush {{r0-r3,r12,lr}}\n\t{extra}\n\tbl {hook}\n\tpop {{r0-r3,r12,lr}}\n")
p.write_text(s)
