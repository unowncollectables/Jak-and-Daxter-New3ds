#pragma once
/* libctru as far as gk-native-music.c uses it, for glue_test.c on a PC: a
 * made-up clock, one worker thread that runs until it sleeps, and the two
 * sound services, which keep what the speakers would get. */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64; typedef int32_t s32; typedef int64_t s64;
typedef int32_t Result;
#define R_FAILED(r) ((r) < 0)
#define R_SUCCEEDED(r) ((r) >= 0)
#define U64_MAX UINT64_MAX
#define SYSCLOCK_ARM11 268111856
#define CUR_THREAD_HANDLE 0
typedef struct { int held; } LightLock;
void LightLock_Init(LightLock *);
void LightLock_Lock(LightLock *);
void LightLock_Unlock(LightLock *);
typedef struct Thread_ *Thread;
Thread threadCreate(void (*fn)(void *), void *arg, size_t stack, int prio, int core, bool detached);
Result threadJoin(Thread, u64);
void threadFree(Thread);
void svcSleepThread(s64 ns);
u64 svcGetSystemTick(void);
Result svcGetThreadPriority(s32 *, int);
void *linearAlloc(size_t);
void linearFree(void *);
enum { NDSP_WBUF_FREE, NDSP_WBUF_QUEUED, NDSP_WBUF_PLAYING, NDSP_WBUF_DONE };
enum { NDSP_INTERP_POLYPHASE, NDSP_FORMAT_STEREO_PCM16 };
typedef struct { int16_t *data_pcm16; u32 nsamples; volatile u8 status; } ndspWaveBuf;
void ndspChnReset(int);
void ndspChnSetInterp(int, int);
void ndspChnSetRate(int, float);
void ndspChnSetFormat(int, int);
void ndspChnSetMix(int, float *);
void ndspChnWaveBufAdd(int, ndspWaveBuf *);
void ndspChnWaveBufClear(int);
bool ndspChnIsPlaying(int);
Result DSP_FlushDataCache(const void *, u32);
#define CSND_NUM_CHANNELS 32
#define CSND_TIMER(n) (0x3FEC3FC / ((u32)(n)))
extern u32 csndChannels;
#define SOUND_CHANNEL(n) ((u32)(n) & 0x1F)
#define SOUND_LINEAR_INTERP (1u << 6)
#define SOUND_REPEAT (1u << 10)
#define SOUND_FORMAT_16BIT (1u << 12)
#define SOUND_ENABLE (1u << 14)
u32 CSND_VOL(float vol, float pan);
u32 osConvertVirtToPhys(const void *);
void CSND_SetChnRegs(u32 flags, u32 pa0, u32 pa1, u32 size, u32 vol, u32 cap);
void CSND_SetPlayStateR(u32 ch, u32 v);
Result csndExecCmds(bool);
Result CSND_FlushDataCache(const void *, u32);
/* sdmc:/ is a folder on this PC */
FILE *host_fopen(const char *path, const char *mode);
#define fopen host_fopen
