#!/usr/bin/env python3
"""Test the production callback relink with asset-free states and compiled C."""
import argparse
import os
import re
import subprocess
import tempfile
from pathlib import Path

PREFIX = r'''
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define GK_SYMTAB_OFF 0x1000u
enum { CRATE=0x180u, STATE=0x200u,
       DIE=0xb00u, CONTENTS=0x200u+0x20u, DIE_NAME=0x450u, CONTENTS_NAME=0x458u,
       ORIGINAL_TRANS=0xf5000030u, ORIGINAL_CODE=0xf5100020u, ORIGINAL_EVENT=0xf510000cu };
static unsigned char buffer[8192], saved[8192];
static unsigned char *gk_ee_base=buffer;
static struct { uint32_t methods[32]; } crate_type;
static uint32_t gk_type_offset(const char *name) {
    return !strcmp(name,"crate") ? CRATE : !strcmp(name,"state") ? STATE : 0;
}
#define type_obj(code) ((code) == CRATE ? &crate_type : NULL)
static int source_actor_span(uint32_t p,size_t n) {
    return p>=4u && p<=sizeof buffer && n<=sizeof buffer-p;
}
static uint32_t source_actor_word(uint32_t p) {
    uint32_t v=0;
    if(source_actor_span(p,sizeof v))memcpy(&v,buffer+p,sizeof v);
    return v;
}
static int static_known=1;
static int gk_sym_index(const char *s) {
    return !strcmp(s,"die") ? 0 : -1;
}
static uint32_t gk_find_static_data_symbol(const char *s) {
    return static_known && !strcmp(s,"special-contents-die") ? CONTENTS_NAME : 0;
}
static uint32_t sym_cell_off(int i) { return DIE_NAME+8*i; }
static int source_linked_state_handler(uint32_t fn) {
    return fn==GK_SYMTAB_OFF || fn==ORIGINAL_TRANS || fn==ORIGINAL_CODE || fn==ORIGINAL_EVENT;
}
static void put(uint32_t p, uint32_t w) { memcpy(buffer+p,&w,4); }
static void state_at(uint32_t p, uint32_t name) {
    put(p-4,STATE); put(p,name);
    for(uint32_t i=4;i<=28;i+=4) put(p+i,GK_SYMTAB_OFF);
}
static void initialize(void) {
    static_known=1;
    memset(buffer,0,sizeof buffer);
    state_at(DIE,DIE_NAME); state_at(CONTENTS,CONTENTS_NAME);
    crate_type.methods[21]=DIE; crate_type.methods[22]=CONTENTS;
    put(DIE+16,ORIGINAL_TRANS);
    put(CONTENTS+16,0xe5832278u); /* first-run invalid callback */
    put(CONTENTS+12,ORIGINAL_CODE); put(CONTENTS+28,ORIGINAL_EVENT);
}
'''

SUFFIX = r'''
static void rejects_unchanged(void) {
    memcpy(saved,buffer,sizeof saved);
    assert(source_link_crate_contents_transition()==0);
    assert(!memcmp(saved,buffer,sizeof saved));
}
int main(void) {
    initialize();
    memcpy(saved,buffer,sizeof saved);
    uint32_t expected=ORIGINAL_TRANS;
    memcpy(saved+CONTENTS+16,&expected,4);
    assert(source_link_crate_contents_transition()==1);
    assert(!memcmp(saved,buffer,sizeof saved));
    assert(source_link_crate_contents_transition()==1);
    assert(!memcmp(saved,buffer,sizeof saved));
    initialize(); static_known=0; rejects_unchanged();
    initialize(); crate_type.methods[21]=0; rejects_unchanged();
    initialize(); crate_type.methods[21]=UINT32_MAX; rejects_unchanged();
    initialize(); crate_type.methods[22]=DIE; rejects_unchanged();
    initialize(); put(DIE-4,CRATE); rejects_unchanged();
    initialize(); put(CONTENTS,0x450); rejects_unchanged();
    initialize(); put(DIE+16,GK_SYMTAB_OFF); rejects_unchanged();
    initialize(); put(DIE+16,0xe5832278u); rejects_unchanged();
    initialize(); put(CONTENTS+12,GK_SYMTAB_OFF); rejects_unchanged();
    initialize(); put(CONTENTS+28,0xdead); rejects_unchanged();
}
'''

if __name__ == "__main__":
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument("gklite",type=Path)
    a=ap.parse_args()
    text=a.gklite.read_text()
    f=re.findall(r"^static int source_link_crate_contents_transition\(void\)\n\{.*?^\}",text,re.M|re.S)
    assert len(f)==1
    call=text.index("if(source_link_crate_contents_transition())")
    start=text.index("void gk_run_top_level(void)")
    assert start<text.index("gk_call1(",start)<call, "linking must follow all native top-level registrations"
    with tempfile.TemporaryDirectory() as t:
        c=Path(t)/"witness.c"; exe=Path(t)/"witness"
        c.write_text(PREFIX+f[0]+"\n"+SUFFIX)
        subprocess.run([os.environ.get("CC","cc"),"-std=c11","-Wall","-Wextra","-Werror","-fsanitize=undefined",str(c),"-o",str(exe)],check=True)
        subprocess.run([str(exe)],check=True)
    print("PASS: exact linked die transition, unchanged authored child handlers, idempotence, and no writes on malformed states")
