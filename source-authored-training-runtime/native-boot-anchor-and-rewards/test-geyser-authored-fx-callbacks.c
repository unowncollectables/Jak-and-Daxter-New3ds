#include "gk-geyser-authored-fx-callbacks.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct { char calls[6]; unsigned used; float random; } Readback;
static void event(Readback *b,char op) { assert(b->used+1<sizeof b->calls); b->calls[b->used++]=op; }
static void kill(void *c) { event(c,'K'); }
static void play(void *c) { event(c,'S'); }
static float random_stock(void *c) { Readback *b=c; event(b,'R'); return b->random; }
static void launch(void *c,bool use3d,uint16_t id,const float *p,float rate) {
    assert(id==(use3d?764:763)&&rate==1.0f&&p[0]==-5&&p[1]==10&&p[2]==-8&&p[3]==1);
    event(c,use3d?'3':'2');
}
int main(void) {
    Readback r={.random=.2499f}; const GkGeyserDropBindings b={&r,kill,random_stock,play,launch};
    float xyz[3]={-5,10,-8}, m[16]={0};
    assert(!gk_geyser_training_spout_rain(xyz,10,&b)&&r.used==0);
    xyz[1]=9;
    assert(gk_geyser_training_spout_rain(xyz,10,&b)&&strcmp(r.calls,"KRS23")==0);
    r=(Readback){.random=.25f};
    assert(gk_geyser_training_spout_rain(xyz,10,&b)&&strcmp(r.calls,"KR23")==0);
    r=(Readback){.random=.0f};
    assert(gk_geyser_training_mist(xyz,10,&b)&&strcmp(r.calls,"K")==0);
    assert(gk_geyser_training_bird_bob(4096,0,xyz)&&xyz[1]==4096&&xyz[0]==-5&&xyz[2]==-8);
    assert(gk_geyser_training_seagull_moon(49152,m)&&m[6]==-32768.0f);
    for(unsigned i=0;i<16;++i)if(i!=6)assert(m[i]==0);
    puts("PASS stock Geyser mist, rain splash 763/764, bird bob and moon callback order");
}
