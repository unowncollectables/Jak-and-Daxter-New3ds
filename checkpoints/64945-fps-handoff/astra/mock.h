#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <assert.h>
typedef uint32_t u32;
typedef uint64_t u64;
typedef int Result;
typedef unsigned gfxScreen_t;
typedef unsigned GSPGPU_Event;
enum { GFX_TOP=0,GSPGPU_EVENT_VBlank0=2,GSPGPU_EVENT_VBlank1=3 };
typedef struct { u32 (*entries)[8]; unsigned maxEntries,numEntries,curEntry,lastEntry; void *callback; } gxCmdQueue_s;
static u32 tid=1,site;
static u64 now;
static u64 svcGetSystemTick(void){return now+=100;}
static void *getThreadLocalStorage(void){return (void*)(uintptr_t)tid;}
#define SITE site

