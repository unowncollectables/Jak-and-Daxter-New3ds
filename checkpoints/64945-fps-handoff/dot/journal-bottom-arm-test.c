#include "native-source-journal.c"
static unsigned char ee[0x20000], bottom[PAGE_BYTES], expected[PAGE_BYTES], top[288000];
unsigned char *gk_ee_base = ee;
static unsigned order, n_get, n_format, n_direct, n_all, n_swap, errors, mode, fb_bad, fake_notice;
static void quit(int r){
    register int r7 asm("r7")=1;register int r0 asm("r0")=r;
    asm volatile("svc 0"::"r"(r0),"r"(r7):"memory");for(;;){}
}
#define CHECK(e) do { if (!(e)) quit(__LINE__); } while (0)
#define ACTOR 0x14000u
#define INFO  0x16000u
#define LEVEL 0x18000u
#define TYPE  0x19000u
void gk_logf(const char *fmt,...){(void)fmt;}
int gk_sym_index(const char *p){
    if(!strcmp(p,"training"))return 10;
    if(!strcmp(p,"active"))return 11;
    if(!strcmp(p,"play"))return 12;
    if(!strcmp(p,"progress"))return 13;
    if(!strcmp(p,"village1"))return 14;
    return -1;
}
uint32_t gk_sym_value(const char *p){
    if(!strcmp(p,"*target*"))return ACTOR;
    if(!strcmp(p,"*game-info*"))return INFO;
    if(fake_notice&&!strcmp(p,"*progress-process*"))return 0x1a000u;
    return 0;
}
uint32_t gk_type_offset(const char *p){return !strcmp(p,"game-info")?TYPE:!strcmp(p,"progress")?0x1c000u:0;}
u8 *gfxGetFramebuffer(gfxScreen_t screen,gfx3dSide_t eye,u16 *w,u16 *h){
    CHECK(screen==GFX_BOTTOM&&eye==GFX_LEFT&&w&&h&&order==0);
    ++n_get;order=1;*w=240;*h=fb_bad?239:320;return bottom;
}
GSPGPU_FramebufferFormat gfxGetScreenFormat(gfxScreen_t screen){
    CHECK(screen==GFX_BOTTOM&&order==1);++n_format;
    return mode==2?GSP_RGB565_OES:GSP_BGR8_OES;
}
Result GSPGPU_FlushDataCache(const void *p,u32 n){
    CHECK(p==bottom&&n==PAGE_BYTES&&order==1);
    CHECK(bottom[0]==gk_source_journal_art[0]);
    ++n_direct;order=2;return mode==3?(Result)-1:0;
}
void gfxFlushBuffers(void){
    CHECK(order==1||order==2);++n_all;order=2;
}
void gfxScreenSwapBuffers(gfxScreen_t screen,bool stereo){
    CHECK(screen==GFX_BOTTOM&&!stereo&&order==2);++n_swap;order=3;
}
static void wr(unsigned p,uint32_t v){memcpy(ee+p,&v,4);}
static void erase(unsigned area){
    wr(LEVEL+16,0);CHECK(!gk_source_field_journal(true));wr(LEVEL+16,sym("active"));
    (void)area;order=n_get=n_format=n_direct=n_all=n_swap=0;memset(bottom,0,sizeof bottom);
}
static void attempt(bool gpu,unsigned m,unsigned a,unsigned b,unsigned d){
    erase(1);mode=m;
    CHECK(gk_source_field_journal(gpu)&&n_get==1&&n_swap==1&&order==3);
    CHECK(n_format==a&&n_direct==b&&n_all==d);
    order=0;
    CHECK(gk_source_field_journal(gpu)&&n_get==1&&n_swap==1&&order==0);
    CHECK(n_format==a&&n_direct==b&&n_all==d);
}
void _start(void){
    wr(ACTOR+472,LEVEL);wr(LEVEL,sym("training"));wr(LEVEL+16,sym("active"));
    wr(INFO-4,TYPE);wr(INFO,sym("play"));wr(INFO+20,0x3f800000);
    memset(top,0x55,sizeof top);
    for(unsigned i=0;i<sizeof gk_source_journal_art;++i)gk_source_journal_art[i]=(unsigned char)(i+0x80u);
    journal_art_ready=true;
    attempt(false,1,0,0,1);memcpy(expected,bottom,sizeof bottom);
    attempt(true,1,1,1,0);CHECK(!memcmp(expected,bottom,sizeof bottom));
    attempt(true,2,1,0,1);CHECK(!memcmp(expected,bottom,sizeof bottom));
    attempt(true,3,1,1,1);CHECK(!memcmp(expected,bottom,sizeof bottom));
    wr(0x1a000u,0x1b000u);wr(0x1affcu,0x1c000u);wr(0x1b07cu,29u);
    fake_notice=1;attempt(true,1,0,0,1);fake_notice=0;
    wr(LEVEL,sym("village1"));attempt(true,1,0,0,1);wr(LEVEL,sym("training"));
    erase(1);fb_bad=1;CHECK(!gk_source_field_journal(true)&&n_get==1&&!n_format&&!n_direct&&!n_all&&!n_swap);
    for(unsigned j=0;j<sizeof top;++j)errors+=top[j]!=0x55;
    CHECK(!errors);quit(0);
}