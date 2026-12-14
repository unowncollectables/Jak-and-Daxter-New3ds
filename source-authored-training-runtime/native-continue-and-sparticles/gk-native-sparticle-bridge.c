/* The engine keeps allocating and freeing its original slots. This bridge
 * turns the authored scratchpad block into a native ARM loop over those slots.
 * Enable only alongside a qualified authored native launcher and draw path. */
#include "gklite.h"
#include "gk-native-sparticle-step.h"
#include <string.h>

extern const unsigned char __start__[];
extern void _fini(void);

typedef struct {
    uint32_t retire,relaunch_2d,relaunch_3d,orbit,time;
} GkSpBindings;
typedef struct {
    uint32_t system,proc;
    const GkSpBindings *functions;
} GkSpCall;

static GkSpBindings bindings;
static bool ready;

static bool ee_data(uint32_t p, uint32_t bytes) {
    return gk_ee_base&&p>=0x10000u&&!(p&3u)&&bytes<=GK_EE_SIZE&&p<=GK_EE_SIZE-bytes;
}

static uint32_t ee_word(uint32_t p) {
    uint32_t word; memcpy(&word,gk_ee_base+p,4); return word;
}

static const void *native_code(uint32_t off) {
    if(off==0u||off==GK_SYMTAB_OFF)return NULL;
    const uintptr_t target=(uintptr_t)gk_ee_base+(uintptr_t)off;
    const uintptr_t addr=target&~(uintptr_t)1u;
    if(addr<(uintptr_t)__start__||addr>=(uintptr_t)_fini||
       (!(target&1u)&&(target&3u)))return NULL;
    return (const void *)target;
}

static void stock_call(const GkSpCall *c,uint32_t off,uint32_t a,uint32_t b,uint32_t d) {
    const void *function=native_code(off);
    if(!function)return;
    const uint32_t args[8]={c->system,a,b,d,0,0,0,0};
    (void)gk_callv(function,gk_ee_base,c->proc,GK_SYMTAB_OFF,args);
}

static uint32_t ee_offset(const void *p) {
    return (uint32_t)((uintptr_t)p-(uintptr_t)gk_ee_base);
}

static void retire_particle(void *p,uint32_t slot,GkNativeSparticle *cpu,GkNativeSparticleSprite *s) {
    const GkSpCall *c=p; stock_call(c,c->functions->retire,slot,ee_offset(cpu),ee_offset(s));
}
static void relaunch_particle(void *p,uint32_t launcher,bool spatial,
                              GkNativeSparticle *cpu,GkNativeSparticleSprite *s) {
    const GkSpCall *c=p;
    const uint32_t f=spatial?c->functions->relaunch_3d:c->functions->relaunch_2d;
    stock_call(c,f,launcher,ee_offset(cpu),ee_offset(s));
}
static void run_callback(void *p,uint32_t off,GkNativeSparticle *cpu,GkNativeSparticleSprite *s) {
    stock_call(p,off,ee_offset(cpu),ee_offset(s),0);
}
static void orbit_particle(void *p,GkNativeSparticle *cpu,GkNativeSparticleSprite *s) {
    const GkSpCall *c=p;
    stock_call(c,c->functions->orbit,ee_offset(cpu),ee_offset(s),0);
}
static bool map_functions(void) {
    GkSpBindings b={
        .retire=gk_func_value("sp-free-particle"),
        .relaunch_2d=gk_func_value("sp-relaunch-particle-2d"),
        .relaunch_3d=gk_func_value("sp-relaunch-particle-3d"),
        .orbit=gk_func_value("sp-orbiter"),
        .time=gk_sym_value("*sp-frame-time*")
    };
    if(!ee_data(b.time,16)||!native_code(b.retire)||!native_code(b.relaunch_2d)||
       !native_code(b.relaunch_3d)||!native_code(b.orbit))return false;
    bindings=b;
    return true;
}

/* Input follows AAPCS, captured by gk-native-sparticle-wrap.s before C can
 * repurpose GOAL's r4/r5/r9. No host callback is run with stale GOAL self. */
uint32_t gk_native_sparticle_block(uint32_t system,uint32_t cpu,uint32_t sprite,uint32_t index,
                                  uint32_t count,uint32_t paused,uint32_t proc,uint32_t spatial) {
    enum { SPAD_DATA=16, MAX_STOCK_ROWS=(0x4000-SPAD_DATA)/(144+48+80) };
    if(count==0||count>MAX_STOCK_ROWS||!ee_data(system,48)||
       cpu!=GK_SCRATCH_OFF+SPAD_DATA||sprite!=cpu+count*144u||
       !ee_data(cpu,count*144u)||!ee_data(sprite,count*48u))return index;
    const uint32_t len0=ee_word(system+8),len1=ee_word(system+12);
    if(len0>65536u||len1>65536u||index>len0+len1||count>len0+len1-index)
        return index;
    /* A failed binding doesn't mutate the scratchpad and can be retried
     * once the source's boot forms have initialized the stock clock. */
    if(!ready){
        if(!map_functions())return index;
        ready=true;
    }
    const uint32_t ticks=ee_word(bindings.time)&255u;
    GkNativeSparticleFrame frame={.ticks=(uint8_t)ticks};
    memcpy(&frame.rate,gk_ee_base+bindings.time+4,4);
    memcpy(&frame.impulse,gk_ee_base+bindings.time+8,4);
    GkSpCall call={system,proc,&bindings};
    const GkNativeSparticleHooks hooks={&call,retire_particle,run_callback,relaunch_particle,orbit_particle};
    GkNativeSparticle *rows=(GkNativeSparticle *)(void *)(gk_ee_base+cpu);
    GkNativeSparticleSprite *sprites=(GkNativeSparticleSprite *)(void *)(gk_ee_base+sprite);
    for(uint32_t i=0;i<count;++i)
        gk_native_sparticle_step(&frame,spatial!=0,paused!=GK_SYMTAB_OFF,GK_SYMTAB_OFF,
                                 index+i,&rows[i],&sprites[i],&hooks);
    return index+count;
}
