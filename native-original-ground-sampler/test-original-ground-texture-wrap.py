#!/usr/bin/env python3
"""Unit-test the exact Training clamp selection without GPU assets."""
from pathlib import Path
import re, sys, tempfile, subprocess, os

src=Path(sys.argv[1]).read_text()
f,=re.findall(r'^static void sourceBindTrainingMaterialTexture\([^)]+\)\n\{.*?^\}',src,re.S|re.M)
h=r'''
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
typedef unsigned u32;
typedef int s32;
typedef struct { void *data; unsigned s,t; } C3D_Tex;
enum {GPU_REPEAT=0, GPU_CLAMP_TO_EDGE=1};
static int pixel;
static C3D_Tex bundle_tex[]={{&pixel,0,0},{&pixel,0,0}};
static unsigned tex_count_loaded=2;
static s32 bound_tex_id=-2;
static int tc_slot=-1, ordinary_count, original_count;
static bool vstream_on,texstream_on,cfg_texcache,textures_loaded=true;
static C3D_Tex *current;
static void bindDrawTexture(s32 id){++ordinary_count; bound_tex_id=id;}
static void C3D_TexSetWrap(C3D_Tex *t,unsigned s,unsigned v){t->s=s;t->t=v;}
static void C3D_TexBind(int channel,C3D_Tex *t){assert(channel==0);++original_count;current=t;}
'''
tests=r'''
int main(void) {
    sourceBindTrainingMaterialTexture(0,0x20000,true);
    assert(original_count==1&&ordinary_count==0);
    assert(current!=bundle_tex&&current->data==&pixel&&current->s==0&&current->t==1);
    assert(bundle_tex[0].s==0&&bundle_tex[0].t==0&&bound_tex_id==-2);
    sourceBindTrainingMaterialTexture(0,0x10000,true);
    assert(current->s==1&&current->t==0);
    sourceBindTrainingMaterialTexture(0,0x30000|0x05000004,true);
    assert(current->s==1&&current->t==1);
    sourceBindTrainingMaterialTexture(0,0,true);
    assert(ordinary_count==1&&bound_tex_id==0);
    sourceBindTrainingMaterialTexture(0,0x20000,false);
    sourceBindTrainingMaterialTexture(-1,0x20000,true);
    sourceBindTrainingMaterialTexture(2,0x20000,true);
    vstream_on=true; sourceBindTrainingMaterialTexture(0,0x20000,true); vstream_on=false;
    cfg_texcache=true;tc_slot=0;sourceBindTrainingMaterialTexture(0,0x20000,true);cfg_texcache=false;
    texstream_on=true;sourceBindTrainingMaterialTexture(0,0x20000,true);texstream_on=false;
    textures_loaded=false;sourceBindTrainingMaterialTexture(0,0x20000,true);
    assert(ordinary_count==8&&original_count==3);
}
'''
assert src.count("authored_training_material);")==6
with tempfile.TemporaryDirectory() as td:
    c=Path(td)/"witness.c";b=Path(td)/"witness"
    c.write_text(h+f+"\n"+tests)
    subprocess.run([os.getenv("CC","cc"),"-Wall","-Wextra","-Werror","-fsanitize=undefined",str(c),"-o",str(b)],check=True)
    subprocess.run([str(b)],check=True)
print("PASS: original S/T clamp modes, shared image unchanged, repeat restored, non-Training and streamed draws unaffected")
