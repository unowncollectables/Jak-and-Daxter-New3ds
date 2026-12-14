#!/usr/bin/env python3
"""Keep the original swim joint payload aligned and complete the draw-only pose."""
from pathlib import Path
from sys import argv
base,new=map(Path,argv[1:])
s=Path(__file__).parent
j=(base/'gk-native-world-joints.c').read_text()
slot='uint32_t gk_world_original_joints(uint32_t who)\n'
assert j.count(slot)==1
j=j.replace(slot,'''/* GOAL compressed joint packets require 16-byte alignment; the
 * C heap's payload follows its eight-byte freelist header. */
static uint32_t allocate_joint_sample(void)
{
    const uint32_t bytes=128u+48u*JOINT_MAX;
    const uint32_t raw=gk_kmalloc_common(bytes+15u);
    return span(raw,bytes+15u)?((raw+15u)&~15u):0;
}
#include "native-original-swim-view.inc"

'''+slot)
j=j.replace('if(!sample)sample=gk_kmalloc_common(128u+48u*JOINT_MAX);','if(!sample)sample=allocate_joint_sample();')
spot='    const unsigned n=publish(who,a,count);'
assert j.count(spot)==1
j=j.replace(spot,spot+'\n    if(n)retain_original_swim_pose(who,a,count);')
off=(base/'native-original-swim-align.inc').read_text()
spot='if(!align_sample)align_sample=gk_kmalloc_common(128u+48u*JOINT_MAX);'
assert off.count(spot)==1
off=off.replace(spot,'if(!align_sample)align_sample=allocate_joint_sample();')
oldlog='if(!seen){seen=true;gk_logf("SOURCE authored native swim align matrix sampled for stroke");}'
assert off.count(oldlog)==1
off=off.replace(oldlog,'''if(!seen){seen=true;gk_logf("SOURCE authored native swim align matrix sampled for stroke");}''')
files={'gk-native-world-joints.c':j,'native-original-swim-align.inc':off,
       'native-source-swim-pose.inc':(s/'native-source-swim-world-palette.inc').read_text(),
       'native-original-swim-view.inc':(s/'native-original-swim-view.inc').read_text()}
for n,body in files.items():
    p=new/n
    p.unlink(missing_ok=True)
    p.write_text(body)
