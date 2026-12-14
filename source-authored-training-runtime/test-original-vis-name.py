#!/usr/bin/env python3
"""Run the exact VIS filename adapter with a bounded synthetic EE symbol table."""
import argparse
from pathlib import Path
import subprocess
import tempfile

p=argparse.ArgumentParser(description=__doc__)
p.add_argument("gklite_dgo",type=Path)
a=p.parse_args()
source=a.gklite_dgo.read_text()
i=source.index("static int ramdisk_restore_vis_symbol(")
j=source.index("\nuint32_t bridge_rpc_call(",i)
component=source[i:j]
program=r'''
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>
#define GK_SYMTAB_OFF 0x1000u
#define GK_SYMTAB_END 0xc000u
#define GK_SYM_SLOT 8u
#define GK_SYM_RESERVED 2u
#define GK_SYMSTR_STR_OFF 0x190000u
#define GK_SYMSTR_STR_END 0x1f0000u
#define GK_SYMSTR_DELTA 0x1ef000u
#define GK_STR_LEN 0
#define GK_STR_CHARS 4
static unsigned char ee[0x200000],*gk_ee_base=ee;
static uint32_t ee_rd32(uint32_t p){uint32_t v;assert(p<=sizeof(ee)-4);memcpy(&v,ee+p,4);return v;}
static void wr(uint32_t p,uint32_t v){assert(p<=sizeof(ee)-4);memcpy(ee+p,&v,4);}
static uint32_t gk_type_offset(const char *n){assert(!strcmp(n,"string"));return 0x123456;}
#define gk_logf(...) do {} while(0)
'''+component+r'''
static void rejected(const char *s){
    char n[24]; assert(strlen(s)<sizeof(n)); strcpy(n,s);
    assert(!ramdisk_restore_vis_symbol(n,sizeof(n)));assert(!strcmp(n,s));
}
int main(void){
    const uint32_t cell=45384u,obj=0x190004u;
    wr(cell+GK_SYMSTR_DELTA,obj); wr(obj-4,0x123456u); wr(obj,3); memcpy(ee+obj+4,"tra",4);
    char n[24]="45384.VIS";
    assert(ramdisk_restore_vis_symbol(n,sizeof(n))&&!strcmp(n,"tra.VIS"));
    strcpy(n,"45384.vis");
    assert(ramdisk_restore_vis_symbol(n,sizeof(n))&&!strcmp(n,"tra.VIS"));
    rejected("VI1.VIS");rejected("45385.VIS");rejected("45384.DGO");
    rejected("1.VIS");rejected("999999999999999.VIS");rejected("49152.VIS");rejected("45384.VISx");
    wr(obj-4,0);rejected("45384.VIS");wr(obj-4,0x123456u);
    memcpy(ee+obj+4,"../",4);rejected("45384.VIS");
    memcpy(ee+obj+4,"t.a",4);rejected("45384.VIS");
    memcpy(ee+obj+4,"trax",4);rejected("45384.VIS");
    wr(cell+GK_SYMSTR_DELTA,0x1f0000u);rejected("45384.VIS");
    puts("Exact typed dynamic symbol resolves; wrong tags, overflow, paths and bad names reject.");
}
'''
with tempfile.TemporaryDirectory() as d:
    w=Path(d);(w/"qa.c").write_text(program)
    subprocess.run(["cc","-Wall","-Wextra","-Werror","-std=c11","-fsanitize=undefined",str(w/"qa.c"),"-o",str(w/"qa")],check=True)
    subprocess.run([str(w/"qa")],check=True)
