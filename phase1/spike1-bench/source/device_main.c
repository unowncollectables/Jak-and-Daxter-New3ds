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

#define BUILD_NUM 7 /* JakP0 Build 7 — Spike 1: ARMv6 check with the trampoline fix for the Build 6 vector-cross fault (numbering shared with Spike 2) */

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

/* Calling generated code — Build 7 mechanism (goal_trampoline.s).
 *
 * Build 6 post-mortem (PROVEN, dump 00000020 + Build 6 ELF
 * disassembly): the old wrappers below this comment were C inline asm
 * that installed the EE base with "mov r10, %[ee]" BEFORE moving the
 * argument operands into r0..r3. GCC is free to allocate an operand
 * to r10 itself — and at the goal_vector_cross call site it did:
 * b (=16) was materialised in sl, "mov sl, <ee>" destroyed it, and
 * "mov r2, sl" delivered the EE base pointer as the b offset. cross
 * faulted at its second vldmia, ip = ee + ee = 0x0040bc40
 * (PC 0x00100178 = cross+0xC, DFSR=5, FAR=0x0040bc40). The audit of
 * the Build 6 ELF showed "mov r2, sl" at ALL five call_goal_3 sites
 * and at call_goal_madd — every multi-operand site was latently
 * broken the same way; cross was simply the first to execute. dot
 * survived by construction (immediates), length by allocation luck.
 *
 * The fix replaces the mechanism, not the instance: the goal_call_*
 * trampolines in goal_trampoline.s are real AAPCS functions that
 * save/restore r10 and d8-d15 (generated code treats the whole VFP
 * file as scratch) around the call. No inline asm remains anywhere
 * in the generated-code call path, so there is no register
 * allocation left to go wrong. */
