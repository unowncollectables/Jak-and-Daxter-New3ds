/* Synthetic fixture for real constructor ABI, ordering and atomic acceptance. */
#include "gklite.h"
#include "gk-native-boundaries.h"
#include <stdio.h>
#include <string.h>
#include <assert.h>

static unsigned char ee[GK_EE_SIZE];
unsigned char *gk_ee_base=ee;
enum { TT=0x102000, LT=0x104000, ST=0x106000, STR=0x401004, PLAYER=0x700004,
       LC=0x1010, GL=0x1018, TC=0x1020, BRD=0x1028, DISP=0x1030 };
static unsigned constructors,calls;
static unsigned inject_failure;
static uint32_t word(uint32_t o) { uint32_t x;memcpy(&x,ee+o,4);return x; }
static void put(uint32_t o,uint32_t x) {memcpy(ee+o,&x,4);}
static float flt(uint32_t o) {float x;memcpy(&x,ee+o,4); return x;}
static uint32_t offset(const void *p) {return(uint32_t)((uintptr_t)p-(uintptr_t)ee);}
static void ctor(void) {}
static void tick(void) {}

int gk_sym_index(const char *name) {
    static const char *names[]={"*load-boundary-list*","global","*target*","beach","display"};
    for(unsigned i=0;i<5;++i)if(!strcmp(name,names[i]))return (int)i;
    return -1;
}
uint32_t gk_type_offset(const char *name) {
    if(!strcmp(name,"type"))return TT;
    if(!strcmp(name,"load-boundary"))return LT;
    if(!strcmp(name,"string"))return ST;
    return 0;
}
uint32_t gk_func_value(const char *name) {
    if(!strcmp(name,"(method new load-boundary)"))return offset((const void*)ctor);
    if(!strcmp(name,"render-boundaries"))return offset((const void*)tick);
    return 0;
}
uint32_t gk_call5(const void *fn,const void *e,uint32_t pp,uint32_t tab,
                  uint32_t alloc,uint32_t ty,uint32_t num,uint32_t closed,uint32_t link) {
    assert(fn==(const void*)ctor&&e==ee&&!pp&&tab==GK_SYMTAB_OFF);
    assert(alloc==GL&&ty==LT&&num>=2&&num<=4&&closed==GK_SYMTAB_OFF&&link==GK_SYMTAB_OFF);
    constructors++;
    if(inject_failure&&constructors==inject_failure)return 0;
    uint32_t o=0x290004u+constructors*0x200u;
    put(o-4,LT);
    put(o,num);
    put(o+16,GK_SYMTAB_OFF);
    return o;
}
uint32_t gk_call1(const void *fn,const void *e,uint32_t pp,uint32_t tab,uint32_t a) {
    assert(fn==(const void*)tick&&e==ee&&pp==PLAYER&&tab==GK_SYMTAB_OFF&&a==GK_SYMTAB_OFF);
    ++calls;
    return GK_SYMTAB_OFF;
}
int main(void) {
    typedef JAKBoundaryPoint Point;
    const Point one[]={{11,12},{21,22},{31,32},{41,42}};
    const Point two[]={{-11,-12},{-21,-22}};
    const JAKBoundaryCommand display={3,{BRD,DISP}}, check={6,{STR,GK_SYMTAB_OFF}},
         absent={0,{GK_SYMTAB_OFF,GK_SYMTAB_OFF}};
    const JAKBoundaryRecord expected[]={{2,4,200,-200,display,absent,one},
                                       {0,2,-250,200,check,absent,two}};
    JAKBoundaryRecord bad[2];
    put(LT-4,TT);put(LT+16,offset((const void*)ctor));
    put(LC,GK_SYMTAB_OFF);put(TC,PLAYER);
    put(STR-4,ST);put(STR,3);memcpy(ee+STR+4,"row",4);
    assert(!gk_native_boundaries_tick(PLAYER));
    memcpy(bad,expected,sizeof(bad));bad[1].forward.argument[0]=0;
    assert(!gk_install_native_boundaries(bad,2)&&constructors==0&&word(LC)==GK_SYMTAB_OFF);
    inject_failure=2;
    assert(!gk_install_native_boundaries(expected,2)&&constructors==2&&word(LC)==GK_SYMTAB_OFF);
    inject_failure=0;
    assert(gk_install_native_boundaries(expected,2)&&constructors==4);
    uint32_t a=word(LC), b=word(a+16);
    assert(a==0x290004u+4*0x200u&&b==0x290004u+3*0x200u);
    assert((word(a)&0xffffu)==4&&ee[a+2]==2&&word(a+20)==3&&word(a+24)==BRD);
    assert(flt(a+4)==200&&flt(a+8)==-200&&flt(a+60)==11&&flt(a+68)==12);
    assert(flt(a+60+3*16)==41&&flt(a+68+3*16)==42);
    assert(flt(b+4)==-250&&flt(b+8)==200&&word(b+16)==GK_SYMTAB_OFF&&word(b+20)==6&&word(b+24)==STR);
    assert(!gk_install_native_boundaries(expected,2)&&constructors==4);
    assert(!gk_native_boundaries_tick(PLAYER+4)&&calls==0);
    assert(gk_native_boundaries_tick(PLAYER)&&calls==1);
    puts("verified native constructor contract, authored order, atomic list, and live-target tick guard");
}
