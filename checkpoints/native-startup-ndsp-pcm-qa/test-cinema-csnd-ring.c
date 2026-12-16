/* Host fixture for the exact retail-independent cinema runtime. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "3ds.h"
#include "gk-cinema-voice.h"
enum { CHANNEL=8, RATE=48000, BLOCK=128*28, RING=64*BLOCK };
_Static_assert(CSND_TIMER(RATE)==0x3FEC3FCu/RATE,"mock must match libctru divider for this fixture");
uint32_t csndChannels=1u<<CHANNEL;
static uint64_t tick=17;
static unsigned reads, flushed, plays, stopped, commits, underruns, finished, exits, inits;
static bool audio_on, reject_play;
static int16_t *memory;
static int16_t device[RING];
static uint64_t svc_tick_for_cursor(uint32_t pos) {return (uint64_t)pos*4u*CSND_TIMER(RATE);}
uint64_t svcGetSystemTick(void) {return tick;}
void *linearAlloc(size_t n) {assert(n==sizeof device && !memory);return memory=malloc(n);}
void linearFree(void *ptr){assert(!audio_on&&ptr==memory);free(ptr);memory=NULL;}
void gk_logf(const char *f,...){if(strstr(f,"underrun"))++underruns;if(strstr(f,"finished"))++finished;}
int ndspInit(void){return -1;}
void ndspExit(void){abort();}
void ndspSetOutputMode(int n){(void)n;abort();}
void ndspChnWaveBufClear(int c){(void)c;abort();}
void ndspChnReset(int c){(void)c;abort();}
void ndspChnSetPaused(int c,bool v){(void)c;(void)v;abort();}
void ndspChnSetInterp(int c,int i){(void)c;(void)i;abort();}
void ndspChnSetRate(int c,float r){(void)c;(void)r;abort();}
void ndspChnSetFormat(int c,int f){(void)c;(void)f;abort();}
void ndspChnSetMix(int c,float *m){(void)c;(void)m;abort();}
void DSP_FlushDataCache(const void *d,uint32_t n){(void)d;(void)n;abort();}
void ndspChnWaveBufAdd(int c,ndspWaveBuf *b){(void)c;(void)b;abort();}
uint16_t ndspChnGetWaveBufSeq(int c){(void)c;abort();}
uint32_t ndspChnGetSamplePos(int c){(void)c;abort();}
int csndInit(void){++inits;return 0;}
void csndExit(void){assert(!audio_on);++exits;}
void CSND_SetPlayStateR(unsigned c,int v){assert(c==CHANNEL&&!v&&audio_on);audio_on=false;++stopped;}
void csndExecCmds(bool wait){assert(wait&&!audio_on);++commits;}
void CSND_FlushDataCache(const void *d,uint32_t n){
 const int16_t *ptr=d;
 assert(n==BLOCK*sizeof(*ptr));
 const ptrdiff_t at=ptr-memory;
 assert(at==(ptrdiff_t)(flushed%RING));
 if(audio_on) assert(reads>=2*BLOCK && flushed>=RING
                     && flushed-RING+BLOCK<=(reads/BLOCK)*BLOCK-BLOCK);
 memcpy(device+at,ptr,n);
 flushed+=BLOCK;
}
int csndPlaySound(int c,uint32_t flags,uint32_t rate,float volume,float pan,
                  const void *a,const void *b,unsigned n){
 assert(!audio_on&&c==CHANNEL&&flags==(SOUND_FORMAT_16BIT|SOUND_REPEAT|SOUND_LINEAR_INTERP));
 assert(rate==RATE&&volume>0&&pan==0&&a==memory&&b==memory&&n==sizeof device&&flushed==RING);
 if(reject_play)return -100;
 audio_on=true;++plays;return 0;
}
static int sample(unsigned n){
 unsigned j=n/28, i=n%28, x=(j*13+7*i+(j>>9))&15u;
 return x<8 ? (int)x : (int)x-16;
}
static void be32(unsigned char *o,unsigned v){
 for(unsigned i=0;i<4;++i)o[i]=(unsigned char)(v>>(24-8*i));
}
static FILE *clip(unsigned blocks){
 unsigned char h[48]={'V','A','G','p'};
 be32(h+12,blocks*16);be32(h+16,RATE);
 FILE *f=tmpfile();assert(f&&fwrite(h,sizeof h,1,f)==1);
 for(unsigned j=0;j<blocks;++j){
  unsigned char b[16]={0x0c};
  for(unsigned i=0;i<28;++i)b[2+i/2]|=((unsigned)sample(28*j+i)&15u)<<(4*(i%2));
  assert(fwrite(b,sizeof b,1,f)==1);
 }
 rewind(f);return f;
}
static void advance(unsigned n,unsigned valid){
 assert(audio_on && reads+n<=flushed);
 for(unsigned i=0;i<n;++i){
  unsigned at=reads+i;
  assert(device[at%RING]==(at<valid?sample(at):0));
 }
 reads+=n;tick+=svc_tick_for_cursor(n);
}
int main(void){
 unsigned cs;uint32_t clock=0;
 assert(gk_cinema_voice_share_device(&cs)==GK_CINE_AUDIO_CSND&&cs==CHANNEL);
 gk_cinema_voice_prepare(clip(12),"cancel");
 assert(flushed==RING&&!audio_on&&!gk_cinema_voice_clock(&clock));
 tick+=svc_tick_for_cursor(RATE);
 gk_cinema_voice_pump();assert(!plays);
 gk_cinema_voice_stop();assert(!stopped);
 reads=flushed=0;
 const unsigned blocks=3*64*128+19, total=28*blocks;
 gk_cinema_voice_prepare(clip(blocks),"exact-ring");
 assert(!gk_cinema_voice_clock(&clock));
 assert(gk_cinema_voice_play_prepared()&&!gk_cinema_voice_play_prepared());
 assert(gk_cinema_voice_clock(&clock)&&!clock);
 const unsigned burst[]={1,100,3500,3584,15000,97000,87707,31,19001};
 for(unsigned j=0;reads<total;j++){
   unsigned n=burst[j%(sizeof burst/sizeof burst[0])];
   if(n>total-reads)n=total-reads;
   advance(n,total);
   gk_cinema_voice_pump();
   assert(gk_cinema_voice_clock(&clock)&&clock==(uint64_t)reads*1024/RATE);
 }
 assert(plays==1&&finished==1&&stopped==1&&commits==1&&!underruns);
 tick+=svc_tick_for_cursor(RATE);
 assert(gk_cinema_voice_clock(&clock)&&clock==(uint64_t)total*1024/RATE+1024);
 printf("CSND: %u exact samples, three ring wraps, final partial block and continued clock.\n", total);
 reads=flushed=0;
 gk_cinema_voice_start(clip(blocks),"deliberate-drain");
 advance(RING,total);gk_cinema_voice_pump();
 assert(plays==2&&stopped==2&&commits==2&&underruns==1&&!audio_on);
 gk_cinema_voice_pump();assert(underruns==1);
 assert(gk_cinema_voice_clock(&clock)&&clock==(uint64_t)RING*1024/RATE);
 reads=flushed=0;reject_play=true;
 gk_cinema_voice_prepare(clip(12),"play-failure");
 assert(!gk_cinema_voice_play_prepared()&&!gk_cinema_voice_clock(&clock));
 assert(!audio_on&&plays==2&&stopped==2);
 gk_cinema_voice_exit();assert(inits==1&&exits==1&&!memory);
 puts("CSND: deferred cancel, guard behind cursor, failed play and forced drain validated.");
}
