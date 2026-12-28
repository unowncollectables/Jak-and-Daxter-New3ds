/* newlib's own malloc over gk-heap-spans.h, laid out as the console build has
 * it: the game's 64 MiB block at the start of the app heap, malloc's first
 * span inside it, the second above it. Checks that every allocation stays
 * inside the two spans and keeps its bytes, that nothing else in the game's
 * block changes, that both spans are really used up before malloc fails, and
 * that the figures the log prints are right. */
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gk-heap-spans.h"

#define EE   (64u << 20)
#define FROM 0x3080000u
#define TO   0x3DE0000u
#define HEAP (90177536u - (TO - FROM)) /* the app heap of run 7's builds, less what the linear heap takes */
static unsigned char heap[HEAP] __attribute__((aligned(4096)));
static gk_heap_spans s;
static unsigned calls, jumps;
/* libctru's start-up puts argv and the main thread's 32 KiB stack at
   fake_heap_start, the upper span's start, after the spans are made
   (stack_adjust.s); runs 9 and 10 crashed when malloc handed them out */
#define MAIN_STACK_END (EE + 40u + 32768u)
static uintptr_t fake_heap_start;
struct _reent;
void* __wrap__sbrk_r(struct _reent* r, ptrdiff_t n);
void* __wrap__sbrk_r(struct _reent* r, ptrdiff_t n)
{
	(void)r;
	if (!s.hi[1])
		gk_spans_init(&s, (uintptr_t)heap + FROM, (uintptr_t)heap + TO, (uintptr_t)heap + EE, (uintptr_t)heap + HEAP);
	const int was = s.span;
	gk_spans_keep_from(&s, fake_heap_start);
	void* p = gk_spans_sbrk(&s, n);
	++calls; jumps += s.span != was;
	return p;
}

static int bad;
#define CHECK(x) do { if (!(x)) { ++bad; printf("FAIL line %d: %s\n", __LINE__, #x); } } while (0)
static uint32_t seed = 1;
static uint32_t rnd(void) { seed ^= seed << 13; seed ^= seed >> 17; return seed ^= seed << 5; }

typedef struct { unsigned char* p; size_t n; unsigned char tag; } slot;
#define SLOTS 700
static slot a[SLOTS];
static int inside(const void* p, size_t n)
{
	const uintptr_t o = (uintptr_t)p - (uintptr_t)heap;
	return (o >= FROM && o + n <= TO) || (o >= MAIN_STACK_END && o + n <= HEAP);
}
static void mark(slot* t) { t->tag = (unsigned char)(1u + rnd() % 255u); if (t->p) memset(t->p, t->tag, t->n); }
static int kept(const slot* t, size_t n)
{
	for (size_t i = 0; i < n; i += n > 65536 ? 61 : 1) if (t->p[i] != t->tag) return 0;
	return !n || t->p[n - 1] == t->tag;
}
static size_t some(void)
{
	const uint32_t k = rnd() % 100u;
	return k < 70 ? 1u + rnd() % 2000u : k < 95 ? 1u + rnd() % 70000u : 1u + rnd() % 900000u;
}

