#include "3ds.h"
#include "gk-native-gameplay-audio.h"
#include "gk-cinema-voice.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned launched[32],stopped[32],changed[32], paused[32];
static float gains[32][2];
static float vol_pan;
static int device;
uint32_t csndChannels = 0x0000ffffu;
uint64_t osGetTime(void) { return 100; }
void *linearAlloc(size_t n) {return malloc(n);}
void linearFree(void *p) {free(p);}
void gk_logf(const char *fmt, ...) {(void)fmt;}
int gk_cinema_voice_share_device(unsigned *exclusive){*exclusive=0; return device;}
void ndspChnWaveBufClear(int n){++stopped[n];}
void ndspChnSetPaused(int n,bool v){paused[n]=v;}
void ndspChnSetMix(int n,float *g){gains[n][0]=g[0];gains[n][1]=g[1];++changed[n];}
void ndspChnReset(int n){(void)n;}
void ndspChnSetInterp(int n,int v){(void)n;(void)v;}
void ndspChnSetFormat(int n,int v){(void)n;(void)v;}
void ndspChnSetRate(int n,float v){(void)n;(void)v;}
void DSP_FlushDataCache(const void *p,uint32_t n){(void)p;(void)n;}
void ndspChnWaveBufAdd(int n,ndspWaveBuf *w){assert(w->looping);++launched[n];}
void CSND_SetPlayStateR(unsigned n,int v){assert(!v);++stopped[n];}
void csndExecCmds(bool sync){(void)sync;}
void CSND_SetVol(unsigned n,float g,int v){
    (void)v;
    float mix[2]={g*(vol_pan>0?1-vol_pan:1),g*(vol_pan<0?1+vol_pan:1)};
    ndspChnSetMix((int)n,mix);
}
float test_csnd_vol(float gain,float pan){vol_pan=pan;return gain;}
void CSND_FlushDataCache(const void *p,uint32_t n){(void)p;(void)n;}
int csndPlaySound(int n,uint32_t flags,uint32_t rate,float gain,float pan,
                  const void *p,const void *loop,unsigned bytes){
    assert(flags&SOUND_REPEAT);assert(rate==44100 && p==loop && bytes==112);
    CSND_SetVol((unsigned)n,test_csnd_vol(gain,pan),0);++launched[n];return 0;
}
static void put16(uint8_t *p,unsigned v){p[0]=v&255;p[1]=(v>>8)&255;}
static void put32(uint8_t *p,uint32_t v){put16(p,v&65535);put16(p+2,v>>16);}
static void packet(uint8_t p[80],unsigned command,unsigned id){
    memset(p,0,80);put16(p+2,command);put32(p+4,id);
}
static void send(uint8_t p[80]){gk_native_sfx_player(p,80);gk_native_sfx_pump();}
static void make_bank(void){
    /* Construct a two-tone repeating cue; no game sample content is used. */
    uint8_t b[2272]={0}, *w=b+2048, *h=w+24, *t=h+64;
    put32(b+20,1); memcpy(b+24,"fixture-water",13);
    put32(b+40,1u<<28|10u<<14); /* Linear falloff from 0 to 10m. */
    put32(w,3);put32(w+4,2);put32(w+8,24);put32(w+12,144);
    put32(w+16,168);put32(w+20,32);
    memcpy(h,"SBlk",4);put32(h+4,1);put16(h+22,1);put16(h+24,2);
    put32(h+28,52);put32(h+32,64);h[52]=127;h[56]=2;
    for(unsigned i=0;i<2;++i){put32(t+40*i,1);t[40*i+9]=127;t[40*i+10]=60;}
    w[169]=6;w[185]=3;w[170]=0x11;w[186]=0x22;
    FILE *f=fopen("sdmc:/jak3ds/COMMON.SBK","wb");
    assert(f && fwrite(b,1,sizeof b,f)==sizeof b && fclose(f)==0);
}
static void backend_cases(int backend){
    uint8_t p[80];
    device=backend;
    memset(launched,0,sizeof launched);memset(stopped,0,sizeof stopped);
    memset(changed,0,sizeof changed);memset(paused,0,sizeof paused);
    memset(gains,0,sizeof gains);
    packet(p,19,0);send(p);
    packet(p,3,42);memcpy(p+16,"fixture-water",13);put32(p+44,1024);
    put32(p+48,512);p[60]=4;send(p);
    assert(launched[9]==1 && launched[10]==1);
    assert(fabsf(gains[9][0]-0.8f)<0.001f && gains[9][1]<gains[9][0]);
    packet(p,7,99);put16(p+8,1);send(p); /* Unknown id cannot move another cue. */
    assert(fabsf(gains[9][0]-0.8f)<0.001f);
    packet(p,7,42);put16(p+8,0x20);put32(p+24,(uint32_t)-512);send(p);
    /* Source moved across the camera. Zero in the volume bytes was not masked in. */
    assert(fabsf(gains[9][1]-0.8f)<0.001f && gains[9][0]<gains[9][1]);
    assert(!memcmp(gains[9],gains[10],sizeof gains[9]));
    packet(p,7,42);put16(p+8,1);put32(p+20,512);put32(p+24,2560);send(p);
    assert(fabsf(gains[9][1]-0.4f)<0.001f && gains[9][0]<gains[9][1]);
    packet(p,7,42);put16(p+8,0x11);put32(p+20,1024);send(p); /* Auto-volume is deferred. */
    assert(fabsf(gains[9][1]-0.4f)<0.001f);
    packet(p,19,2048);send(p); /* Listener alone moved out of range. */
    assert(gains[9][0]==0.f && gains[9][1]==0.f && launched[9]==1);
    packet(p,19,0);send(p);
    assert(fabsf(gains[9][1]-0.4f)<0.001f && launched[9]==1);
    unsigned count=changed[9];send(p);assert(changed[9]==count);
    packet(p,4,42);send(p);
    packet(p,7,42);put16(p+8,1);put32(p+20,256);send(p);
    if(backend==GK_CINE_AUDIO_NDSP)assert(paused[9]&&paused[10]);
    else assert(gains[9][0]==0.f&&gains[9][1]==0.f);
    packet(p,6,42);send(p);
    assert(fabsf(gains[9][1]-0.2f)<0.001f && launched[9]==1 && !paused[9]);
    packet(p,5,42);send(p);assert(stopped[9]==1 && stopped[10]==1);
    count=changed[9];
    packet(p,7,42);put16(p+8,1);put32(p+20,1024);send(p);
    assert(changed[9]==count);
    gk_native_sfx_exit();
}

