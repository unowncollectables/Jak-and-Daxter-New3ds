#include "gklite.h"
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum { LEGACY = 0x48000u, OTHER = 0x4a000u, META = 0x10400u, PD = 0x11400u,
       TARGET = 0x12400u, CRATE = 0x13400u, BUZZER_CRATE = 0x14400u,
       WARP_SWITCH = 0x15400u, FUEL_CELL = 0x16400u, UNRELATED = 0x17400u };
static const struct Type { const char *name; uint32_t offset; } types[] = {
    {"type",META}, {"process-drawable",PD}, {"target",TARGET}, {"crate",CRATE},
    {"crate-buzzer",BUZZER_CRATE}, {"warp-gate-switch",WARP_SWITCH},
    {"fuel-cell",FUEL_CELL}, {"money",UNRELATED}, {"draw-control",0x18400u},
    {"cspace-array",0x19400u}, {"joint-control",0x1a400u}, {"art-joint-anim",0x1b400u},
};
static _Alignas(16) unsigned char memory[0x20000];
unsigned char *gk_ee_base=memory;
static uint32_t has_original_override;
bool gk_install_native_world_joints(void);
void gk_world_joint_dispatch_arm(void) {}
uint32_t gk_type_offset(const char *name) {
    for(size_t i=0;i<sizeof(types)/sizeof(types[0]);++i)
        if(!strcmp(name,types[i].name))return types[i].offset;
    return 0;
}
uint32_t gk_func_value(const char *name) {
    if(!strcmp(name,"(method do-joint-math! process-drawable)"))
        return has_original_override;
    return 0x45000u;
}
static void poke(uint32_t a,uint32_t d){memcpy(memory+a,&d,4);}
static uint32_t peek(uint32_t a){uint32_t x;memcpy(&x,memory+a,4);return x;}
static void reset(void) {
    memset(memory,0,sizeof memory);has_original_override=0;
    for(size_t i=0;i<sizeof(types)/sizeof(types[0]);++i){
        poke(types[i].offset-4u,META); poke(types[i].offset+84u,LEGACY);
    }
}
int main(int argc,char**argv) {
    const bool old=argc==2&&!strcmp(argv[1],"old");
    const uint32_t entry=(uint32_t)((uintptr_t)gk_world_joint_dispatch_arm-(uintptr_t)memory);
    assert(entry!=LEGACY&&entry!=OTHER);
    reset();
    assert(gk_install_native_world_joints());
    assert(peek(TARGET+84u)==entry&&peek(CRATE+84u)==entry&&
           peek(BUZZER_CRATE+84u)==entry&&peek(WARP_SWITCH+84u)==entry);
    assert(peek(FUEL_CELL+84u)==(old?LEGACY:entry));
    assert(peek(UNRELATED+84u)==LEGACY&&peek(PD+84u)==LEGACY);
    assert(gk_install_native_world_joints());
    assert(peek(FUEL_CELL+84u)==(old?LEGACY:entry));
    reset();poke(FUEL_CELL+84u,OTHER);
    assert(gk_install_native_world_joints());assert(peek(FUEL_CELL+84u)==OTHER);
    reset();poke(FUEL_CELL-4u,OTHER);
    assert(gk_install_native_world_joints());assert(peek(FUEL_CELL+84u)==LEGACY);
    reset();has_original_override=OTHER;
    assert(!gk_install_native_world_joints());
    assert(peek(FUEL_CELL+84u)==LEGACY&&peek(TARGET+84u)==LEGACY);
    puts(old?"Baseline: original Cell did not receive joint publication":"Candidate: exact Cell type added; inherited and invalid-method guards passed");
}
