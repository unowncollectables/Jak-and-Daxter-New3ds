#!/usr/bin/env python3
"""Apply the scoped original surface and pose integration to a new local candidate."""
from pathlib import Path
from sys import argv

def once(s,old,new):
    if s.count(old)!=1:
        raise ValueError('not the expected integrated source')
    return s.replace(old,new,1)

base, out=map(Path,argv[1:])
here=Path(__file__).parent
changes={}
for f in ('main.c','gklite.c','native-source-world.inc'):
    changes[f]=(base/f).read_text()
f='main.c';s=changes[f]
s=once(s,'\tbool anim_loaded;\n\tfloat world[MERC_MAX_BONES][16];',
       '\tbool anim_loaded;\n\tbool native_world_palette;\n\tfloat world[MERC_MAX_BONES][16];')
s=once(s,'\t\tcomposeBonesFor(ch, ch->t_override_on ? ch->t_override : t);\n',
       '\t\tif(!ch->native_world_palette)composeBonesFor(ch, ch->t_override_on ? ch->t_override : t);\n')
s=once(s,'\t\tif (ch->attach >= 0 && have[ch->attach])',
       '\t\tif(ch->native_world_palette)mIdent(Wf[i]);\n\t\telse if (ch->attach >= 0 && have[ch->attach])')
changes[f]=s
f='native-source-world.inc'; s=changes[f]
s=once(s,'#include "native-source-warp-draw-clock.inc"',
       '#include "native-source-warp-draw-clock.inc"\n#include "native-source-swim-pose.inc"')
s=once(s,'    chars[0].yaw=atan2f(',
       '    chars[0].native_world_palette=source_swim_animation(&chars[0],actor);\n    chars[0].yaw=atan2f(')
changes[f]=s
f='gklite.c'; s=changes[f]
s=once(s,'#include "link-stock-training-water-parent-states.inc"',
       '#include "link-stock-training-water-parent-states.inc"\n#include "link-original-swim-surface.inc"')
s=once(s,'    if (source_link_blue_projectile_states())',
       '    if(source_link_original_swim_surface())\n        gk_logf("SOURCE original swim surface alias linked to stone");\n    if (source_link_blue_projectile_states())')
changes[f]=s
for n in ('link-original-swim-surface.inc','native-source-swim-pose.inc'):
    changes[n]=(here/n).read_text()
for n,s in changes.items():
    p=out/n
    p.unlink(missing_ok=True)
    p.write_text(s)
