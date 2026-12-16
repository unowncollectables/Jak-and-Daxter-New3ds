#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "3ds.h"
#include "gk-cinema-voice.h"
static ndspWaveBuf *queue[64];
static unsigned head,tail,pos,init,teardown,cleared;
static unsigned underrun_receipts, resets, pause_calls;
static bool paused, setting_pause;
static bool verify_pcm;
static unsigned consumed, blocks_this_clip;
static int16_t *predictor_reference;
static uint64_t tick=1;
static int pcm_expected(unsigned n)
{
 const unsigned block=n/28;
 const unsigned i=n%28;
 /* Filter 0, shift 12: decoded value is the signed nibble. */
 const unsigned v=(block*3u + i*7u + (block>>8)) & 15u;
 return v<8 ? (int)v : (int)v-16;
}
uint32_t csndChannels;
uint64_t svcGetSystemTick(void){return tick;}
void gk_logf(const char *f,...){if(strstr(f,"queue drained"))underrun_receipts++;}
void *linearAlloc(size_t sz){return malloc(sz);} void linearFree(void *p){free(p);}
int ndspInit(void){++init;return 0;} void ndspExit(void){++teardown;}
int csndInit(void){return -1;} void csndExit(void){abort();}
void ndspSetOutputMode(int c){(void)c;}
void ndspChnWaveBufClear(int c){assert(c==0);++cleared;head=tail=pos=0;consumed=0;}
void ndspChnReset(int c){assert(c==0&&head==tail); ++resets; setting_pause=false;}
void ndspChnSetPaused(int c,bool on){
 assert(c==0); ++pause_calls; setting_pause=true; paused=on;
}
void ndspChnSetInterp(int c,int i){assert(c==0);(void)i;}
void ndspChnSetRate(int c,float r){assert(c==0&&r==48000);}
void ndspChnSetFormat(int c,int i){assert(c==0);(void)i;}
void ndspChnSetMix(int c,float *m){assert(c==0&&m[0]>0);}
void DSP_FlushDataCache(const void *d,uint32_t n){assert(d&&n);}
void ndspChnWaveBufAdd(int c,ndspWaveBuf *b){
 assert(c==0&&tail-head<64&&setting_pause);
 b->sequence_id=(uint16_t)(tail+1);
 b->status=head==tail?NDSP_WBUF_PLAYING:1;
 queue[tail++%64]=b;
}
uint16_t ndspChnGetWaveBufSeq(int c){assert(c==0);return head==tail?0:queue[head%64]->sequence_id;}
uint32_t ndspChnGetSamplePos(int c){assert(c==0);return pos;}
void CSND_SetPlayStateR(unsigned c,int s){(void)c;(void)s;abort();}
void csndExecCmds(bool v){(void)v;abort();}
void CSND_FlushDataCache(const void *d,uint32_t n){(void)d;(void)n;abort();}
int csndPlaySound(int c,uint32_t f,uint32_t r,float v,float p,const void *a,const void *b,unsigned n) {
 (void)c;(void)f;(void)r;(void)v;(void)p;(void)a;(void)b;(void)n;abort();
}
static uint32_t advance(uint32_t n){
 if(paused)return n;
 while(n&&head!=tail){
  ndspWaveBuf *b=queue[head%64];
  unsigned a=b->nsamples-pos;
  unsigned delta=n<a?n:a;
  if(verify_pcm){
   const int16_t *samples=b->data_pcm16;
   assert(consumed+delta<=blocks_this_clip*28u);
   for(unsigned i=0;i<delta;i++){
    const int expected=predictor_reference ? predictor_reference[consumed+i] : pcm_expected(consumed+i);
    assert(samples[pos+i]==expected);
   }
  }
  consumed+=delta;
  if(n<a){pos+=n;return 0;}
  n-=a;b->status=NDSP_WBUF_DONE;++head;pos=0;
  if(head!=tail)queue[head%64]->status=NDSP_WBUF_PLAYING;
 }
 return n;
}
static FILE *fixture(void) {
 unsigned char data[16]={0x0c,0x00,0x17};
 unsigned char h[48]={'V','A','G','p'};
 h[13]=2;h[16]=0;h[17]=0;h[18]=0xbb;h[19]=0x80;
 FILE *f=tmpfile();assert(f);assert(fwrite(h,48,1,f)==1);
 for(unsigned i=0;i<8192;i++){assert(fwrite(data,16,1,f)==1);}
 rewind(f);return f;
}
static void put_be32(unsigned char *out,unsigned value)
{
 for(unsigned i=0;i<4;i++)out[i]=(unsigned char)(value>>(24-8*i));
}

static FILE *varying_pcm(unsigned blocks,bool predictor)
{
 unsigned char h[48]={'V','A','G','p'};
 put_be32(h+12,blocks*16);
 put_be32(h+16,48000);
 FILE *f=tmpfile(); assert(f);
 if(predictor){
  predictor_reference=malloc((size_t)blocks*28*sizeof(*predictor_reference));
  assert(predictor_reference);
 }
 int previous=0;
 assert(fwrite(h,sizeof h,1,f)==1);
 for(unsigned j=0;j<blocks;j++){
  const bool carry=predictor&&j%9!=0;
  unsigned char raw[16]={(unsigned char)(carry?0x1c:0x0c),0};
  for(unsigned i=0;i<28;i++){
   const int input=pcm_expected(j*28+i);
   const unsigned sample=(unsigned)input&15u;
   if(predictor){
    /* Floor after adding the original nearest-integer bias. Test values
       stay well within PCM16; the production filter history crosses buffers. */
    const int scaled=60*previous+32;
    const int pulse=carry?(scaled<0?(scaled-63)/64:scaled/64):0;
    previous=input+pulse;
    predictor_reference[j*28+i]=(int16_t)previous;
   }
   raw[2+i/2]|=(unsigned char)(sample<<(4*(i%2)));
  }
  assert(fwrite(raw,sizeof raw,1,f)==1);
 }
 rewind(f);
 return f;
}