static int cold_entry(int backend) {
    uint8_t p[80];
    memset(launched,0,sizeof launched);memset(stopped,0,sizeof stopped);
    memset(changed,0,sizeof changed);memset(paused,0,sizeof paused);memset(gains,0,sizeof gains);
    device=backend;
    packet(p,19,0);send(p);
    packet(p,3,128);memcpy(p+16,"fixture-water",13);put32(p+44,1024);
    put32(p+48,4096);p[60]=4;send(p); /* Authored one-time admission at 16m. */
    assert(gains[9][0]==0.f && gains[9][1]==0.f);
    packet(p,19,3584);put32(p+16,3584);send(p); /* Jak and camera now only 2m away. */
    unsigned available=(gains[9][0]>0.6f || gains[9][1]>0.6f) && launched[9]==1;
    printf("backend=%d audible after crossing from 16m to 2m: %s\n",backend,available?"yes":"no");
    gk_native_sfx_exit();
    return !available;
}

static int dormant_control(void) {
    uint8_t p[80];
    device=GK_CINE_AUDIO_NDSP;memset(launched,0,sizeof launched);
    /* Stop before entering range: no dormant instance can come back. */
    packet(p,19,0);send(p);
    packet(p,3,129);memcpy(p+16,"fixture-water",13);put32(p+44,1024);
    put32(p+48,4096);p[60]=4;send(p);
    packet(p,5,129);send(p);
    packet(p,19,3584);put32(p+16,3584);send(p);
    assert(launched[9]==0);
    /* Group pause applies even before a decoded voice exists. */
    packet(p,19,0);send(p);
    packet(p,3,130);memcpy(p+16,"fixture-water",13);put32(p+44,1024);
    put32(p+48,4096);p[60]=4;send(p);
    packet(p,9,4);send(p);
    packet(p,19,3584);put32(p+16,3584);send(p);
    assert(launched[9]==0);
    packet(p,11,4);send(p);
    assert(launched[9]==1);
    gk_native_sfx_exit();
    /* Never keep a deferred pointer into a bank that was unloaded. */
    memset(launched,0,sizeof launched);
    packet(p,19,0);send(p);
    packet(p,3,131);memcpy(p+16,"fixture-water",13);put32(p+44,1024);
    put32(p+48,4096);p[60]=4;send(p);
    packet(p,2,0);memcpy(p+16,"COMMON",6);gk_native_sfx_loader(p,80);gk_native_sfx_pump();
    packet(p,19,3584);put32(p+16,3584);send(p);
    assert(launched[9]==0);
    gk_native_sfx_exit();
    puts("PASS: dormant stop, group pause/resume, and bank unload");
    return 0;
}
int main(void){make_bank();backend_cases(GK_CINE_AUDIO_NDSP);backend_cases(GK_CINE_AUDIO_CSND);
    return cold_entry(GK_CINE_AUDIO_NDSP)+cold_entry(GK_CINE_AUDIO_CSND)+dormant_control();}