int main(void)
{
	fake_heap_start = (uintptr_t)heap + MAIN_STACK_END;
	memset(heap + EE, 0x5C, MAIN_STACK_END - EE);
	/* the game's own parts of the block */
	for (size_t i = 0; i < EE; i += 4096)
		if (i < FROM || i >= TO) heap[i] = heap[i + 4095] = (unsigned char)(i >> 12 ^ i >> 20);
	size_t most = 0, live = 0;
	unsigned refused = 0;
	for (unsigned step = 0; step < 60000; ++step)
	{
		slot* t = &a[rnd() % SLOTS];
		if (!t->p)
		{
			/* rounds of growing and shrinking */
			if ((step / 6000) % 3 == 2 && rnd() % 4) continue;
			t->n = some();
			const uint32_t how = rnd() % 8u;
			t->p = how == 0 ? memalign(4096, t->n) : how == 1 ? calloc(1, t->n) : malloc(t->n);
			if (!t->p) { ++refused; continue; }
			if (how == 0) CHECK(!((uintptr_t)t->p & 4095u));
			if (how == 1) for (size_t i = 0; i < t->n; i += 97) if (t->p[i]) { CHECK(!"calloc clears"); break; }
			CHECK(inside(t->p, t->n));
			mark(t); live += t->n;
		}
		else if (rnd() % 5 == 0)
		{
			const size_t n = some(), m = n < t->n ? n : t->n;
			unsigned char* q = realloc(t->p, n);
			if (!q) { ++refused; continue; }
			t->p = q;
			CHECK(inside(q, n)); CHECK(kept(t, m));
			live += n - t->n; t->n = n; mark(t);
		}
		else if ((step / 6000) % 3 != 0 || rnd() % 3 == 0)
		{
			CHECK(kept(t, t->n)); free(t->p); live -= t->n; t->p = NULL;
		}
		if (live > most) most = live;
		if (step % 5000 == 0)
		{
			const struct mallinfo mi = mallinfo();
			CHECK((size_t)mi.uordblks - s.gap >= live && (size_t)mi.uordblks - s.gap <= gk_spans_used(&s));
		}
	}
	for (int i = 0; i < SLOTS; ++i) if (a[i].p) { CHECK(kept(&a[i], a[i].n)); free(a[i].p); a[i].p = NULL; }
	const unsigned mixed_jumps = jumps;
	/* fill it: 64 KiB pieces until malloc says no */
	static void* f[400];
	unsigned n = 0;
	while (n < 400 && (f[n] = malloc(65536)))
	{
		CHECK(inside(f[n], 65536)); memset(f[n], 0xA5, 65536); ++n;
	}
	const size_t room = (TO - FROM) + (HEAP - EE);
	printf("mixed: most in use at once %lu, refused %u, second span reached %u time(s)\n", (unsigned long)most, refused, mixed_jumps);
	printf("filled: %u x 64 KiB = %lu of %lu bytes in the two spans\n", n, (unsigned long)n * 65536u, (unsigned long)room);
	CHECK(n * 65536u > room - (1u << 20));
	CHECK(s.span == 1); CHECK(gk_spans_untouched(&s) < 131072u);
	while (n) free(f[--n]);
	/* one large piece in each span afterwards */
	void* big = malloc(12u << 20);
	CHECK(big && inside(big, 12u << 20));
	free(big);
	for (size_t i = 0; i < EE; i += 4096)
		if ((i < FROM || i >= TO) && (heap[i] != (unsigned char)(i >> 12 ^ i >> 20) || heap[i + 4095] != heap[i])) { CHECK(!"the game's block is untouched"); break; }
	for (size_t i = EE; i < MAIN_STACK_END; ++i) if (heap[i] != 0x5C) { CHECK(!"the main thread's stack is untouched"); break; }
	/* the processes' stacks (gk_spans_take_top): above the game's block, so
	   that the game's suspend check, (dram stack's top) - (sp - block), is
	   negative as it is without the switch (run 9 read 15,947,960 bytes) */
	{
		gk_heap_spans t;
		gk_spans_init(&t, (uintptr_t)heap + FROM, (uintptr_t)heap + TO, (uintptr_t)heap + EE, (uintptr_t)heap + HEAP);
		CHECK(gk_spans_sbrk(&t, 1 << 20) == (void*)(heap + FROM));
		unsigned char* st[12];
		for (int i = 0; i < 12; ++i)
		{
			st[i] = gk_spans_take_top(&t, 65536, 16);
			CHECK(st[i] && !((uintptr_t)st[i] & 15u) && st[i] >= heap + EE && st[i] + 65536 <= heap + HEAP);
			if (i) CHECK(st[i] + 65536 <= st[i - 1]);
			const uint32_t dram_top = 0x3FF0000u + 0x8000u, sp_goal = (uint32_t)(st[i] + 65536 - 16 - heap);
			CHECK((int32_t)(dram_top - sp_goal) < 0);
		}
		/* a stack taken from the lower span, as before this fix, reads as
		   millions of bytes deep: the fault this guards against */
		CHECK((int32_t)(0x3FF8000u - (uint32_t)(FROM + 0x42748u)) > 1000000);
		/* malloc's break never reaches them, in either span */
		CHECK(gk_spans_sbrk(&t, (ptrdiff_t)(TO - FROM - (1u << 20))) != (void*)-1); /* the lower span full */
		CHECK(gk_spans_sbrk(&t, 4096) == (void*)(heap + EE) && t.span == 1);
		void* top = gk_spans_sbrk(&t, 0);
		CHECK((unsigned char*)top <= st[11]);
		CHECK(gk_spans_sbrk(&t, (ptrdiff_t)(st[11] - (unsigned char*)top) + 1) == (void*)-1);
		CHECK(gk_spans_sbrk(&t, (ptrdiff_t)(st[11] - (unsigned char*)top)) != (void*)-1);
		CHECK(gk_spans_take_top(&t, 16, 16) == NULL);
	}
	printf("%s (%u sbrk calls)\n", bad ? "FAILED" : "ALL PASS", calls);
	return bad != 0;
}
