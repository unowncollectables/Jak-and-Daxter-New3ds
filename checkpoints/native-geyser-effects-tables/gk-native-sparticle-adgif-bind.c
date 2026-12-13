#include "gklite.h"
#include "gk-native-sparticle-adgif.h"

extern const unsigned char __start__[];
extern void _fini(void);
extern uint32_t gk_native_sparticle_adgif_arm(uint32_t,uint32_t);
uint32_t gk_native_sparticle_adgif_arm_c(uint32_t dst,uint32_t material,uint32_t proc);
bool gk_install_native_sparticle_adgif(void);

typedef struct { uint32_t proc; const void *setup; } SpAdgifCall;
static const void *code_pointer(uint32_t off)
{
    if(!gk_ee_base||!off||off==GK_SYMTAB_OFF)return NULL;
    const uintptr_t entry=(uintptr_t)gk_ee_base+(uintptr_t)off;
    const uintptr_t addr=entry&~(uintptr_t)1u;
    if(addr<(uintptr_t)__start__||addr>=(uintptr_t)_fini||(!(entry&1u)&&(entry&3u)))
        return NULL;
    return (const void *)entry;
}
static bool stock(void *ctx,uint32_t dst,uint32_t material)
{
    const SpAdgifCall *call=ctx;
    const uint32_t args[8]={dst,material,0,0,0,0,0,0};
    (void)gk_callv(call->setup,gk_ee_base,call->proc,GK_SYMTAB_OFF,args);
    return true;
}
uint32_t gk_native_sparticle_adgif_arm_c(uint32_t dst,uint32_t material,uint32_t proc)
{
    const SpAdgifCall call={proc,code_pointer(gk_func_value("particle-setup-adgif"))};
    if(!call.setup)return GK_SYMTAB_OFF;
    const uint32_t cache=gk_sym_value("*particle-adgif-cache*");
    return gk_native_sp_adgif(gk_ee_base,GK_EE_SIZE,cache,dst,material,stock,(void *)&call)?
           dst:GK_SYMTAB_OFF;
}
bool gk_install_native_sparticle_adgif(void)
{
    if(!gk_ee_base||gk_sym_index("particle-adgif")<0||gk_func_value("particle-adgif")||
       !code_pointer(gk_func_value("particle-setup-adgif")))return false;
    const uint32_t cache=gk_sym_value("*particle-adgif-cache*");
    if(cache<0x10000u||cache>GK_EE_SIZE-GK_SP_ADGIF_CACHE_BYTES||(cache&3u))
        return false;
    const uint32_t arm=(uint32_t)((uintptr_t)gk_native_sparticle_adgif_arm-(uintptr_t)gk_ee_base);
    gk_set_sym_value("particle-adgif",arm);
    return gk_sym_value("particle-adgif")==arm;
}
