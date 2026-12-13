#include "gk-native-sparticle-style.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static bool material(void *input,uint32_t key,uint8_t p[GK_SP_ADGIF_BYTES])
{
    const uint32_t expected=*(const uint32_t *)input;
    if(key!=expected)return false;
    for(unsigned i=0;i<GK_SP_ADGIF_BYTES;++i)p[i]=(uint8_t)i;
    return true;
}
int main(void)
{
    uint32_t key=0x12508100;
    const float origin[3]={100.f,200.f,300.f};
    const float bad[3]={1.f,INFINITY,2.f};
    GkNativeSparticleSprite s={.pos_scale_x={1.f,2.f,3.f,460.f},.rgba={10.f,20.f,40.f,128.f}};
    const GkNativeSparticleSprite before=s;
    uint8_t packet[GK_SP_ADGIF_BYTES]={0};
    assert(!gk_sp_apply_launch_style(&s,bad,0,key,packet,material,&key));
    assert(!gk_sp_apply_launch_style(&s,origin,0,key^1u,packet,material,&key));
    assert(!memcmp(&s,&before,sizeof s));
    for(unsigned i=0;i<sizeof packet;++i)assert(packet[i]==0);
    assert(gk_sp_apply_launch_style(&s,origin,0,key,packet,material,&key));
    assert(s.pos_scale_x[0]==101.f&&s.pos_scale_x[1]==202.f&&s.pos_scale_x[2]==303.f&&s.pos_scale_x[3]==460.f);
    assert(!memcmp(s.rgba,before.rgba,sizeof s.rgba));
    for(unsigned i=0;i<sizeof packet;++i)assert(packet[i]==i);
    s=before;
    assert(gk_sp_apply_launch_style(&s,origin,32,key,packet,material,&key));
    assert(packet[64]==134&&packet[65]==0&&packet[66]==0&&packet[67]==0&&packet[68]==68);
    s=before;
    assert(gk_sp_apply_launch_style(&s,origin,32|16,key,packet,material,&key));
    assert(packet[64]==66);
    s=before;
    assert(gk_sp_apply_launch_style(&s,origin,32|16|8|512,key,packet,material,&key));
    static const uint8_t want[8]={0xc0,1,0,1,0,0,0,0};
    assert(!memcmp(packet+48,want,8)&&packet[47]==47&&packet[56]==56);
    assert(packet[64]==72&&packet[68]==68);
    puts("PASS original particle placement, material fallback rejection, blend precedence, and TEX override");
}
