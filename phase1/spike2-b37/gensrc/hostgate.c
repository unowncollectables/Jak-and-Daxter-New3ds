/* hostgate.c -- PROPER-0 + PROPER-1 host execution gate
 * (AI-assisted).
 *
 * Runs the gk-lite proof (the same checks the harness runs on
 * hardware, minus the level loads/census) under qemu-arm
 * semihosting: the generated slices + the kernel + the process
 * model, executed by the real ARM code. Build 35 extends
 * Build 33's gate with the rung-1 checks: free-list kmalloc
 * discipline, statics record fixups, the format service,
 * gk-new type construction, catch frames, and the pool free
 * list. The math and PROPER-0 process sections are Build 33's,
 * unchanged (same vectors, same bit-exact expectations, same
 * spawn-one-run-one pattern with a common-heap result cell).
 *
 * Build (from spike2-b35/):
 *   arm-none-eabi-gcc -march=armv6k -mtune=mpcore -mfpu=vfpv2 \
 *     -mfloat-abi=hard -specs=rdimon.specs -O1 -g \
 *     -I source -o /tmp/proper1-hostgate.elf \
 *     gensrc/hostgate.c source/gklite.c source/gkslice.s \
 *     source/gkslice1.s source/gk_asm.s source/gk_trampoline.s
 *   qemu-arm /tmp/proper1-hostgate.elf
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#include "gklite.h"

static int fails;

static void sink(const char* line)
{
	fputs(line, stdout);
	fflush(stdout);
}

/* capture sink for the format check: forwards to stdout and
 * records the lines the format service emits */
static char fmt_capture[512];
static int fmt_armed;

static void capture_sink(const char* line)
{
	sink(line);
	if (fmt_armed)
		strncat(fmt_capture, line, sizeof(fmt_capture) - strlen(fmt_capture) - 1);
}

static uint32_t ubits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static float fbits(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }
static uint32_t ee_word(uint32_t off) { return *(uint32_t*)(gk_ee_base + off); }

#define FN(name) (const void*)(gk_ee_base + gk_func_value(name))

static void check_line(const char* text, int ok)
{
	if (!ok) fails++;
	printf("%s verdict=%s\n", text, ok ? "PASS" : "FAIL");
	fflush(stdout);
}

/* ---------------- rung-1 C-side checks ---------------- */

static void alloc_checks(void)
{
	const uint32_t C = GK_COMMON_OFF;
	char d[224];
	uint32_t a = gk_kmalloc_common(256);
	uint32_t b = gk_kmalloc_common(256);
	uint32_t c = gk_kmalloc_common(256);
	snprintf(d, sizeof(d), "PROPER alloc first-fit A=0x%lx B=0x%lx C=0x%lx want 0x%lx/0x%lx/0x%lx",
	         (unsigned long)a, (unsigned long)b, (unsigned long)c,
	         (unsigned long)(C + 8), (unsigned long)(C + 272),
	         (unsigned long)(C + 536));
	check_line(d, a == C + 8 && b == C + 272 && c == C + 536);

	gk_kfree_common(a);
	gk_kfree_common(b);
	uint32_t dd = gk_kmalloc_common(512);
	snprintf(d, sizeof(d), "PROPER alloc coalesce D=0x%lx want 0x%lx (coalesced 520-byte block, no split)",
	         (unsigned long)dd, (unsigned long)(C + 8));
	check_line(d, dd == C + 8);

	gk_kfree_common(c);
	gk_kfree_common(dd);
	uint32_t e = gk_kmalloc_common(512);
	snprintf(d, sizeof(d), "PROPER alloc restore E=0x%lx want 0x%lx (heap coalesced back to one block)",
	         (unsigned long)e, (unsigned long)(C + 8));
	check_line(d, e == C + 8);
	gk_kfree_common(e);

	int stable = 1;
	for (int i = 0; i < 200; i++)
	{
		uint32_t x = gk_kmalloc_common(96);
		uint32_t y = gk_kmalloc_common(48);
		if (!x || !y) { stable = 0; break; }
		gk_kfree_common(x);
		gk_kfree_common(y);
	}
	uint32_t oom = gk_kmalloc_common(2u * 1024u * 1024u);
	snprintf(d, sizeof(d), "PROPER alloc churn+oom churn-stable=%d oom=0x%lx want oom=0",
	         stable, (unsigned long)oom);
	check_line(d, stable && oom == 0);
}

