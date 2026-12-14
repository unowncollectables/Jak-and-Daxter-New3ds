/* Native arithmetic corresponding to stock sp-launch-particles-var blocks
 * 52–62; OpenGOAL v0.3.6 game/mips2c/jak1_functions/sparticle_launcher.cpp.
 * This does not spawn jobs, allocate slots or invent art or placement. */
#include "gk-native-sparticle-birth.h"
#include <math.h>
#include <string.h>

enum {
    SP_KILL_ALPHA=4, SP_READY=64, SP_AUX=256,
    SP_LEVEL0=1024, SP_LEVEL1=2048, SP_TINT=4096
};

static bool heap_contains(GkSpLaunchHeap heap,uint32_t obj) {
    return obj>=heap.first&&obj<heap.end;
}

bool gk_sp_birth_commit(GkNativeSparticle *row,GkNativeSparticleSprite *dst,
                        const GkNativeSparticleSprite *authored,GkSpBirthContext ctx) {
    if(!row||!dst||!authored||!ctx.launcher)return false;
    const bool aux=(row->flags&SP_AUX)!=0;
    const bool tint=(row->flags&(SP_TINT|SP_AUX))==SP_TINT;
    if(aux&&!ctx.original_aux_callback)return false;
    if(tint){
        if(!ctx.stock_mood_rgb)return false;
        for(unsigned i=0;i<3;++i)
            if(!isfinite(ctx.stock_mood_rgb[i]))return false;
    }
    GkNativeSparticleSprite staged=*authored;
    if(aux){
        row->callback=ctx.original_aux_callback;
        row->flags&=~(uint32_t)SP_KILL_ALPHA;
        staged.rgba[3]=row->fade[3]=0.f;
        int32_t raw;
        memcpy(&raw,&staged.rot_scale_y[0],sizeof raw);
        const int32_t layer=raw<3?3:raw>11?11:raw;
        memcpy(&staged.rot_scale_y[0],&layer,sizeof layer);
    }
    if(heap_contains(ctx.first_level,ctx.launcher))
        row->flags|=SP_LEVEL0;
    else if(heap_contains(ctx.second_level,ctx.launcher))
        row->flags|=SP_LEVEL1;
    if(tint){
        for(unsigned i=0;i<3;++i){
            staged.rgba[i]*=ctx.stock_mood_rgb[i];
            row->fade[i]*=ctx.stock_mood_rgb[i];
        }
    }
    row->key=ctx.original_control;
    memcpy(&row->cached_alpha,&staged.rgba[3],sizeof staged.rgba[3]);
    staged.rgba[3]=0.f;
    *dst=staged;
    row->flags|=SP_READY;
    return true;
}
