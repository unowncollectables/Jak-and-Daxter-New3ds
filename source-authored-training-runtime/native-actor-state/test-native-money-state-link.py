#!/usr/bin/env python3
"""Test the exact patched state-link function with asset-free typed fixtures."""
import os
import subprocess
import sys
import tempfile
from pathlib import Path

p = Path(sys.argv[1])
s = p.read_text()
src = s[s.index("static int source_linked_state_handler("):
        s.index("void gk_run_top_level(void)")]
harness = r"""
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
enum { GK_EE_SIZE=0x30000, GK_SYMTAB_OFF=0x1000, GK_FUNC_COUNT=24 };
enum { MONEY=1,ECO,STATE };
static unsigned char memory[GK_EE_SIZE],*gk_ee_base=memory;
static uint32_t gk_func_table[GK_FUNC_COUNT];
static unsigned good,bad;
static void gk_logf(const char *msg) {
    if(strstr(msg,"validation"))++bad;
    else ++good;
}
static uint32_t gk_type_offset(const char *name) {
    return strcmp(name,"money")==0 ? MONEY :
           strcmp(name,"eco-collectable")==0 ? ECO :
           strcmp(name,"state")==0 ? STATE : 0;
}
typedef struct { uint32_t methods[32]; } type;
static type kinds[4];
static type *type_obj(uint32_t kind) { return &kinds[kind]; }
static int type_is_a(uint32_t child,uint32_t parent) { return child==MONEY && parent==ECO; }
static int source_actor_span(uint32_t a,size_t n) {
    return a>=0x10000 && !(a&3u) && n<=GK_EE_SIZE && a<=GK_EE_SIZE-n;
}
static void setword(uint32_t p,uint32_t v) { assert(source_actor_span(p,4)); memcpy(memory+p,&v,4); }
static uint32_t source_actor_word(uint32_t p) {
    uint32_t v=0; if(source_actor_span(p,4))memcpy(&v,memory+p,4);return v;
}
"""
main = r"""
int main(void) {
    uint32_t expected[3][6], dst[3], src[3]; const int ids[]={22,23,26};
    for(unsigned i=0;i<GK_FUNC_COUNT;++i)
        gk_func_table[i]=(uint32_t)(uintptr_t)memory+0xf0002000+4*i;
    for(unsigned i=0;i<3;++i) {
        dst[i]=kinds[MONEY].methods[ids[i]]=0x11004+i*64;
        src[i]=kinds[ECO].methods[ids[i]]=0x11104+i*64;
        setword(dst[i]-4,STATE); setword(src[i]-4,STATE);
        setword(dst[i],0x55); setword(dst[i]+4,0x66);
        for(unsigned k=0;k<6;++k) {
            expected[i][k]=k ? 0xf0002000+4*(6*i+k) : GK_SYMTAB_OFF;
            setword(src[i]+8+4*k,k==1 ? 0xf0002050 : expected[i][k]);
            setword(dst[i]+8+4*k,k==1 ? expected[i][k] : 0xe3a00a01);
        }
    }
    source_link_money_states();
    assert(good==1 && bad==0);
    for(unsigned i=0;i<3;++i) {
        assert(source_actor_word(dst[i]-4)==STATE);
        assert(source_actor_word(dst[i])==0x55 && source_actor_word(dst[i]+4)==0x66);
        assert(!memcmp(memory+dst[i]+8,expected[i],6*4));
    }
    setword(dst[0]+24,0xe3a00a01);
    setword(src[2]+24,0xdeadbeef);
    source_link_money_states();
    assert(good==1 && bad==1 && source_actor_word(dst[0]+24)==0xe3a00a01);
    setword(src[2]+24,expected[2][4]);
    setword(src[2]-4,ECO);
    source_link_money_states();
    assert(good==1 && bad==2 && source_actor_word(dst[0]+24)==0xe3a00a01);
    puts("PASS: actual three-state linker preserves stock code, restores inherited handlers, and rejects malformed parents atomically");
}
"""
with tempfile.TemporaryDirectory() as td:
    f = Path(td) / "fixture.c"
    binary = f.with_suffix("")
    f.write_text(harness + src + main)
    subprocess.run([os.environ.get("CC", "cc"), "-std=c11", "-O2", "-g",
                    "-fsanitize=undefined", "-fno-sanitize-recover=all",
                    "-Wall", "-Wextra", "-Werror", str(f), "-o", str(binary)], check=True)
    subprocess.run([str(binary)], check=True)
