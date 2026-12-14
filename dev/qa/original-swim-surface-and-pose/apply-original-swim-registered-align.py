#!/usr/bin/env python3
"""Install a scoped original swim alignment hook without replacing the AOT slice."""
from pathlib import Path
from sys import argv
base,new=map(Path,argv[1:]); p=Path(__file__).parent
g=(base/'gklite.c').read_text()
anchor='    if (source_link_blue_projectile_states())'
assert g.count(anchor)==1
g=g.replace(anchor,'''    extern void gk_swim_align_dispatch_arm(void);
    extern void gkfn_cspace_lt_matrix_no_push_joint_bang(void);
    const char *const swim_align_symbol="cspace<-matrix-no-push-joint!";
    const uint32_t swim_original=(uint32_t)((uintptr_t)gkfn_cspace_lt_matrix_no_push_joint_bang-(uintptr_t)gk_ee_base);
    const uint32_t swim_hook=(uint32_t)((uintptr_t)gk_swim_align_dispatch_arm-(uintptr_t)gk_ee_base);
    if(gk_func_value(swim_align_symbol)==swim_original){
        gk_set_sym_value(swim_align_symbol,swim_hook);
        gk_logf("SOURCE original authored swim alignment dispatcher installed");
    }
'''+anchor,1)
pose=(base/'native-source-swim-pose.inc').read_text()
spot="        const uint32_t ptr=source_vs_word(arr+28u+32u*(unsigned)bone);"
assert pose.count(spot)==1
pose=pose.replace(spot,'''        if(!ch->pal_referenced[bone]&&bone!=0&&bone!=chars[1].attach_bone){
            mIdent(w[bone]);continue;
        }
'''+spot,1)
private={
 'gklite.c':g,'native-source-swim-pose.inc':pose,
 'gk-native-world-joints.c':(base/'gk-native-world-joints.c').read_text()+'\n#include "native-original-swim-align.inc"\n',
 'native-original-swim-align.inc':(p/'native-original-swim-align.inc').read_text(),
 'native-swim-align-dispatch.s':(p/'native-swim-align-dispatch.s').read_text(),
}
for n,text in private.items():
 f=new/n
 f.unlink(missing_ok=True);f.write_text(text)