extern uint32_t goal_call_1f(void *fn, const void *ee, uint32_t a);
extern uint32_t goal_call_2f(void *fn, const void *ee, uint32_t a, uint32_t b);
extern void goal_call_3(void *fn, const void *ee, uint32_t d, uint32_t a, uint32_t b);
extern void goal_call_4(void *fn, const void *ee, uint32_t d, uint32_t a, uint32_t b, uint32_t s);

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
   * it. (In Build 6 it did exactly that: "ARMV6 calling vector-cross"
   * was the log's last line, and the dump + ELF disassembly proved
   * the fault was in the old inline-asm call wrapper, not the
   * generated code — see the trampoline note above. The d8-d15
   * hazard that Build 6's clobber lists guarded against is now
   * handled structurally by the trampolines' vpush/vpop.) */
  setvbuf(log, NULL, _IONBF, 0);
  fprintf(log, "SECTION armv6-backend-check (BONUS: IGenARMv6-generated objects, executed on device)\n");
  /* offsets: A=0 (vec), B=16 (vec), OUT=32, MAT=64 (16 floats), Q=128 */
  float *A = ee, *B = ee + 4, *O = ee + 8, *M = ee + 16, *Q = ee + 32;
  A[0] = 1; A[1] = 2; A[2] = 3; A[3] = 0;
  B[0] = 4; B[1] = 5; B[2] = 6; B[3] = 0;
  /* dot takes (a,b); length takes (a). All calls go through the
   * goal_trampoline.s AAPCS trampolines (Build 7) — no inline asm. */
  fprintf(log, "ARMV6 calling vector-dot\n");
  {
    uint32_t r = goal_call_2f((void *)goal_vector_dot, ee, 0, 16);
    int ok = (r == ubits(32.0f));
    if (!ok) fails++;
    fprintf(log, "ARMV6 vector-dot (1,2,3).(4,5,6) = %g bits=0x%08lx verdict=%s\n", fbits(r), (unsigned long)r, ok ? "PASS" : "FAIL");
  }
  fprintf(log, "ARMV6 calling vector-length\n");
  {
    A[0] = 3; A[1] = 4; A[2] = 0;
    uint32_t r = goal_call_1f((void *)goal_vector_length, ee, 0);
    int ok = (r == ubits(5.0f));
    if (!ok) fails++;
    fprintf(log, "ARMV6 vector-length (3,4,0) = %g verdict=%s\n", fbits(r), ok ? "PASS" : "FAIL");
  }
  fprintf(log, "ARMV6 calling vector-cross\n");
  {
    A[0] = 1; A[1] = 0; A[2] = 0; B[0] = 0; B[1] = 1; B[2] = 0;
    goal_call_3((void *)goal_vector_cross, ee, 32, 0, 16);
    int ok = (O[0] == 0 && O[1] == 0 && O[2] == 1);
    if (!ok) fails++;
    fprintf(log, "ARMV6 vector-cross! x cross y = (%g %g %g) verdict=%s\n", O[0], O[1], O[2], ok ? "PASS" : "FAIL");
  }
  fprintf(log, "ARMV6 calling vector-add\n");
  {
    A[0] = 1; A[1] = 2; A[2] = 3; A[3] = 4; B[0] = 10; B[1] = 20; B[2] = 30; B[3] = 40;
    goal_call_3((void *)goal_vector_add, ee, 32, 0, 16);
    int ok = (O[0] == 11 && O[1] == 22 && O[2] == 33 && O[3] == 44);
    if (!ok) fails++;
    fprintf(log, "ARMV6 vector+! = (%g %g %g %g) verdict=%s\n", O[0], O[1], O[2], O[3], ok ? "PASS" : "FAIL");
    fprintf(log, "ARMV6 calling vector-madd\n");
    goal_call_4((void *)goal_vector_madd, ee, 32, 0, 16, ubits(0.5f));
    ok = (O[0] == 6 && O[1] == 12 && O[2] == 18 && O[3] == 24);
    if (!ok) fails++;
    fprintf(log, "ARMV6 vector+*! scale=0.5 = (%g %g %g %g) verdict=%s\n", O[0], O[1], O[2], O[3], ok ? "PASS" : "FAIL");
  }
  fprintf(log, "ARMV6 calling vector-normalize\n");
  {
    A[0] = 3; A[1] = 4; A[2] = 0; A[3] = 0;
    (void)goal_call_2f((void *)goal_vector_normalize, ee, 0, ubits(1.0f));
    float inv = 1.0f / 5.0f;
    int ok = (ubits(A[0]) == ubits(3.0f * inv) && ubits(A[1]) == ubits(4.0f * inv) && A[2] == 0);
    if (!ok) fails++;
    fprintf(log, "ARMV6 vector-normalize! (3,4,0) = (%g %g %g) verdict=%s\n", A[0], A[1], A[2], ok ? "PASS" : "FAIL");
    fprintf(log, "ARMV6 calling vector-normalize (zero vector)\n");
    A[0] = 0; A[1] = 0; A[2] = 0; A[3] = 0;
    (void)goal_call_2f((void *)goal_vector_normalize, ee, 0, ubits(1.0f));
    ok = (ubits(A[0]) == 0x7fc00000u); /* NaN policy: ARM default NaN, canonical at compare */
    if (!ok) fails++;
    fprintf(log, "ARMV6 normalize(zero) bits=0x%08lx verdict=%s (NaN policy: ARM default NaN expected)\n",
            (unsigned long)ubits(A[0]), ok ? "PASS" : "FAIL");
  }
  fprintf(log, "ARMV6 calling vector-matrix\n");
  {
    for (int i = 0; i < 16; i++) M[i] = (i % 5 == 0) ? 1.0f : 0.0f; /* identity */
    A[0] = 7; A[1] = 8; A[2] = 9; A[3] = 10;
    goal_call_3((void *)goal_vector_matrix, ee, 32, 0, 64);
    int ok = (O[0] == 7 && O[1] == 8 && O[2] == 9 && O[3] == 10);
    if (!ok) fails++;
    fprintf(log, "ARMV6 vector-matrix*! identity = (%g %g %g %g) verdict=%s\n", O[0], O[1], O[2], O[3], ok ? "PASS" : "FAIL");
    fprintf(log, "ARMV6 calling quaternion-mul\n");
    /* quaternion: identity * q = q */
    Q[0] = 0.5f; Q[1] = 0.5f; Q[2] = 0.5f; Q[3] = 0.5f;      /* q at offset 128 */
    A[0] = 0; A[1] = 0; A[2] = 0; A[3] = 1;                    /* identity quat at 0 */
    goal_call_3((void *)goal_quaternion_mul, ee, 32, 0, 128);
    ok = (O[0] == 0.5f && O[1] == 0.5f && O[2] == 0.5f && O[3] == 0.5f);
    if (!ok) fails++;
    fprintf(log, "ARMV6 quaternion*! identity*q = (%g %g %g %g) verdict=%s\n", O[0], O[1], O[2], O[3], ok ? "PASS" : "FAIL");
  }
  fprintf(log, "ARMV6 calling matrix-mul\n");
  {
    /* matrix*! proper: dst=256, a=identity at 64, b at 192 */
    float *B2 = ee + 48;
    for (int i = 0; i < 16; i++) B2[i] = (float)(i + 1);
    goal_call_3((void *)goal_matrix_mul, ee, 256, 64, 192);
    float *D = ee + 64;
    int ok = 1;
    for (int i = 0; i < 16; i++) if (D[i] != (float)(i + 1)) ok = 0;
    if (!ok) fails++;
    fprintf(log, "ARMV6 matrix*! identity*B = B verdict=%s\n", ok ? "PASS" : "FAIL");
  }
  fprintf(log, "ARMV6 summary fails=%d verdict=%s\n", fails, fails == 0 ? "ALL-PASS" : "HAS-FAILS");
  fflush(log);
}