static void check_exact_pcm(void)
{
 /* Deliberately cross several complete buffer generations; this fixture
    differs per sample, per compressed block, and per buffer generation. */
 blocks_this_clip=8192+19;
 verify_pcm=true;
 gk_cinema_voice_prepare(varying_pcm(blocks_this_clip,true),"host-pcm-full");
 assert(advance(128)==128 && consumed==0);
 assert(gk_cinema_voice_play_prepared() && consumed==0);
 const unsigned intervals[]={117,1976,8501,512,2197,29796,2,33017,286,54608};
 for(unsigned j=0;consumed<blocks_this_clip*28u;j++){
   unsigned request=intervals[j%(sizeof intervals/sizeof intervals[0])];
   const unsigned remaining=blocks_this_clip*28u-consumed;
   if(request>remaining)request=remaining;
   assert(advance(request)==0);
   gk_cinema_voice_pump();
   uint32_t voice_clock=0;
   assert(gk_cinema_voice_clock(&voice_clock));
   assert(voice_clock==(uint64_t)consumed*1024u/48000u);
 }
 uint32_t tail_clock=0;
 tick+=SYSCLOCK_ARM11;
 assert(gk_cinema_voice_clock(&tail_clock));
 assert(tail_clock==(uint64_t)consumed*1024u/48000u+1024u);
 assert(consumed==(8192+19)*28u && head==tail && tail>64);
 puts("All 229,908 NDSP samples arrived in exact order, through reuse and the partial final buffer.");
 gk_cinema_voice_stop();
 free(predictor_reference);predictor_reference=NULL;

 /* Over-reserve stall: no samples can arrive while queue is empty, but
    refilling must resume from the next verified sample, not skip or repeat. */
 blocks_this_clip=6000;
 gk_cinema_voice_prepare(varying_pcm(blocks_this_clip,false),"host-pcm-drain");
 assert(gk_cinema_voice_play_prepared());
 const unsigned old_warning=underrun_receipts;
 assert(advance(70000)==70000-16*128*28);
 gk_cinema_voice_pump();
 assert(underrun_receipts==old_warning+1);
 assert(advance(10001)==0 && consumed==16*128*28+10001);
 gk_cinema_voice_stop(); verify_pcm=false;
 puts("After forced queue drain, the next 10,001 samples resumed without repetition or loss.");
}
int main(void){
 unsigned ch;uint32_t clock=1234;
 assert(gk_cinema_voice_share_device(&ch)==GK_CINE_AUDIO_NDSP&&init==1);
 gk_cinema_voice_prepare(fixture(),"logo-cancel");
 assert(resets==1&&pause_calls==1&&paused&&tail-head==16);
 assert(advance(900*48)==900*48&&head==0&&pos==0);
 assert(!gk_cinema_voice_clock(&clock)&&clock==1234);
 gk_cinema_voice_pump();assert(tail-head==16);
 gk_cinema_voice_stop(); assert(cleared==1&&tail==0);
 assert(!gk_cinema_voice_play_prepared()&&!gk_cinema_voice_clock(&clock));
 gk_cinema_voice_prepare(fixture(),"logo-release");
 assert(paused&&pause_calls==2&&tail-head==16);
 assert(advance(900*48)==900*48);
 assert(gk_cinema_voice_play_prepared()&&!paused&&pause_calls==3);
 assert(!gk_cinema_voice_play_prepared());
 assert(gk_cinema_voice_clock(&clock)&&clock==0);
 const unsigned hitches[]={50,167,500,900};
 uint32_t before=0;
 for(unsigned i=0;i<4;i++){
   assert(advance(hitches[i]*48)==0);
   gk_cinema_voice_pump();
   assert(gk_cinema_voice_clock(&clock)&&clock>before);
   before=clock;
 }
 assert(!underrun_receipts);
 gk_cinema_voice_start(fixture(),"sage-immediate");
 assert(resets==3&&cleared==2&&!paused&&pause_calls==4);
 assert(tail-head==16&&gk_cinema_voice_clock(&clock)&&clock==0);
 assert(!gk_cinema_voice_play_prepared()&&advance(167*48)==0);
 assert(gk_cinema_voice_clock(&clock)&&clock>=170&&clock<=172);
 gk_cinema_voice_prepare(NULL,"missing");
 assert(cleared==3&&!gk_cinema_voice_play_prepared()&&!gk_cinema_voice_clock(&clock));
 check_exact_pcm();
 gk_cinema_voice_exit(); assert(teardown==1);
 puts("paused-before-first-queue, pending-clock guard, cancel, single release, 16-buffer hitches, Sage immediate and single teardown passed");
}
