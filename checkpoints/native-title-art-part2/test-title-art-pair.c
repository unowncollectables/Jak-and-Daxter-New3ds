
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
static bool source_logo_expose_demanded_part(uint32_t ctl,uint32_t nm)
{
    const uint32_t r0=ctl+12u,r1=ctl+60u,r2=ctl+108u;
    const uint32_t record=gk_type_offset("spool-anim");
    const uint32_t bc=gk_type_offset("external-art-control");
    const uint32_t bt=gk_type_offset("external-art-buffer");
    const int act=gk_sym_index("active"),locked=gk_sym_index("locked");
    if(!record||!bc||!bt||act<0||locked<0||source_actor_word(ctl-4u)!=bc)return false;
    const uint32_t current=source_actor_word(r0+24u);
    if(current<1u||current>=14u||source_actor_word(r1+24u)!=current-1u||
       source_actor_word(r2+24u)!=current+1u)return false;
    const uint32_t slot=source_actor_word(ctl+156u),pid=source_actor_word(ctl+160u);
    if(gk_source_money_process_handle(slot,pid)==GK_SYMTAB_OFF)return false;
    for(unsigned i=0;i<3u;++i){
        const uint32_t r=ctl+12u+48u*i;
        if(source_actor_word(r)!=record||source_actor_word(r+16u)!=nm||
           source_actor_word(r+28u)!=0xc1a00000u||
           source_actor_word(r+32u)!=slot||source_actor_word(r+36u)!=pid)return false;
    }
    uint32_t active_buffer=0,stale_buffer=0;
    for(unsigned i=0;i<2u;++i){
        const uint32_t b=source_actor_word(ctl+4u*i);
        if(!source_actor_span(b,104u)||source_actor_word(b-4u)!=bt||
           source_actor_word(b+44u)!=nm||source_actor_word(b+64u)!=nm||
           source_actor_word(b+52u)!=slot||source_actor_word(b+56u)!=pid||
           source_actor_word(b+76u)!=slot||source_actor_word(b+80u)!=pid)continue;
        const uint32_t part=source_actor_word(b+68u),state=source_actor_word(b+8u);
        if(part!=source_actor_word(b+48u)||!source_actor_span(source_actor_word(b+96u),32))continue;
        if(part==current&&state==sym_cell_off(act)&&
           source_actor_word(b+12u)==GK_SYMTAB_OFF)active_buffer=b;
        if(part==current-1u&&state==sym_cell_off(locked)&&
           source_actor_word(b+12u)==GK_SYMTAB_OFF+8u)stale_buffer=b;
    }
    if(!active_buffer||!stale_buffer||source_actor_word(active_buffer+4u)!=stale_buffer||
       source_actor_word(stale_buffer+4u)!=active_buffer)return false;
    uint8_t old[48];
    memcpy(old,gk_ee_base+r1,sizeof old);
    memcpy(gk_ee_base+r1,gk_ee_base+r2,sizeof old);
    memcpy(gk_ee_base+r2,old,sizeof old);
    gk_logf("SOURCE original logo demand exposed: active=%lu stale=%lu needed=%lu",
            (unsigned long)current,(unsigned long)(current-1u),(unsigned long)(current+1u));
    return true;
}
void gk_source_logo_playback_queue(uint32_t ctl)
{
    if(!source_actor_span(ctl,192)||source_actor_word(ctl+168u))return;
    const uint32_t nm=source_actor_word(ctl+172u);
    if(!source_actor_span(nm,17)||source_actor_word(nm)!=12u||
       memcmp(gk_ee_base+nm+4u,"logo-intro-2",12)!=0)return;
    if(source_logo_expose_demanded_part(ctl,nm))return;
    const uint32_t rec0=ctl+12u, rec1=ctl+60u;
    const uint32_t old_part=source_actor_word(rec0+24u);
    const uint32_t next_part=source_actor_word(rec1+24u);
    /* A cold boot with START during the second logo flyover showed
     * the typed, same-owner 1 active / 2 locked pair at equal priority. */
    if(!((old_part==0u&&next_part==1u)||(old_part==1u&&next_part==2u)||
         (old_part==7u&&next_part==8u)))return;
    if(source_actor_word(rec0+16u)!=nm||source_actor_word(rec1+16u)!=nm||
       source_actor_word(rec0+28u)!=0xc1a00000u||source_actor_word(rec1+28u)!=0xc1a00000u)return;
    const uint32_t slot=source_actor_word(ctl+156u), pid=source_actor_word(ctl+160u);
    if(source_actor_word(rec0+32u)!=slot||source_actor_word(rec1+32u)!=slot||
       source_actor_word(rec0+36u)!=pid||source_actor_word(rec1+36u)!=pid||
       gk_source_money_process_handle(slot,pid)==GK_SYMTAB_OFF)return;
    const uint32_t bc=gk_type_offset("external-art-control"), bt=gk_type_offset("external-art-buffer");
    const uint32_t record=gk_type_offset("spool-anim");
    const int active=gk_sym_index("active"), locked=gk_sym_index("locked");
    if(!bc||!bt||!record||active<0||locked<0||source_actor_word(ctl-4u)!=bc||
       source_actor_word(rec0)!=record||source_actor_word(rec1)!=record)return;
    uint32_t prev=0, next=0;
    for(unsigned i=0;i<2;++i){
        const uint32_t bf=source_actor_word(ctl+4u*i);
        if(!source_actor_span(bf,104)||source_actor_word(bf-4u)!=bt||
           source_actor_word(bf+44u)!=nm||source_actor_word(bf+64u)!=nm||
           source_actor_word(bf+52u)!=slot||source_actor_word(bf+56u)!=pid||
           source_actor_word(bf+76u)!=slot||source_actor_word(bf+80u)!=pid)continue;
        const uint32_t part=source_actor_word(bf+68u), status=source_actor_word(bf+8u);
        if(part!=source_actor_word(bf+48u)||!source_actor_span(source_actor_word(bf+96u),32))continue;
        if(part==old_part&&status==sym_cell_off(active)&&source_actor_word(bf+12u)==GK_SYMTAB_OFF)prev=bf;
        if(part==next_part&&status==sym_cell_off(locked)&&source_actor_word(bf+12u)==GK_SYMTAB_OFF+8u)next=bf;
    }
    if(!prev||!next||source_actor_word(prev+4u)!=next||source_actor_word(next+4u)!=prev)return;
    uint8_t old[48];
    memcpy(old,gk_ee_base+rec0,sizeof old);
    memcpy(gk_ee_base+rec0,gk_ee_base+rec1,sizeof old);
    memcpy(gk_ee_base+rec1,old,sizeof old);
    gk_logf("SOURCE original logo chunk %lu promoted ahead of its stale older playback part",
            (unsigned long)next_part);
}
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
    reorder(0u,1u);reorder(1u,2u);reorder(7u,8u);
    promote_third(1u);promote_third(13u);
    state(1u,0u);third(3u);unchanged();
    state(1u,0u);third(2u);wr(CTL+136u,0xc1200000u);unchanged();
    state(1u,0u);third(2u);wr(CTL+144u,43u);unchanged();
    state(14u,13u);third(15u);unchanged();
    state(2u,3u);unchanged();
    state(1u,2u);wr(R1+28u,0xc1200000u);unchanged();
    state(1u,2u);wr(B+80u,43u);unchanged();
    state(1u,2u);wr(B+8u,sym_cell_off(100));unchanged();
    state(1u,2u);wr(CTL+168u,1u);unchanged();
    state(0u,1u);wr(R1+28u,0xc1200000u);unchanged();
    state(0u,1u);wr(B+8u,sym_cell_off(100));unchanged();
    state(0u,1u);wr(B+76u,0x10708u);unchanged();
    state(0u,1u);wr(B+80u,43u);unchanged();
    state(0u,1u);wr(B+4u,0x10900u);unchanged();
    state(0u,1u);wr(CTL+168u,1u);unchanged();
    state(0u,1u);ee[NM+4u]='n';unchanged();
}
