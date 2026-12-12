#include "gklite.h"
#include "journal_art_geometry.h"
#include <3ds.h>
#include <stdbool.h>
#include <string.h>
extern const uint8_t gk_source_journal_art[];
extern const uint8_t gk_source_journal_art_end[];
enum { STRIDE=720 };
static uint32_t word(uint32_t p)
{
    uint32_t v=0;
    if(p>=0x10000u&&p<=GK_EE_SIZE-4u)memcpy(&v,gk_ee_base+p,4);
    return v;
}
static uint32_t sym(const char *name)
{
    const int i=gk_sym_index(name);
    return i<0?0:GK_SYMTAB_OFF+(GK_SYM_RESERVED+(uint32_t)i)*GK_SYM_SLOT;
}
static void overlay(uint8_t *b,const uint8_t *src,unsigned x,unsigned y,unsigned w,unsigned h)
{
    b+=x*STRIDE+3*(240-y-h);
    for(unsigned i=0;i<w;++i)memcpy(b+i*STRIDE,src+i*3*h,3*h);
}
static int number_at(uint32_t p)
{
    uint32_t w=word(p);float f;
    memcpy(&f,&w,4);
    return f>=0&&f<4096?(int)f:-1;
}
static void number(uint8_t *b,const uint8_t *digits,unsigned value,unsigned x,uint32_t ink)
{
    uint8_t id[4];unsigned n=0;
    do{id[n++]=value%10;value/=10;}while(value);
    b+=x*STRIDE+3*(240-104-DIGIT_H);
    while(n)
    {
        const uint8_t *a=digits+(unsigned)id[--n]*DIGIT_H*DIGIT_W;
        for(unsigned col=0;col<DIGIT_W;++col)
        {
            uint8_t *p=b+col*STRIDE;
            for(unsigned k=0;k<DIGIT_H;++k,p+=3)
            {
                unsigned cov=*a++;
                if(cov)for(unsigned ch=0;ch<3;++ch)
                {
                    unsigned fg=(ink>>(8*ch))&255u;
                    p[ch]=(uint8_t)(((p[ch]*(255-cov)+fg*cov+128)*257)>>16);
                }
            }
        }
        b+=12*STRIDE;
    }
}
/* Returns false for original title/cutscene or absent native state. */
bool gk_source_field_journal(void)
{
    static unsigned lastscore=0xffffffffu,lastpage=0xffffffffu;
    static bool live;
    if(!gk_ee_base)return false;
    const uint32_t actor=gk_sym_value("*target*"), info=gk_sym_value("*game-info*");
    const uint32_t level=word(actor+472), stage=word(level);
    unsigned page=stage==sym("training")?1:stage==sym("village1")?2:stage==sym("beach")?3:0;
    if(!page||word(level+16)!=sym("active")||word(info-4)!=gk_type_offset("game-info")||word(info)!=sym("play"))
    {live=false;return false;}
    const size_t required=PAGE_BYTES+5*AREA_BYTES+LOCK_BYTES+10*DIGIT_W*DIGIT_H;
    if((size_t)(gk_source_journal_art_end-gk_source_journal_art)!=required)return false;
    int c=number_at(info+92),o=number_at(info+20),f=number_at(info+88);
    if(c<0||o<0||f<0||c>255||f>255)return false;
    const unsigned score=(unsigned)c|((unsigned)o<<8)|((unsigned)f<<21);
    if(live&&lastscore==score&&lastpage==page)return true;
    uint16_t w=0,h=0;
    uint8_t *fb=gfxGetFramebuffer(GFX_BOTTOM,GFX_LEFT,&w,&h);
    if(!fb||!((w==240&&h==320)||(w==320&&h==240)))return false;
    const uint8_t *art=gk_source_journal_art;
    memcpy(fb,art,PAGE_BYTES);
    overlay(fb,art+PAGE_BYTES+page*AREA_BYTES,AREA_X,AREA_Y,AREA_W,AREA_H);
    const uint8_t *glyph=art+PAGE_BYTES+5*AREA_BYTES+LOCK_BYTES;
    number(fb,glyph,(unsigned)c,64,0xffde9b);
    number(fb,glyph,(unsigned)o,157,0xffd0a8);
    number(fb,glyph,(unsigned)f,250,0x8ce2cd);
    gfxFlushBuffers();
    gfxScreenSwapBuffers(GFX_BOTTOM,false);
    live=true;lastscore=score;lastpage=page;
    return true;
}
