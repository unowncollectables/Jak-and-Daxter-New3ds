#include "gk-native-sparticle-style.h"
#include <math.h>
#include <string.h>

/* Last launch placement and shader setup before the authored initializer:
 * Jak 1 sp-launch-particles-var block 45, OpenGOAL v0.3.6
 * game/mips2c/jak1_functions/sparticle_launcher.cpp.
 * Rotate in original helpers before this; never translate scale (W). */
bool gk_sp_apply_launch_style(GkNativeSparticleSprite *sprite,const float origin[3],
                              uint32_t flags,uint32_t material,
                              uint8_t packet[GK_SP_ADGIF_BYTES],
                              GkSpResolveAdgif resolve,void *lookup)
{
    if(!sprite||!origin||!packet||!material||!resolve)return false;
    float xyz[3];
    for(unsigned i=0;i<3;++i)
    {
        xyz[i]=sprite->pos_scale_x[i]+origin[i];
        if(!isfinite(xyz[i]))return false;
    }
    uint8_t next[GK_SP_ADGIF_BYTES]={0};
    if(!resolve(lookup,material,next))return false;
    const uint8_t blend=flags&8?72:flags&16?66:flags&32?134:0;
    if(blend){
        next[64]=blend;
        memset(next+65,0,3);  /* EE sw writes all four low bytes. */
    }
    if(flags&512){
        const uint8_t tex_override[8]={0xc0,0x01,0x00,0x01,0,0,0,0};
        memcpy(next+48,tex_override,sizeof tex_override);
    }
    memcpy(packet,next,sizeof next);
    memcpy(sprite->pos_scale_x,xyz,sizeof xyz);
    return true;
}
