/* Native 320x240 field guide for the exact test image. No save writes. */
#include <stdint.h>
typedef uint8_t U8;
typedef uint16_t U16;
typedef uint32_t U32;
#define BG 0x102427
#define BAND 0x193538
#define PANEL 0x254043
#define LINE 0x405b55
#define GOLD 0xffcf75
#define AQUA 0x93ddd1
#define WHITE 0xfff1d6
#define DIM 0xc0d4ca
extern U8 *game_framebuffer(int,int,U16 *,U16 *);
extern void game_text(U8 *,int,int,const char *,U32);
extern void game_flush(void);
extern void game_swap(int,int);
extern int game_cinema(void);
#define U32AT(p) (*(volatile const U32 *)(uintptr_t)(p))
#define U8RW(p) (*(volatile U8 *)(uintptr_t)(p))
#define U32RW(p) (*(volatile U32 *)(uintptr_t)(p))
#define DIRTY 0x5a780c
#define UI_STATE 0x6ca318
#define HUD_CACHE 0x93a210

static void box(U8 *b,unsigned x,unsigned y,unsigned w,unsigned h,U32 color) {
    b+=x*720+3*(240-y-h);
    while(w--){
        U8 *p=b;
        for(unsigned i=h;i;--i){*p++=(U8)color;*p++=(U8)(color>>8);*p++=(U8)(color>>16);}
        b+=720;
    }
}
static void big(U8 *b,unsigned x,unsigned y,const char *s,U32 color) {
    const U8 *font=(const U8 *)(uintptr_t)0x4fe62c;
    for(;*s;s++,x+=12){
        const U8 *g=font+5*(unsigned)(*s-32);
        for(unsigned c=0;c<5;c++){
            unsigned bits=g[c];
            for(unsigned r=0;bits;bits>>=1,r++)if(bits&1)box(b,x+2*c,y+2*r,2,2,color);
        }
    }
}
static void card(U8 *b,unsigned x,const char *s,unsigned n,U32 col){
    char d[5];
    box(b,x,65,94,56,PANEL);
    box(b,x,65,94,2,col);
    game_text(b,x+5,75,s,DIM);
    unsigned i=4;d[i]=0;
    do{unsigned q=(n*52429u)>>19;d[--i]=(char)('0'+n-q*10u);n=q;}while(n);
    big(b,x+24+6*i,94,d+i,col);
}
__attribute__((noinline)) static int count(U32 ptr){
    union {U32 v;float f;} q={U32AT(ptr)};
    if(!(q.f>=0.0f && q.f<4096.0f))return -1;
    return (int)q.f;
}
__attribute__((noinline)) static int held(U32 q){return q>=0x1004 && q<=0x3fffe00 && !(q&3);}

__attribute__((section(".text.hud_entry"))) void hud_present(void){
    U32 ee=U32AT(0x6cac44),stage=0;
    unsigned view=0,cells=0,orbs=0,flies=0;
    if(ee){
        U32 info=U32AT(ee+0x1a30),t=U32AT(ee+0x2110);
        if(held(info)&&held(t)&&U32AT(ee+info-4)==0x123730){
            U32 lev=U32AT(ee+t+472);
            if(held(lev)&&U32AT(ee+lev-4)==0x12acc0)stage=U32AT(ee+lev);
            if(stage && stage!=0x3320 && stage!=0x38d8 && U32AT(ee+info)==0x2a50){
                int c=count(ee+info+92),o=count(ee+info+20),f=count(ee+info+88);
                if((c|o|f)>=0&&c<256&&f<256){view=1;cells=c;orbs=o;flies=f;}
            }
        }
    }
    U32 score=cells|(orbs<<8)|(flies<<21);
    U32 state=stage+(view<<24)+(U8RW(UI_STATE)<<26);
    if(!U8RW(DIRTY)&&score==U32RW(HUD_CACHE)&&state==U32RW(HUD_CACHE+4))return;
    U16 w=0,h=0;
    U8 *b=game_framebuffer(1,0,&w,&h);
    if(!b||!((w==240&&h==320)||(w==320&&h==240)))return;
    box(b,0,0,320,240,BG);
    box(b,0,0,320,52,BAND);
    box(b,0,51,320,2,GOLD);
    big(b,14,13,"JAK AND DAXTER",GOLD);
    game_text(b,229,23,"FIELD GUIDE",AQUA);
    const char *area=stage==0x2af8?"GEYSER ROCK":stage==0x2d98?"SANDOVER VILLAGE":stage==0x2dc0?"SENTINEL BEACH":"THE ADVENTURE";
    game_text(b,16,38,view?area:"NEW 3DS",DIM);
    if(view) {
        card(b,14,"POWER CELLS",cells,GOLD);
        card(b,113,"PRECURSOR ORBS",orbs,WHITE);
        card(b,212,"SCOUT FLIES",flies,AQUA);
        game_text(b,213,39,"TOTAL COLLECTED",DIM);
    } else {
        game_text(b,16,99,U8RW(UI_STATE)==0&&U8RW(0x6ca334)=='N'?
                  (const char *)(uintptr_t)0x6ca334:"FOLLOW THE TOP SCREEN",DIM);
    }
    box(b,14,133,292,67,BAND);
    box(b,14,133,3,67,AQUA);
    static const struct Tip {const char *label; U8 x,y;} tips[] __attribute__((section(".rodata.hud_tips")))={
        {"CONTROLS",27,141},{"CIRCLE PAD  MOVE",27,157},{"A      JUMP",168,157},
        {"B      TALK / SPIN",27,171},{"Y      PUNCH",168,171},
        {"X      LOOK AROUND",27,185},{"HOME   SYSTEM MENU",168,185},
        {"GET OUT THERE, JAK!",16,223}
    };
    for(unsigned i=0;i<sizeof(tips)/sizeof(*tips);++i)
        game_text(b,tips[i].x,tips[i].y,tips[i].label,
                  i==0?GOLD:i==7?AQUA:i>=5?DIM:WHITE);
    game_flush();
    game_swap(1,0);
    U32RW(HUD_CACHE)=score;U32RW(HUD_CACHE+4)=state;U8RW(DIRTY)=0;
}
