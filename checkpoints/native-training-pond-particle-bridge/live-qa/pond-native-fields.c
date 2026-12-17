#include "pond-native-fields.h"
#include "gklite.h"
#include <string.h>

_Static_assert(_Alignof(GkPondNativeFields)>=16,"native scratch vector alignment");
_Static_assert(offsetof(GkPondNativeFields,sprite)%16u==0,"stock sprite scratch alignment");
_Static_assert(offsetof(GkPondNativeFields,cpu)%16u==0,"stock CPU scratch alignment");

static bool in_ee(uint32_t p,uint32_t bytes)
{
    return p>=0x10000u&&!(p&3u)&&bytes<=GK_EE_SIZE&&p<=GK_EE_SIZE-bytes;
}

static uint32_t read_word(uint32_t p)
{
    uint32_t v=0;
    if(in_ee(p,4u))memcpy(&v,gk_ee_base+p,4);
    return v;
}

static uint32_t goal_offset(const void *p)
{
    return (uint32_t)((uintptr_t)p-(uintptr_t)gk_ee_base);
}

static const void *native_function(const char *s)
{
    const uint32_t a=gk_func_value(s);
    if(!a||a==GK_SYMTAB_OFF)return NULL;
    return (const void*)((uintptr_t)gk_ee_base+a);
}

/* Restrict to known authored field spec format with a bounded terminator.
 * Call only after live tracker/group membership and source fx data have
 * been proven. Allocation/admission/lifecycle belong to the caller. */
static bool validate(const uint32_t specs)
{
    unsigned previous=0;
    for(unsigned i=0;i<64u;++i){
        const uint32_t p=specs+16u*i;
        if(!in_ee(p,16))return false;
        const uint32_t lead=read_word(p);
        const unsigned field=lead&65535u,mode=lead>>16;
        if(field==67u)return previous>0;
        if(!field||field<=previous||field>66u||mode>6u)return false;
        if(mode==3u){
            if(field==8u||field==9u||field==22u||field==23u||field==52u||field==53u)return false;
            int32_t delta=(int32_t)read_word(p+4u);
            const unsigned first=field<8u?1u:field<22u?10u:field<52u?24u:54u;
            if(delta>=0||delta< -65||(int)field+delta<(int)first)return false;
        }
        previous=field;
    }
    return false;
}

bool pond_native_misc(uint32_t proc,uint32_t launcher,GkPondNativeFields *out,uint32_t *next)
{
    if(!out||!next||!in_ee(launcher,12u)||!in_ee(proc,112u))return false;
    const uint32_t specs=read_word(launcher+8u);
    const void *fn=native_function("sp-init-fields!");
    if(!fn||!validate(specs))return false;
    memset(out,0,sizeof *out);
    *next=gk_call5(fn,gk_ee_base,proc,GK_SYMTAB_OFF,goal_offset(out->misc),specs,0,8,GK_SYMTAB_OFF+8u);
    return in_ee(*next,16u);
}

bool pond_native_sprite_cpu(uint32_t proc,uint32_t next,GkPondNativeFields *out,bool world_plane)
{
    if(!out||!in_ee(next,16u)||!in_ee(proc,112u))return false;
    const void *init=native_function("sp-init-fields!");
    const void *adjust=native_function("sp-adjust-launch");
    const void *euler=world_plane?native_function("sp-euler-convert"):NULL;
    if(!init||!adjust||(world_plane&&!euler))return false;
    next=gk_call5(init,gk_ee_base,proc,GK_SYMTAB_OFF,goal_offset(out->sprite),next,9,22,GK_SYMTAB_OFF+8u);
    if(!in_ee(next,16u))return false;
    next=gk_call5(init,gk_ee_base,proc,GK_SYMTAB_OFF,goal_offset(out->cpu+3u),next,23,52,GK_SYMTAB_OFF+8u);
    if(!in_ee(next,16u))return false;
    if((read_word(next)&65535u)<64u)
        (void)gk_call3(adjust,gk_ee_base,proc,GK_SYMTAB_OFF,goal_offset(out->sprite),goal_offset(out->cpu),next);
    if(euler)(void)gk_call2(euler,gk_ee_base,proc,GK_SYMTAB_OFF,goal_offset(out->sprite),goal_offset(out->cpu));
    return true;
}

bool pond_native_relaunch(uint32_t proc,uint32_t system,uint32_t launcher,
                          GkPondNativeFields *data,bool world_plane)
{
    if(!data||!in_ee(proc,112u)||!in_ee(system,44u)||!in_ee(launcher,12u)||
       !validate(read_word(launcher+8u)))return false;
    const void *fn=native_function(world_plane?"sp-relaunch-particle-3d":"sp-relaunch-particle-2d");
    if(!fn)return false;
    (void)gk_call4(fn,gk_ee_base,proc,GK_SYMTAB_OFF,system,launcher,
                   goal_offset(data->cpu),goal_offset(data->sprite));
    return true;
}
