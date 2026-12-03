/* bench_platform.h — the ONLY platform-dependent file in the harness.
 *
 * Host / Linux (incl. qemu-arm): POSIX clock_gettime(CLOCK_MONOTONIC).
 * New 3DS (define JAK_ON_3DS, build with devkitARM + libctru):
 *   svcGetSystemTick() — the ARM11 system tick counter.
 *   Tick frequency on 3DS is 268123480 Hz (SYSCLOCK). The on-device
 *   runner converts ticks to ns with this constant; see the protocol
 *   in task3-vfp-bench.md. Nothing else in the harness knows what
 *   machine it is running on.
 */
#ifndef BENCH_PLATFORM_H
#define BENCH_PLATFORM_H

#include <stdint.h>

#if defined(JAK_ON_3DS)
#include <3ds.h>
static inline uint64_t bench_now_ticks(void) { return svcGetSystemTick(); }
#define BENCH_TICKS_PER_SEC 268123480ULL
#define BENCH_PLATFORM_NAME "new3ds-arm11 (libctru svcGetSystemTick)"
#else
#include <time.h>
static inline uint64_t bench_now_ticks(void) {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}
#define BENCH_TICKS_PER_SEC 1000000000ULL
#if defined(__x86_64__)
#define BENCH_PLATFORM_NAME "x86-64 host (HOST-ONLY timing)"
#elif defined(__arm__)
#define BENCH_PLATFORM_NAME "arm-linux (qemu-user emulation unless on real hw)"
#else
#define BENCH_PLATFORM_NAME "posix"
#endif
#endif

static inline double bench_ticks_to_ns(uint64_t ticks) {
  return (double)ticks * (1000000000.0 / (double)BENCH_TICKS_PER_SEC);
}

#endif