static void statics_format_new_checks(void)
{
	char d[256];
	const void* ee = (const void*)gk_ee_base;

	/* statics record fixups, read back from the EE block */
	uint32_t rec = gk_sym_value("*proper-rec*");
	uint32_t dot_cell = GK_SYMTAB_OFF +
		(GK_SYM_RESERVED + (uint32_t)gk_sym_index("vector-dot")) * GK_SYM_SLOT;
	snprintf(d, sizeof(d), "PROPER statics fixup rec=0x%lx hdr=0x%lx sym=0x%lx fn=0x%lx ty=0x%lx num=%lu",
	         (unsigned long)rec, (unsigned long)ee_word(rec + 0),
	         (unsigned long)ee_word(rec + 4), (unsigned long)ee_word(rec + 8),
	         (unsigned long)ee_word(rec + 12), (unsigned long)ee_word(rec + 16));
	check_line(d, rec >= GK_STATIC_OFF && rec < GK_STATIC_OFF + GK_STATIC_REGION && /* placement is the compiler's (goalc-regenerated) */
	           ee_word(rec + 0) == gk_type_offset("proper-rec") &&
	           ee_word(rec + 4) == dot_cell &&
	           ee_word(rec + 8) == gk_func_value("vector-dot") &&
	           ee_word(rec + 12) == gk_type_offset("proper-pair") &&
	           ee_word(rec + 16) == 1234);
	{
		uint32_t r = gk_call1(FN("gk-rec-num"), ee, 0, GK_SYMTAB_OFF, 0);
		snprintf(d, sizeof(d), "PROPER statics gk-rec-num = %lu want 1234",
		         (unsigned long)r);
		check_line(d, r == 1234);
	}

	/* format service: capture the rendered line */
	fmt_capture[0] = 0;
	fmt_armed = 1;
	gk_log_sink = capture_sink;
	uint32_t flen = gk_call1(FN("gk-fmt-test"), ee, 0, GK_SYMTAB_OFF, 0);
	fmt_armed = 0;
	gk_log_sink = sink;
	snprintf(d, sizeof(d), "PROPER format gk-format len=%lu want 43 line=\"PROPER-FMT val=4242 hex=abc str=jak-one end\"",
	         (unsigned long)flen);
	check_line(d, flen == 43 &&
	           strcmp(fmt_capture, "PROPER-FMT val=4242 hex=abc str=jak-one end\n") == 0);

	/* gk-new type construction on the pristine common heap */
	uint32_t p1 = gk_call2(FN("gk-make-pair"), ee, 0, GK_SYMTAB_OFF, 40, 2);
	uint32_t p2 = gk_call2(FN("gk-make-pair"), ee, 0, GK_SYMTAB_OFF, 1, 1);
	snprintf(d, sizeof(d), "PROPER new pair p1=0x%lx p2=0x%lx hdr=0x%lx f=(%lu,%lu)/(%lu,%lu)",
	         (unsigned long)p1, (unsigned long)p2, (unsigned long)ee_word(p1),
	         (unsigned long)ee_word(p1 + 4), (unsigned long)ee_word(p1 + 8),
	         (unsigned long)ee_word(p2 + 4), (unsigned long)ee_word(p2 + 8));
	check_line(d, p1 == GK_COMMON_OFF + 8 && p2 == p1 + 24 &&
	           ee_word(p1) == gk_type_offset("proper-pair") &&
	           ee_word(p1 + 4) == 40 && ee_word(p1 + 8) == 2 &&
	           ee_word(p2 + 4) == 1 && ee_word(p2 + 8) == 1);
	gk_kfree_common(p1);
	uint32_t p3 = gk_call2(FN("gk-make-pair"), ee, 0, GK_SYMTAB_OFF, 7, 7);
	snprintf(d, sizeof(d), "PROPER new reuse p3=0x%lx want == p1 (0x%lx), fields=(%lu,%lu)",
	         (unsigned long)p3, (unsigned long)p1,
	         (unsigned long)ee_word(p3 + 4), (unsigned long)ee_word(p3 + 8));
	check_line(d, p3 == p1 && ee_word(p3 + 4) == 7 && ee_word(p3 + 8) == 7);
	gk_kfree_common(p2);
	gk_kfree_common(p3);
}

