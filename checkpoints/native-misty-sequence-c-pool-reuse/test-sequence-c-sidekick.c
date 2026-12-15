#include <assert.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#define GK_SYMTAB_OFF 0x1000u
enum {E=0x10100, LINK=0x10200, LV=0x10300,B=0x10400, P=0x10500, REF=0x10600,NEXT=0x10700,
      CTYPE=0x10800,BTYPE=0x10900,ETYPE=0x10a00,SK=0x10b00,TAG=0x10c00,STATE=0x10d00,INIT=0x10e00,
      MISTY=1,ACTIVE=2,DEAD=3,WAIT=4};
static unsigned char bytes[0x20000],*gk_ee_base=bytes;
static int source_actor_span(uint32_t p,size_t n){return p>=0x10000&&p<sizeof bytes&&n<=sizeof bytes-p;}
static uint32_t source_actor_word(uint32_t p){uint32_t x=0;if(source_actor_span(p,4))memcpy(&x,bytes+p,4);return x;}
static void set(uint32_t p,uint32_t x){assert(source_actor_span(p,4));memcpy(bytes+p,&x,4);}
static uint32_t gk_type_offset(const char *n){
    if(!strcmp(n,"sequenceC"))return CTYPE;if(!strcmp(n,"sequenceB"))return BTYPE;
    if(!strcmp(n,"entity-actor"))return ETYPE;if(!strcmp(n,"sidekick"))return SK;
    if(!strcmp(n,"type"))return TAG;if(!strcmp(n,"state"))return STATE;
    return 0;
}
static uint32_t gk_func_value(const char *n){return strcmp(n,"(method init-from-entity! sequenceC)")?0:INIT;}
static int gk_sym_index(const char *n){
    if(!strcmp(n,"misty"))return MISTY;if(!strcmp(n,"active"))return ACTIVE;
    if(!strcmp(n,"dead"))return DEAD;if(!strcmp(n,"waiting-to-run"))return WAIT;
    return -1;
}
static uint32_t sym_cell_off(int n){return GK_SYMTAB_OFF+(uint32_t)n*8;}
static void gk_logf(const char *n,...){(void)n;}
#include "guard-actual.inc"
static void fixture(void){
    memset(bytes,0,sizeof bytes);
    set(B-4,BTYPE);set(E-4,ETYPE);set(E+44,22138);set(E+52,CTYPE);set(CTYPE+60,INIT);
    set(E+20,LINK);set(LINK+8,E);set(LINK+12,P);set(LINK+16,LV);set(LINK+56,8);set(LINK+60,22138);
    set(LV,sym_cell_off(MISTY));set(LV+16,sym_cell_off(ACTIVE));set(SK-4,TAG);set(NEXT-4,STATE);
    set(P-4,SK);set(P+20,REF);set(REF,P);set(P+32,sym_cell_off(WAIT));set(P+36,32);
    set(P+48,GK_SYMTAB_OFF);set(P+52,GK_SYMTAB_OFF);set(P+72,NEXT);
}
static void expect(bool clears){
    unsigned char pristine[sizeof bytes];memcpy(pristine,bytes,sizeof bytes);
    gk_source_sequence_c_release_pending_link(E,B);
    if(clears){uint32_t x=GK_SYMTAB_OFF;memcpy(pristine+LINK+12,&x,4);}
    assert(memcmp(pristine,bytes,sizeof bytes)==0);
}
int main(void){
    fixture();expect(true);
    fixture();set(P+32,sym_cell_off(DEAD));set(P+36,0);set(P+72,GK_SYMTAB_OFF);expect(true);
    struct Check {uint32_t where, value;};
    const struct Check checks[]={{B-4,ETYPE},{E-4,BTYPE},{E+44,22137},{E+52,SK},
        {CTYPE+60,0},{LINK+8,B},{LINK+16,0},{LINK+56,9},{LINK+60,0},{LV,0},{LV+16,0},
        {P-4,CTYPE},{P-4,ETYPE},{P+20,0},{REF,0},{P+32,sym_cell_off(ACTIVE)},
        {P+36,0},{P+48,E},{P+52,NEXT},{P+72,12},{SK-4,ETYPE},{NEXT-4,ETYPE}};
    for(size_t i=0;i<sizeof checks/sizeof checks[0];++i){
       fixture();set(checks[i].where,checks[i].value);expect(false);
    }
    fixture();set(LINK+12,UINT32_MAX);expect(false);
    puts("Passed two exact stale states and 23 negative states; only C's link can change.");
}
