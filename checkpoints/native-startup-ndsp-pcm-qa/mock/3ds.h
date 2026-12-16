#ifndef TEST_3DS_H
#define TEST_3DS_H
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
typedef struct { void *data_pcm16; uint32_t nsamples; bool looping; unsigned status; uint16_t sequence_id; } ndspWaveBuf;
enum { NDSP_INTERP_LINEAR=1, NDSP_FORMAT_MONO_PCM16=2, NDSP_WBUF_DONE=3,
       CSND_NUM_CHANNELS=32, SOUND_FORMAT_16BIT=1, SOUND_LINEAR_INTERP=2,
       SOUND_REPEAT=4, SOUND_ONE_SHOT=8 };
#define R_FAILED(n) ((n)<0)
float test_csnd_vol(float gain,float pan);
#define CSND_VOL(gain,pan) test_csnd_vol(gain,pan)
extern uint32_t csndChannels;
uint64_t osGetTime(void);
void *linearAlloc(size_t);
void linearFree(void *);
void ndspChnWaveBufClear(int);
void ndspChnSetPaused(int,bool);
void ndspChnSetMix(int,float *);
void ndspChnReset(int);
void ndspChnSetInterp(int,int);
void ndspChnSetRate(int,float);
void ndspChnSetFormat(int,int);
void DSP_FlushDataCache(const void *,uint32_t);
void ndspChnWaveBufAdd(int,ndspWaveBuf *);
void CSND_SetPlayStateR(unsigned,int);
void csndExecCmds(bool);
void CSND_SetVol(unsigned,float,int);
void CSND_FlushDataCache(const void *,uint32_t);
int csndPlaySound(int,uint32_t,uint32_t,float,float,const void *,const void *,unsigned);
typedef int Result;
#define R_SUCCEEDED(x) (!R_FAILED(x))
#define CSND_TIMER(r) (67030862u/(r))
#define SYSCLOCK_ARM11 268123480u
enum {NDSP_INTERP_POLYPHASE=3, NDSP_OUTPUT_STEREO=1,NDSP_WBUF_FREE=0,NDSP_WBUF_PLAYING=2};
uint64_t svcGetSystemTick(void);
int ndspInit(void); void ndspExit(void);
int csndInit(void); void csndExit(void);
void ndspSetOutputMode(int);
uint16_t ndspChnGetWaveBufSeq(int);
uint32_t ndspChnGetSamplePos(int);
#endif

