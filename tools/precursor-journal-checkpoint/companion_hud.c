/* Precursor-inspired field journal, in the stock bottom framebuffer.
 * Only reads native level/progress fields; originals, saves, and APT untouched.
 */
#include <stdint.h>
#include "journal_art_geometry.h"
typedef uint8_t U8;
typedef uint16_t U16;
typedef uint32_t U32;
extern U8 *game_framebuffer(int,int,U16 *,U16 *);
extern void game_flush(void);
extern void game_swap(int,int);
#define U32AT(p) (*(volatile const U32 *)(uintptr_t)(p))
#define U8RW(p) (*(volatile U8 *)(uintptr_t)(p))
#define U32RW(p) (*(volatile U32 *)(uintptr_t)(p))
#define DIRTY 0x5a780c
#define UI_STATE 0x6ca318
#define HUD_CACHE 0x93a210
#define BOTTOM_STRIDE 720
/* Read-only by this code; the exact emulator bridge places well after old BSS. */
#define ART ((const U8 *)(uintptr_t)0x93b000)
#define AREA_ART (ART+PAGE_BYTES)
#define LOCK_ART (AREA_ART+5*AREA_BYTES)
#define DIGITS (LOCK_ART+LOCK_BYTES)

static void overlay(U8 *b,const U8 *src,unsigned x,unsigned y,unsigned w,unsigned h){
    b+=x*BOTTOM_STRIDE+3*(240-y-h);
    const unsigned row=h*3;
    while(w--){
        for(unsigned j=0;j<row;++j)b[j]=*src++;
        b+=BOTTOM_STRIDE;
    }
}
static void number(U8 *b,unsigned n,unsigned x,U32 ink){
    U8 digits[4]; unsigned used=0;
    do{
        unsigned q=(n*52429u)>>19;
        digits[used++]=(U8)(n-q*10u);
        n=q;
    }while(n);
    b+=x*BOTTOM_STRIDE+3*(240-104-DIGIT_H);
    while(used){
        const U8 *a=DIGITS+(unsigned)digits[--used]*DIGIT_H*DIGIT_W;
        for(unsigned col=0;col<DIGIT_W;++col){
            U8 *p=b+col*BOTTOM_STRIDE;
            for(unsigned k=0;k<DIGIT_H;++k){
                unsigned coverage=*a++;
                if(coverage)for(unsigned ch=0;ch<3;++ch){
                    unsigned fg=(ink>>(8*ch))&255u;
                    p[ch]=(U8)(((p[ch]*(255-coverage)+fg*coverage+128)*257)>>16);
                }
                p+=3;
            }
        }
        b+=12*BOTTOM_STRIDE;
    }
}
__attribute__((noinline)) static int count(U32 ptr){
    union {U32 v;float f;} q={U32AT(ptr)};
    return q.f>=0.0f && q.f<4096.0f ? (int)q.f:-1;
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
    if(!((uintptr_t)b&3)){
        U32 *dst=(U32 *)b;
        const U32 *src=(const U32 *)ART;
        for(unsigned i=0;i<PAGE_BYTES/4;++i)dst[i]=src[i];
    }else for(unsigned i=0;i<PAGE_BYTES;++i)b[i]=ART[i];
    unsigned page=!view?4:stage==0x2af8?1:stage==0x2d98?2:stage==0x2dc0?3:0;
    overlay(b,AREA_ART+page*AREA_BYTES,AREA_X,AREA_Y,AREA_W,AREA_H);
    if(view){
        number(b,cells,64,0xffde9b);
        number(b,orbs,157,0xffd0a8);
        number(b,flies,250,0x8ce2cd);
    }else{
        overlay(b,LOCK_ART,LOCK_X,LOCK_Y,LOCK_W,LOCK_H);
    }
    game_flush();
    game_swap(1,0);
    U32RW(HUD_CACHE)=score;U32RW(HUD_CACHE+4)=state;U8RW(DIRTY)=0;
}
