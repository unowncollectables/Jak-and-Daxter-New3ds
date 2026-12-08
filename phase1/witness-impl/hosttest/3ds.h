/* hosttest/3ds.h -- HOST STUB for witness_jak.c's host gate.
 * NOT the real libctru header. Provides just the surface the
 * witness module uses, with libctru-compatible signatures, so the
 * module compiles and runs on the build host against
 * stub3ds.c (pthreads + monotonic clock). The on-device build
 * uses the real <3ds.h> from devkitPro. */
#ifndef JAKW_HOSTTEST_3DS_H
#define JAKW_HOSTTEST_3DS_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t   s8;
typedef int16_t  s16;
typedef int32_t  s32;
typedef int64_t  s64;
typedef s32      Result;
typedef u32      Handle;
typedef void (*ThreadFunc)(void*);
typedef struct stub_thread_t* Thread;  /* libctru-compatible shape */

#define CUR_THREAD_HANDLE  ((Handle)0xFFFF8000u)
#define CUR_PROCESS_HANDLE ((Handle)0xFFFF8001u)
#define R_SUCCEEDED(res) ((res) >= 0)
#define R_FAILED(res)    ((res) < 0)

u64    svcGetSystemTick(void);
void   svcSleepThread(s64 ns);
void   svcExitThread(void);
Result svcCreateThread(Handle* out, ThreadFunc entry, u32 arg,
                       u32* stack_top, s32 prio, s32 core);
Result svcWaitSynchronization(Handle handle, s64 timeout_ns);
Result svcCloseHandle(Handle handle);
Result svcGetThreadPriority(s32* out, Handle handle);
Result socInit(u32* buffer, u32 size);
void   socExit(void);
/* libctru thread API (B70: the sampler is created through this,
 * not raw svcCreateThread, so the stub must provide it). */
Thread threadCreate(ThreadFunc entrypoint, void* arg,
                    size_t stack_size, int prio, int core_id,
                    int detached);
Result threadJoin(Thread thread, u64 timeout_ns);
void   threadFree(Thread thread);

#endif
