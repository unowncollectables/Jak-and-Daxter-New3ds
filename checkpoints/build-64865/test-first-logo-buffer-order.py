#!/usr/bin/env python3
"""Exercise the actual port code against typed two-slot synthetic queues."""
import os
import importlib.util
from pathlib import Path
import subprocess
import tempfile

ROOT=Path(__file__).resolve().parents[2]
SOURCE=ROOT/"source-only-native-logo-buffer-order/gklite.c.diff"
prefix=r'''
#include <assert.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#define GK_SYMTAB_OFF 0x1000u
static uint8_t ee[0x20000];
static uint8_t *gk_ee_base=ee;
static unsigned logs;
static int source_actor_span(uint32_t p,size_t n) {
    return p>=0x10000u&&p<sizeof ee&&n<=sizeof ee-p;
}
static uint32_t source_actor_word(uint32_t p) {
    uint32_t v=0;if(source_actor_span(p,4))memcpy(&v,ee+p,4);return v;
}
static void wr(uint32_t p,uint32_t v){assert(source_actor_span(p,4));memcpy(ee+p,&v,4);}
static uint32_t gk_source_money_process_handle(uint32_t slot,uint32_t pid){
    return slot==0x10700u&&pid==42u?0x10800u:GK_SYMTAB_OFF;
}
static uint32_t gk_type_offset(const char *name){
    if(!strcmp(name,"external-art-control"))return 0x11100u;
    if(!strcmp(name,"external-art-buffer"))return 0x11200u;
    if(!strcmp(name,"spool-anim"))return 0x11300u;
    return 0;
}
static int gk_sym_index(const char *name){
    if(!strcmp(name,"active"))return 100;
    if(!strcmp(name,"locked"))return 101;
    return -1;
}
static uint32_t sym_cell_off(int n){return GK_SYMTAB_OFF+8u*(unsigned)n;}
static void gk_logf(const char *fmt,...){(void)fmt;++logs;}
'''
suffix=r'''
#define CTL 0x10100u
#define NM 0x10500u
#define R0 (CTL+12u)
#define R1 (CTL+60u)
#define A 0x10200u
#define B 0x10300u
static void state(unsigned old_part,unsigned next_part){
    memset(ee,0,sizeof ee);logs=0;
    wr(CTL-4u,0x11100u);wr(CTL+172u,NM);wr(NM,12u);
    memcpy(ee+NM+4u,"logo-intro-2",13u);
    wr(CTL, A);wr(CTL+4u,B);
    wr(CTL+156u,0x10700u);wr(CTL+160u,42u);
    for(unsigned i=0;i<2;++i){
        uint32_t rec=i?R1:R0,b=i?B:A,part=i?next_part:old_part;
        wr(rec,0x11300u);wr(rec+16u,NM);wr(rec+24u,part);
        wr(rec+28u,0xc1a00000u);wr(rec+32u,0x10700u);wr(rec+36u,42u);
        wr(b-4u,0x11200u);wr(b+4u,i?A:B);
        wr(b+8u,sym_cell_off(i?101:100));wr(b+12u,i?GK_SYMTAB_OFF+8u:GK_SYMTAB_OFF);
        wr(b+44u,NM);wr(b+48u,part);wr(b+52u,0x10700u);wr(b+56u,42u);
        wr(b+64u,NM);wr(b+68u,part);wr(b+76u,0x10700u);wr(b+80u,42u);
        wr(b+96u,0x11000u);
    }
}
static unsigned char reference[sizeof ee];
static void unchanged(void){
    memcpy(reference,ee,sizeof reference);
    gk_source_logo_playback_queue(CTL);
    assert(!memcmp(ee,reference,sizeof ee));
    assert(logs==0);
}
static void reorder(unsigned old,unsigned next){
    state(old,next);
    memcpy(reference,ee,sizeof ee);
    memcpy(reference+R0,ee+R1,48u);
    memcpy(reference+R1,ee+R0,48u);
    gk_source_logo_playback_queue(CTL);
    assert(logs==1&&!memcmp(ee,reference,sizeof ee));
    gk_source_logo_playback_queue(CTL);
    assert(logs==1&&!memcmp(ee,reference,sizeof ee));
}
static void third(unsigned part){
    const unsigned r=CTL+108u;
    wr(r,0x11300u);wr(r+16u,NM);wr(r+24u,part);
    wr(r+28u,0xc1a00000u);wr(r+32u,0x10700u);wr(r+36u,42u);
}
static void promote_third(unsigned current){
    state(current,current-1u);third(current+1u);
    memcpy(reference,ee,sizeof ee);
    memcpy(reference+R1,ee+CTL+108u,48u);
    memcpy(reference+CTL+108u,ee+R1,48u);
    gk_source_logo_playback_queue(CTL);
    assert(logs==1&&!memcmp(ee,reference,sizeof ee));
    gk_source_logo_playback_queue(CTL);
    assert(logs==1&&!memcmp(ee,reference,sizeof ee));
}
int main(void){
    reorder(0u,1u);reorder(7u,8u);
    promote_third(1u);promote_third(13u);
    state(1u,0u);third(3u);unchanged();
    state(1u,0u);third(2u);wr(CTL+136u,0xc1200000u);unchanged();
    state(1u,0u);third(2u);wr(CTL+144u,43u);unchanged();
    state(14u,13u);third(15u);unchanged();
    state(1u,2u);unchanged();
    state(0u,1u);wr(R1+28u,0xc1200000u);unchanged();
    state(0u,1u);wr(B+8u,sym_cell_off(100));unchanged();
    state(0u,1u);wr(B+76u,0x10708u);unchanged();
    state(0u,1u);wr(B+80u,43u);unchanged();
    state(0u,1u);wr(B+4u,0x10900u);unchanged();
    state(0u,1u);wr(CTL+168u,1u);unchanged();
    state(0u,1u);ee[NM+4u]='n';unchanged();
}
'''


def main():
    original="\n".join(line[1:] for line in SOURCE.read_text().splitlines()
                       if line.startswith("+") and not line.startswith("+++"))
    patcher=Path(__file__).with_name("repair-first-logo-buffer-order.py")
    spec=importlib.util.spec_from_file_location("startup_queue_patch",patcher)
    mod=importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    candidate=mod.patch(original)
    spec=importlib.util.spec_from_file_location("third_request",
        Path(__file__).with_name("repair-logo-missing-third-request.py"))
    mod=importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    candidate=mod.patch(candidate)
    with tempfile.TemporaryDirectory(prefix="jak-startup-order-test-") as tmp:
        c,exe=(Path(tmp)/name for name in ("fixture.c","fixture"))
        c.write_text(prefix+candidate+suffix)
        subprocess.run(["cc","-std=c11","-Wall","-Wextra","-Werror",
                        "-fsanitize=address,undefined","-g","-no-pie",c,"-o",exe],check=True)
        subprocess.run([exe],env=dict(os.environ,ASAN_OPTIONS="detect_leaks=0"),check=True)
    print("Original pair checks and live-observed three-record queue pattern pass with refusal controls.")


if __name__=="__main__":
    main()
