/* device_main.c — New 3DS entry point for the harness (devkitARM/libctru).
 *
 * NOT built on the host. Build with the P0 skeleton's Makefile flags:
 *   -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft -DJAK_ON_3DS
 * link bench.c + jak_math_scalar.c + jak_math_ref.c + this file.
 *
 * Behaviour (house style, mirrors jak-phase0-scope.md §1.2.8):
 *   - line 1 of the SD log is the build number (BUILD_NUM below),
 *   - log goes to sdmc:/jakp0-s1-log.txt, flushed after every section,
 *   - a crash before completion leaves the partial log + the marker
 *     file sdmc:/jakp0-s1-crash.txt (written at start, its text updated
 *     to name the current phase as the run advances, deleted on success),
 *   - bottom screen shows progress; START exits after the run.
 */
#ifdef JAK_ON_3DS
#include <3ds.h>
#include <stdio.h>

#define BUILD_NUM 6 /* JakP0 Build 6 — Spike 1 rerun: math soak (incl. SOAK-REAL) + ARMv6 check with the Build 3 crash fix (numbering shared with Spike 2) */

extern int bench_main(int argc, char **argv);
static void armv6_check(FILE *log);

int main(int argc, char **argv) {
  (void)argc;
  (void)argv;
  osSetSpeedupEnable(true); /* New 3DS profile: 804 MHz + L2 cache on */
  gfxInitDefault();
  consoleInit(GFX_BOTTOM, NULL);
  printf("JakP0 Spike1 math bench — Build %d\n", BUILD_NUM);
  printf("running... (log -> sdmc:/jakp0-s1-log.txt)\n");

  FILE *crash = fopen("sdmc:/jakp0-s1-crash.txt", "w");
  if (crash) {
    fprintf(crash, "build %d started, did not finish\n", BUILD_NUM);
    fclose(crash);
  }
  FILE *log = fopen("sdmc:/jakp0-s1-log.txt", "w");
  if (!log) {
    printf("FATAL: cannot open SD log\n");
  } else {
    fprintf(log, "%d\n", BUILD_NUM); /* line 1: build number */
    fflush(log);
    /* bench.c writes to stdout; on device, stdout is the console.
     * Redirect: freopen the log over stdout so the harness code is
     * identical on every platform. */
    freopen("sdmc:/jakp0-s1-log.txt", "a", stdout);
    char *args[] = {"bench", "4", NULL}; /* scale 4: keep device run < 2 min */
    bench_main(2, args);
    fflush(stdout);
    /* Phase marker: if the process dies inside the ARMv6 check, the
     * sentinel left behind names the phase instead of the generic
     * "did not finish" (Build 3 forensics, phase1 crash investigation:
     * the original sentinel could not distinguish a bench crash from
     * an armv6-check crash). */
    {
      FILE *ph = fopen("sdmc:/jakp0-s1-crash.txt", "w");
      if (ph) {
        fprintf(ph, "build %d: bench complete, armv6 check in progress\n", BUILD_NUM);
        fclose(ph);
      }
    }
    {
      FILE *log2 = fopen("sdmc:/jakp0-s1-log.txt", "a");
      if (log2) { armv6_check(log2); fclose(log2); }
    }
    fclose(log);
    remove("sdmc:/jakp0-s1-crash.txt");
    consoleInit(GFX_BOTTOM, NULL); /* restore stdout to the bottom-screen console */
  }
  printf("DONE — log written. Press START to exit.\n");
  while (aptMainLoop()) {
    hidScanInput();
    if (hidKeysDown() & KEY_START)
      break;
    gfxFlushBuffers();
    gfxSwapBuffers();
    gspWaitForVBlank();
  }
  gfxExit();
  return 0;
}
#endif

