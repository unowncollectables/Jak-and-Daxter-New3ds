#include <3ds.h>
#include "gk-native-cpad.h"
#include "gklite.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

static unsigned char memory[GK_EE_SIZE];
unsigned char *gk_ee_base=memory;
static uint32_t value, exists, buttons;
static circlePosition position;
enum {ST=0x102000, HT=0x104000, PT=0x106000, LT=0x108000,
      L=0x160004, H=0x161004, P=0x162004, H0=0x163004};
static uint32_t word(uint32_t o){uint32_t x;memcpy(&x,memory+o,4);return x;}
static void put(uint32_t o,uint32_t x){memcpy(memory+o,&x,4);}
static float flt(uint32_t o){float x;memcpy(&x,memory+o,4);return x;}
u32 hidKeysHeld(void){return buttons;}
void hidCircleRead(circlePosition *r){*r=position;}
int gk_sym_index(const char *s){return !strcmp(s,"service-cpads")?1:-1;}
uint32_t gk_sym_value(const char *n) {
    if(!strcmp(n,"service-cpads"))return value;
    if(!strcmp(n,"*cpad-list*"))return L;
    if(!strcmp(n,"*cpad-history-list*"))return H;
    return 0;
}
void gk_set_sym_value(const char *n,uint32_t v) {assert(!strcmp(n,"service-cpads"));value=v;}
uint32_t gk_func_value(const char *n){return !strcmp(n,"service-cpads")?exists:0;}
uint32_t gk_type_offset(const char *n){
    if(!strcmp(n,"cpad-list"))return LT;
    if(!strcmp(n,"cpad-history-list"))return ST;
    if(!strcmp(n,"cpad-info"))return PT;
    if(!strcmp(n,"cpad-history"))return HT;
    return 0;
}
int main(void) {
    assert((uintptr_t)memory<=UINT32_MAX);
    put(L-4,LT);put(L,1);put(L+4,P);put(P-4,PT);
    put(H-4,ST);put(H,1);put(H+4,H0);put(H0-4,HT);
    exists=1;
    assert(!gk_install_native_cpad()&&!value);
    exists=0;
    assert(gk_install_native_cpad());
    uint32_t (*s)(void)=(void *)(uintptr_t)((uint32_t)(uintptr_t)memory+value);
    assert(s()==L&&word(P+40)==0&&word(P+56)==0&&flt(P+72)==0.f);
    buttons=KEY_START|KEY_A;position.dx=156;
    assert(s()==L&&word(P+40)==0x4008&&word(P+56)==0x4008&&word(H0+60)==0x4008);
    assert(memory[P+1]==0x79&&memory[P+6]==255&&flt(P+72)>.98f);
    assert(s()==L&&word(P+40)==0x4008&&word(P+56)==0&&word(P+60)==0x4008);
    buttons=0;position.dx=0;
    assert(s()==L&&word(P+40)==0&&word(P+44)==0x4008&&flt(P+72)==0.f);
    position.dx=156;position.dy=0;
    assert(s()==L&&fabsf(flt(P+68)+16466.f)<100.f&&flt(P+72)>.98f);
    position.dx=-156;
    assert(s()==L&&fabsf(flt(P+68)-16466.f)<100.f);
    position.dx=0;position.dy=156;
    assert(s()==L&&fabsf(flt(P+68))<1.f&&flt(P+72)>.98f);
    position.dy=-156;
    assert(s()==L&&fabsf(fabsf(flt(P+68))-32768.f)<1.f);
    position.dx=8;position.dy=0;
    assert(s()==L&&flt(P+72)==0.f&&flt(P+68)==0.f);
    buttons=KEY_A;put(P-4,0);
    assert(s()==L&&word(P+40)==0);
    puts("native-input fallback, direction, rising edge, release, history and wrong-type guard passed");
}
