#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>

#define GK_SYMTAB_OFF 0x1000u
enum { TARGET=0x10010u,DRAW=0x11010u,MSG=0x12010u,TYPE=0x13010u,DRAW_TYPE=0x13110u,
       WARP_OUT=0x14010u,PAUSE_PC=0x15010u,SEND_PC=0x15110u,DEATH_END=0x2010u };
static uint8_t arena[0x19000],*gk_ee_base=arena;
static bool paused,allow_alloc=true;
static unsigned event_calls,free_calls;
static uint32_t event_value;
static bool source_vs_span(uint32_t p,size_t n){
    return !(p&3u)&&p>=0x10000u&&n<=sizeof(arena)&&p<=sizeof(arena)-n;
}
static uint32_t source_vs_word(uint32_t p){
    uint32_t v=0;if(source_vs_span(p,4))memcpy(&v,arena+p,4);return v;
}
static void put(uint32_t p,uint32_t v){assert(source_vs_span(p,4));memcpy(arena+p,&v,4);}
static uint32_t gk_type_offset(const char *s){
    return !strcmp(s,"target")?TYPE:!strcmp(s,"draw-control")?DRAW_TYPE:0u;
}
static uint32_t gk_sym_value(const char *s){
    return !strcmp(s,"target-warp-out")?WARP_OUT:!strcmp(s,"paused?")?PAUSE_PC:!strcmp(s,"send-event-function")?SEND_PC:0u;
}
static uint32_t source_lv_symbol(const char *s){return !strcmp(s,"death-end")?DEATH_END:0u;}
static uint32_t gk_call1(const void *fn,const void *ee,uint32_t p,uint32_t s,uint32_t a){
    assert(fn==arena+PAUSE_PC&&ee==arena&&p==0&&s==GK_SYMTAB_OFF&&a==0);
    return paused?GK_SYMTAB_OFF+8u:GK_SYMTAB_OFF;
}
static uint32_t gk_kmalloc_common(size_t n){assert(n==72);return allow_alloc?MSG:0u;}
static void gk_kfree_common(uint32_t p){assert(p==MSG);++free_calls;}
static uint32_t gk_call2(const void *fn,const void *ee,uint32_t p,uint32_t s,uint32_t a,uint32_t m){
    assert(fn==arena+SEND_PC&&ee==arena&&p==0&&s==GK_SYMTAB_OFF&&a==TARGET&&m==MSG);
    assert(source_vs_word(m)==TARGET&&source_vs_word(m+4u)==GK_SYMTAB_OFF);
    assert(source_vs_word(m+8u)==1&&source_vs_word(m+12u)==DEATH_END);
    assert(source_vs_word(m+16u)==DRAW&&source_vs_word(m+20u)==0u);
    ++event_calls;
    event_value=source_vs_word(DRAW+72)&255u;
    /* Simulate the original state handler, not the timer code. */
    put(DRAW,source_vs_word(DRAW)|2u);
    return 1u;
}
static void gk_logf(const char *fmt,...){(void)fmt;}
#include "native-source-warp-draw-clock.inc"

int main(void){
    put(TARGET-4,TYPE);put(TARGET+52,WARP_OUT);put(TARGET+116,DRAW);
    put(DRAW-4,DRAW_TYPE);put(DRAW+84,TARGET);put(DRAW+76,0x29u);put(DRAW,0x80u);
    put(DRAW+72,0x00961f1fu);
    source_original_warp_draw_tick(0);assert(source_vs_word(DRAW+72)==0x00961f1fu);
    put(DRAW+84,0);source_original_warp_draw_tick(TARGET);assert(source_vs_word(DRAW+72)==0x00961f1fu);
    put(DRAW+84,TARGET);put(TARGET+52,0);source_original_warp_draw_tick(TARGET);
    assert(source_vs_word(DRAW+72)==0x00961f1fu);put(TARGET+52,WARP_OUT);
    put(DRAW+76,0x2au);source_original_warp_draw_tick(TARGET);
    assert(source_vs_word(DRAW+72)==0x00961f1fu);put(DRAW+76,0x29u);
    paused=true;source_original_warp_draw_tick(TARGET);
    assert(source_vs_word(DRAW+72)==0x00961f1fu);paused=false;
    for(unsigned want=30;want>=2;--want){
        source_original_warp_draw_tick(TARGET);
        assert(source_vs_word(DRAW+72)==(0x00961f00u|want)&&event_calls==0);
    }
    allow_alloc=false;source_original_warp_draw_tick(TARGET);
    assert(source_vs_word(DRAW+72)==0x00961f02u&&event_calls==0);allow_alloc=true;
    source_original_warp_draw_tick(TARGET);
    assert(event_calls==1&&event_value==1&&free_calls==1&&(source_vs_word(DRAW)&2u));
    source_original_warp_draw_tick(TARGET);assert(event_calls==1&&free_calls==1);
    puts("PASS: typed original clock, pause, event layout, one terminal callback");
}
