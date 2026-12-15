#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <assert.h>
#include <stdarg.h>
#include <string.h>
enum {CT=0x11000,ET=0x11400,MT=0x11800,PT=0x11c00,LT=0x12000,P=0x12400,E=0x12800,L=0x13000,V=0x13400};
static uint32_t vm[0x20000/4];
static void wr(uint32_t p,uint32_t v){vm[p/4]=v;}
static uint32_t source_actor_word(uint32_t p){return p<sizeof vm&&!(p&3u)?vm[p/4]:0;}
static bool source_actor_span(uint32_t p, size_t n){return p>=0x10000&&p<=sizeof vm-n;}
static uint32_t gk_type_offset(const char*s){
    return !strcmp(s,"crate")?CT:!strcmp(s,"entity-actor")?ET:!strcmp(s,"type")?MT:!strcmp(s,"process")?PT:!strcmp(s,"level")?LT:0u;
}
static bool type_is_a(uint32_t x,uint32_t y){return x==CT&&y==PT;}
static uint32_t gk_func_value(const char*s){return !strcmp(s,"(method init-from-entity! crate)")?0x16000u:0u;}
static int gk_sym_index(const char*s){return !strcmp(s,"training")?3:!strcmp(s,"active")?4:-1;}
static uint32_t sym_cell_off(int i){return 0x1000u+(uint32_t)i*8u;}
#include "native-training-crate-birth-guard.inc"
int main(void){
    wr(CT-4,MT);wr(P-4,CT);wr(E-4,ET);wr(E+52,CT);wr(CT+60,0x16000u);
    wr(E+20,L);wr(L+16,V);wr(E+44,17623);wr(L+60,17623);wr(L+8,E);
    wr(V-4,LT);wr(V,sym_cell_off(3));wr(V+16,sym_cell_off(4));
    assert(source_training_crate_init_is_native(CT,P,E));
    wr(V+16,0);assert(!source_training_crate_init_is_native(CT,P,E));wr(V+16,sym_cell_off(4));
    wr(CT+60,0x16400u);assert(!source_training_crate_init_is_native(CT,P,E));wr(CT+60,0x16000u);
    wr(P-4,PT);assert(!source_training_crate_init_is_native(CT,P,E));wr(P-4,CT);
    wr(L+60,17625);assert(!source_training_crate_init_is_native(CT,P,E));wr(L+60,17623);
    wr(L+8,0);assert(!source_training_crate_init_is_native(CT,P,E));wr(L+8,E);
    assert(!source_training_crate_init_is_native(CT,2,E));
    assert(!source_training_crate_init_is_native(MT,P,E));
    assert(source_training_crate_init_is_native(CT,P,E));
    puts("PASS authored Training crate exact native initializer; inactive or mismatched entities rejected");
}
