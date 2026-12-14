/* Synthetic ABI fixture for the no-fixed-address binder. No external assets. */
#include "gklite.h"
#include "foreground-cache.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

bool gk_bind_rope_foreground_cache(void);
static uint8_t memory[GK_EE_SIZE];
unsigned char *gk_ee_base=memory;
enum { TT=0x101000, CT=0x102000, PT=0x103000, RT=0x104000, MT=0x105000, ST=0x106000,
       A=0x201004, S=0x202004, P=0x203004, M=0x204004, V=0x205010,
       N=0x206004, T=0x207010, C=0x208004, NAME=0x213004, TMP=0x214010 };
static unsigned calls, fallback_calls;
static uint32_t word(uint32_t p) { uint32_t x; memcpy(&x,memory+p,4); return x; }
static void put(uint32_t p,uint32_t x) { memcpy(memory+p,&x,4); }
static uint32_t native_offset(const void *f) { return (uint32_t)((uintptr_t)f-(uintptr_t)memory); }
static void *native_addr(uint32_t off) { return (void *)(uintptr_t)((uint32_t)(uintptr_t)memory+off); }
static void stock_populate(void) {}
static void stock_foreign(void) {}
uint32_t gk_read_pp(void) { return A; }
uint32_t gk_type_offset(const char *n) {
    static const char *names[]={"type","collide-cache","collide-shape-prim-mesh",
                                 "ropebridge","collide-mesh","collide-shape"};
    uint32_t ty[]={TT,CT,PT,RT,MT,ST};
    for (unsigned i=0;i<6;++i) if(!strcmp(n,names[i]))return ty[i];
    return 0;
}
uint32_t gk_func_value(const char *name) {
    if(!strcmp(name,"(method populate-cache! collide-mesh)")) return native_offset((const void *)stock_populate);
    return 0;
}
uint32_t gk_kmalloc_common(uint32_t n) {
    assert(n==24*96+15);
    return TMP-4;
}
void gk_kfree_common(uint32_t o) { assert(o==TMP-4); }
uint32_t gk_call3(const void *fn,const void *ee,uint32_t pp,uint32_t tab,
                  uint32_t m,uint32_t dest,uint32_t world) {
    assert(fn==(const void*)stock_populate&&ee==memory&&pp==A&&tab==GK_SYMTAB_OFF);
    assert(m==M&&dest==TMP&&world==T);
    for(unsigned i=0;i<24;++i) {
        for(unsigned j=0;j<48;++j)memory[dest+96*i+j]=(uint8_t)(i*7+j);
        put(dest+96*i+60,832+(i&1)*8);
    }
    calls++;
    return GK_SYMTAB_OFF;
}
uint32_t gk_call2(const void *fn,const void *ee,uint32_t pp,uint32_t tab,
                  uint32_t a,uint32_t c) {
    assert(fn==(const void*)stock_foreign&&ee==memory&&pp==A&&tab==GK_SYMTAB_OFF&&a==P&&c==C);
    ++fallback_calls;
    return 0x1234;
}
int main(void) {
    typedef uint32_t (*native_method)(uint32_t,uint32_t);
    gk_type_obj *ty=(gk_type_obj *)(memory+PT);
    const uint32_t types[]={TT,CT,PT,RT,MT,ST};
    assert((uintptr_t)gk_ee_base<=UINT32_MAX);
    for(unsigned i=0;i<6;++i)put(types[i]-4,TT);
    for(unsigned i=12;i<=14;++i)ty->methods[i]=native_offset((const void*)stock_foreign);
    put(A-4,RT);put(A+108,S);put(A+112,N);put(A+180,NAME);
    put(NAME,13);memcpy(memory+NAME+4,"ropebridge-32",14);
    put(S-4,ST);put(S+136,A);put(S+156,P);
    put(P-4,PT);put(P,S);put(P+8,4);put(P+68,M);put(P+72,3);
    memset(memory+P+12,0x11,32);
    put(M-4,MT);put(M,UINT32_MAX-2u);put(M+4,24);put(M+8,20);put(M+12,V);
    put(N+28+4*32,T);put(T+60,0x3f800000);
    put(C-4,CT);
    assert(gk_bind_rope_foreground_cache()&&gk_bind_rope_foreground_cache());
    for(unsigned i=12;i<=14;++i) {
        native_method f=(native_method)native_addr(ty->methods[i]);
        assert(f(P,C)==GK_SYMTAB_OFF);
    }
    assert(calls==3&&word(C)==72&&word(C+4)==3&&word(C+FG_TRIS_OFFSET+48)==832);
    native_method f=(native_method)native_addr(ty->methods[12]);
    put(P+72,1);assert(f(P,C)==0x1234&&fallback_calls==1&&calls==3);
    put(P+72,3);put(T+60,0);assert(f(P,C)==0x1234&&fallback_calls==2&&calls==3);
    put(T+60,0x3f800000);put(T+20,0x7fc00000);
    assert(f(P,C)==0x1234&&fallback_calls==3&&calls==3);put(T+20,0);
    for(unsigned i=12;i<=14;++i)ty->methods[i]=native_offset((const void*)stock_foreign);
    assert(gk_bind_rope_foreground_cache()); /* fake same EE address after gk_init */
    put(T+60,0x3f800000);
    f=(native_method)native_addr(ty->methods[12]);
    assert(f(P,C)==GK_SYMTAB_OFF&&calls==4);
    puts("three methods, full tagged geometry, preserved fallback, and same-address new kernel passed");
}