/* ---------------- Build 33 math (regression) ---------------- */

static void math_checks(void)
{
	const void* ee = (const void*)gk_ee_base;
	char d[224];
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

	A[0] = 1; A[1] = 2; A[2] = 3; A[3] = 0;
	B[0] = 4; B[1] = 5; B[2] = 6; B[3] = 0;
	{
		uint32_t r = gk_call2(FN("vector-dot"), ee, 0, GK_SYMTAB_OFF, oA, oB);
		snprintf(d, sizeof(d), "PROPER math vector-dot (1,2,3).(4,5,6) = %g bits=0x%08lx",
		         fbits(r), (unsigned long)r);
		check_line(d, r == ubits(32.0f));
	}
	A[0] = 3; A[1] = 4; A[2] = 0; A[3] = 0;
	{
		uint32_t r = gk_call1(FN("vector-length"), ee, 0, GK_SYMTAB_OFF, oA);
		snprintf(d, sizeof(d), "PROPER math vector-length (3,4,0) = %g", fbits(r));
		check_line(d, r == ubits(5.0f));
	}
	A[0] = 1; A[1] = 0; A[2] = 0; A[3] = 0;
	B[0] = 0; B[1] = 1; B[2] = 0; B[3] = 0;
	gk_call3(FN("vector-cross!"), ee, 0, GK_SYMTAB_OFF, oO, oA, oB);
	snprintf(d, sizeof(d), "PROPER math vector-cross! x cross y = (%g %g %g)", O[0], O[1], O[2]);
	check_line(d, O[0] == 0 && O[1] == 0 && O[2] == 1);
	A[0] = 1; A[1] = 2; A[2] = 3; A[3] = 4;
	B[0] = 10; B[1] = 20; B[2] = 30; B[3] = 40;
	gk_call3(FN("vector+!"), ee, 0, GK_SYMTAB_OFF, oO, oA, oB);
	snprintf(d, sizeof(d), "PROPER math vector+! = (%g %g %g %g)", O[0], O[1], O[2], O[3]);
	check_line(d, O[0] == 11 && O[1] == 22 && O[2] == 33 && O[3] == 44);
	gk_call4(FN("vector+*!"), ee, 0, GK_SYMTAB_OFF, oO, oA, oB, ubits(0.5f));
	snprintf(d, sizeof(d), "PROPER math vector+*! scale=0.5 = (%g %g %g %g)", O[0], O[1], O[2], O[3]);
	check_line(d, O[0] == 6 && O[1] == 12 && O[2] == 18 && O[3] == 24);
	A[0] = 3; A[1] = 4; A[2] = 0; A[3] = 0;
	gk_call2(FN("vector-normalize!"), ee, 0, GK_SYMTAB_OFF, oA, ubits(1.0f));
	{
		float inv = 1.0f / 5.0f;
		snprintf(d, sizeof(d), "PROPER math vector-normalize! (3,4,0) = (%g %g %g)", A[0], A[1], A[2]);
		check_line(d, ubits(A[0]) == ubits(3.0f * inv) &&
		           ubits(A[1]) == ubits(4.0f * inv) && A[2] == 0);
	}
	A[0] = 0; A[1] = 0; A[2] = 0; A[3] = 0;
	gk_call2(FN("vector-normalize!"), ee, 0, GK_SYMTAB_OFF, oA, ubits(1.0f));
	snprintf(d, sizeof(d), "PROPER math vector-normalize! (zero) bits=0x%08lx (goalc div semantics: +0 expected)",
	         (unsigned long)ubits(A[0]));
	check_line(d, ubits(A[0]) == 0);
	for (int i = 0; i < 16; i++) M[i] = (i % 5 == 0) ? 1.0f : 0.0f;
	A[0] = 7; A[1] = 8; A[2] = 9; A[3] = 10;
	gk_call3(FN("vector-matrix*!"), ee, 0, GK_SYMTAB_OFF, oO, oA, oM);
	snprintf(d, sizeof(d), "PROPER math vector-matrix*! identity = (%g %g %g %g)", O[0], O[1], O[2], O[3]);
	check_line(d, O[0] == 7 && O[1] == 8 && O[2] == 9 && O[3] == 10);
	Q[0] = 0.5f; Q[1] = 0.5f; Q[2] = 0.5f; Q[3] = 0.5f;
	A[0] = 0; A[1] = 0; A[2] = 0; A[3] = 1;
	gk_call3(FN("quaternion*!"), ee, 0, GK_SYMTAB_OFF, oO, oA, oQ);
	snprintf(d, sizeof(d), "PROPER math quaternion*! identity*q = (%g %g %g %g)", O[0], O[1], O[2], O[3]);
	check_line(d, O[0] == 0.5f && O[1] == 0.5f && O[2] == 0.5f && O[3] == 0.5f);
	for (int i = 0; i < 16; i++) M[i] = (i % 5 == 0) ? 1.0f : 0.0f;
	for (int i = 0; i < 16; i++) B[i] = (float)(i + 1);
	{
		uint32_t oD = gk_kmalloc_common(256);
		float* D = (float*)(gk_ee_base + oD);
		gk_call3(FN("matrix*!"), ee, 0, GK_SYMTAB_OFF, oD, oM, oB);
		int ok = 1;
		for (int i = 0; i < 16; i++) if (D[i] != (float)(i + 1)) ok = 0;
		snprintf(d, sizeof(d), "PROPER math matrix*! identity*B = B");
		check_line(d, ok);
	}
}

