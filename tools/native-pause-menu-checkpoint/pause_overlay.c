/* Draw the verified native menu state. Do not change input or save state. */
#include <stdint.h>
typedef uint32_t U;
typedef uint16_t H;
typedef uint8_t B;
#define READ(a) (*(volatile const U *)(uintptr_t)(a))
extern U game_symbol(const char*);
extern B *get_fb(int,int,H*,H*);
extern void game_flush(void);
extern int card_ready(void);
extern int slot_present(unsigned);
extern int game_format(char *,unsigned,const char *,...);
extern void game_log(const char *);
#define BASE 0x9c4000u

#define BG 217116u
#define TITLE 26226u
#define ROW 13158u
#define ROWS (BG+12*TITLE)
static const char sym[]="*progress-process*";
static const char trace[]="PROGRESS frame=%u p=%lx pos=%u disp=%d/%d option=%d\n";
static U process(void){
    U ee=READ(0x6cac44); if(!ee)return 0;
    U slot=game_symbol(sym); if(slot<=0x1000 || slot>0x3fffffc || (slot&3))return 0;
    U p=READ(ee+slot);return p>0x1000 && p<0x3ffff00 && !(p&3) ? p : 0;
}
__attribute__((section(".entry_log"))) void pause_log(unsigned frame,unsigned held){
    (void)held;
    U p=process(),ee=READ(0x6cac44);
    if(!p||!ee)return;
    char b[112];p+=ee;
    game_format(b,sizeof b,trace,frame,(unsigned long)(p-ee),
                READ(p+120),READ(p+124),READ(p+132),READ(p+140));
    game_log(b);
}
static void block(B *f,U x,U y,U w,U h,U a){
    const B *s=(const B *)(uintptr_t)a;
    f+=x*720+3*(240-y-h);
    h*=3;
    for(U i=0;i<w;i++,f+=720,s+=h)for(U j=0;j<h;j++)f[j]=s[j];
}
static void row(B *f,U k,U y,U active,U width,U x){
    block(f,x,y,width,17,BASE+ROWS+(2*k+active)*ROW);
}
static void draw(B*fb,U p,U ee){
    U s=READ(p+124), n=READ(p+140), title;
    if(READ(p+120)>=4090||READ(p+128))return;
    U slots=(s==16||s==17);
    U yes=2;
    if(s==11||s==34){
        U st=game_symbol("*progress-state*");
        if(st<=0x1000||st>=0x3ffff00||(st&3))return;
        U ch=READ(ee+st+8);
        if(ch!=0x1000&&ch!=0x1008)return;
        yes=ch==0x1008;
        title=s==11?10:11;
    }else if(s<=3)title=s;
    else if(slots)title=s-12;
    else if(s==12||s==13)title=s-6;
    else if(s==20||s==21)title=s-12;
    else return;
    if(s==0||s==1||s==2){
        block(fb,37,9,326,222,BASE);
        block(fb,59,34,282,31,BASE+BG+title*TITLE);
        row(fb,18,105,0,258,71);
        row(fb,14,208,0,258,71);
        return;
    }
    block(fb,37,9,326,222,BASE);
    block(fb,59,34,282,31,BASE+BG+title*TITLE);
    if(yes<2){
        row(fb,s==11?21:22,81,0,258,71);
        row(fb,20,120,yes,100,88);
        row(fb,19,120,!yes,100,211);
    }else if(s==3){
        for(U i=0;i<7;i++)row(fb,i,74+i*17,n==i,258,71);
    }else if(slots){
        int ready=card_ready();
        for(U i=0;i<4;i++){
            U y=75+20*i;
            row(fb,i+7,y,n==i,150,71);
            row(fb,ready?(slot_present(i)?11:12):13,y,n==i,108,221);
        }
        row(fb,6,155,n==4,258,71);
    }else{
        row(fb,s<20?16:17,106,0,258,71);
        return;
    }
    row(fb,15,208,0,258,71);
}
__attribute__((section(".entry_flush"))) void present_pause(void){
    U ee=READ(0x6cac44);
    if(ee){
        U p=process(), info=READ(ee+0x1a30);
        if(p&&info>0x1000&&info<0x3ffff00&&!(info&3)&&
           READ(ee+info-4)==0x123730&&READ(ee+info)==0x2a50){
            /* Only the live game; the original title and intro path stay untouched. */
            U target=READ(ee+0x2110);
            if(target>0x1000&&target<0x3fffe00&&!(target&3)){
                U l=READ(ee+target+472);
                if(l>0x1000&&l<0x3ffff00&&!(l&3)&&READ(ee+l-4)==0x12acc0){
                    U stage=READ(ee+l),s=READ(ee+p+124);
                    if(stage&&stage!=0x3320&&stage!=0x38d8&&
                       ((s<=3)||(s>=11&&s<=13)||(s>=16&&s<=17)||(s>=20&&s<=21)||s==34)){
                        H w=0,h=0;
                        B* f=get_fb(0,0,&w,&h);
                        if(f&&((w==240&&h==400)||(w==400&&h==240)))draw(f,ee+p,ee);
                    }
                }
            }
        }
    }
    game_flush();
}
