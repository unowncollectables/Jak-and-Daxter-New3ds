#!/usr/bin/env python3
"""Tie the actual swim drawing pose to the current native clip and key."""
from pathlib import Path
from sys import argv
old,new=map(Path,argv[1:]);p=Path(__file__).parent
view=(old/'native-source-swim-pose.inc').read_text()
spot='static bool source_swim_animation(Char *ch, uint32_t actor)'
assert view.count(spot)==1
view=view.replace(spot,'#include "native-source-original-swim-key-banks.inc"\n'+spot)
spot='    if(!gk_original_swim_render_pose(actor,(unsigned)ch->bones,native,ready))return false;'
assert view.count(spot)==1
view=view.replace(spot,spot+'''
    if(source_apply_exact_swim_key(ch,actor,native)){
        static bool drew;
        if(!drew){drew=true;gk_logf("SOURCE live original swim pose rendered from %u native bones",(unsigned)ch->bones);}
        return true;
    }''')
world=(old/'native-source-world.inc').read_text()
spot='#include "native-source-warp-draw-clock.inc"\n#include "native-source-swim-pose.inc"\n'
assert world.count(spot)==1
world=world.replace(spot,'')
spot='    num_chars=2;'
idx=world.index(spot)
# The key bank declarations must precede the source hero initializer.
fun=world.rfind('static ',0,idx)
assert world[fun:idx].find('void')>=0
world=world[:fun]+'#include "native-source-swim-pose.inc"\n'+world[fun:]
spot='        source_hero_count=1;'
assert world.count(spot)==1
world=world.replace(spot,spot+'\n        source_load_authored_swim_banks(jak);')
spot='static unsigned source_hero_state(uint32_t actor)'
assert world.count(spot)==1
world=world.replace(spot,'#include "native-source-warp-draw-clock.inc"\n'+spot)
for name,data in {'native-source-swim-pose.inc':view,'native-source-world.inc':world,
 'native-source-original-swim-key-banks.inc':(p/'native-source-original-swim-key-banks.inc').read_text()}.items():
    target=new/name;target.unlink(missing_ok=True);target.write_text(data)
