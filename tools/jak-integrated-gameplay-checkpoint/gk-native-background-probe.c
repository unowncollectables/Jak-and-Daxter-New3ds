#include "background-y-probe.h"
#include "foreground-cache.h"
#include "gklite.h"
#include <string.h>

enum { BG_Y_METHOD=30, Y_WORK_SIZE=48, Y_RESULT_SIZE=84 };
static unsigned long calls,hits;
static const uint8_t *arena;
static uint32_t cache_type, saved;

static bool bounded(uint32_t p,size_t n) {
    return gk_ee_base&&!(p&3u)&&p>=0x10000&&n<=GK_EE_SIZE&&p<=GK_EE_SIZE-n;
}
static uint8_t *temp_pointer(uint32_t p,size_t n,uintptr_t stack_here) {
    if(p&3u)return NULL;
    const uintptr_t ptr=(uint32_t)((uintptr_t)gk_ee_base+p);
    /* GOAL can put the caller-owned work and result on its ARM stack.
       If that stack is outside the arena contract, accept only nearby
       live caller frames. Never treat an arbitrary EE offset as memory. */
    if(bounded(p,n)||(ptr>=stack_here&&ptr-stack_here<32768u&&n<=32768u-(ptr-stack_here)))
        return (uint8_t *)ptr;
    return NULL;
}
static uint32_t word(uint32_t p) {
    uint32_t value; memcpy(&value,gk_ee_base+p,4);return value;
}
static uint16_t half(uint32_t p) {
    uint16_t value; memcpy(&value,gk_ee_base+p,2);return value;
}

/* Uses the original cache and publishes to the original GOAL result object.
   No change to cast vectors, motion, floor position or camera. */
uint32_t gk_background_y_arm(uint32_t cache,uint32_t work,uint32_t prim) {
    uint8_t stack_anchor;
    if(arena!=gk_ee_base||!bounded(cache,FG_MIN_SIZE)||word(cache-4)!=cache_type||
       !bounded(prim,FG_PRIM_BYTES))return 0;
    uint8_t *workp=temp_pointer(work,Y_WORK_SIZE,(uintptr_t)&stack_anchor);
    if(!workp)return 0;
    unsigned count=word(cache), num_prims=word(cache+4);
    uint32_t prim0=cache+FG_CACHE_HEAD;
    if(count>FG_MAX_TRIS||num_prims>FG_MAX_PRIMS||prim<prim0||
       prim>=prim0+num_prims*FG_PRIM_BYTES||(prim-prim0)%FG_PRIM_BYTES)return 0;
    unsigned first=half(prim+40), n=half(prim+42);
    uint32_t result, ignore;
    memcpy(&result,workp+8,4);memcpy(&ignore,workp+4,4);
    uint8_t *resultp=temp_pointer(result,Y_RESULT_SIZE,(uintptr_t)&stack_anchor);
    if(first>count||n>count-first||!n||!resultp)return 0;
    float start[4], move[4];
    JakBackgroundHit hit={0};
    memcpy(&hit.u,workp,4);
    memcpy(start,workp+16,16);
    memcpy(move,workp+32,16);
    JakBackgroundFace best;
    bool changed=false;
    for(unsigned i=first;i<first+n;++i) {
        uint32_t tri=cache+FG_TRIS_OFFSET+i*FG_TRI_BYTES;
        JakBackgroundFace face;
        memcpy(face.v,gk_ee_base+tri,48);
        face.surface=word(tri+48);
        if(jak_background_y_probe(&face,start,move,ignore,&hit)) {
            best=face;
            changed=true;
        }
    }
    ++calls;
    if(changed) {
        memcpy(workp,&hit.u,4);
        memcpy(resultp,best.v,48);
        memcpy(resultp+48,hit.intersect,16);
        memcpy(resultp+64,hit.normal,16);
        memcpy(resultp+80,&best.surface,4);
        ++hits;
    }
    if(calls<=5||calls%300u==0)gk_logf("BG Y queries=%lu hits=%lu faces=%u",calls,hits,n);
    return 0;
}
bool gk_install_native_background_y(void) {
    const uint32_t off=gk_type_offset("collide-cache"), type=gk_type_offset("type");
    if(!bounded(off,sizeof(gk_type_obj))||!type||word(off-4)!=type)return false;
    gk_type_obj *t=(gk_type_obj *)(gk_ee_base+off);
    uint32_t replacement=(uint32_t)((uintptr_t)gk_background_y_arm-(uintptr_t)gk_ee_base);
    if(t->methods[BG_Y_METHOD]==replacement)return saved==replacement;
    t->methods[BG_Y_METHOD]=replacement;
    arena=gk_ee_base;cache_type=off;saved=replacement;calls=hits=0;
    return true;
}
