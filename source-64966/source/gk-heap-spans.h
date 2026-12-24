/* gk-heap-spans.h -- the C heap in two pieces (JAK_ARENA_HEAP).
 *
 * The game's memory block (GK_EE_SIZE, 64 MiB) holds a span for the package
 * files the game loads outside its level heaps, ART.CGO and COMMON.CGO. Boot
 * used to fill the rest of it with three link tests of the port's own
 * (TITLE.DGO, VI1.DGO, INT.DGO: 14.2 MB nothing reads afterwards). With the
 * switch the tests are left out, that span ends at GK_ARENA_HOLE_OFF, and the
 * C heap uses the memory from there to GK_ARENA_HOLE_END before it uses its
 * own span above the block. No address the game's code or data holds moves.
 *
 * gk_spans_sbrk is sbrk over the two: it grows the lower one until a request
 * no longer fits, then the upper one. Newlib's malloc takes a break that
 * jumps upwards as memory someone else asked for: it closes the old piece and
 * keeps what was left of it on its free lists. tools/heap-spans/check.sh runs
 * newlib's own malloc over it. */
#ifndef GK_HEAP_SPANS_H
#define GK_HEAP_SPANS_H
#include <stddef.h>
#include <stdint.h>

typedef struct {
	uintptr_t lo[2], hi[2];
	uintptr_t cur;   /* the break, inside span `span` */
	uintptr_t peak;  /* the highest it has been there */
	size_t gap;      /* from the lower span's last break to the upper one's start */
	int span;
} gk_heap_spans;

static inline void gk_spans_init(gk_heap_spans* s, uintptr_t lo0, uintptr_t hi0, uintptr_t lo1, uintptr_t hi1)
{
	s->lo[0] = lo0; s->hi[0] = hi0; s->lo[1] = lo1; s->hi[1] = hi1;
	s->cur = s->peak = lo0;
	s->gap = 0;
	s->span = 0;
}

/* Memory at the upper span's start that someone else has taken, up to
 * `taken_to`: libctru's start-up (initSystem in stack_adjust.s) puts the main
 * thread's stack (__stacksize__, 32 KiB) and argv at fake_heap_start, which
 * __system_allocateHeaps sets to the upper span's start, after the spans are
 * made. Without this, the first request too big for what is left of the lower
 * span was handed the main thread's own stack (runs 9 and 10: a level file
 * read over it, and FSFILE_Read returned to the file's bytes). Only while
 * malloc is still in the lower span. */
static inline void gk_spans_keep_from(gk_heap_spans* s, uintptr_t taken_to)
{
	if (s->span != 0 || taken_to <= s->lo[1] || taken_to > s->hi[1]) return;
	const uintptr_t lo = (taken_to + 15u) & ~(uintptr_t)15u;
	s->lo[1] = lo < s->hi[1] ? lo : s->hi[1];
}

static inline void* gk_spans_sbrk(gk_heap_spans* s, ptrdiff_t incr)
{
	const uintptr_t was = s->cur;
	if (incr < 0)
	{
		if ((size_t)-incr > was - s->lo[s->span]) return (void*)-1;
		s->cur = was - (size_t)-incr;
		return (void*)was;
	}
	if ((size_t)incr <= s->hi[s->span] - was)
	{
		s->cur = was + (size_t)incr;
		if (s->cur > s->peak) s->peak = s->cur;
		return (void*)was;
	}
	if (s->span == 0 && (size_t)incr <= s->hi[1] - s->lo[1])
	{
		s->span = 1;
		s->gap = s->lo[1] - was;
		s->cur = s->peak = s->lo[1] + (size_t)incr;
		return (void*)s->lo[1];
	}
	return (void*)-1;
}

/* Memory from the top of the upper span that malloc will never reach: for
 * the stacks the game's processes run on. Those have to lie above the game's
 * block, as they do without the switch: the game's own suspend measures a
 * process's stack from its kernel stack's top near the block's end
 * (GK_DRAM_STACK_OFF) down to the stack pointer, and a stack inside the block
 * reads to it as millions of bytes too deep. Call it with malloc's lock held;
 * NULL when the span has no such room left. */
static inline void* gk_spans_take_top(gk_heap_spans* s, size_t n, size_t align)
{
	const uintptr_t floor = s->span == 1 ? s->cur : s->lo[1];
	if (!n || !align || (align & (align - 1)) || n > s->hi[1] - floor) return NULL;
	const uintptr_t top = (s->hi[1] - n) & ~(uintptr_t)(align - 1);
	if (top < floor) return NULL;
	s->hi[1] = top;
	return (void*)top;
}

/* Bytes malloc has asked for, and bytes it never has. */
static inline size_t gk_spans_used(const gk_heap_spans* s)
{
	return s->span ? s->lo[1] - s->gap - s->lo[0] + (s->cur - s->lo[1]) : s->cur - s->lo[0];
}
static inline size_t gk_spans_untouched(const gk_heap_spans* s)
{
	return (s->span ? 0 : s->hi[1] - s->lo[1]) + (s->hi[s->span] - s->peak);
}
#endif
