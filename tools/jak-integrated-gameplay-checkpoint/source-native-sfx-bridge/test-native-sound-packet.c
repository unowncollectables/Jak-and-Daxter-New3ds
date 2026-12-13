#include "gk-native-sound-packet.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
static unsigned count;
static GkSoundPacket seen[8];
static void record(const GkSoundPacket *p,void *tag) {
    assert(tag==&count && count<8);
    seen[count++]=*p;
}
static void put32(uint8_t *p,uint32_t n) {
    for(unsigned i=0;i<4;++i)p[i]=(uint8_t)(n>>(8*i));
}
int main(void) {
    uint8_t a[1+9*GK_SFX_RPC_STRIDE]={0},*p=a+1;
    p[2]=GK_SFX_PLAY;put32(p+4,55);
    memcpy(p+16,"sixteen-char-key",16);
    p[32]=0xe0;p[34]=0xa8;p[35]=0xff;p[36]=44;
    p[38]=8;p[40]=31;p[42]=3;p[43]=0xfe;
    put32(p+44,1003);put32(p+48,(uint32_t)-402);put32(p+52,INT32_MAX);put32(p+56,(uint32_t)INT32_MIN);
    p[60]=7;p+=GK_SFX_RPC_STRIDE;
    p[2]=GK_SFX_EAR;put32(p+4,(uint32_t)-427);put32(p+16,77);put32(p+28,359);
    p+=GK_SFX_RPC_STRIDE;
    p[2]=GK_SFX_PLAY;put32(p+4,1);memcpy(p+16,"spool-test",10);
    p+=GK_SFX_RPC_STRIDE;p[2]=GK_SFX_STOP;put32(p+4,55);
    p+=GK_SFX_RPC_STRIDE;p[2]=GK_SFX_PLAY;put32(p+4,2);p[16]=0xff;
    p+=GK_SFX_RPC_STRIDE;p[2]=GK_SFX_EAR;put32(p+28,360);
    p+=GK_SFX_RPC_STRIDE;p[2]=GK_SFX_PLAY;memcpy(p+16,"zero-id",7);
    p+=GK_SFX_RPC_STRIDE;p[2]=GK_SFX_PAUSE;put32(p+4,55);
    p+=GK_SFX_RPC_STRIDE;p[2]=GK_SFX_CONTINUE;put32(p+4,55);
    assert(gk_visit_sound_packets(a+1,9*GK_SFX_RPC_STRIDE,record,&count)==5 && count==5);
    const GkSoundPacket *v=seen;
    assert(v->action==GK_SFX_PLAY && v->id==55 && !strcmp(v->name,"sixteen-char-key"));
    assert(v->mask==0xe0 && v->pitch==-88 && v->bend==44 && v->priority==-2);
    assert(v->falloff_min==8 && v->falloff_max==31 && v->curve==3);
    assert(v->volume==1003 && v->pos[0]==-402 && v->pos[1]==INT32_MAX && v->pos[2]==INT32_MIN && v->group==7);
    ++v;assert(v->action==GK_SFX_EAR && v->pos[0]==-427 && v->camera[0]==77 && v->angle==359);
    ++v;assert(v->action==GK_SFX_STOP && v->id==55);
    ++v;assert(v->action==GK_SFX_PAUSE && v->id==55);
    ++v;assert(v->action==GK_SFX_CONTINUE && v->id==55);
    assert(!gk_visit_sound_packets(a+1,79,record,&count));
    assert(!gk_visit_sound_packets(a+1,SIZE_MAX,record,&count));
    assert(!gk_visit_sound_packets(a+1,129*GK_SFX_RPC_STRIDE,record,&count));
    assert(!gk_visit_sound_packets(NULL,80,record,&count) && count==5);
    puts("Sound-player RPC width, fields, signed values, and strict bounds passed.");
    return 0;
}
