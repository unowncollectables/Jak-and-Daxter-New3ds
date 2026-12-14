#include "gk-native-sparticle-birth.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>

static uint32_t word(float a) { uint32_t b; memcpy(&b,&a,4); return b; }

int main(void) {
    GkNativeSparticle row={.flags=4096,.fade={1,2,3,4}};
    GkNativeSparticleSprite dst={0}, in={.pos_scale_x={7,8,9,10},.rgba={100,200,80,64}};
    const float mood[]={.5f,.25f,2.f};
    GkSpBirthContext c={{1024,2048},{2048,4096},1024,52,0,mood};
    assert(gk_sp_birth_commit(&row,&dst,&in,c));
    assert(row.flags==(4096|1024|64)&&row.key==52&&row.cached_alpha==word(64.f));
    assert(dst.pos_scale_x[2]==9&&dst.rgba[0]==50&&dst.rgba[1]==50&&dst.rgba[2]==160&&dst.rgba[3]==0);
    assert(row.fade[0]==.5f&&row.fade[1]==.5f&&row.fade[2]==6.f&&row.fade[3]==4.f);

    const int32_t desired_aux_layer=99;
    memcpy(&in.rot_scale_y[0],&desired_aux_layer,4);
    row=(GkNativeSparticle){.flags=4096|256|4,.fade={1,2,3,-6}};
    c.launcher=2048;
    assert(!gk_sp_birth_commit(&row,&dst,&in,c)&&row.flags==(4096|256|4));
    c.original_aux_callback=59;
    assert(gk_sp_birth_commit(&row,&dst,&in,c)&&row.callback==59);
    assert(row.flags==(4096|2048|256|64)&&row.cached_alpha==0&&row.fade[3]==0);
    int32_t observed_aux_layer;
    memcpy(&observed_aux_layer,&dst.rot_scale_y[0],4);
    assert(observed_aux_layer==11&&dst.rgba[0]==100);

    row=(GkNativeSparticle){.flags=4096};
    c.stock_mood_rgb=NULL;
    assert(!gk_sp_birth_commit(&row,&dst,&in,c)&&row.flags==4096);
    puts("PASS stock particle birth level ownership, mood, alpha, and aux setup");
}
