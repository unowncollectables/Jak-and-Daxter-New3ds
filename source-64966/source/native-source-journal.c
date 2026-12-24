#include "gklite.h"
#include "journal_art_geometry.h"
#include <3ds.h>
#include <stdbool.h>
#include <string.h>
#include "field-journal-package-art.inc"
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
/* Mirror only the native first-save notice. Original GOAL controls own
 * the modal, text screen lifetime, and player's A/B acknowledgment. */
static bool native_autosave_notice_active(void)
{
    const uint32_t link=gk_sym_value("*progress-process*");
    const uint32_t p=word(link),type=gk_type_offset("progress");
    /* Stock progress-screen auto-save is 29. display-state is +124. */
    return type&&p>=0x10004u&&p<=GK_EE_SIZE-136u&&word(p-4)==type&&word(p+124)==29u;
}
#include "native-source-progress-panel.inc"

/* The original progress process is authoritative; this only mirrors it. */
bool gk_source_title_progress_panel(void)
{
    static unsigned last=~0u;
    const uint32_t proc=np_owner(), mode=proc?word(proc+124u):~0u;
    bool visible=false;
    /* every menu the game opens at the title, the autosave notice aside */
    if(proc&&mode>=3u&&mode!=29u&&journal_art_ready)visible=np_draw_owner(proc,last!=mode);
    if(visible&&last!=mode)
        gk_logf("SOURCE original title progress screen=%u index=%lu",mode,
                (unsigned long)word(proc+140u));
    last=visible?mode:~0u;
    return visible;
}

/* Short stock save states can complete between ordinary Journal ticks.
 * While the native pause controller owns progress, mirror at frame
 * cadence. Keep the idle path to one cached symbol-cell read. */
bool gk_source_journal_prompt_active(void)
{
    static uint32_t mode_offset,progress_mode;
    static bool last;
    if(!gk_ee_base)return false;
    if(!mode_offset){mode_offset=sym("*master-mode*");progress_mode=sym("progress");}
    uint32_t mode=0;
    if(mode_offset)memcpy(&mode,gk_ee_base+mode_offset,4);
    const bool now=progress_mode&&mode==progress_mode,refresh=now||last;
    last=now;
    return refresh;
}

/* Returns false for original title/cutscene or absent native state. */
static bool native_autosave_write_active(uint32_t gi)
{
    const uint32_t link=word(gi+268u),pid=word(gi+272u),p=word(link);
    const uint32_t type=gk_type_offset("auto-save");
    if(!pid||!type||p<0x10004u||p>GK_EE_SIZE-128u||word(p-4)!=type||
       word(p+36u)!=pid||word(p+124u)!=sym("auto-save"))return false;
    const uint32_t name=word(word(p+72u));
    return name&&name!=sym("done")&&name!=sym("error");
}
bool gk_source_field_journal(bool gpu_top)
{
    static unsigned lastscore=0xffffffffu,lastpage=0xffffffffu;
    static bool live;
    static unsigned lastnotice;
    if(!gk_ee_base)return false;
    const uint32_t actor=gk_sym_value("*target*"), info=gk_sym_value("*game-info*");
    const uint32_t level=word(actor+472), stage=word(level);
    /* the areas the art has a name for; any other level's comes from the game */
    const unsigned page=stage==sym("training")?1:stage==sym("village1")?2:stage==sym("beach")?3:0;
    if(!stage||word(level+16)!=sym("active")||word(info-4)!=gk_type_offset("game-info")||word(info)!=sym("play"))
    {live=false;return false;}
    if(!journal_art_ready)return false;
    int c=number_at(info+92),o=number_at(info+16),f=number_at(info+88);
    if(c<0||o<0||f<0||c>255||f>255)return false;
    static bool panel_live;
    const uint32_t pause=np_owner();
    /* the art has the autosave notice drawn on it, below */
    if(pause&&word(pause+124u)!=29u&&np_draw_owner(pause,!panel_live)){panel_live=true;live=false;return true;}
    panel_live=false;
    const unsigned score=(unsigned)c|((unsigned)o<<8)|((unsigned)f<<21);
    const bool waiting=native_autosave_write_active(info);
    const bool confirm=native_autosave_notice_active();
    const unsigned notice=confirm?2u:waiting?1u:0u;
    static uint32_t laststage;
    if(live&&lastscore==score&&laststage==stage&&lastnotice==notice)return true;
    uint16_t w=0,h=0;
    uint8_t *fb=gfxGetFramebuffer(GFX_BOTTOM,GFX_LEFT,&w,&h);
    if(!fb||!((w==240&&h==320)||(w==320&&h==240)))return false;
    const uint8_t *art=gk_source_journal_art;
    memcpy(fb,art,PAGE_BYTES);
    char name[32];
    if(page)overlay(fb,art+PAGE_BYTES+page*AREA_BYTES,AREA_X,AREA_Y,AREA_W,AREA_H);
    else if(np_level_info_name(word(word(level+52u)+12u),name,sizeof name)){
        np_text(fb,AREA_X,AREA_Y+17,name,true,0x162a22);
        np_text(fb,AREA_X,AREA_Y+16,name,true,0xfff1cc);
    }
    const uint8_t *glyph=art+PAGE_BYTES+5*AREA_BYTES+LOCK_BYTES;
    number(fb,glyph,(unsigned)c,64,0xffde9b);
    number(fb,glyph,(unsigned)o,157,0xffd0a8);
    number(fb,glyph,(unsigned)f,250,0x8ce2cd);
    if(confirm)overlay(fb,gk_original_autosave_notice_art,24,62,272,134);
    else if(waiting)overlay(fb,gk_original_autosave_wait_art,24,62,272,134);
    if(notice==2u&&lastnotice!=2u)
        gk_logf("SOURCE original first autosave notice presented");
    else if(notice!=2u&&lastnotice==2u)
        gk_logf("SOURCE original first autosave notice dismissed by stock progress");
    else if(notice==1u&&!lastnotice)
        gk_logf("SOURCE native save wait presented");
    /* Geyser world rendering submits its own top transfer. Only the
       acquired bottom back buffer was written here. Retain the stock
       two-screen flush in software-top paths and on format/IPC failure. */
    _Static_assert(PAGE_BYTES == 320u * 240u * 3u, "Journal BGR8 size");
    if (!gpu_top || page != 1u || notice != 0u ||
        gfxGetScreenFormat(GFX_BOTTOM) != GSP_BGR8_OES ||
        R_FAILED(GSPGPU_FlushDataCache(fb, PAGE_BYTES)))
        gfxFlushBuffers();
    gfxScreenSwapBuffers(GFX_BOTTOM,false);
    if(notice==0u&&(!live||lastpage!=page||((lastscore>>8)&0x1fffu)!=(unsigned)o))
        gk_logf("SOURCE Field Journal displayed area=%u orbs=%u",page,(unsigned)o);
    live=true;lastscore=score;lastpage=page;laststage=stage;lastnotice=notice;
    return true;
}
