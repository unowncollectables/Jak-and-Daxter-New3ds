/* Jak 1 native scalar implementation of the sparticle scratchpad row step.
 * Primary algorithm reference: OpenGOAL jak-project game/mips2c/jak1_functions/
 * sparticle.cpp, v0.3.6. The arithmetic below is native to the 3DS port. */
#include "gk-native-sparticle-step.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

_Static_assert(sizeof(GkNativeSparticle)==144,"stock CPU row");
_Static_assert(offsetof(GkNativeSparticle,friction)==96,"stock CPU friction");
_Static_assert(offsetof(GkNativeSparticle,callback)==112,"stock CPU callback");
_Static_assert(offsetof(GkNativeSparticle,valid)==128,"stock CPU validity");
_Static_assert(sizeof(GkNativeSparticleSprite)==48,"stock sprite row");

enum {
    SP_KILL_NEGATIVE_SCALE=1, SP_KILL_BLACK=2, SP_KILL_ALPHA=4,
    SP_RESTORE_ALPHA=64, SP_ORBIT_2D=128, SP_SIMULATE_WHEN_PAUSED=8192
};

static uint32_t float_bits(float f) {
    uint32_t b; memcpy(&b,&f,sizeof b); return b;
}
static void restore_alpha(GkNativeSparticle *c,GkNativeSparticleSprite *s) {
    if(c->flags&SP_RESTORE_ALPHA){
        c->flags&=~(uint32_t)SP_RESTORE_ALPHA;
        memcpy(&s->rgba[3],&c->cached_alpha,sizeof(float));
    }
}
static float wrapped_angle(float a) {
    if(!isfinite(a))return 0.0f;
    const int32_t v=(int32_t)fmodf(truncf(a),65536.0f);
    const uint32_t n=(uint32_t)v&65535u;
    return (float)((int32_t)n-((n&32768u)?65536:0));
}
static void quat_mul(float a[4],const float b[4]) {
    const float x=a[0],y=a[1],z=a[2],w=a[3];
    a[0]=(x*b[3]+b[0]*w)+(y*b[2]-z*b[1]);
    a[1]=(y*b[3]+b[1]*w)+(z*b[0]-x*b[2]);
    a[2]=(z*b[3]+b[2]*w)+(x*b[1]-y*b[0]);
    a[3]=(((w*b[3]-z*b[2])-y*b[1])-x*b[0]);
}
static void rotate_spatial(GkNativeSparticleSprite *s,const GkNativeSparticle *c,unsigned ticks) {
    float q[4];
    memcpy(q,s->rot_scale_y,3*sizeof(float));
    q[3]=sqrtf(fabsf(((1.0f-q[2]*q[2])-q[1]*q[1])-q[0]*q[0]));
    if(ticks>=10)quat_mul(q,c->rotvelocity);
    quat_mul(q,c->rotvelocity);
    for(unsigned i=0;i<3;++i)s->rot_scale_y[i]=q[3]<0.0f?-q[i]:q[i];
}
static bool negative_float_word(float f) {
    return (float_bits(f)>>31)!=0;
}
static bool expired_by_flags(uint32_t flags,const GkNativeSparticleSprite *s,
                             const float numeric_scales[2]) {
    /* The EE test's color zero comparison deliberately excludes alpha. */
    if((flags&SP_KILL_BLACK)&&
       !(float_bits(s->rgba[0])|float_bits(s->rgba[1])|float_bits(s->rgba[2])))
        return true;
    if((flags&SP_KILL_ALPHA)&&
       (float_bits(s->rgba[3])==0u||negative_float_word(s->rgba[3])))
        return true;
    return (flags&SP_KILL_NEGATIVE_SCALE)&&
           (negative_float_word(numeric_scales[0])||negative_float_word(numeric_scales[1]));
}

void gk_native_sparticle_step(const GkNativeSparticleFrame *f,bool spatial,bool paused,
                              uint32_t false_symbol,uint32_t slot,GkNativeSparticle *c,
                              GkNativeSparticleSprite *s,const GkNativeSparticleHooks *hooks) {
    if(!f||!c||!s||!hooks||c->valid==false_symbol)return;
    if(c->timer==0)goto retire;
    if(paused&&!(c->flags&SP_SIMULATE_WHEN_PAUSED)){
        restore_alpha(c,s);
        return;
    }
    if(c->timer!=-1){
        const int64_t next=(int64_t)c->timer-f->ticks;
        c->timer=next>0?(int32_t)next:0;
    }
    restore_alpha(c,s);
    if(c->callback&&hooks->update)hooks->update(hooks->data,c->callback,c,s);
    if(c->next_launcher){
        int32_t signed_time; memcpy(&signed_time,&c->next_time,sizeof signed_time);
        const int64_t left=(int64_t)signed_time-f->ticks;
        c->next_time=(uint32_t)left;
        /* Stock 2D retires next-time at zero. 3D waits through zero. */
        if(hooks->relaunch&&(spatial?left<0:left<=0))
            hooks->relaunch(hooks->data,c->next_launcher,spatial,c,s);
    }
    const bool has_friction=float_bits(c->friction)!=0u;
    const float friction=has_friction?1.0f-c->friction*f->rate:1.0f;
    for(unsigned i=0;i<3;++i){
        float accelerated=c->velocity_scale_x[i]+c->acceleration[i]*f->impulse;
        c->velocity_scale_x[i]=has_friction?accelerated*friction:accelerated;
    }
    for(unsigned i=0;i<4;++i){
        s->pos_scale_x[i]+=c->velocity_scale_x[i]*f->rate;
        s->rgba[i]=fmaxf(0.0f,s->rgba[i]+c->fade[i]*f->rate);
    }
    s->rot_scale_y[3]+=c->rotation_scale_y[3]*f->rate;
    if(spatial)
        rotate_spatial(s,c,f->ticks);
    else {
        s->rot_scale_y[2]=wrapped_angle(s->rot_scale_y[2]+c->rotation_scale_y[2]*f->rate);
    }
    const float scales[]={s->pos_scale_x[3],s->rot_scale_y[3]};
    if(!spatial&&(c->flags&SP_ORBIT_2D)&&hooks->orbit)hooks->orbit(hooks->data,c,s);
    if(!expired_by_flags(c->flags,s,scales))return;
retire:
    if(hooks->retire)hooks->retire(hooks->data,slot,c,s);
}
