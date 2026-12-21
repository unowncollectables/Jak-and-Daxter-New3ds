/* Real 3DS HID to GOAL cpad service for source baselines with a missing
 * service-cpads. No title state, target location, or save overrides. */
#include "gk-native-cpad.h"
#include "gklite.h"
#include <3ds.h>
#include <math.h>
#include <string.h>

enum { ABS=40, SHADOW=52, REL=56, DIR=68, SPEED=72, HREL=60 };
static uint32_t info_type,list_type,history_type,history_list_type;
static bool camera_irrst;
static circlePosition camera_nub;

void gk_native_camera_input_init(void)
{
    bool is_new = false;
    if(!camera_irrst && R_SUCCEEDED(APT_CheckNew3DS(&is_new)) && is_new)
        camera_irrst=R_SUCCEEDED(irrstInit());
}

void gk_native_camera_input_scan(void)
{
    camera_nub=(circlePosition){0,0};
    if(camera_irrst){
        irrstScanInput();
        irrstCstickRead(&camera_nub);
    }
}

void gk_native_camera_input_exit(void)
{
    if(camera_irrst)irrstExit();
    camera_irrst=false;
    camera_nub=(circlePosition){0,0};
}

/* Same New 3DS nub dead zone and signed-square radial curve as the
 * proven original 3DS walk selector. Sample the same pair for each consumer. */
void gk_native_camera_input(float *x,float *y)
{
    const float dx=(float)camera_nub.dx,dy=(float)camera_nub.dy;
    const float mag=sqrtf(dx*dx+dy*dy);
    *x=*y=0.f;
    if(mag>28.f){
        const float n=fminf((mag-28.f)/(156.f-28.f),1.f),s=n*n/mag;
        *x=dx*s;*y=dy*s;
    }
}
static uint32_t read32(uint32_t p) {
    uint32_t x;
    memcpy(&x,gk_ee_base+p,4);
    return x;
}
static void write32(uint32_t p,uint32_t x) {memcpy(gk_ee_base+p,&x,4);}
static void f32(uint32_t p,float x) {memcpy(gk_ee_base+p,&x,4);}
static bool object(uint32_t p,unsigned n,uint32_t type) {
    return p>=0x10000u && (p&3u)==0 && n<=GK_EE_SIZE &&
           p<=GK_EE_SIZE-n && type && read32(p-4)==type;
}
static uint16_t translate(u32 k) {
    static const struct { u32 handheld; uint16_t goal; } pairs[]={
        {KEY_SELECT,1u<<0},{KEY_START,1u<<3},
        {KEY_DUP,1u<<4},{KEY_DRIGHT,1u<<5},{KEY_DDOWN,1u<<6},{KEY_DLEFT,1u<<7},
        {KEY_ZL,1u<<8},{KEY_ZR,1u<<9},{KEY_L,1u<<10},{KEY_R,1u<<11},
        {KEY_X,1u<<12},{KEY_B,1u<<13},{KEY_A,1u<<14},{KEY_Y,1u<<15}
    };
    uint16_t q=0;
    for(unsigned i=0;i<sizeof(pairs)/sizeof(*pairs);++i)
        if(k&pairs[i].handheld)q|=pairs[i].goal;
    return q;
}
static uint8_t axis(int x) {
    if (x>127)x=127;
    if (x<-128)x=-128;
    return (uint8_t)(128+x);
}
static uint32_t native_service(void) {
    uint32_t l=gk_sym_value("*cpad-list*"), hs=gk_sym_value("*cpad-history-list*");
    if(!object(l,20,list_type)||read32(l)>4)return GK_SYMTAB_OFF;
    if(!object(hs,20,history_list_type)||read32(hs)>4)hs=0;
    u32 held=hidKeysHeld();
    circlePosition pos;
    hidCircleRead(&pos);
    const uint16_t down=translate(held);
    const uint8_t ax=axis((int)pos.dx*128/156), ay=axis(-(int)pos.dy*128/156);
    float cx,cy;
    gk_native_camera_input(&cx,&cy);
    const uint8_t rx=axis((int)(cx*128.f)),ry=axis((int)(-cy*128.f));
    static const unsigned pressure_map[]={5,7,4,6,12,13,14,15,10,11,8,9};
    for(unsigned n=0;n<read32(l);++n) {
        uint32_t q=read32(l+4+n*4);
        if(!object(q,76,info_type))continue;
        uint32_t h=(hs&&n<read32(hs))?read32(hs+4+n*4):0;
        uint32_t mask=n==0?down:0;
        uint32_t was=read32(q+SHADOW);
        uint32_t rel=mask&~was;
        unsigned char *p=gk_ee_base+q;
        const uint16_t raw=(uint16_t)mask;
        p[0]=n==0?0:128;p[1]=n==0?0x79:0;
        memcpy(p+2,&raw,2);
        p[4]=n==0?rx:128;p[5]=n==0?ry:128;
        p[6]=n==0?ax:128;p[7]=n==0?ay:128;
        for(unsigned i=0;i<12;++i)p[8+i]=(mask&(1u<<pressure_map[i]))?255:0;
        write32(q+ABS+8,read32(q+ABS+4));
        write32(q+ABS+4,was);
        write32(q+ABS,mask);
        write32(q+SHADOW,mask);
        write32(q+REL+8,read32(q+REL+4));
        write32(q+REL+4,read32(q+REL));
        write32(q+REL,rel);
        if(object(h,120,history_type)) {
            for(unsigned i=14;i>1;--i) {
                write32(h+4*i,read32(h+4*(i-1)));
                write32(h+HREL+4*i,read32(h+HREL+4*(i-1)));
            }
            write32(h+4,was); write32(h,mask);
            write32(h+HREL+4,read32(h+HREL));
            write32(h+HREL,rel);
        }
        if(n==0) {
            float x=((float)ax-128.f)/128.f,y=(127.f-(float)ay)/128.f;
            float speed=fminf(sqrtf(x*x+y*y),1.f);
            /* GOAL sin/cos and the target control consume 65536 units per
               turn, not radians. Preserve the original stick dead zone. */
            float heading=speed>=0.30f?atan2f(-x,y)*10430.37835f:0.f;
            f32(q+DIR,heading);
            f32(q+SPEED,speed>=0.30f?speed:0.f);
        } else { f32(q+DIR,0.f); f32(q+SPEED,0.f); }
    }
    return l;
}
bool gk_install_native_cpad(void) {
    if(!gk_ee_base||gk_sym_index("service-cpads")<0||gk_func_value("service-cpads"))return false;
    info_type=gk_type_offset("cpad-info");
    list_type=gk_type_offset("cpad-list");
    history_type=gk_type_offset("cpad-history");
    history_list_type=gk_type_offset("cpad-history-list");
    if(!info_type||!list_type||!history_type||!history_list_type)return false;
    uint32_t f=(uint32_t)((uintptr_t)native_service-(uintptr_t)gk_ee_base);
    gk_set_sym_value("service-cpads",f);
    return gk_sym_value("service-cpads")==f;
}
