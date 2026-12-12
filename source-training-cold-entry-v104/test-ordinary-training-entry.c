#include "gklite.h"
#include <stdbool.h>
#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
bool gk_source_ordinary_training_entry(uint32_t request,uint32_t actor);
enum {STYPE=0x123000,CTYPE=0x123400,GI=0x200000,REQ=0x210004,CP=0x210104,
      ACT=0x230004,LEV=0x240004,RS=0x250004,CS=0x250104,TSYM=GK_SYMTAB_OFF+(GK_SYM_RESERVED+1)*GK_SYM_SLOT};
static uint8_t mem[GK_EE_SIZE];
unsigned char *gk_ee_base=mem;
static void wr(uint32_t p,uint32_t x){memcpy(mem+p,&x,4);}
static void str(uint32_t p,const char *s){
    size_t n=strlen(s);
    wr(p-4,STYPE);wr(p,n);memcpy(mem+p+4,s,n+1);
}
uint32_t gk_type_offset(const char*s){return !strcmp(s,"string")?STYPE:!strcmp(s,"continue-point")?CTYPE:0;}
uint32_t gk_sym_value(const char*s){return !strcmp(s,"*game-info*")?GI:0;}
int gk_sym_index(const char*s){return !strcmp(s,"training")?1:-1;}
void gk_logf(const char*s,...){(void)s;}
int main(void)
{
    wr(GI+104,CP);wr(ACT+472,LEV);wr(REQ-4,CTYPE);wr(CP-4,CTYPE);
    wr(REQ,RS);wr(CP,CS);wr(CP+4,TSYM);wr(LEV,TSYM);
    str(RS,"game-start");str(CS,"training-start");
    assert(gk_source_ordinary_training_entry(REQ,ACT));
    str(RS,"training-warp");assert(gk_source_ordinary_training_entry(REQ,ACT));
    str(RS,"village1-warp");assert(!gk_source_ordinary_training_entry(REQ,ACT));
    str(RS,"game-start");wr(CP+8,0x10);assert(!gk_source_ordinary_training_entry(REQ,ACT));
    wr(CP+8,0);wr(LEV,TSYM+GK_SYM_SLOT);assert(!gk_source_ordinary_training_entry(REQ,ACT));
    wr(LEV,TSYM);wr(CP-4,STYPE);assert(!gk_source_ordinary_training_entry(REQ,ACT));
    assert(!gk_source_ordinary_training_entry(0,0));
    puts("Training fallback: two native request names accepted; malformed and other stages refused");
}
