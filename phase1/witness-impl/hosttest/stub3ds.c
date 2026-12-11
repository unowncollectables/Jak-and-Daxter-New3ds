/* hosttest/stub3ds.c -- pthread/clock backing for the stub 3ds.h.
 * svcCreateThread honours one test hook: with JAKW_STUB_REFUSE2=1
 * in the environment, core 2 refuses with a plausible kernel
 * Result, so the sampler's 2 -> 1 -> 0 probe fallback is
 * exercised on the host gate too. */
#include "3ds.h"
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

u64 svcGetSystemTick(void)
{
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  const u64 ns = (u64)ts.tv_sec * 1000000000ULL + (u64)ts.tv_nsec;
  return (u64)((double)ns * 0.268123480); /* ns -> 268123480 Hz ticks */
}

void svcExitThread(void)
{
  pthread_exit(NULL);
}

void svcSleepThread(s64 ns)
{
  struct timespec ts;
  ts.tv_sec = (time_t)(ns / 1000000000LL);
  ts.tv_nsec = (long)(ns % 1000000000LL);
  nanosleep(&ts, NULL);
}

struct stub_thread {
  pthread_t th;
  int used;
};
static struct stub_thread stub_threads[16];

Result svcCreateThread(Handle* out, ThreadFunc entry, u32 arg,
                       u32* stack_top, s32 prio, s32 core)
{
  (void)arg; (void)stack_top; (void)prio;
  if (core == 2 && getenv("JAKW_STUB_REFUSE2"))
    return (Result)0xE0A01839; /* refused: not in the granted mask */
  for (int i = 0; i < 16; i++) {
    if (!stub_threads[i].used) {
      stub_threads[i].used = 1;
      if (pthread_create(&stub_threads[i].th, NULL,
                         (void* (*)(void*))entry, NULL) != 0) {
        stub_threads[i].used = 0;
        return (Result)-1;
      }
      *out = (Handle)(i + 1);
      return 0;
    }
  }
  return (Result)-1;
}

Result svcWaitSynchronization(Handle handle, s64 timeout_ns)
{
  (void)timeout_ns;
  const int i = (int)handle - 1;
  if (i < 0 || i >= 16 || !stub_threads[i].used) return (Result)-1;
  pthread_join(stub_threads[i].th, NULL);
  return 0;
}

Result svcCloseHandle(Handle handle)
{
  const int i = (int)handle - 1;
  if (i >= 0 && i < 16) stub_threads[i].used = 0;
  return 0;
}

Result svcGetThreadPriority(s32* out, Handle handle)
{
  (void)handle;
  *out = 0x30;
  return 0;
}

Result socInit(u32* buffer, u32 size)
{
  (void)buffer; (void)size;
  return 0; /* host: always succeeds; socket() is the real test */
}

void socExit(void) {}

/* ---- libctru thread API (B70) ------------------------------------
 * threadCreate wraps pthread_create; the entry runs through a
 * trampoline so threadFree can tell finished from running,
 * mirroring libctru's semantics (join waits, free only once
 * finished). Core id is ignored (pthreads have no affinity here);
 * core REFUSAL is the raw probe's business and stays stubbed in
 * svcCreateThread above. */
struct stub_thread_t {
  pthread_t th;
  ThreadFunc entry;
  void* arg;
  volatile int finished;
};

static void* stub_thread_tramp(void* p)
{
  struct stub_thread_t* t = (struct stub_thread_t*)p;
  t->entry(t->arg);
  t->finished = 1;
  return NULL;
}

Thread threadCreate(ThreadFunc entrypoint, void* arg,
                    size_t stack_size, int prio, int core_id,
                    int detached)
{
  (void)stack_size; (void)prio; (void)core_id; (void)detached;
  struct stub_thread_t* t =
    (struct stub_thread_t*)malloc(sizeof(*t));
  if (!t) return NULL;
  t->entry = entrypoint;
  t->arg = arg;
  t->finished = 0;
  if (pthread_create(&t->th, NULL, stub_thread_tramp, t) != 0) {
    free(t);
    return NULL;
  }
  return t;
}

Result threadJoin(Thread thread, u64 timeout_ns)
{
  (void)timeout_ns;  /* host: the sampler always exits on stop */
  if (!thread) return 0;
  pthread_join(thread->th, NULL);
  return 0;
}

void threadFree(Thread thread)
{
  if (!thread || !thread->finished) return;
  free(thread);
}
