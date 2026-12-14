from pathlib import Path
import sys
def r(s,x,y):
    if s.count(x)!=1:raise ValueError((x,s.count(x)))
    return s.replace(x,y,1)
main,dgo=map(Path,sys.argv[1:3])
m=main.read_text();d=dgo.read_text()
m=r(m,'static float walk_eye[3], walk_tgt[3];',
    'static float walk_eye[3], walk_tgt[3];\nstatic bool source_opening_up_active;\nstatic float source_opening_up[3];')
m=r(m,'FVec4_New(tx, ty, tz, 1.0f),\n\t\t\tFVec4_New(0.0f, 1.0f, 0.0f, 0.0f),',
    '''FVec4_New(tx, ty, tz, 1.0f),
            source_opening_up_active?
                FVec4_New(source_opening_up[0],source_opening_up[1],source_opening_up[2],0.f):
                FVec4_New(0.f,1.f,0.f,0.f),''')
m=r(m,'#include "native-source-world.inc"',
    '#include "native-source-world.inc"\nbool gk_source_opening_a_position(uint32_t *out);\n#include "native-source-opening-camera.inc"')
m=r(m,'if(!source_render_world((float)frames/60.0f))',
    'if(!source_render_opening_a((float)frames/60.0f)&&!source_render_world((float)frames/60.0f))')
pos=d.index('static FILE* str_open_file')
d=d[:pos]+'''static uint32_t source_opening_a_voice;
bool gk_source_opening_a_position(uint32_t *out)
{
    const uint32_t info=gk_sym_value("*sound-iop-info*");
    if(!out||!source_opening_a_voice||info<0x10000u||info+24u>=GK_EE_SIZE||
       ee_rd32(info+20)!=source_opening_a_voice)return false;
    const uint32_t pos=ee_rd32(info+16);
    if(pos>100u*1024u)return false;
    *out=pos;
    return true;
}

'''+d[pos:]
d=r(d,'playstr.id = ee_rd32(msg + 4);',
    'playstr.id = ee_rd32(msg + 4);\n                source_opening_a_voice=!strcmp(nm,"sage-intro-sequence-a")?playstr.id:0;')
d=r(d,'playstr.active = 0;','playstr.active = 0;\n                source_opening_a_voice=0;')
main.write_text(m);dgo.write_text(d)