/* ---- BONUS (Build 3): execute the ARMv6-backend-generated math-slice
 * objects on device. The generated functions use the GOAL convention
 * (offsets in r0.., r10 = EE base), so each call goes through a wrapper
 * that installs r10 and restores it after. Results are compared
 * bit-exact against the same computations in C float arithmetic and
 * appended to the same SD log. See phase1/armv6-backend/COVERAGE.md. */
#include <math.h>
#include <stdint.h>
#include <string.h>
extern void goal_vector_dot(void);
extern void goal_vector_length(void);
extern void goal_vector_cross(void);
extern void goal_vector_add(void);
extern void goal_vector_madd(void);
extern void goal_vector_normalize(void);
extern void goal_vector_matrix(void);
extern void goal_quaternion_mul(void);
extern void goal_matrix_mul(void);

static uint32_t call_goal_1f(const void *ee, void *fn, uint32_t a) {
  uint32_t out;
  __asm__ volatile("push {r10}\n\tmov r10, %[ee]\n\tmov r0, %[a]\n\tblx %[f]\n\tmov %[o], r0\n\tpop {r10}"
                   : [o] "=r"(out)
                   : [ee] "r"(ee), [a] "r"(a), [f] "r"(fn)
                   : "r0", "r1", "r2", "r3", "r12", "lr", "d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7", "d8", "d9", "d10", "d11", "d12", "d13", "d14", "d15",
                     "memory", "cc");
  return out;
}
static void call_goal_3(const void *ee, void *fn, uint32_t d, uint32_t a, uint32_t b) {
  __asm__ volatile("push {r10}\n\tmov r10, %[ee]\n\tmov r0, %[d]\n\tmov r1, %[a]\n\tmov r2, %[b]\n\tblx %[f]\n\tpop {r10}"
                   :
                   : [ee] "r"(ee), [d] "r"(d), [a] "r"(a), [b] "r"(b), [f] "r"(fn)
                   : "r0", "r1", "r2", "r3", "r12", "lr", "d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7", "d8", "d9", "d10", "d11", "d12", "d13", "d14", "d15",
                     "memory", "cc");
}
static void call_goal_madd(const void *ee, uint32_t d, uint32_t a, uint32_t b, uint32_t scale_bits) {
  __asm__ volatile("push {r10}\n\tmov r10, %[ee]\n\tmov r0, %[d]\n\tmov r1, %[a]\n\tmov r2, %[b]\n\tmov r3, %[s]\n\tbl goal_vector_madd\n\tpop {r10}"
                   :
                   : [ee] "r"(ee), [d] "r"(d), [a] "r"(a), [b] "r"(b), [s] "r"(scale_bits)
                   : "r0", "r1", "r2", "r3", "r12", "lr", "d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7", "d8", "d9", "d10", "d11", "d12", "d13", "d14", "d15",
                     "memory", "cc");
}
static void call_goal_norm(const void *ee, uint32_t v, uint32_t scale_bits) {
  __asm__ volatile("push {r10}\n\tmov r10, %[ee]\n\tmov r0, %[v]\n\tmov r1, %[s]\n\tbl goal_vector_normalize\n\tpop {r10}"
                   :
                   : [ee] "r"(ee), [v] "r"(v), [s] "r"(scale_bits)
                   : "r0", "r1", "r2", "r3", "r12", "lr", "d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7", "d8", "d9", "d10", "d11", "d12", "d13", "d14", "d15",
                     "memory", "cc");
}

static float fbits(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }
static uint32_t ubits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }

