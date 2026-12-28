#include "gklite.h"
#include <stdbool.h>
#include <string.h>
static bool span(uint32_t p, unsigned n)
{
    return p>=0x10000u&&!(p&3u)&&n<=GK_EE_SIZE&&p<=GK_EE_SIZE-n;
}
static uint32_t word(uint32_t p)
{
    uint32_t x=0;
    if(span(p,4))memcpy(&x,gk_ee_base+p,4);
    return x;
}
static bool goal_string(uint32_t p,const char *literal)
{
    const unsigned n=strlen(literal);
    const uint32_t str=gk_type_offset("string");
    return span(p,4+n+1)&&str&&word(p-4)==str&&word(p)==n&&
           !memcmp(gk_ee_base+p+4,literal,n+1);
}
bool gk_source_ordinary_training_entry(uint32_t request,uint32_t actor)
{
    const uint32_t turn=gk_type_offset("continue-point");
    const uint32_t gi=gk_sym_value("*game-info*");
    const uint32_t cp=word(gi+104), lv=word(actor+472);
    const int ix=gk_sym_index("training");
    if(ix<0||!turn||!span(request,12)||!span(cp,12)||!span(actor,476)||!span(lv,20))return false;
    const uint32_t training=GK_SYMTAB_OFF+(GK_SYM_RESERVED+(unsigned)ix)*GK_SYM_SLOT;
    if(word(request-4)!=turn||word(cp-4)!=turn||word(cp+4)!=training||word(lv)!=training||
       word(cp+8)!=0||!goal_string(word(cp),"training-start")||
       (!goal_string(word(request),"game-start")&&!goal_string(word(request),"training-warp")))
        return false;
    gk_logf("SOURCE Training entered via normal landing; warp appearance unavailable");
    return true;
}
