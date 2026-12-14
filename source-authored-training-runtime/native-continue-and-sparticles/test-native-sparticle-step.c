#include "gk-native-sparticle-step.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static const uint32_t nil=4096;
typedef struct { unsigned retired,called,born,orbited,order; } Trace;
static void retire(void *env,uint32_t slot,GkNativeSparticle *c,GkNativeSparticleSprite *s) {
    Trace *t=env; assert(slot==123);
    ++t->retired; c->valid=nil; s->rgba[3]=0.0f;
}
static void update(void *env,uint32_t cb,GkNativeSparticle *c,GkNativeSparticleSprite *s) {
    Trace *t=env; assert(cb==42); assert(c->timer==2); assert(s->rgba[3]==9);
    ++t->called; t->order=1; c->velocity_scale_x[0]=4;
}
static void relaunch(void *env,uint32_t launcher,bool spatial,GkNativeSparticle *c,GkNativeSparticleSprite *s) {
    Trace *t=env; (void)s;
    assert(launcher==760&&t->order==1);
    assert(c->next_time==(spatial?UINT32_MAX:0u));
    t->order=2; ++t->born;
}
static void orbit(void *env,GkNativeSparticle *c,GkNativeSparticleSprite *s) {
    Trace *t=env; (void)c; (void)s;
    assert(t->order==2);
    t->order=3; ++t->orbited;
}
static uint32_t word(float f) { uint32_t b; memcpy(&b,&f,4); return b; }
static GkNativeSparticle cpu(uint32_t valid,int32_t timer) {
    GkNativeSparticle c={.valid=valid,.timer=timer,.rotvelocity={0,0,0,1}};
    return c;
}
static GkNativeSparticleSprite sprite(void) {
    return (GkNativeSparticleSprite){.rgba={1,1,1,1},.pos_scale_x={0,0,0,2},.rot_scale_y={0,0,0,2}};
}
static void eq(float a,float b) { assert(fabsf(a-b)<0.00002f); }

int main(void) {
    const GkNativeSparticleFrame frame={.ticks=5,.rate=5,.impulse=1};
    Trace t={0};
    const GkNativeSparticleHooks h={&t,retire,update,relaunch,orbit};
    GkNativeSparticle c=cpu(nil,9); GkNativeSparticleSprite s=sprite();
    gk_native_sparticle_step(&frame,false,false,nil,123,&c,&s,&h);
    assert(c.timer==9&&!t.retired);
    c=cpu(4104,7); c.flags=64u; c.cached_alpha=word(9.0f); c.callback=42;
    gk_native_sparticle_step(&frame,false,true,nil,123,&c,&s,&h);
    assert(c.timer==7&&c.flags==0&&s.rgba[3]==9&&!t.called);
    c.flags=8192u|128u; c.next_launcher=760; c.next_time=5;
    c.friction=0.1f; c.acceleration[0]=2; c.velocity_scale_x[3]=1;
    c.rotation_scale_y[2]=0.95f; c.rotation_scale_y[3]=2;
    s.rot_scale_y[2]=32767.6f;
    c.fade[0]=-2;
    gk_native_sparticle_step(&frame,false,true,nil,123,&c,&s,&h);
    assert(c.timer==2&&t.called==1&&t.born==1&&t.orbited==1&&t.order==3);
    eq(c.velocity_scale_x[0],3); eq(s.pos_scale_x[0],15);
    eq(s.pos_scale_x[3],7); eq(s.rot_scale_y[3],12); eq(s.rot_scale_y[2],-32764);
    eq(s.rgba[0],0);

    c=cpu(4104,7); c.callback=42; c.next_launcher=760; c.next_time=5;
    s=sprite(); s.rgba[3]=9;
    t.order=0;
    gk_native_sparticle_step(&frame,true,false,nil,123,&c,&s,&h);
    assert(c.next_time==0&&t.born==1);
    c.timer=7; t.order=0;
    const GkNativeSparticleFrame one={.ticks=1,.rate=1,.impulse=1};
    // The authored next-launcher test is separate from the update timer.
    c.timer=3;
    gk_native_sparticle_step(&one,true,false,nil,123,&c,&s,&h);
    assert(c.next_time==UINT32_MAX&&t.born==2);

    // Rotation is applied twice on a ten-tick PS2 frame, once on five ticks.
    c=cpu(4104,-1); s=sprite(); c.rotvelocity[2]=0.6f; c.rotvelocity[3]=0.8f;
    const GkNativeSparticleFrame ten={.ticks=10,.rate=10,.impulse=2};
    gk_native_sparticle_step(&ten,true,false,nil,123,&c,&s,&h);
    eq(s.rot_scale_y[2],0.96f); assert(c.timer==-1);
    c=cpu(4104,2); s=sprite();
    gk_native_sparticle_step(&frame,false,false,nil,123,&c,&s,&h);
    assert(c.timer==0&&t.retired==0);
    gk_native_sparticle_step(&frame,false,false,nil,123,&c,&s,&h);
    assert(t.retired==1&&c.valid==nil);
    c=cpu(4104,10); c.flags=2; s=sprite(); s.rgba[0]=s.rgba[1]=s.rgba[2]=0;
    gk_native_sparticle_step(&frame,false,false,nil,123,&c,&s,&h);
    assert(t.retired==2&&c.valid==nil);
    c=cpu(4104,10); c.flags=4; s=sprite(); s.rgba[3]=0;
    gk_native_sparticle_step(&frame,true,false,nil,123,&c,&s,&h);
    assert(t.retired==3&&c.valid==nil);
    c=cpu(4104,10); c.flags=1; s=sprite(); s.pos_scale_x[3]=-1;
    gk_native_sparticle_step(&frame,false,false,nil,123,&c,&s,&h);
    assert(t.retired==4&&c.valid==nil);

    puts("PASS native 2D/3D particle row: cadence, friction, fades, callbacks, rotation and retirement");
}
