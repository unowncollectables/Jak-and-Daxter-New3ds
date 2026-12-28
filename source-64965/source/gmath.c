/* gmath.c -- Build 40/41 / PROPER-3 rung-3 game-math checks (AI-assisted).
 * Shared by the device harness (main.c) and the qemu host gate
 * (gensrc/hostgate.c): run one case of gmath_cases.h through the
 * goalc-compiled engine/math function and compare every output word
 * with the x86 reference (gmath_expect.h). */
#include <stdio.h>
#include <string.h>
#include "gklite.h"
#include "gmath_cases.h"
#include "gmath_expect.h"
#include "gmath.h"
_Static_assert(sizeof(gmath_cases) / sizeof(gmath_cases[0]) == 28, "gmath.h count must match gmath_cases.h");

static uint32_t gm_u(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }

int gmath_check(int idx, char* line, size_t n)
{
	const gmath_case* c = &gmath_cases[idx];
	const void* ee = (const void*)gk_ee_base;
	const uint32_t st = GK_SYMTAB_OFF;
	uint32_t fv = gk_func_value(c->fn);
	if (!fv) {
		snprintf(line, n, "PROPER3 gmath %s #%d function missing from the slice verdict=FAIL\n", c->fn, idx);
		return 0;
	}
	const void* fn = (const void*)(gk_ee_base + fv);
	uint32_t oA = gk_kmalloc_common(80), oB = gk_kmalloc_common(80), oO = gk_kmalloc_common(80);
	if (!oA || !oB || !oO) {
		snprintf(line, n, "PROPER3 gmath %s #%d kmalloc failed verdict=FAIL\n", c->fn, idx);
		return 0;
	}
	/* 16-byte align the vector/matrix buffers inside the blocks */
	uint32_t a = (oA + 15) & ~15u, b = (oB + 15) & ~15u, o = (oO + 15) & ~15u;
	float* A = (float*)(gk_ee_base + a);
	float* B = (float*)(gk_ee_base + b);
	float* O = (float*)(gk_ee_base + o);
	memcpy(A, c->kind == K_RM || c->kind == K_MS ? c->m : c->a, 16);
	if (c->kind == K_RM || c->kind == K_MS) memcpy(A, c->m, 64);
	memcpy(B, c->b, 16);
	for (int i = 0; i < 16; i++) O[i] = -12345.0f; /* poison: every word must be written */
	uint32_t got[16];
	const float* s = c->s;
	uint32_t r = 0;
	switch (c->kind) {
	case K_F1: r = gk_call1(fn, ee, 0, st, gm_u(s[0])); break;
	case K_F2: r = gk_call2(fn, ee, 0, st, gm_u(s[0]), gm_u(s[1])); break;
	case K_F5: r = gk_call5(fn, ee, 0, st, gm_u(s[0]), gm_u(s[1]), gm_u(s[2]), gm_u(s[3]), gm_u(s[4])); break;
	case K_VVV: gk_call3(fn, ee, 0, st, o, a, b); break;
	case K_VVF: gk_call3(fn, ee, 0, st, o, a, gm_u(s[0])); break;
	case K_VVVF: gk_call4(fn, ee, 0, st, o, a, b, gm_u(s[0])); break;
	case K_VV: gk_call2(fn, ee, 0, st, o, a); break;
	case K_RV: r = gk_call1(fn, ee, 0, st, a); break;
	case K_RVV: r = gk_call2(fn, ee, 0, st, a, b); break;
	case K_Q: gk_call1(fn, ee, 0, st, a); memcpy(O, A, 16); break;
	case K_RM: r = gk_call1(fn, ee, 0, st, a); break;
	case K_MF: gk_call2(fn, ee, 0, st, o, gm_u(s[0])); break;
	case K_MS:
		/* f(dst-matrix, src-matrix): a holds src; give dst its own
		 * buffer so the reference is a plain src^T comparison. */
		memcpy(B, A, 64);
		gk_call2(fn, ee, 0, st, o, b);
		break;
	}
	int nw = gmath_out_words(c->kind);
	if (nw == 1) got[0] = r;
	else memcpy(got, O, 4u * (unsigned)nw);
	int ok = 1, bad = -1;
	for (int i = 0; i < nw; i++)
		if (got[i] != gmath_expect[idx][i]) { ok = 0; if (bad < 0) bad = i; }
	if (nw == 1)
		snprintf(line, n, "PROPER3 gmath %s #%d = %.9g bits=0x%08lx want=0x%08lx verdict=%s\n",
		         c->fn, idx, (double)*(float*)&got[0], (unsigned long)got[0],
		         (unsigned long)gmath_expect[idx][0], ok ? "PASS" : "FAIL");
	else
		snprintf(line, n, "PROPER3 gmath %s #%d words=%d w0=0x%08lx w1=0x%08lx w2=0x%08lx w3=0x%08lx%s%s first-mismatch=%d verdict=%s\n",
		         c->fn, idx, nw, (unsigned long)got[0], (unsigned long)got[1],
		         (unsigned long)got[2], (unsigned long)got[3], nw > 4 ? " ..." : "", "",
		         bad, ok ? "PASS" : "FAIL");
	if (!ok && bad >= 0) {
		size_t l = strlen(line);
		if (l > 0 && l < n) snprintf(line + l - 1, n - l + 1, " got[%d]=0x%08lx want[%d]=0x%08lx\n",
		                             bad, (unsigned long)got[bad], bad, (unsigned long)gmath_expect[idx][bad]);
	}
	gk_kfree_common(oO); gk_kfree_common(oB); gk_kfree_common(oA);
	return ok;
}
