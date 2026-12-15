#!/usr/bin/env python3
"""Restore Training's original actor-work feedback in a compatible private runtime."""
from argparse import ArgumentParser
from pathlib import Path

p=ArgumentParser(description=__doc__)
p.add_argument("source",type=Path)
p.add_argument("--check",action="store_true")
a=p.parse_args()

def patched(name,pairs):
    path=a.source/name
    s=path.read_text()
    for old,new in pairs:
        if s.count(new)==1:continue
        if s.count(old)!=1:p.error(f"{name} has an unfamiliar implementation at {old.splitlines()[0]}")
        s=s.replace(old,new,1)
    return path,s

out=[
patched("native-original-gameplay.inc",(
("static bool source_render_world(float t)","static uint64_t training_dispatch_work,training_previous_work;\nstatic bool source_render_world(float t)"),
("        source_hero_motion_clear();","        training_previous_work=0;\n        source_hero_motion_clear();"),
("    if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW)){walk_active=false;return false;}",
 "    if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW)){walk_active=false;return false;}\n    const uint64_t acquired=svcGetSystemTick();"),
("    C3D_FrameEnd(0);\n    walk_active=false;",
 "    C3D_FrameEnd(0);\n    training_previous_work=training_dispatch_work+svcGetSystemTick()-acquired;\n    walk_active=false;"),
)),
patched("main.c",(
("        const uint32_t previous_training_draw_hook=source_training_begin_native_draw_tail();",
 "        const uint64_t native_start=svcGetSystemTick();\n        const uint32_t previous_training_draw_hook=source_training_begin_native_draw_tail();"),
("        source_training_end_native_draw_tail(previous_training_draw_hook);",
 "        source_training_end_native_draw_tail(previous_training_draw_hook);\n        training_dispatch_work=svcGetSystemTick()-native_start;"),
)),
patched("native-source-training-draw-tail.inc",(
("extern volatile uint32_t gk_native_training_wait[3];",
 "extern volatile uint32_t gk_native_training_wait[3];\n#include \"native-training-actor-feedback.inc\""),
("    (void)gk_call1((const void *)(uintptr_t)(uint32_t)(ee+actors),gk_ee_base,pp,symtab,group);",
 """    const uint32_t sample=jak_actor_work_sample(training_previous_work);
    const uint32_t slot=source_training_begin_feedback(sample);
    (void)gk_call1((const void *)(uintptr_t)(uint32_t)(ee+actors),gk_ee_base,pp,symtab,group);
    source_training_end_feedback(slot,sample);"""),
)),
]
here=Path(__file__).resolve().parent
for name in ("native-training-actor-feedback.h","native-training-actor-feedback.inc"):
    original=(here/name).read_text()
    dst=a.source/name
    if dst.exists() and dst.read_text()!=original:p.error(f"refusing to replace a different {name}")
    out.append((dst,original))
if not a.check:
    for path,text in out:path.write_text(text)
print("compatible Training actor feedback" if a.check else "installed Training actor feedback")
