#!/usr/bin/env python3
"""Compile the exact authored runtime relinker against plain synthetic states."""
from pathlib import Path
from runpy import run_path
import subprocess
import tempfile

tool = run_path(str(Path(__file__).with_name("repair-authored-blue-projectile-inheritance.py")))
C = r'''
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
static uint32_t mem[1024];
static unsigned char *gk_ee_base=(void *)mem;
enum { GK_SYMTAB_OFF=0x1000, STATE=98, BLUE=17, PROJECTILE=11 };
enum { BS1=128, PS1=256, BS2=384, PS2=512, OWN1=0x9004, OWN2=0x9008 };
static struct mock_type { uint32_t methods[32]; } kinds[18];
static struct mock_type* type_obj(uint32_t p) { return kinds+p; }
static uint32_t gk_type_offset(const char *n) {
   if(!strcmp(n,"projectile-blue"))return BLUE;
   if(!strcmp(n,"projectile"))return PROJECTILE;
   if(!strcmp(n,"state"))return STATE;
   return 0;
}
static int type_is_a(uint32_t a,uint32_t b){return a==BLUE&&b==PROJECTILE;}
static int source_actor_span(uint32_t p,size_t n){return p>=4&&p<=sizeof mem-n&&p%4==0;}
static uint32_t source_actor_word(uint32_t p){assert(source_actor_span(p,4));return mem[p/4];}
static int gk_sym_index(const char *n){return !strcmp(n,"projectile-dissipate")?9:-1;}
static uint32_t sym_cell_off(int n){return 1820u+(unsigned)n*8u;}
static uint32_t gk_find_static_data_symbol(const char *n){return !strcmp(n,"projectile-impact")?2220:0;}
static int source_linked_state_handler(uint32_t f){
   return f==GK_SYMTAB_OFF || (f>=0x9000&&f<0x9040&&f%4==0);
}
static void put(unsigned a,uint32_t b){mem[a/4]=b;}
static void seed(void) {
   memset(mem,0,sizeof mem);
   kinds[BLUE].methods[21]=BS1;kinds[PROJECTILE].methods[21]=PS1;
   kinds[BLUE].methods[22]=BS2;kinds[PROJECTILE].methods[22]=PS2;
   for(unsigned s=0;s<2;++s){
      unsigned p=s?PS2:PS1,b=s?BS2:BS1,key=s?2220:sym_cell_off(9);
      put(p-4,STATE); put(b-4,STATE); put(p,key); put(b,key);
      for(unsigned i=0;i<6;++i){put(p+8+4*i,GK_SYMTAB_OFF);put(b+8+4*i,0xe3a00a01);}
      put(p+16,0x900c);put(b+12,s?OWN2:OWN1);
   }
}
'''
TEST = r'''
int main(void){
    seed();
    assert(source_actor_word(BS1+24)==0xe3a00a01);
    assert(source_link_blue_projectile_states());
    assert(source_actor_word(BS1+24)==GK_SYMTAB_OFF && source_actor_word(BS2+24)==GK_SYMTAB_OFF);
    assert(source_actor_word(BS1+12)==OWN1 && source_actor_word(BS2+12)==OWN2);
    assert(source_actor_word(BS1+16)==0x900c && source_actor_word(BS2+16)==0x900c);
    assert(source_actor_word(PS1+12)==GK_SYMTAB_OFF && source_actor_word(PS2+12)==GK_SYMTAB_OFF);
    assert(source_link_blue_projectile_states());

    seed(); put(PS2+24,0xe3a00a01);
    assert(!source_link_blue_projectile_states());
    assert(source_actor_word(BS1+24)==0xe3a00a01 && source_actor_word(BS2+24)==0xe3a00a01);
    seed(); put(BS2-4,STATE+4); assert(!source_link_blue_projectile_states());
    assert(source_actor_word(BS1+24)==0xe3a00a01);
    seed(); put(BS2+12,GK_SYMTAB_OFF); assert(!source_link_blue_projectile_states());
    assert(source_actor_word(BS1+24)==0xe3a00a01);
    seed(); put(PS2,0); assert(!source_link_blue_projectile_states());
    puts("PASS linked original state callbacks, preserved code, rejected wrong parent without partial mutation");
}
'''
try:
    tool["patch"](b"unverified fixture source")
except ValueError:
    pass
else:
    raise AssertionError("unexpected source layout was patched")
with tempfile.TemporaryDirectory(prefix="jak-proj-fixture-") as d:
    p = Path(d) / "fixture.c"
    p.write_text(C + tool["CODE"] + TEST)
    exe = p.with_suffix("")
    subprocess.run(("cc", "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror", str(p), "-o", str(exe)), check=True)
    subprocess.run((str(exe),), check=True)
