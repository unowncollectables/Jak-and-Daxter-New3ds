"""Instrument exact readiness guards rather than changing the retail handoff."""
from pathlib import Path
import sys

src,out=(Path(x) for x in sys.argv[1:])
data=src.read_text()
start=data.index('bool gk_resume_native_training_wait(void)\n{')
end=data.index('/* (thread-suspend): pp holds',start)
gate=data[start:end]
prefix='''/* Private test build only: report changed readiness receipts. */
static bool gk_training_wait_reject(unsigned check,bool registered)
{
    static unsigned previous;
    if(registered&&check!=previous)
        gk_logf("SOURCE Training waiter readiness check=%u",check);
    previous=registered?check:0;
    return false;
}

'''
pairs=[
 ('if(!p||!gk_ee_base||gt_depth',1),
 ('if(!gt_valid_word(info+104u)||!gt_valid_word(group+20u)||',2),
 ('if(self_index>=7u||!gt_valid_word(bsp+124u))',3),
 ('if(!gt_valid_word(vis+48u)||ee32(vis+8u)!=bsp||',4),
 ('if(sample>=limit||!gt_valid_word(vis+48u+4u*sample))',5),
 ('if(ready==0xffffffffu||ready!=ee32(vis+48u+4u*sample))',6),
 ('if(!gt_valid_word(thread+TH_PC)||ee32(thread+TH_PROCESS)!=p||',7),
 ('if(!r||!r->live||r->running||r->pp!=p||r->owner_pid!=ee32(p+PR_PID)||',8),
]
for mark,code in pairs:
    assert gate.count(mark)==1,mark
    a=gate.index(mark)+len(mark)
    stop=gate.index("return false;",a)
    gate=gate[:stop]+f"return gk_training_wait_reject({code},p!=0);"+gate[stop+len("return false;"):]
out.write_text(data[:start]+prefix+gate+data[end:])
