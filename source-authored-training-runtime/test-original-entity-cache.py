#!/usr/bin/env python3
"""Verify the original entity-info slot stays metadata only on process types."""
import argparse
from pathlib import Path
import subprocess
import tempfile

parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument("gklite",type=Path)
a=parser.parse_args()
s=a.gklite.read_text()
i=s.index('\tconst uint32_t process_tree = gk_type_offset("process-tree");',s.index("static void types_build(void)"))
j=s.index("\n}\n",i)
loop=s[i:j]
p=r'''
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#define GK_TYPE_COUNT 6
#define GK_TYPE_OFF 0x30000u
#define GK_TYPE_OBJSZ 0x240u
typedef struct { uint32_t parent, methods[32]; } T;
static T t[GK_TYPE_COUNT];
static uint32_t id(unsigned i){return GK_TYPE_OFF+i*GK_TYPE_OBJSZ;}
static T *type_obj(uint32_t off){assert(off>=GK_TYPE_OFF && (off-GK_TYPE_OFF)%GK_TYPE_OBJSZ==0);return &t[(off-GK_TYPE_OFF)/GK_TYPE_OBJSZ];}
static uint32_t gk_type_offset(const char *name){assert(!strcmp(name,"process-tree"));return id(1);}
static int type_is_a(uint32_t child_off,uint32_t parent_off){
  for(int i=0;i<64&&child_off;++i){if(child_off==parent_off)return 1;
    uint32_t p=type_obj(child_off)->parent;if(p==child_off)break;child_off=p;}
  return 0;
}
static void reset(void){
'''+loop+r'''
}
int main(void){
 for(unsigned i=0;i<GK_TYPE_COUNT;++i){
   t[i].parent=id(0);
   for(unsigned j=0;j<32;++j)t[i].methods[j]=0xf830007c;
 }
 t[2].parent=id(1);             /* original process */
 t[3].parent=id(2);             /* original pickup */
 t[4].parent=id(3);             /* original derived actor */
 t[5].methods[13]=0xcafe;       /* unrelated real method */
 reset();
 for(unsigned i=1;i<5;++i)assert(t[i].methods[13]==0);
 assert(t[0].methods[13]==0xf830007c&&t[5].methods[13]==0xcafe);
 for(unsigned i=0;i<GK_TYPE_COUNT;++i)for(unsigned k=0;k<32;++k)
   if(k!=13) assert(t[i].methods[k]==0xf830007c);
 puts("Original process metadata slot starts empty; all unrelated virtual methods are unchanged.");
}
'''
with tempfile.TemporaryDirectory() as d:
 path=Path(d)
 (path/"test.c").write_text(p)
 subprocess.run(["cc","-Wall","-Wextra","-Werror","-std=c11","-fsanitize=undefined",str(path/"test.c"),"-o",str(path/"test")],check=True)
 subprocess.run([str(path/"test")],check=True)
