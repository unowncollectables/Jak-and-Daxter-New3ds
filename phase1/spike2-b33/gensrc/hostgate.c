/* hostgate.c -- PROPER-0 host execution gate (AI-assisted).
 *
 * Runs the gk-lite proof (the same checks the harness runs on
 * hardware, minus the level census) under qemu-arm semihosting:
 * goalc's generated slice + the kernel + the process model,
 * executed end to end on the host before any hardware minute is
 * spent. Build:
 *   arm-none-eabi-gcc -march=armv6k -mtune=mpcore -mfpu=vfpv2 \
 *     -mfloat-abi=hard -specs=rdimon.specs -I<source> \
 *     hostgate.c <source>/gklite.c <source>/gkslice.s \
 *     <source>/gk_asm.s <source>/gk_trampoline.s -o hostgate.elf
 *   qemu-arm -semihosting hostgate.elf
 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "gklite.h"

static void sink(const char* line) { fputs(line, stdout); fflush(stdout); }
static uint32_t ubits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static float fbits(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }

int main(void)
{
	gk_log_sink = sink;
	printf("HOSTGATE begin\n");
	gk_init();

	uint32_t oA = gk_kmalloc_common(64);
	uint32_t oB = gk_kmalloc_common(64);
	uint32_t oO = gk_kmalloc_common(64);
	uint32_t oM = gk_kmalloc_common(256);
	uint32_t oQ = gk_kmalloc_common(64);
	float* A = (float*)(gk_ee_base + oA);
	float* B = (float*)(gk_ee_base + oB);
	float* O = (float*)(gk_ee_base + oO);
	float* M = (float*)(gk_ee_base + oM);
	float* Q = (float*)(gk_ee_base + oQ);
	const void* ee = (const void*)gk_ee_base;
	int fails = 0;
#define FN(name) (const void*)(gk_ee_base + gk_func_value(name))
#define CHK(ok) do { if (!(ok)) fails++; printf("  verdict=%s\n", (ok) ? "PASS" : "FAIL"); } while (0)

	A[0] = 1; A[1] = 2; A[2] = 3; A[3] = 0;
	B[0] = 4; B[1] = 5; B[2] = 6; B[3] = 0;
	{
		uint32_t r = gk_call2(FN("vector-dot"), ee, 0, GK_SYMTAB_OFF, oA, oB);
		printf("vector-dot = %g bits=0x%08lx", fbits(r), (unsigned long)r);
		CHK(r == ubits(32.0f));
	}
	A[0] = 3; A[1] = 4; A[2] = 0; A[3] = 0;
	{
		uint32_t r = gk_call1(FN("vector-length"), ee, 0, GK_SYMTAB_OFF, oA);
		printf("vector-length = %g", fbits(r));
		CHK(r == ubits(5.0f));
	}
	A[0] = 1; A[1] = 0; A[2] = 0; A[3] = 0;
	B[0] = 0; B[1] = 1; B[2] = 0; B[3] = 0;
	gk_call3(FN("vector-cross!"), ee, 0, GK_SYMTAB_OFF, oO, oA, oB);
	printf("vector-cross! = (%g %g %g)", O[0], O[1], O[2]);
	CHK(O[0] == 0 && O[1] == 0 && O[2] == 1);
	A[0] = 1; A[1] = 2; A[2] = 3; A[3] = 4;
	B[0] = 10; B[1] = 20; B[2] = 30; B[3] = 40;
	gk_call3(FN("vector+!"), ee, 0, GK_SYMTAB_OFF, oO, oA, oB);
	printf("vector+! = (%g %g %g %g)", O[0], O[1], O[2], O[3]);
	CHK(O[0] == 11 && O[1] == 22 && O[2] == 33 && O[3] == 44);
	gk_call4(FN("vector+*!"), ee, 0, GK_SYMTAB_OFF, oO, oA, oB, ubits(0.5f));
	printf("vector+*! = (%g %g %g %g)", O[0], O[1], O[2], O[3]);
	CHK(O[0] == 6 && O[1] == 12 && O[2] == 18 && O[3] == 24);
	A[0] = 3; A[1] = 4; A[2] = 0; A[3] = 0;
	gk_call2(FN("vector-normalize!"), ee, 0, GK_SYMTAB_OFF, oA, ubits(1.0f));
	{
		float inv = 1.0f / 5.0f;
		printf("vector-normalize! = (%g %g %g)", A[0], A[1], A[2]);
		CHK(ubits(A[0]) == ubits(3.0f * inv) && ubits(A[1]) == ubits(4.0f * inv) && A[2] == 0);
	}
	A[0] = 0; A[1] = 0; A[2] = 0; A[3] = 0;
	gk_call2(FN("vector-normalize!"), ee, 0, GK_SYMTAB_OFF, oA, ubits(1.0f));
	/* goalc's `/` semantics, NOT the standalone backend's NaN
	 * policy: x/0 saturates to +-FLT_MAX (0x7f7fffff, sign =
	 * xor of operand signs), so the lanes are 0 * FLT_MAX = +0.
	 * The standalone backend chose the ARM default NaN instead;
	 * the game's own semantics win (see build33-worklog). */
	printf("vector-normalize! (zero) bits=0x%08lx", (unsigned long)ubits(A[0]));
	CHK(ubits(A[0]) == 0);
	for (int i = 0; i < 16; i++) M[i] = (i % 5 == 0) ? 1.0f : 0.0f;
	A[0] = 7; A[1] = 8; A[2] = 9; A[3] = 10;
	gk_call3(FN("vector-matrix*!"), ee, 0, GK_SYMTAB_OFF, oO, oA, oM);
	printf("vector-matrix*! = (%g %g %g %g)", O[0], O[1], O[2], O[3]);
	CHK(O[0] == 7 && O[1] == 8 && O[2] == 9 && O[3] == 10);
	Q[0] = 0.5f; Q[1] = 0.5f; Q[2] = 0.5f; Q[3] = 0.5f;
	A[0] = 0; A[1] = 0; A[2] = 0; A[3] = 1;
	gk_call3(FN("quaternion*!"), ee, 0, GK_SYMTAB_OFF, oO, oA, oQ);
	printf("quaternion*! = (%g %g %g %g)", O[0], O[1], O[2], O[3]);
	CHK(O[0] == 0.5f && O[1] == 0.5f && O[2] == 0.5f && O[3] == 0.5f);
	for (int i = 0; i < 16; i++) M[i] = (i % 5 == 0) ? 1.0f : 0.0f;
	for (int i = 0; i < 16; i++) B[i] = (float)(i + 1);
	{
		uint32_t oD = gk_kmalloc_common(256);
		float* D = (float*)(gk_ee_base + oD);
		gk_call3(FN("matrix*!"), ee, 0, GK_SYMTAB_OFF, oD, oM, oB);
		int ok = 1;
		for (int i = 0; i < 16; i++) if (D[i] != (float)(i + 1)) ok = 0;
		printf("matrix*! identity*B = B");
		CHK(ok);
	}
	printf("HOSTGATE math fails=%d\n", fails);

	int pfails = 0;
	uint32_t oCell = gk_kmalloc_common(16);
	int32_t* cell = (int32_t*)(gk_ee_base + oCell);
	{
		uint32_t s0, s1, t, e;
		gk_stats(&s0, &t, &e);
		*cell = 0;
		gk_proc* p = gk_spawn("suspend-test", "gk-proc-suspend-test", oCell);
		if (p) gk_run_all();
		gk_stats(&s1, &t, &e);
		int ok = p && p->state == GK_PROC_RETURNED && p->retval == 222 && *cell == 222 && (s1 - s0) == 1;
		printf("proc suspend/resume state=%s retval=%lu cell=%ld suspends=%lu",
		       p ? gk_state_name(p->state) : "NOSPAWN", p ? (unsigned long)p->retval : 0ul,
		       (long)*cell, (unsigned long)(s1 - s0));
		if (!ok) pfails++;
		printf("  verdict=%s\n", ok ? "PASS" : "FAIL");
	}
	{
		*cell = 0;
		gk_proc* p = gk_spawn("throw-test", "gk-proc-throw-test", oCell);
		if (p) gk_run_all();
		int ok = p && p->state == GK_PROC_THREW && p->throw_code == 77 && *cell == 333;
		printf("proc throw state=%s code=%lu cell=%ld",
		       p ? gk_state_name(p->state) : "NOSPAWN", p ? (unsigned long)p->throw_code : 0ul,
		       (long)*cell);
		if (!ok) pfails++;
		printf("  verdict=%s\n", ok ? "PASS" : "FAIL");
	}
	{
		*cell = 0;
		gk_proc* p = gk_spawn("pool-test", "gk-proc-pool-test", oCell);
		if (p) gk_run_all();
		int ok = p && p->state == GK_PROC_EXITED && *cell > 0 &&
		         (uint32_t)*cell >= p->pool_base && (uint32_t)*cell < p->pool_base + GK_POOL_SIZE &&
		         p->pool_used >= 64;
		printf("proc pool+exit state=%s cell=0x%lx pool_used=%lu",
		       p ? gk_state_name(p->state) : "NOSPAWN", (long)*cell,
		       p ? (unsigned long)p->pool_used : 0ul);
		if (!ok) pfails++;
		printf("  verdict=%s\n", ok ? "PASS" : "FAIL");
	}
	printf("HOSTGATE proc fails=%d\n", pfails);
	gk_census("hostgate");
	printf("HOSTGATE summary verdict=%s\n", (fails == 0 && pfails == 0) ? "ALL-PASS" : "HAS-FAILS");
	return (fails == 0 && pfails == 0) ? 0 : 1;
}