/* ---------------- process checks (B33 + rung 1) ---------------- */

static int32_t* cellp;
static uint32_t cell_off;

static gk_proc* run_one(const char* pname, const char* fname)
{
	memset(gk_ee_base + cell_off, 0, 32);
	gk_proc* p = gk_spawn(pname, fname, cell_off);
	if (p) gk_run_all();
	return p;
}

static void proc_checks(void)
{
	char d[256];
	cell_off = gk_kmalloc_common(32);
	cellp = (int32_t*)(gk_ee_base + cell_off);
	uint32_t ps0, pt0, pe0, ph0 = gk_catch_hits();
	gk_stats(&ps0, &pt0, &pe0);

	/* B33 check 1: spawn / suspend / resume */
	{
		uint32_t s0, t0, e0, s1, t1, e1;
		gk_stats(&s0, &t0, &e0);
		gk_proc* p = run_one("suspend-test", "gk-proc-suspend-test");
		gk_stats(&s1, &t1, &e1);
		snprintf(d, sizeof(d), "PROPER proc suspend/resume state=%s retval=%lu cell=%ld suspends=%lu",
		         p ? gk_state_name(p->state) : "NOSPAWN",
		         p ? (unsigned long)p->retval : 0ul, (long)cellp[0],
		         (unsigned long)(s1 - s0));
		check_line(d, p && p->state == GK_PROC_RETURNED && p->retval == 222 &&
		           cellp[0] == 222 && (s1 - s0) == 1);
	}
	/* B33 check 2: throw across the process boundary */
	{
		gk_proc* p = run_one("throw-test", "gk-proc-throw-test");
		snprintf(d, sizeof(d), "PROPER proc throw state=%s code=%lu cell=%ld",
		         p ? gk_state_name(p->state) : "NOSPAWN",
		         p ? (unsigned long)p->throw_code : 0ul, (long)cellp[0]);
		check_line(d, p && p->state == GK_PROC_THREW && p->throw_code == 77 &&
		           cellp[0] == 333);
	}
	/* B33 check 3: pool alloc + exit (pool_used is now span
	 * accounting: 64 payload + 8 header = 72) */
	{
		gk_proc* p = run_one("pool-test", "gk-proc-pool-test");
		snprintf(d, sizeof(d), "PROPER proc pool+exit state=%s cell=0x%lx pool_used=%lu",
		         p ? gk_state_name(p->state) : "NOSPAWN", (long)cellp[0],
		         p ? (unsigned long)p->pool_used : 0ul);
		check_line(d, p && p->state == GK_PROC_EXITED && cellp[0] > 0 &&
		           (uint32_t)cellp[0] >= p->pool_base &&
		           (uint32_t)cellp[0] < p->pool_base + GK_POOL_SIZE &&
		           p->pool_used >= 64);
	}
	/* rung 1: catch frame on the process' own stack */
	{
		gk_proc* p = run_one("catch-test", "gk-proc-catch-test");
		snprintf(d, sizeof(d), "PROPER proc catch-frame state=%s retval=%lu cell=%ld hits-delta=%lu",
		         p ? gk_state_name(p->state) : "NOSPAWN",
		         p ? (unsigned long)p->retval : 0ul, (long)cellp[0],
		         (unsigned long)(gk_catch_hits() - ph0));
		check_line(d, p && p->state == GK_PROC_RETURNED && p->retval == 777 &&
		           cellp[0] == 777);
	}
	/* rung 1: nested catch frames */
	{
		gk_proc* p = run_one("catch-nested-test", "gk-proc-catch-nested-test");
		snprintf(d, sizeof(d), "PROPER proc catch-nested state=%s retval=%lu cells=(%ld,%ld)",
		         p ? gk_state_name(p->state) : "NOSPAWN",
		         p ? (unsigned long)p->retval : 0ul,
		         (long)cellp[0], (long)cellp[1]);
		check_line(d, p && p->state == GK_PROC_RETURNED && p->retval == 999 &&
		           cellp[0] == 555 && cellp[1] == 666);
	}
	/* rung 1: a throw with no matching frame keeps B33 semantics */
	{
		gk_proc* p = run_one("catch-miss-test", "gk-proc-catch-miss-test");
		snprintf(d, sizeof(d), "PROPER proc catch-miss state=%s code=%lu cell=%ld",
		         p ? gk_state_name(p->state) : "NOSPAWN",
		         p ? (unsigned long)p->throw_code : 0ul, (long)cellp[0]);
		check_line(d, p && p->state == GK_PROC_THREW && p->throw_code == 888 &&
		           cellp[0] == 0);
	}
	/* rung 1: pool free list + catch depth, from GOAL */
	{
		gk_proc* p = run_one("pool-fl-test", "gk-proc-pool-fl-test");
		snprintf(d, sizeof(d), "PROPER proc pool-freelist state=%s retval=%lu cells=(0x%lx,0x%lx,0x%lx,%ld,%ld) pool=0x%lx",
		         p ? gk_state_name(p->state) : "NOSPAWN",
		         p ? (unsigned long)p->retval : 0ul,
		         (unsigned long)(uint32_t)cellp[0], (unsigned long)(uint32_t)cellp[1],
		         (unsigned long)(uint32_t)cellp[2], (long)cellp[3], (long)cellp[4],
		         p ? (unsigned long)p->pool_base : 0ul);
		check_line(d, p && p->state == GK_PROC_RETURNED && p->retval == 4242 &&
		           (uint32_t)cellp[0] == p->pool_base + 8 &&
		           (uint32_t)cellp[1] == p->pool_base + 80 &&
		           (uint32_t)cellp[2] == p->pool_base + 8 &&
		           cellp[3] == 1 && cellp[4] == 0);
	}
	/* accounting across the whole proc section */
	{
		uint32_t ps1, pt1, pe1;
		gk_stats(&ps1, &pt1, &pe1);
		snprintf(d, sizeof(d), "PROPER proc catch-accounting throws=%lu hits=%lu exits=%lu",
		         (unsigned long)(pt1 - pt0), (unsigned long)(gk_catch_hits() - ph0),
		         (unsigned long)(pe1 - pe0));
		check_line(d, (pt1 - pt0) == 5 && (gk_catch_hits() - ph0) == 3 &&
		           (pe1 - pe0) == 1);
	}
}

