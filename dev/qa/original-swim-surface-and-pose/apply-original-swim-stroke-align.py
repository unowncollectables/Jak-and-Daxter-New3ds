#!/usr/bin/env python3
"""Use the original decoded align-joint matrix in native swim stroke playback."""
from pathlib import Path
from sys import argv
base,new=map(Path,argv[1:])
anchor="gkfn_cspace_lt_matrix_no_push_joint_bang:\n\tpush {r4, r8, lr}\n"
entry="""gkfn_cspace_lt_matrix_no_push_joint_bang:
    push {r0-r3, r10, lr}
    bl gk_source_authored_swim_align
    cmp r0, #0
    mov r12, r0
    pop {r0-r3, r10, lr}
    movne r0, r12
    bxne lr
\tpush {r4, r8, lr}
"""
s=(base/'gkslice.s').read_text()
assert s.count(anchor)==1
pairs={'gkslice.s':s.replace(anchor,entry,1),
 'gk-native-world-joints.c':(base/'gk-native-world-joints.c').read_text()+'\n#include "native-original-swim-align.inc"\n',
 'native-original-swim-align.inc':Path(__file__).with_name('native-original-swim-align.inc').read_text()}
pose=(base/'native-source-swim-pose.inc').read_text()
spot='''        const uint32_t ptr=source_vs_word(arr+28u+32u*(unsigned)bone);'''
assert pose.count(spot)==1
pose=pose.replace(spot,'''        if(!ch->pal_referenced[bone]&&bone!=0&&bone!=chars[1].attach_bone){
            mIdent(w[bone]);continue;
        }
        const uint32_t ptr=source_vs_word(arr+28u+32u*(unsigned)bone);''')
pairs['native-source-swim-pose.inc']=pose
for f,data in pairs.items():
    dest=new/f
    dest.unlink(missing_ok=True)
    dest.write_text(data)
