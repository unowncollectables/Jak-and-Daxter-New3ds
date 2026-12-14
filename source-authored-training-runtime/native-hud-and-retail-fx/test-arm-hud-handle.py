#!/usr/bin/env python3
"""Run the actual ARM adapter in an asset-free host fixture."""
import os
import subprocess
import sys
import tempfile
from pathlib import Path

s=Path(sys.argv[1]).read_text()
bridge=s[s.index('uint32_t gk_source_hud_handle('):s.index('static void types_build(')]
preamble=r"""
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
enum { GK_TYPE_OFF=0x10000,GK_TYPE_COUNT=6,GK_TYPE_OBJSZ=528,GK_SYMTAB_OFF=0x1000 };
enum { TYPE=GK_TYPE_OFF, HUD=TYPE+528, HUD_ORB=HUD+528, NOT_HUD=HUD_ORB+528 };
enum { SLOT=0x12900, PROC=0x13124, OTHER=0x13fa4 };
static uint8_t bytes[0x14000];
static void word(uint32_t at,uint32_t x) { assert(at>=0x10000 && at+4<=sizeof bytes && !(at&3)); memcpy(bytes+at,&x,4); }
static int source_actor_span(uint32_t p,size_t n) { return p>=0x10000 && !(p&3) && n<=sizeof bytes && p<=sizeof bytes-n; }
static uint32_t source_actor_word(uint32_t p) { uint32_t v=0; if(source_actor_span(p,4))memcpy(&v,bytes+p,4);return v; }
static uint32_t gk_type_offset(const char *n) { return !strcmp(n,"hud")?HUD:!strcmp(n,"type")?TYPE:0; }
static int type_is_a(uint32_t child,uint32_t par) {return par==HUD&&(child==HUD_ORB||child==HUD);}
"""
test=r"""
int main(void)
{
    const uint32_t pid=0xfa78963b;
    word(HUD_ORB-4,TYPE);word(NOT_HUD-4,TYPE);word(SLOT,PROC);
    word(PROC-4,HUD_ORB);word(PROC+20,SLOT);word(PROC+36,pid);
    assert(gk_source_hud_handle(SLOT,pid)==PROC);
    assert(gk_source_hud_handle(SLOT,pid^0x01000000)==GK_SYMTAB_OFF);
    assert(gk_source_hud_handle(SLOT+1,pid)==GK_SYMTAB_OFF);
    assert(gk_source_hud_handle(SLOT,0)==GK_SYMTAB_OFF);
    word(PROC-4,NOT_HUD);
    assert(gk_source_hud_handle(SLOT,pid)==GK_SYMTAB_OFF);
    word(PROC-4,HUD_ORB);word(PROC+20,SLOT+4);
    assert(gk_source_hud_handle(SLOT,pid)==GK_SYMTAB_OFF);
    word(SLOT,OTHER);word(OTHER-4,HUD_ORB);word(OTHER+20,SLOT);word(OTHER+36,pid+1);
    assert(gk_source_hud_handle(SLOT,pid)==GK_SYMTAB_OFF);
    assert(gk_source_hud_handle(SLOT,pid+1)==OTHER);
    word(SLOT,0xfffffffcu);
    assert(gk_source_hud_handle(SLOT,pid)==GK_SYMTAB_OFF);
    puts("PASS: full PID retained; malformed, unrelated and recycled HUD references rejected");
}
"""
with tempfile.TemporaryDirectory() as d:
    f=Path(d)/"test.c"
    f.write_text(preamble+bridge+test)
    b=f.with_suffix("")
    subprocess.run([os.environ.get("CC","cc"),"-std=c11","-O2","-fsanitize=undefined",
                    "-fno-sanitize-recover=all","-Wall","-Wextra","-Werror",str(f),"-o",str(b)],check=True)
    subprocess.run([str(b)],check=True)