/* ---------------- PROPER-2 (Build 37) rung-2 checks ---------------- */

static void proper2_checks(void)
{
	char d[320];
	const void* ee = (const void*)gk_ee_base;

	/* compiler-emitted record statics, second form: the
	 * static-construction object must carry the same record
	 * values as *proper-rec* (which arrived by top-level
	 * set!), with its own num. */
	{
		uint32_t rec2 = gk_sym_value("*proper-rec2*");
		uint32_t dot_cell = GK_SYMTAB_OFF +
			(GK_SYM_RESERVED + (uint32_t)gk_sym_index("vector-dot")) * GK_SYM_SLOT;
		uint32_t r = rec2 ? gk_call1(FN("gk-rec2-num"), ee, 0, GK_SYMTAB_OFF, 0) : 0;
		snprintf(d, sizeof(d), "PROPER2 statics rec2 rec=0x%lx hdr=0x%lx sym=0x%lx fn=0x%lx ty=0x%lx num=%lu gk-rec2-num=%lu",
		         (unsigned long)rec2,
		         rec2 ? (unsigned long)ee_word(rec2 + 0) : 0ul,
		         rec2 ? (unsigned long)ee_word(rec2 + 4) : 0ul,
		         rec2 ? (unsigned long)ee_word(rec2 + 8) : 0ul,
		         rec2 ? (unsigned long)ee_word(rec2 + 12) : 0ul,
		         rec2 ? (unsigned long)ee_word(rec2 + 16) : 0ul,
		         (unsigned long)r);
		check_line(d, rec2 != 0 &&
		           ee_word(rec2 + 0) == gk_type_offset("proper-rec") &&
		           ee_word(rec2 + 4) == dot_cell &&
		           ee_word(rec2 + 8) == 0 && /* a function value is not a static constant in GOAL: unset */
		           ee_word(rec2 + 12) == gk_type_offset("proper-pair") &&
		           ee_word(rec2 + 16) == 777 && r == 777);
	}

	/* format with the real ~ syntax: #t destination */
	{
		fmt_capture[0] = 0;
		fmt_armed = 1;
		gk_log_sink = capture_sink;
		uint32_t flen = gk_call1(FN("gk-fmt2-test"), ee, 0, GK_SYMTAB_OFF, 0);
		fmt_armed = 0;
		gk_log_sink = sink;
		snprintf(d, sizeof(d), "PROPER2 format-tilde hash-t len=%lu want 45 line=\"PROPER-FMT2 n=4242 hex=abc ch=A s=jak-two end\"",
		         (unsigned long)flen);
		check_line(d, flen == 45 &&
		           strcmp(fmt_capture, "PROPER-FMT2 n=4242 hex=abc ch=A s=jak-two end\n") == 0);
	}
	/* format: string destination (a string object built in
	 * the common heap, header copied from *proper-str2*) */
	{
		uint32_t str2 = gk_sym_value("*proper-str2*");
		uint32_t buf = gk_kmalloc_common(64);
		memset(gk_ee_base + buf, 0, 64);
		*(uint32_t*)(gk_ee_base + buf) = str2 ? ee_word(str2) : 0;
		*(uint32_t*)(gk_ee_base + buf + 4) = 48; /* capacity */
		uint32_t r = gk_call1(FN("gk-fmt2-dest"), ee, 0, GK_SYMTAB_OFF, buf);
		const char* txt = (const char*)(gk_ee_base + buf + 8);
		uint32_t lenw = ee_word(buf + 4);
		snprintf(d, sizeof(d), "PROPER2 format-tilde string-dest ret=%lu len=%lu text=\"%s\" want 21 \"FMT2D v=777 s=jak-two\"",
		         (unsigned long)r, (unsigned long)lenw, txt);
		check_line(d, str2 != 0 && r == 21 && lenw == 21 &&
		           strcmp(txt, "FMT2D v=777 s=jak-two") == 0);
		gk_kfree_common(buf);
	}

	/* catch frames created by GOAL's own construction */
	{
		uint32_t h0 = gk_catch_hits();
		gk_proc* p = run_one("catch-form-test", "gk-proc-catch-form-test");
		snprintf(d, sizeof(d), "PROPER2 catch-form state=%s retval=%lu cells=(%ld,%ld) frame=0x%lx pool=0x%lx hits-delta=%lu",
		         p ? gk_state_name(p->state) : "NOSPAWN",
		         p ? (unsigned long)p->retval : 0ul,
		         (long)cellp[0], (long)cellp[1],
		         (unsigned long)(uint32_t)cellp[2],
		         p ? (unsigned long)p->pool_base : 0ul,
		         (unsigned long)(gk_catch_hits() - h0));
		check_line(d, p && p->state == GK_PROC_RETURNED && p->retval == 2025 &&
		           cellp[0] == 2025 && cellp[1] == 2025 &&
		           (uint32_t)cellp[2] >= p->pool_base &&
		           (uint32_t)cellp[2] < p->pool_base + GK_POOL_SIZE &&
		           (gk_catch_hits() - h0) == 1);
	}
	{
		gk_proc* p = run_one("catch-form-disarm-test", "gk-proc-catch-form-disarm-test");
		snprintf(d, sizeof(d), "PROPER2 catch-form-disarm state=%s retval=%lu cells=(%ld,%ld) frame-in-pool=%d",
		         p ? gk_state_name(p->state) : "NOSPAWN",
		         p ? (unsigned long)p->retval : 0ul,
		         (long)cellp[0], (long)cellp[2],
		         p && (uint32_t)cellp[1] >= p->pool_base &&
		         (uint32_t)cellp[1] < p->pool_base + GK_POOL_SIZE);
		check_line(d, p && p->state == GK_PROC_RETURNED && p->retval == 3131 &&
		           cellp[0] == 1 && cellp[2] == 0 &&
		           (uint32_t)cellp[1] >= p->pool_base &&
		           (uint32_t)cellp[1] < p->pool_base + GK_POOL_SIZE);
	}
}