static void armv6_check(FILE *log) {
  static float ee[1024] __attribute__((aligned(16)));
  memset(ee, 0, sizeof ee);
  int fails = 0;
  /* Forensics (Build 3 crash investigation): this log stream is
   * UNBUFFERED and every generated-code call is preceded by a flushed
   * "calling" breadcrumb. In Build 3 the whole section rode in a
   * stdio buffer that never reached the card when the process died
   * inside this function — the log showed a complete bench and no
   * section at all, and the crash could not be localised. Never again:
   * if a generated function faults, the last breadcrumb on disk names
   * it. The call wrappers above also declare d8-d15 clobbered: the
   * IGenARMv6 allocator treats the full VFP file as scratch, and if
   * generated code trashes a callee-saved VFP register the surrounding
   * C/libc state corrupts — the prime suspect mechanism for the
   * Build 3 death. Declaring the full file costs nothing here. */
  setvbuf(log, NULL, _IONBF, 0);
  fprintf(log, "SECTION armv6-backend-check (BONUS: IGenARMv6-generated objects, executed on device)\n");
  /* offsets: A=0 (vec), B=16 (vec), OUT=32, MAT=64 (16 floats), Q=128 */
  float *A = ee, *B = ee + 4, *O = ee + 8, *M = ee + 16, *Q = ee + 32;
  A[0] = 1; A[1] = 2; A[2] = 3; A[3] = 0;
  B[0] = 4; B[1] = 5; B[2] = 6; B[3] = 0;
  /* dot takes (a,b) via an explicit two-arg wrapper; length takes (a) */
  fprintf(log, "ARMV6 calling vector-dot\n");
  {
    uint32_t r;
    __asm__ volatile("push {r10}\n\tmov r10, %[ee]\n\tmov r0, #0\n\tmov r1, #16\n\tbl goal_vector_dot\n\tmov %[o], r0\n\tpop {r10}"
                     : [o] "=r"(r)
                     : [ee] "r"(ee)
                     : "r0", "r1", "r2", "r3", "r12", "lr", "d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7", "d8", "d9", "d10", "d11", "d12", "d13", "d14", "d15", "memory", "cc");
    int ok = (r == ubits(32.0f));
    if (!ok) fails++;
    fprintf(log, "ARMV6 vector-dot (1,2,3).(4,5,6) = %g bits=0x%08lx verdict=%s\n", fbits(r), (unsigned long)r, ok ? "PASS" : "FAIL");
  }
  fprintf(log, "ARMV6 calling vector-length\n");
  {
    A[0] = 3; A[1] = 4; A[2] = 0;
    uint32_t r = call_goal_1f(ee, (void *)goal_vector_length, 0);
    int ok = (r == ubits(5.0f));
    if (!ok) fails++;
    fprintf(log, "ARMV6 vector-length (3,4,0) = %g verdict=%s\n", fbits(r), ok ? "PASS" : "FAIL");
  }
  fprintf(log, "ARMV6 calling vector-cross\n");
  {
    A[0] = 1; A[1] = 0; A[2] = 0; B[0] = 0; B[1] = 1; B[2] = 0;
    call_goal_3(ee, (void *)goal_vector_cross, 32, 0, 16);
    int ok = (O[0] == 0 && O[1] == 0 && O[2] == 1);
    if (!ok) fails++;
    fprintf(log, "ARMV6 vector-cross! x cross y = (%g %g %g) verdict=%s\n", O[0], O[1], O[2], ok ? "PASS" : "FAIL");
  }
  fprintf(log, "ARMV6 calling vector-add\n");
  {
    A[0] = 1; A[1] = 2; A[2] = 3; A[3] = 4; B[0] = 10; B[1] = 20; B[2] = 30; B[3] = 40;
    call_goal_3(ee, (void *)goal_vector_add, 32, 0, 16);
    int ok = (O[0] == 11 && O[1] == 22 && O[2] == 33 && O[3] == 44);
    if (!ok) fails++;
    fprintf(log, "ARMV6 vector+! = (%g %g %g %g) verdict=%s\n", O[0], O[1], O[2], O[3], ok ? "PASS" : "FAIL");
    fprintf(log, "ARMV6 calling vector-madd\n");
    call_goal_madd(ee, 32, 0, 16, ubits(0.5f));
    ok = (O[0] == 6 && O[1] == 12 && O[2] == 18 && O[3] == 24);
    if (!ok) fails++;
    fprintf(log, "ARMV6 vector+*! scale=0.5 = (%g %g %g %g) verdict=%s\n", O[0], O[1], O[2], O[3], ok ? "PASS" : "FAIL");
  }
  fprintf(log, "ARMV6 calling vector-normalize\n");
  {
    A[0] = 3; A[1] = 4; A[2] = 0; A[3] = 0;
    call_goal_norm(ee, 0, ubits(1.0f));
    float inv = 1.0f / 5.0f;
    int ok = (ubits(A[0]) == ubits(3.0f * inv) && ubits(A[1]) == ubits(4.0f * inv) && A[2] == 0);
    if (!ok) fails++;
    fprintf(log, "ARMV6 vector-normalize! (3,4,0) = (%g %g %g) verdict=%s\n", A[0], A[1], A[2], ok ? "PASS" : "FAIL");
    fprintf(log, "ARMV6 calling vector-normalize (zero vector)\n");
    A[0] = 0; A[1] = 0; A[2] = 0; A[3] = 0;
    call_goal_norm(ee, 0, ubits(1.0f));
    ok = (ubits(A[0]) == 0x7fc00000u); /* NaN policy: ARM default NaN, canonical at compare */
    if (!ok) fails++;
    fprintf(log, "ARMV6 normalize(zero) bits=0x%08lx verdict=%s (NaN policy: ARM default NaN expected)\n",
            (unsigned long)ubits(A[0]), ok ? "PASS" : "FAIL");
  }
  fprintf(log, "ARMV6 calling vector-matrix\n");
  {
    for (int i = 0; i < 16; i++) M[i] = (i % 5 == 0) ? 1.0f : 0.0f; /* identity */
    A[0] = 7; A[1] = 8; A[2] = 9; A[3] = 10;
    call_goal_3(ee, (void *)goal_vector_matrix, 32, 0, 64);
    int ok = (O[0] == 7 && O[1] == 8 && O[2] == 9 && O[3] == 10);
    if (!ok) fails++;
    fprintf(log, "ARMV6 vector-matrix*! identity = (%g %g %g %g) verdict=%s\n", O[0], O[1], O[2], O[3], ok ? "PASS" : "FAIL");
    fprintf(log, "ARMV6 calling quaternion-mul\n");
    /* quaternion: identity * q = q */
    Q[0] = 0.5f; Q[1] = 0.5f; Q[2] = 0.5f; Q[3] = 0.5f;      /* q at offset 128 */
    A[0] = 0; A[1] = 0; A[2] = 0; A[3] = 1;                    /* identity quat at 0 */
    call_goal_3(ee, (void *)goal_quaternion_mul, 32, 0, 128);
    ok = (O[0] == 0.5f && O[1] == 0.5f && O[2] == 0.5f && O[3] == 0.5f);
    if (!ok) fails++;
    fprintf(log, "ARMV6 quaternion*! identity*q = (%g %g %g %g) verdict=%s\n", O[0], O[1], O[2], O[3], ok ? "PASS" : "FAIL");
  }
  fprintf(log, "ARMV6 calling matrix-mul\n");
  {
    /* matrix*! proper: dst=256, a=identity at 64, b at 192 */
    float *B2 = ee + 48;
    for (int i = 0; i < 16; i++) B2[i] = (float)(i + 1);
    call_goal_3(ee, (void *)goal_matrix_mul, 256, 64, 192);
    float *D = ee + 64;
    int ok = 1;
    for (int i = 0; i < 16; i++) if (D[i] != (float)(i + 1)) ok = 0;
    if (!ok) fails++;
    fprintf(log, "ARMV6 matrix*! identity*B = B verdict=%s\n", ok ? "PASS" : "FAIL");
  }
  fprintf(log, "ARMV6 summary fails=%d verdict=%s\n", fails, fails == 0 ? "ALL-PASS" : "HAS-FAILS");
  fflush(log);
}