/* The process-mix soak: 3 waves x 8 workers x 24 rounds.
 * Predictions stated in advance (the design's numbers):
 *  - per wave: suspends +192 (8 x 24), scheduler activations
 *    +200 (8 x 25), throws +24 and catch hits +24 (3 catch
 *    cycles per worker, all caught);
 *  - slot recycles: wave 1 +7 (the ladder's earlier sections
 *    leave 7 dead slots and 1 EMPTY) [CORRECTED Build 39: the ladder
 *    spawns 9 processes before the soak -- the two catch-form tests
 *    were missed -- so the 9th already recycled one slot and the soak
 *    meets 8 dead slots: +8 on every wave], waves 2-3 +8 each;
 *  - a 9th spawn while all 8 slots are live fails;
 *  - every worker returns 5000+seed with a clean cell;
 *  - after each wave every pool is back to used=0 with ONE
 *    free block of 262136 (full coalescing after churn);
 *  - the common heap ends the soak exactly as it began. */
static void soak_checks(void)
{
	char d[320];
	const int ROUNDS = 24;
	uint32_t cells[GK_MAX_PROCS];
	uint32_t cu0, cb0, cl0;
	gk_common_stats(&cu0, &cb0, &cl0);
	for (int i = 0; i < GK_MAX_PROCS; i++)
	{
		cells[i] = gk_kmalloc_common(64);
		memset(gk_ee_base + cells[i], 0, 64);
	}
	uint32_t rec_base = gk_recycles();
	clock_t t_start = clock();
	for (int wave = 0; wave < 3; wave++)
	{
		uint32_t s0, t0, e0, h0 = gk_catch_hits(), sw0 = gk_switches();
		gk_stats(&s0, &t0, &e0);
		gk_proc* ps[GK_MAX_PROCS];
		int spawned = 0;
		for (int i = 0; i < GK_MAX_PROCS; i++)
		{
			int32_t* cp = (int32_t*)(gk_ee_base + cells[i]);
			memset(cp, 0, 64);
			cp[3] = ROUNDS;
			cp[4] = wave * 8 + i + 1; /* seed 1..24 */
			char nm[32];
			snprintf(nm, sizeof(nm), "soak-w%d-%d", wave, i);
			ps[i] = gk_spawn(nm, "gk-soak-worker", cells[i]);
			if (ps[i]) spawned++;
		}
		gk_proc* ninth = NULL;
		if (wave == 0)
			ninth = gk_spawn("soak-overflow", "gk-soak-worker", cells[0]);
		gk_run_all();
		uint32_t s1, t1, e1;
		gk_stats(&s1, &t1, &e1);
		int cells_ok = 1;
		for (int i = 0; i < GK_MAX_PROCS; i++)
		{
			int32_t* cp = (int32_t*)(gk_ee_base + cells[i]);
			uint32_t seed = (uint32_t)(wave * 8 + i + 1);
			if (!ps[i] || ps[i]->state != GK_PROC_RETURNED ||
			    ps[i]->retval != 5000u + seed ||
			    cp[0] != ROUNDS || cp[1] != ROUNDS || cp[2] != 0 ||
			    cp[5] != (int32_t)(5000u + seed) || cp[6] != 3 ||
			    cp[7] != 0)
				cells_ok = 0;
		}
		uint32_t fb, lg, fs;
		int pools_ok = 1;
		for (int i = 0; i < GK_MAX_PROCS; i++)
		{
			if (!ps[i]) { pools_ok = 0; break; }
			gk_heap_stats(&ps[i]->heap, &fb, &lg, &fs);
			if (ps[i]->heap.used_span != 0 || fb != 1 ||
			    lg != GK_POOL_SIZE - 8u)
				pools_ok = 0;
		}
		uint32_t rec_delta = gk_recycles() - rec_base;
		snprintf(d, sizeof(d), "PROPER2 soak wave=%d spawned=%d ninth=%s suspends=%lu switches=%lu throws=%lu hits=%lu recycles-total=%lu cells_ok=%d pools_ok=%d",
		         wave, spawned, ninth ? "SPAWNED" : "NULL",
		         (unsigned long)(s1 - s0), (unsigned long)(gk_switches() - sw0),
		         (unsigned long)(t1 - t0), (unsigned long)(gk_catch_hits() - h0),
		         (unsigned long)rec_delta, cells_ok, pools_ok);
		check_line(d, spawned == GK_MAX_PROCS &&
		           (wave != 0 || ninth == NULL) &&
		           (s1 - s0) == 192 && (gk_switches() - sw0) == 200 &&
		           (t1 - t0) == 24 && (gk_catch_hits() - h0) == 24 &&
		           rec_delta == 8u && /* corrected prediction, see below */
		           cells_ok && pools_ok);
		rec_base = gk_recycles();
	}
	clock_t t_end = clock();
	for (int i = 0; i < GK_MAX_PROCS; i++)
		gk_kfree_common(cells[i]);
	uint32_t cu1, cb1, cl1;
	gk_common_stats(&cu1, &cb1, &cl1);
	long ticks = (long)(t_end - t_start);
	snprintf(d, sizeof(d), "PROPER2 soak common-heap before used=%lu blocks=%lu largest=%lu after used=%lu blocks=%lu largest=%lu clock-ticks=%ld (600 activations over 3 waves)",
	         (unsigned long)cu0, (unsigned long)cb0, (unsigned long)cl0,
	         (unsigned long)cu1, (unsigned long)cb1, (unsigned long)cl1,
	         ticks);
	check_line(d, cu1 == cu0 && cb1 == cb0 && cl1 == cl0);
	printf("PROPER2 soak timing ticks=%ld per-activation-ticks=%.2f (host gate clock; device card carries the hardware price)\n",
	       ticks, ticks > 0 ? (double)ticks / 600.0 : 0.0);
}

int main(void)
{
	gk_log_sink = sink;
	printf("PROPER-2 host gate (Build 39, tree spike2-b37): gk-lite + goalc-regenerated slice under qemu-arm\n");
	fflush(stdout);
	gk_init();
	gk_run_top_level();
	gk_census("pre-level");

	alloc_checks();
	statics_format_new_checks();
	math_checks();
	proc_checks();
	proper2_checks();
	soak_checks();

	gk_census("post-checks");
	printf("PROPER summary fails=%d verdict=%s\n", fails,
	       fails ? "HAS-FAILS" : "ALL-PASS");
	return fails ? 1 : 0;
}
