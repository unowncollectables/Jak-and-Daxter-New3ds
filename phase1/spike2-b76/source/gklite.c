/* gklite.c -- PROPER-0 (Build 33) + PROPER-1 (Build 35): gk-lite,
 * a minimal GOAL kernel alive inside the harness process (PROPER
 * rungs 1-2, priced by phase1/proper-programme-scope.md).
 *
 * What is here:
 *  - the 32 MiB EE block the generated code addresses by offset
 *    (r10 = its host base, installed by the call trampolines and
 *    the process contexts);
 *  - the symbol table: value cells in the EE block at
 *    GK_SYMTAB_OFF (r11). Slots 0/1 are reserved so jak1's fixed
 *    symbols keep their upstream pointers (#f = table+0,
 *    #t = table+8, matching FIX_SYM_FALSE/FIX_SYM_TRUE with the
 *    target's 8-byte slots); user symbols follow in the manifest's
 *    first-use order. Function symbols are bound from the
 *    generated func tables; the kernel primitives are bound to
 *    the bridges below.
 *  - kmalloc heaps (Build 35): one common heap + one pool per
 *    process, all free-list allocators over EE regions (address-
 *    ordered, coalescing, first-fit -- deterministic offsets).
 *    PROPER-0's bump allocators are gone; block headers cost 8 B
 *    per allocation, which the PROPER-1 checks price explicitly.
 *    Build 73: object allocations through the `new` bridges cost
 *    4 B more (the type tag lives below the returned pointer;
 *    see bridge_new).
 *  - types (Build 35): type objects built at init from the
 *    manifest's type table into the GK_TYPE region; a type's
 *    name symbol (when it has one) holds the type object in its
 *    value cell, as in GOAL. gk-new constructs: allocate the
 *    type's size from the chosen heap, zero it, write the type
 *    object into the header word.
 *  - statics (Build 35): the statics image (gkslice1.s .data) is
 *    copied into the GK_STATIC region at init and its record
 *    words are fixed up from the manifest's fixup table --
 *    symbol / function / type records resolved to EE offsets.
 *    This is the runtime half of the record-fixing pass; the
 *    compiler half (goalc emitting record-carrying statics) is
 *    gated on the goalc clone, which did not survive (see
 *    build35-worklog).
 *  - the process model, synthetic scale: cooperative processes
 *    on fabricated contexts (gk_asm.s), spawn / suspend / resume
 *    / pool-alloc / exit, scheduled by gk_run_all.
 *  - catch frames (Build 35): per-process stacks of catch-frame
 *    GOAL objects in the GK_CATCH region. gk-catch-begin
 *    captures the continuation (gk_catch_capture, setjmp-style);
 *    gk-throw2 walks the current process' frames for its tag
 *    and, on a match, unwinds IN-PROCESS to that frame -- the
 *    throw never reaches the scheduler. No match keeps the
 *    PROPER-0 semantics: the process dies THREW and the
 *    scheduler records the code.
 *  - format (Build 35): gk-format is the GOAL-visible format
 *    service (gk_logf stays the kernel's C-side sink): a
 *    bounded formatter over EE-resident strings, output through
 *    the log sink.
 *
 * Bridges are plain C: the generated code's environment
 * registers (r9 process, r10 EE base, r11 symbol table) are all
 * AAPCS callee-saved, so a C callee preserves them by
 * construction -- the same property the Build 7 trampolines
 * rely on.
 */

#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <stdarg.h>
#include <stddef.h>

#include "gklite.h"
#include "gkmanifest.h"
#include "gklite_dgo.h" // Build 69: DGO load+link bridge registration
#include "witness_jak.h" // Build 69: THE WITNESS client (kernel stamps K2/K3)

/* defined with the format bridges below; the PROPER-1 format
 * bridge (earlier in the file) uses it too */
static const char* gk_str_data(uint32_t off, uint32_t* len_out);

extern const uint32_t gk_func_table[];  /* in gkslice.s */
extern const uint32_t gk_func_table1[]; /* in gkslice1.s */
extern const unsigned char gk_static_image[];    /* in gkslice1.s */
extern const unsigned char gk_static_image_end[];

/* Build 40: the EE block comes from the application heap at the
 * first gk_init, not from .bss. As a 32 MiB .bss array it was part
 * of the program image, which the kernel commits before
 * __system_allocateHeaps runs -- so it came straight out of the
 * linear heap's share (B39 HEAPGRANT: remaining 151.5 MB, linear
 * 48.5 MiB vs the harness' 80.5 MiB). From the 96 MiB app heap it
 * costs the linear heap nothing. */
unsigned char* gk_ee_base;

void (*gk_log_sink)(const char* line) = NULL;

extern int gk_quiet;
extern uint32_t gk_quiet_count;
void gk_logf(const char* fmt, ...)
{
	char buf[256];
	va_list ap;
	va_start(ap, fmt);
	vsnprintf(buf, sizeof(buf), fmt, ap);
	va_end(ap);
	size_t n = strlen(buf);
	if (n == 0 || buf[n - 1] != '\n')
	{
		if (n + 1 < sizeof(buf))
		{
			buf[n] = '\n';
			buf[n + 1] = 0;
		}
	}
	/* Build 40: quiet mode (the soak) drops the per-operation GK
	 * lines -- B39's soak pushed ~240 KB of them through the 64 KiB
	 * log ring and the evidence lines were lost with them. Failure
	 * lines always print; the suppressed count is reported. */
	if (gk_quiet && strncmp(buf, "GK ", 3) == 0 &&
	    !strstr(buf, "FAIL") && !strstr(buf, "BAD"))
	{
		gk_quiet_count++;
		return;
	}
	if (gk_log_sink)
		gk_log_sink(buf);
}

int gk_quiet = 0;
uint32_t gk_quiet_count = 0;

/* ---------------- symbol table ---------------- */

static uint32_t* sym_cell(int idx)
{
	return (uint32_t*)(gk_ee_base + GK_SYMTAB_OFF +
	                   (GK_SYM_RESERVED + (uint32_t)idx) * GK_SYM_SLOT);
}

static uint32_t sym_cell_off(int idx)
{
	return GK_SYMTAB_OFF + (GK_SYM_RESERVED + (uint32_t)idx) * GK_SYM_SLOT;
}

int gk_sym_index(const char* name)
{
	for (int i = 0; i < GK_SYM_COUNT; i++)
		if (strcmp(gk_sym_names[i], name) == 0)
			return i;
	return -1;
}

uint32_t gk_sym_value(const char* name)
{
	int i = gk_sym_index(name);
	return i < 0 ? 0 : *sym_cell(i);
}

void gk_set_sym_value(const char* name, uint32_t v)
{
	int i = gk_sym_index(name);
	if (i >= 0)
		*sym_cell(i) = v;
}

uint32_t gk_func_value(const char* name)
{
	/* the tables hold host addresses; a function VALUE is the
	 * EE offset (host - EE base) */
	for (int i = 0; i < GK_FUNC_COUNT; i++)
		if (strcmp(gk_func_names[i], name) == 0)
			return gk_func_table[i] - (uint32_t)(uintptr_t)gk_ee_base;
	for (int i = 0; i < GK_FUNC1_COUNT; i++)
		if (strcmp(gk_func1_names[i], name) == 0)
			return gk_func_table1[i] - (uint32_t)(uintptr_t)gk_ee_base;
	return 0;
}

/* ---------------- free-list heaps (Build 35) ---------------- */

/* block header in EE memory: word0 = payload size | (1 = used),
 * word1 = next free block's header offset (free blocks only) */
#define GK_BLK_USED 1u
#define GK_BLK_PAYLOAD(w) ((w) & ~7u)

static uint32_t* blk_word(uint32_t hdr_off, int w)
{
	return (uint32_t*)(gk_ee_base + hdr_off + (uint32_t)w * 4u);
}

void gk_heap_init(gk_heap* h, uint32_t base, uint32_t size)
{
	h->base = base;
	h->size = size;
	h->used_span = 0;
	h->free_head = base;
	*blk_word(base, 0) = (size - 8u) & ~GK_BLK_USED; /* payload, free */
	*blk_word(base, 1) = 0;
}

uint32_t gk_heap_alloc(gk_heap* h, uint32_t bytes)
{
	uint32_t need = (bytes + 7u) & ~7u;
	if (need < 8u)
		need = 8u;
	uint32_t prev = 0, cur = h->free_head;
	while (cur)
	{
		uint32_t payload = GK_BLK_PAYLOAD(*blk_word(cur, 0));
		if (payload >= need)
		{
			uint32_t next = *blk_word(cur, 1);
			if (payload >= need + 16u)
			{
				/* split: used block of `need`, free remainder */
				uint32_t rem = cur + 8u + need;
				*blk_word(rem, 0) = (payload - need - 8u) & ~GK_BLK_USED;
				*blk_word(rem, 1) = next;
				next = rem;
				*blk_word(cur, 0) = need | GK_BLK_USED;
				h->used_span += 8u + need;
			}
			else
			{
				/* consume whole: payload may exceed need */
				*blk_word(cur, 0) = payload | GK_BLK_USED;
				h->used_span += 8u + payload;
			}
			if (prev)
				*blk_word(prev, 1) = next;
			else
				h->free_head = next;
			return cur + 8u;
		}
		prev = cur;
		cur = *blk_word(cur, 1);
	}
	return 0;
}

void gk_heap_free(gk_heap* h, uint32_t payload_off)
{
	if (!payload_off)
		return;
	uint32_t cur = payload_off - 8u;
	uint32_t payload = GK_BLK_PAYLOAD(*blk_word(cur, 0));
	if (!(*blk_word(cur, 0) & GK_BLK_USED))
	{
		/* Build 73: the caller may hold a basic OBJECT pointer
		 * (bridge allocation base + 4; see bridge_new) rather
		 * than the heap payload the allocator returned. If the
		 * word at payload_off - 4 is a live type tag and the
		 * block whose payload is payload_off - 4 is used, this
		 * is an object free: translate and proceed. Raw frees
		 * of live blocks take the path above bit-exactly; a
		 * genuine double free still lands in the log below --
		 * its -4 word is a free-list link, and heap links stay
		 * inside their own heap region, which never overlaps
		 * the type region, so it can never pose as a tag. */
		uint32_t op = payload_off - 4u;
		if (payload_off >= 4u && op >= h->base + 8u &&
		    (*blk_word(op - 8u, 0) & GK_BLK_USED))
		{
			uint32_t stamp = *(uint32_t*)(gk_ee_base + op);
			if (stamp >= GK_TYPE_OFF &&
			    stamp < GK_TYPE_OFF + GK_TYPE_REGION &&
			    (stamp - GK_TYPE_OFF) % GK_TYPE_OBJSZ == 0 &&
			    *gk_type_tag(stamp) ==
			        gk_type_offset("type"))
			{
				payload_off = op;
				cur = op - 8u;
				payload = GK_BLK_PAYLOAD(*blk_word(cur, 0));
			}
		}
	}
	if (!(*blk_word(cur, 0) & GK_BLK_USED))
	{
		gk_logf("GK heap DOUBLE-FREE heap=0x%lx off=0x%lx",
		        (unsigned long)h->base, (unsigned long)payload_off);
		return;
	}
	*blk_word(cur, 0) = payload & ~GK_BLK_USED;
	h->used_span -= 8u + payload;
	/* insert address-ordered, then coalesce with the physical
	 * neighbours (the list is complete, so list neighbours are
	 * the physical ones) */
	uint32_t prev = 0, next = h->free_head;
	while (next && next < cur)
	{
		prev = next;
		next = *blk_word(next, 1);
	}
	*blk_word(cur, 1) = next;
	if (prev)
		*blk_word(prev, 1) = cur;
	else
		h->free_head = cur;
	if (next && cur + 8u + payload == next)
	{
		payload += 8u + GK_BLK_PAYLOAD(*blk_word(next, 0));
		*blk_word(cur, 0) = payload & ~GK_BLK_USED;
		*blk_word(cur, 1) = *blk_word(next, 1);
	}
	if (prev && prev + 8u + GK_BLK_PAYLOAD(*blk_word(prev, 0)) == cur)
	{
		uint32_t pp = GK_BLK_PAYLOAD(*blk_word(prev, 0)) + 8u + payload;
		*blk_word(prev, 0) = pp & ~GK_BLK_USED;
		*blk_word(prev, 1) = *blk_word(cur, 1);
	}
}

void gk_heap_stats(const gk_heap* h, uint32_t* free_blocks,
                   uint32_t* largest_free, uint32_t* free_span)
{
	uint32_t nb = 0, lg = 0, sp = 0;
	for (uint32_t cur = h->free_head; cur; cur = *blk_word(cur, 1))
	{
		uint32_t p = GK_BLK_PAYLOAD(*blk_word(cur, 0));
		nb++;
		sp += 8u + p;
		if (p > lg)
			lg = p;
	}
	if (free_blocks) *free_blocks = nb;
	if (largest_free) *largest_free = lg;
	if (free_span) *free_span = sp;
}

/* ---------------- heaps: common + pools ---------------- */

static gk_heap common_heap;
static gk_heap global_heap;  /* Build 41 G5: (new 'global X) target */
#ifdef GK_HEAP_CHECK
/* Build 76 debug: the global heap is never freed, so its free list is
 * one node with next 0. A longer list means a GOAL write ran past an
 * object into the next block header. Log the first time it happens,
 * naming the previous allocation (the likely overrunner). */
static uint32_t hc_prev_off, hc_prev_size, hc_prev_type, hc_done;
static void heap_check(const char* site, uint32_t off, uint32_t size, uint32_t type_off)
{
	if (!hc_done && global_heap.free_head &&
	    *(uint32_t*)(gk_ee_base + global_heap.free_head + 4u) != 0u)
	{
		hc_done = 1;
		gk_logf("GK HEAPCHECK corrupt before %s: head=0x%lx next=0x%lx; prev alloc off=0x%lx size=%lu type=0x%lx",
		        site, (unsigned long)global_heap.free_head,
		        (unsigned long)*(uint32_t*)(gk_ee_base + global_heap.free_head + 4u),
		        (unsigned long)hc_prev_off, (unsigned long)hc_prev_size,
		        (unsigned long)hc_prev_type);
	}
	if (size) { hc_prev_off = off; hc_prev_size = size; hc_prev_type = type_off; }
}
#define HEAP_CHECK(site, off, size, t) heap_check(site, off, size, t)
#else
#define HEAP_CHECK(site, off, size, t) ((void)0)
#endif

uint32_t gk_kmalloc_common(uint32_t bytes)
{
	return gk_heap_alloc(&common_heap, bytes);
}

void gk_kfree_common(uint32_t payload_off)
{
	gk_heap_free(&common_heap, payload_off);
}

void gk_common_stats(uint32_t* used, uint32_t* free_blocks,
                     uint32_t* largest_free)
{
	uint32_t fs;
	gk_heap_stats(&common_heap, free_blocks, largest_free, &fs);
	if (used) *used = common_heap.used_span;
}

uint32_t gk_pool_alloc(gk_proc* p, uint32_t bytes)
{
	if (!p)
		return 0;
	uint32_t off = gk_heap_alloc(&p->heap, bytes);
	p->pool_used = p->heap.used_span;
	return off;
}

void gk_pool_free(gk_proc* p, uint32_t payload_off)
{
	if (!p)
		return;
	gk_heap_free(&p->heap, payload_off);
	p->pool_used = p->heap.used_span;
}

/* ---------------- types (Build 35) ---------------- */

static gk_type_obj* type_obj(uint32_t off)
{
	return (gk_type_obj*)(gk_ee_base + off);
}

uint32_t gk_type_offset(const char* name)
{
	for (int i = 0; i < GK_TYPE_COUNT; i++)
		if (strcmp(gk_type_names[i], name) == 0)
			return GK_TYPE_OFF + (uint32_t)i * GK_TYPE_OBJSZ;
	return 0;
}

/* Build 41 (G5): (new 'global X) dispatches through X's type object
 * 'new' method (method id 0, get_offset_of_method(0) = +16). Types
 * without a defmethod 'new' use the kernel default: allocate from the
 * chosen heap (arg 0 = allocation symbol cell offset, arg 1 = the type
 * object offset), zero, stamp the header. Same semantics as bridge_new
 * but in method form (the 'global allocation = the common heap).
 *
 * Build 73: the GOAL basic-pointer convention (see bridge_new): the
 * allocation is size + 4, the type tag is stamped at the allocation
 * base, and the returned object pointer is base + 4, so generated
 * code's virtual dispatch ([ptr, #-4] -> type -> method table) reads
 * the real tag. Field accesses are pointer-relative throughout the
 * generated corpus and the kernel's own object readers, so the +4
 * shift is self-consistent; the allocation grows by the same 4 so
 * the last field stays in bounds. */
static uint32_t new_object_sized(uint32_t type_off, uint32_t req);
static uint32_t bridge_new_method(uint32_t allocation, uint32_t type_off)
{
	(void)allocation;
	return new_object_sized(type_off, 0u);
}

/* Build 76: `object`'s new method is the GOAL kernel's alloc_heap_object
 * (heap type SIZE): (object-new alloc type size) -- dead-pool-heap,
 * process, and every other dynamic-size new -- passes the real size.
 * B75 sized everything from the type, so *nk-dead-pool*'s record
 * array ran past its block and cut the global free list into a cycle
 * (play then hung in gk_heap_alloc). basic/structure keep the 2-arg
 * bridge (new_basic ignores its size arg, as in the GOAL kernel). */
static uint32_t bridge_object_new(uint32_t allocation, uint32_t type_off, uint32_t size)
{
	(void)allocation;
	return new_object_sized(type_off, size);
}

static uint32_t new_object_sized(uint32_t type_off, uint32_t req)
{
	if (type_off < GK_TYPE_OFF ||
	    type_off >= GK_TYPE_OFF + GK_TYPE_REGION ||
	    (type_off - GK_TYPE_OFF) % GK_TYPE_OBJSZ != 0)
	{
		gk_logf("GK new-method BADTYPE off=0x%lx", (unsigned long)type_off);
		return 0;
	}
	gk_type_obj* t = type_obj(type_off);
	uint32_t size = (req > t->size) ? req : t->size;
	/* Build 75: texture-pool's initialize! clears ids[0..159] of a
	 * 126-entry array -- 136 B past the object (a game bug; harmless on
	 * the PS2 bump kheap). Here it overwrote the next free block's
	 * in-band header and every later 'global allocation OOM'd with
	 * ~6.5 MB free (gate: OOM size=52 right after size=688). Pad that
	 * one type's allocation so the overrun lands in its own block. */
	static uint32_t texpool_type;
	if (!texpool_type)
		texpool_type = gk_type_offset("texture-pool");
	uint32_t pad = (type_off == texpool_type) ? 144u : 0u;
	HEAP_CHECK("new", 0, 0, 0);
	uint32_t obj = gk_heap_alloc(&global_heap, size + 4u + pad);
	HEAP_CHECK("new-post", obj, size + 4u + pad, type_off);
	if (!obj)
	{
		gk_logf("GK new-method OOM size=%lu",
		        (unsigned long)size);
		return 0;
	}
	memset(gk_ee_base + obj, 0, size + 4u + pad);
	*(uint32_t*)(gk_ee_base + obj) = type_off;
	/* Build 75: also fill the object's own `type` field (ptr+0). Under
	 * header addressing goalc reads (-> x type) / rtype-of / type? at
	 * ptr+0, while dispatch reads the tag at ptr-4; until B74 that word
	 * was left 0, so every type test on a bridge-allocated basic said
	 * "not a <type>". */
	*(uint32_t*)(gk_ee_base + obj + 4u) = type_off;
	gk_logf("GK new-method size=%lu -> off=0x%lx",
	        (unsigned long)size, (unsigned long)obj + 4u);
	return obj + 4u;
}

/* Build 76: an unset method slot. B75 left slots 0, so a call to any
 * method no type in the chain defined jumped to EE+0 (play's
 * (level-status-set! #f 'active) when no level loaded). Log the
 * caller and return #f instead of crashing. Rate-limited. */
static uint32_t gk_unset_method_hits;
static uint32_t bridge_unset_method(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
	(void)a1; (void)a2; (void)a3;
	if (gk_unset_method_hits++ < 64u)
		gk_logf("GK UNSET-METHOD obj=0x%lx caller=%p",
		        (unsigned long)a0, __builtin_return_address(0));
	return GK_SYMTAB_OFF; /* #f */
}

static int type_is_a(uint32_t child_off, uint32_t parent_off)
{
	for (int depth = 0; depth < 64 && child_off; depth++)
	{
		if (child_off == parent_off)
			return 1;
		uint32_t up = type_obj(child_off)->parent;
		if (up == child_off)
			break;
		child_off = up;
	}
	return 0;
}

static void types_build(void)
{
	uint32_t type_of_type = gk_type_offset("type");
	for (int i = 0; i < GK_TYPE_COUNT; i++)
	{
		uint32_t off = GK_TYPE_OFF + (uint32_t)i * GK_TYPE_OBJSZ;
		gk_type_obj* t = type_obj(off);
		memset(t, 0, sizeof(*t));
		/* Build 74: object is its own parent, as in the GOAL
		 * kernel, so a parent walk that reaches the root stays
		 * on a type object instead of stepping to EE+0. (From
		 * Claude's PR #2 (fix d3), adopted with the manifest
		 * parent re-derivation in the B74 reconciliation.) */
		t->parent = gk_type_parents[i] >= 0
			? GK_TYPE_OFF + (uint32_t)gk_type_parents[i] * GK_TYPE_OBJSZ
			: (strcmp(gk_type_names[i], "object") == 0 ? off : 0);
		t->size = gk_type_sizes[i];
		int si = gk_sym_index(gk_type_names[i]);
		t->name_cell = si >= 0 ? sym_cell_off(si) : 0;
		/* name lives in the manifest; the object has no name field */
		/* a type's name symbol holds the type object, as in GOAL */
		if (si >= 0)
			*sym_cell(si) = off;
		/* Build 41 (G5): default 'new' (method id 0) = the kernel's
		 * allocator; defmethods registered later overwrite it. */
		t->methods[0] = (uint32_t)(uintptr_t)bridge_new_method - (uint32_t)(uintptr_t)gk_ee_base;
		if (strcmp(gk_type_names[i], "object") == 0)
			t->methods[0] = (uint32_t)(uintptr_t)bridge_object_new - (uint32_t)(uintptr_t)gk_ee_base;
		t->heap_alloc = (uint32_t)GK_TYPE_NMETHODS << 16;
		for (uint32_t m = 1; m < GK_TYPE_NMETHODS - 1u; m++)
			t->methods[m] = (uint32_t)(uintptr_t)bridge_unset_method - (uint32_t)(uintptr_t)gk_ee_base;
	}
	/* Build 75: type tags at ptr-4 (second pass: the memset above
	 * clears the previous slot's last word). */
	for (int i = 0; i < GK_TYPE_COUNT; i++)
		*gk_type_tag(GK_TYPE_OFF + (uint32_t)i * GK_TYPE_OBJSZ) = type_of_type;
}

/* ---------------- statics (Build 35) ---------------- */

static uint32_t statics_bytes;

/* Build 62: layout guards -- fail the build, not the device. */
_Static_assert(GK_TYPE_COUNT * GK_TYPE_OBJSZ <= GK_TYPE_REGION, "type region overflow");
_Static_assert(GK_SYMTAB_OFF + (GK_SYM_RESERVED + GK_SYM_COUNT) * GK_SYM_SLOT <= GK_SYMTAB_END, "symtab overflow");
_Static_assert(GK_STATIC_OFF + GK_STATIC_REGION <= GK_TYPE_OFF, "statics overlap types");
_Static_assert(GK_TYPE_OFF + GK_TYPE_REGION <= GK_COMMON_OFF, "types overlap common heap");
_Static_assert(GK_COMMON_OFF + GK_COMMON_SIZE <= GK_POOL_OFF, "common overlaps pools");
/* Build 74: catch stacks sit between the process stacks and the
 * global heap, inside neither (PR #2 fix f, adopted). */
_Static_assert(GK_STACK_OFF + GK_MAX_PROCS * GK_STACK_SIZE <= GK_CATCH_OFF, "stacks overlap catch frames");
_Static_assert(GK_CATCH_OFF + GK_MAX_PROCS * GK_CATCH_PER_PROC <= GK_GLOBAL_OFF, "catch frames overlap global heap");
/* Build 66: fixup word index is u32 (manifest), no 256 KiB cap */

static void statics_build(void)
{
	uint32_t n = (uint32_t)(gk_static_image_end - gk_static_image);
	if (n > GK_STATIC_REGION) {
		gk_logf("GK BAD statics image %lu > region %lu — refusing truncate",
		        (unsigned long)n, (unsigned long)GK_STATIC_REGION);
		JakWitnessStaticsVerdict(0, 0); // Build 69 (Witness K3)
		statics_bytes = 0;
		return;
	}
	memcpy(gk_ee_base + GK_STATIC_OFF, gk_static_image, n);
	statics_bytes = n;
	JakWitnessStaticsVerdict(1, n); // Build 69 (Witness K3)
	for (int i = 0; i < GK_FIXUP_COUNT; i++)
	{
		uint32_t* word = (uint32_t*)(gk_ee_base + GK_STATIC_OFF +
		                              (uint32_t)gk_fixups[i].word * 4u);
		switch (gk_fixups[i].kind)
		{
		case GK_FIXUP_SYM: {
			int si = gk_sym_index(gk_fixups[i].target);
			*word = si >= 0 ? sym_cell_off(si) : 0;
			break;
		}
		case GK_FIXUP_FN:
			*word = gk_func_value(gk_fixups[i].target);
			break;
		case GK_FIXUP_TYPE:
			*word = gk_type_offset(gk_fixups[i].target);
			break;
		default:
			*word = 0;
			break;
		}
	}
	/* data globals: the symbols' cells hold the objects' offsets.
	 * With a goalc-regenerated slice (PROPER-2 / Build 39) the
	 * generated top-level function stores every define'd static's
	 * address into its symbol (gk_run_top_level), as GOAL's own
	 * loader does; the PROPER-1 hand slice needed the kernel to do it. */
#ifndef GK_TOPLEVEL_SETS_STATICS
	gk_set_sym_value("*proper-rec*", GK_STATIC_OFF + GK_STATIC_REC_OFF);
	gk_set_sym_value("*proper-fmt*", GK_STATIC_OFF + GK_STATIC_FMT_OFF);
	gk_set_sym_value("*proper-str*", GK_STATIC_OFF + GK_STATIC_STR_OFF);
#endif
}

/* ---------------- processes ---------------- */

static gk_proc procs[GK_MAX_PROCS];
static gk_ctx sched_ctx;
static gk_proc* cur_proc;
static uint32_t stat_suspends, stat_throws, stat_exits, stat_catch_hits;
static uint32_t stat_switches, stat_recycles;

void gk_stats(uint32_t* suspends, uint32_t* throws_, uint32_t* exits)
{
	if (suspends) *suspends = stat_suspends;
	if (throws_) *throws_ = stat_throws;
	if (exits) *exits = stat_exits;
}

uint32_t gk_catch_hits(void)
{
	return stat_catch_hits;
}

uint32_t gk_switches(void)
{
	return stat_switches;
}

uint32_t gk_recycles(void)
{
	return stat_recycles;
}

extern void gk_proc_finish(uint32_t retval); /* below */

/* Bridges: the GOAL-visible kernel primitives. AAPCS callee-saved
 * discipline preserves r9/r10/r11 + d8-d15 across every call. */

static uint32_t bridge_pool_alloc(uint32_t bytes)
{
	uint32_t off = gk_pool_alloc(cur_proc, bytes);
	gk_logf("GK pool-alloc proc=%s bytes=%lu -> off=0x%lx",
	        cur_proc ? cur_proc->name : "?", (unsigned long)bytes,
	        (unsigned long)off);
	return off;
}

static uint32_t bridge_pool_free(uint32_t payload_off)
{
	gk_pool_free(cur_proc, payload_off);
	gk_logf("GK pool-free proc=%s off=0x%lx -> used=%lu",
	        cur_proc ? cur_proc->name : "?", (unsigned long)payload_off,
	        cur_proc ? (unsigned long)cur_proc->pool_used : 0ul);
	return payload_off;
}

static uint32_t bridge_kmalloc(uint32_t bytes)
{
	uint32_t off = gk_kmalloc_common(bytes);
	gk_logf("GK kmalloc bytes=%lu -> off=0x%lx",
	        (unsigned long)bytes, (unsigned long)off);
	return off;
}

/* Build 62: the C-kernel `kmalloc` (heap size flags name) that GAME
 * top-level forms call, e.g. generic-h's *gsf-buffer* (9216, align-64).
 * B61's ladder segfaulted at gd 67 calling the null define-extern.
 * Served from the GOAL global heap; align-64 honoured by over-allocating;
 * memory is always cleared (covers kmalloc-flags memclear). */
static uint32_t bridge_kmalloc4(uint32_t heap, uint32_t bytes, uint32_t flags, uint32_t name)
{
	(void)heap; (void)name;
	HEAP_CHECK("kmalloc", 0, 0, 0);
	uint32_t raw = gk_heap_alloc(&global_heap, bytes + 64u);
	HEAP_CHECK("kmalloc-post", raw, bytes + 64u, 0);
	if (!raw)
	{
		gk_logf("GK kmalloc4 OOM bytes=%lu", (unsigned long)bytes);
		return 0;
	}
	uint32_t off = (raw + 63u) & ~63u;
	memset(gk_ee_base + raw, 0, bytes + 64u);
	gk_logf("GK kmalloc4 bytes=%lu flags=0x%lx -> off=0x%lx",
	        (unsigned long)bytes, (unsigned long)flags, (unsigned long)off);
	return off;
}

/* Build 62: C-kernel `malloc` (heap-symbol size) -- res.gc's
 * *res-static-buf* (malloc 'global 128) at gd 92. 16-byte aligned. */
static uint32_t bridge_malloc2(uint32_t heap, uint32_t bytes)
{
	return bridge_kmalloc4(heap, bytes, 0u, 0u);
}

/* Build 62: PC-port `__pc-get-mips2c` (name) -> function. OpenGOAL's
 * PC build replaces VU/asm-heavy functions with mips2c C++; we have
 * none on ARM. Hand back a stub that returns 0 so top-level binding
 * succeeds (font.gc at gd 173); calling one is logged, never silent. */
static uint32_t mips2c_stub_calls;
static uint32_t bridge_mips2c_stub(void)
{
	mips2c_stub_calls++;
	gk_logf("GK mips2c-stub call n=%lu (no ARM implementation)", (unsigned long)mips2c_stub_calls);
	return 0;
}
static uint32_t bridge_pc_get_mips2c(uint32_t name_off)
{
	uint32_t sl = 0;
	const char* nm = (name_off >= GK_STATIC_OFF && name_off < GK_EE_SIZE) ? gk_str_data(name_off, &sl) : "?";
	gk_logf("GK mips2c-lookup %.*s -> stub", (int)(sl ? sl : 1), nm);
	return (uint32_t)(uintptr_t)bridge_mips2c_stub - (uint32_t)(uintptr_t)gk_ee_base;
}

static uint32_t bridge_kfree(uint32_t payload_off)
{
	gk_kfree_common(payload_off);
	gk_logf("GK kfree off=0x%lx", (unsigned long)payload_off);
	return payload_off;
}

static void bridge_suspend(void)
{
	stat_suspends++;
	gk_logf("GK suspend proc=%s", cur_proc ? cur_proc->name : "?");
	cur_proc->state = GK_PROC_SUSPENDED;
	gk_switch(&cur_proc->ctx, &sched_ctx);
	/* resumed here when the scheduler picks the process again */
}

/* catch frames: layout mirrors gk_catch_hdr + ctx at +16 */
typedef struct {
	uint32_t type_of;
	uint32_t tag;
	uint32_t code;
	uint32_t prev;
	gk_ctx ctx;
} gk_catch_frame;

static uint32_t catch_region_base(const gk_proc* p)
{
	return GK_CATCH_OFF + (uint32_t)p->slot * GK_CATCH_PER_PROC;
}

/* Frame allocation half of gk-catch-begin; the continuation
 * capture itself lives in gk_catch_begin_wrap (gk_asm.s),
 * which calls this and then stores the CALLER's context into
 * the frame. Returns the frame's EE offset, 0 on failure. */
uint32_t bridge_catch_alloc(uint32_t tag)
{
	if (!cur_proc)
	{
		gk_logf("GK catch-begin with no live process");
		return 0;
	}
	uint32_t off = cur_proc->catch_next;
	if (off + GK_CATCH_FRAME_SIZE >
	    catch_region_base(cur_proc) + GK_CATCH_PER_PROC)
	{
		gk_logf("GK catch-begin OVERFLOW proc=%s tag=%lu",
		        cur_proc->name, (unsigned long)tag);
		return 0;
	}
	gk_catch_frame* fr = (gk_catch_frame*)(gk_ee_base + off);
	memset(fr, 0, sizeof(*fr));
	fr->type_of = gk_type_offset("catch-frame");
	fr->tag = tag;
	fr->prev = cur_proc->catch_top;
	cur_proc->catch_top = off;
	cur_proc->catch_next = off + GK_CATCH_FRAME_SIZE;
	gk_logf("GK catch-begin proc=%s tag=%lu frame=0x%lx",
	        cur_proc->name, (unsigned long)tag, (unsigned long)off);
	return off;
}

static uint32_t bridge_catch_end(uint32_t tag)
{
	if (!cur_proc)
		return 0;
	uint32_t off = cur_proc->catch_top;
	while (off)
	{
		gk_catch_frame* fr = (gk_catch_frame*)(gk_ee_base + off);
		if (fr->tag == tag)
		{
			cur_proc->catch_top = fr->prev;
			cur_proc->catch_next = off; /* stack discipline */
			gk_logf("GK catch-end proc=%s tag=%lu frame=0x%lx",
			        cur_proc->name, (unsigned long)tag,
			        (unsigned long)off);
			break;
		}
		off = fr->prev;
	}
	if (!off)
		gk_logf("GK catch-end MISS proc=%s tag=%lu",
		        cur_proc->name, (unsigned long)tag);
	uint32_t depth = 0;
	for (uint32_t o = cur_proc->catch_top; o;
	     o = ((gk_catch_frame*)(gk_ee_base + o))->prev)
		depth++;
	return depth;
}

/* PROPER-2: GOAL-allocated catch frames. The corpus allocates
 * the frame object itself (gk-new from its own pool, type
 * gk-catch-frame, layout identical to gk_catch_frame: type,
 * tag, code, prev, ctx at +16) and hands its EE offset here.
 * bridge_catch_arm_pre links it into the current process'
 * catch list; the continuation capture lives in
 * gk_catch_arm_wrap (gk_asm.s), exactly as gk-catch-begin's
 * capture lives in its wrap. bridge_throw2 walks the same
 * list, so a GOAL-armed frame catches identically.
 * Build 73: the handed offset is a basic pointer (base + 4);
 * the type tag is validated at offset - 4 (see below). */
uint32_t bridge_catch_arm_pre(uint32_t frame_off)
{
	if (!cur_proc)
	{
		gk_logf("GK catch-arm with no live process");
		return 0;
	}
	if (frame_off < GK_POOL_OFF ||
	    frame_off + GK_CATCH_FRAME_SIZE > GK_STACK_OFF ||
	    (frame_off & 3u))
	{
		gk_logf("GK catch-arm BADFRAME proc=%s frame=0x%lx",
		        cur_proc->name, (unsigned long)frame_off);
		return 0;
	}
	gk_catch_frame* fr = (gk_catch_frame*)(gk_ee_base + frame_off);
	/* Build 73: the corpus allocated this frame through gk-new, so
	 * frame_off is a basic pointer (base + 4) and the type tag the
	 * bridge stamped sits at frame_off - 4, not at frame_off + 0.
	 * The remaining fields (tag/code/prev/ctx at +4/+8/+12/+16)
	 * are read through frame_off in the pointer's own frame,
	 * exactly where the corpus's field accesses put them. */
	uint32_t stamp = *(uint32_t*)(gk_ee_base + frame_off - 4u);
	if (stamp != gk_type_offset("gk-catch-frame"))
	{
		gk_logf("GK catch-arm BADTYPE proc=%s frame=0x%lx hdr=0x%lx",
		        cur_proc->name, (unsigned long)frame_off,
		        (unsigned long)stamp);
		return 0;
	}
	fr->code = 0;
	fr->prev = cur_proc->catch_top;
	cur_proc->catch_top = frame_off;
	gk_logf("GK catch-arm proc=%s tag=%lu frame=0x%lx",
	        cur_proc->name, (unsigned long)fr->tag,
	        (unsigned long)frame_off);
	return frame_off;
}

static uint32_t bridge_catch_disarm(uint32_t frame_off)
{
	if (!cur_proc)
		return 0;
	if (cur_proc->catch_top == frame_off)
	{
		gk_catch_frame* fr = (gk_catch_frame*)(gk_ee_base + frame_off);
		cur_proc->catch_top = fr->prev;
		gk_logf("GK catch-disarm proc=%s frame=0x%lx",
		        cur_proc->name, (unsigned long)frame_off);
		return 1;
	}
	gk_logf("GK catch-disarm MISS proc=%s frame=0x%lx top=0x%lx",
	        cur_proc->name, (unsigned long)frame_off,
	        (unsigned long)cur_proc->catch_top);
	return 0;
}

static uint32_t bridge_catch_depth(void)
{
	if (!cur_proc)
		return 0;
	uint32_t depth = 0;
	for (uint32_t o = cur_proc->catch_top; o;
	     o = ((gk_catch_frame*)(gk_ee_base + o))->prev)
		depth++;
	return depth;
}

static uint32_t bridge_throw2(uint32_t tag, uint32_t code)
{
	stat_throws++;
	if (cur_proc)
	{
		uint32_t off = cur_proc->catch_top;
		while (off)
		{
			gk_catch_frame* fr = (gk_catch_frame*)(gk_ee_base + off);
			if (fr->tag == tag)
			{
				/* unwind in-process: pop through this frame,
				 * deliver the code through the captured ctx's
				 * r0 (gk_catch_capture "returns" it), and
				 * resume the frame's continuation. The
				 * scheduler never sees this throw. */
				cur_proc->catch_top = fr->prev;
				cur_proc->catch_next = off;
				fr->code = code;
				fr->ctx.r0 = code;
				stat_catch_hits++;
				gk_logf("GK throw-caught proc=%s tag=%lu code=%lu frame=0x%lx",
				        cur_proc->name, (unsigned long)tag,
				        (unsigned long)code, (unsigned long)off);
				gk_switch(NULL, &fr->ctx);
				__builtin_unreachable();
			}
			off = fr->prev;
		}
	}
	/* uncaught: PROPER-0 semantics -- the process dies THREW */
	gk_logf("GK throw proc=%s code=%lu",
	        cur_proc ? cur_proc->name : "?", (unsigned long)code);
	if (cur_proc)
	{
		cur_proc->state = GK_PROC_THREW;
		cur_proc->throw_code = code;
		gk_switch(&cur_proc->ctx, &sched_ctx);
	}
	__builtin_unreachable();
}

static uint32_t bridge_throw(uint32_t code)
{
	/* the PROPER-0 form: untagged, so no frame can match */
	return bridge_throw2(0xFFFFFFFFu, code);
}

static void bridge_exit(void)
{
	stat_exits++;
	gk_logf("GK exit-process proc=%s", cur_proc ? cur_proc->name : "?");
	cur_proc->state = GK_PROC_EXITED;
	gk_switch(&cur_proc->ctx, &sched_ctx);
	__builtin_unreachable();
}

/* gk-format: the GOAL-visible format service. fmt_off is the EE
 * offset of a NUL-terminated format string; %d/%x consume int
 * args, %s consumes the EE offset of a NUL-terminated string.
 * Output goes through the kernel log sink. Returns the number
 * of characters emitted. Bounded on every read. */
static uint32_t bridge_format(uint32_t fmt_off, uint32_t a0,
                              uint32_t a1, uint32_t a2)
{
	if (fmt_off >= GK_EE_SIZE)
	{
		gk_logf("GK format BADARG fmt=0x%lx", (unsigned long)fmt_off);
		return 0;
	}
	/* PROPER-2: the format string arrives as a real string
	 * object under regeneration (chars at +8); gk_str_data
	 * also accepts PROPER-1's raw char-array form. */
	uint32_t fmt_len = 0;
	const char* fmt = gk_str_data(fmt_off, &fmt_len);
	uint32_t args[3] = { a0, a1, a2 };
	int ai = 0;
	char out[256];
	size_t o = 0;
	for (size_t i = 0; i < fmt_len && fmt[i] && i < 200 && o < 240; i++)
	{
		if (fmt[i] != '%')
		{
			out[o++] = fmt[i];
			continue;
		}
		char spec = fmt[++i];
		if (spec == '%')
		{
			out[o++] = '%';
			continue;
		}
		if (ai >= 3)
		{
			out[o++] = '?';
			continue;
		}
		uint32_t v = args[ai++];
		if (spec == 'd')
			o += (size_t)snprintf(out + o, sizeof(out) - o, "%ld",
			                      (long)(int32_t)v);
		else if (spec == 'x')
			o += (size_t)snprintf(out + o, sizeof(out) - o, "%lx",
			                      (unsigned long)v);
		else if (spec == 's')
		{
			if (v < GK_EE_SIZE)
			{
				uint32_t sl = 0;
				const char* s = gk_str_data(v, &sl);
				if (sl > 64)
					sl = 64;
				for (uint32_t k = 0; k < sl && s[k] && o < 248; k++)
					out[o++] = s[k];
			}
		}
		else
			out[o++] = '?';
	}
	out[o] = 0;
	gk_logf("%s", out);
	return (uint32_t)o;
}

/* PROPER-2: the real GOAL `format` (all-types: (function
 * _varargs_ object)). Varargs arrive in r0..r7 positionally:
 * r0 = destination, r1 = the format string object, r2..r7 =
 * up to six arguments, consumed as the ~ directives demand.
 * The format string is a GOAL string object (header word,
 * length word, chars at +8) -- the same layout as the statics
 * strings. Destinations: #t (the symbol-table base + 8, the
 * value of the #t literal) writes through the log sink; a
 * string object receives the text (its length word is set to
 * the character count) -- the string destination form real
 * game code uses with make-string buffers. Directives: ~D
 * signed decimal, ~X hex, ~S/~A string object contents (an
 * int argument prints as decimal), ~C character from code,
 * ~% newline, ~~ a literal tilde. Returns the character
 * count. Bounded on every read and write. */
/* A GOAL string object: header word, length word, chars at
 * +8. The discriminator is the length word -- a raw char
 * array (PROPER-1's hand statics form) has text bytes where
 * the length would be, never a plausible small length with
 * NUL-terminated text behind it. Returns the char pointer
 * and length for either form: object (chars at +8) when the
 * length word is sane, raw (chars at +0) otherwise. */
static const char* gk_str_data(uint32_t off, uint32_t* len_out)
{
	if (off + 8u <= GK_EE_SIZE)
	{
		uint32_t len = *(uint32_t*)(gk_ee_base + off + 4u);
		if (len <= 4096u && off + 8u + len <= GK_EE_SIZE &&
		    (len == 0 || gk_ee_base[off + 8u + len] == 0 ||
		     memchr(gk_ee_base + off + 8u, 0, len) != NULL))
		{
			if (len_out) *len_out = len;
			return (const char*)(gk_ee_base + off + 8u);
		}
	}
	if (len_out)
	{
		uint32_t n = 0;
		while (off + n < GK_EE_SIZE && n < 8192u && gk_ee_base[off + n])
			n++;
		*len_out = n;
	}
	return (const char*)(gk_ee_base + off);
}

static int fmt_is_string_obj(uint32_t off)
{
	if (off < GK_STATIC_OFF || off + 12u > GK_EE_SIZE)
		return 0;
	uint32_t len = *(uint32_t*)(gk_ee_base + off + 4u);
	return len <= 4096u && off + 8u + len <= GK_EE_SIZE &&
	       (len == 0 || gk_ee_base[off + 8u + len] == 0 ||
	        memchr(gk_ee_base + off + 8u, 0, len) != NULL);
}

uint32_t bridge_format_real(uint32_t dest, uint32_t fmt_off,
                                   uint32_t a0, uint32_t a1, uint32_t a2,
                                   uint32_t a3, uint32_t a4, uint32_t a5)
{
	uint32_t fmt_len = 0;
	const char* fmt = gk_str_data(fmt_off, &fmt_len);
	if (fmt_len == 0)
	{
		gk_logf("GK format-real BADFMT off=0x%lx", (unsigned long)fmt_off);
		return 0;
	}
	uint32_t args[6] = { a0, a1, a2, a3, a4, a5 };
	int ai = 0;
	char out[256];
	size_t o = 0;
	for (uint32_t i = 0; i < fmt_len && fmt[i] && o < 240; i++)
	{
		if (fmt[i] != '~')
		{
			out[o++] = fmt[i];
			continue;
		}
		char spec = fmt[++i];
		if (spec == '~')
		{
			out[o++] = '~';
			continue;
		}
		if (spec == '%')
		{
			out[o++] = '\n';
			continue;
		}
		if (ai >= 6)
		{
			out[o++] = '?';
			continue;
		}
		uint32_t v = args[ai++];
		if (spec == 'D' || spec == 'd')
			o += (size_t)snprintf(out + o, sizeof(out) - o, "%ld",
			                      (long)(int32_t)v);
		else if (spec == 'X' || spec == 'x')
			o += (size_t)snprintf(out + o, sizeof(out) - o, "%lx",
			                      (unsigned long)v);
		else if (spec == 'C' || spec == 'c')
		{
			if (v >= 32u && v < 127u)
				out[o++] = (char)v;
		}
		else if (spec == 'S' || spec == 's' || spec == 'A' || spec == 'a')
		{
			if (v >= GK_STATIC_OFF && v < GK_EE_SIZE)
			{
				uint32_t sl = 0;
				const char* s = gk_str_data(v, &sl);
				for (uint32_t k = 0; k < sl && s[k] && o < 248; k++)
					out[o++] = s[k];
			}
			else
				o += (size_t)snprintf(out + o, sizeof(out) - o, "%ld",
				                      (long)(int32_t)v);
		}
		else
			out[o++] = '?';
	}
	out[o] = 0;
	if (dest == GK_SYMTAB_OFF + GK_SYM_SLOT || dest == 0)
	{
		/* #t: through the log sink, minus a trailing newline
		 * (gk_logf adds its own) */
		size_t n = strlen(out);
		if (n && out[n - 1] == '\n')
			out[n - 1] = 0;
		gk_logf("%s", out);
	}
	else if (fmt_is_string_obj(dest))
	{
		uint32_t cap = *(uint32_t*)(gk_ee_base + dest + 4u);
		char* d = (char*)(gk_ee_base + dest + 8u);
		size_t n = o < cap ? o : cap;
		memcpy(d, out, n);
		d[n] = 0;
		*(uint32_t*)(gk_ee_base + dest + 4u) = (uint32_t)n;
		o = n;
	}
	else
	{
		gk_logf("GK format-real BADDEST off=0x%lx", (unsigned long)dest);
		return 0;
	}
	return (uint32_t)o;
}

/* gk-new: type construction. arg0 is the EE offset of the type
 * symbol's value cell (the GOAL form of naming a type); the
 * cell holds the type object. heap_sel 0 = common (global),
 * 1 = the current process' pool. The object is zeroed and its
 * header word is the type object -- the allocation half of
 * GOAL's `new`; field initialisation is the caller's (the
 * type's new method, in the game's terms).
 *
 * Build 73: the basic-pointer convention. GOAL object pointers
 * are base + 4 with the type tag at ptr - 4; the generated
 * dispatch sequence (ldr type, [obj, #-4]; ldr fn, [type,
 * #16 + 4*id]; blx) is the one consumer that reads the tag at
 * that absolute offset. Through B72 the bridges stamped the
 * tag at the allocation base and returned the base, so a
 * dispatch on a freshly bridge-allocated basic read the heap
 * block header's second word instead (0 for texture-pool ->
 * method call to EE+0; the B67/B71/B72 un-deny crash). The
 * bridges now allocate size + 4, stamp the tag at the base,
 * and return base + 4. Every other consumer (generated field
 * accesses, the kernel's string/format readers) works in
 * pointer-relative offsets, so the uniform +4 shift leaves
 * them self-consistent, and the +4 allocation keeps the last
 * field in bounds. Raw-memory bridges (gk-kmalloc, kmalloc,
 * gk-pool-alloc) do NOT construct basics and are unchanged. */
static uint32_t bridge_new(uint32_t type_cell_off, uint32_t heap_sel)
{
	if (type_cell_off + 4u > GK_EE_SIZE)
	{
		gk_logf("GK new BADCELL off=0x%lx", (unsigned long)type_cell_off);
		return 0;
	}
	uint32_t type_off = *(uint32_t*)(gk_ee_base + type_cell_off);
	if (type_off < GK_TYPE_OFF ||
	    type_off >= GK_TYPE_OFF + GK_TYPE_REGION ||
	    (type_off - GK_TYPE_OFF) % GK_TYPE_OBJSZ != 0)
	{
		gk_logf("GK new BADTYPE cell=0x%lx val=0x%lx",
		        (unsigned long)type_cell_off, (unsigned long)type_off);
		return 0;
	}
	gk_type_obj* t = type_obj(type_off);
	if (*gk_type_tag(type_off) != gk_type_offset("type"))
	{
		gk_logf("GK new BADTYPE cell=0x%lx val=0x%lx (not a type)",
		        (unsigned long)type_cell_off, (unsigned long)type_off);
		return 0;
	}
	uint32_t obj = heap_sel == 1 && cur_proc
		? gk_pool_alloc(cur_proc, t->size + 4u)
		: gk_kmalloc_common(t->size + 4u);
	if (!obj)
	{
		gk_logf("GK new OOM size=%lu",
		        (unsigned long)t->size);
		return 0;
	}
	memset(gk_ee_base + obj, 0, t->size + 4u);
	*(uint32_t*)(gk_ee_base + obj) = type_off;
	/* Build 75: also fill the object's own `type` field (ptr+0). Under
	 * header addressing goalc reads (-> x type) / rtype-of / type? at
	 * ptr+0, while dispatch reads the tag at ptr-4; until B74 that word
	 * was left 0, so every type test on a bridge-allocated basic said
	 * "not a <type>". */
	*(uint32_t*)(gk_ee_base + obj + 4u) = type_off;
	gk_logf("GK new size=%lu heap=%lu -> off=0x%lx",
	        (unsigned long)t->size, (unsigned long)heap_sel,
	        (unsigned long)obj + 4u);
	return obj + 4u;
}

/* Build 41 (G4): the engine's method-set! primitive: write the method
 * into the type object at get_offset_of_method(id) = 16 + 4*id. */
static uint32_t bridge_method_set(uint32_t type_obj_off, uint32_t id, uint32_t method_val)
{
	if (type_obj_off < GK_TYPE_OFF ||
	    type_obj_off >= GK_TYPE_OFF + GK_TYPE_REGION ||
	    (type_obj_off - GK_TYPE_OFF) % GK_TYPE_OBJSZ != 0)
	{
		gk_logf("GK method-set BADTYPE off=0x%lx id=%lu",
		        (unsigned long)type_obj_off, (unsigned long)id);
		return 0;
	}
	if (id >= GK_TYPE_NMETHODS - 1u) /* Build 75: 127 holds the next type's tag */
	{
		gk_logf("GK method-set BADID id=%lu (table holds %u)",
		        (unsigned long)id, (unsigned)GK_TYPE_NMETHODS);
		return 0;
	}
	gk_type_obj* t = type_obj(type_obj_off);
	/* Build 76: GOAL's method_set propagates a new method to every
	 * child type still holding the parent's old one (inheritance).
	 * B75 set only the named type, so e.g. a child without its own
	 * print/relocate/level method jumped to EE+0. */
	uint32_t old = t->methods[id];
	if (old != method_val)
	{
		for (int i = 0; i < GK_TYPE_COUNT; i++)
		{
			uint32_t coff = GK_TYPE_OFF + (uint32_t)i * GK_TYPE_OBJSZ;
			if (coff == type_obj_off)
				continue;
			gk_type_obj* c = type_obj(coff);
			if (c->methods[id] == old && type_is_a(coff, type_obj_off))
				c->methods[id] = method_val;
		}
	}
	t->methods[id] = method_val;
	return method_val;
}

/* Entered (via the fabricated context's lr) when a spawned
 * process' function returns normally, with the value in r0. */
void gk_proc_finish(uint32_t retval)
{
	if (cur_proc)
	{
		cur_proc->state = GK_PROC_RETURNED;
		cur_proc->retval = retval;
		gk_switch(&cur_proc->ctx, &sched_ctx);
	}
	__builtin_unreachable();
}

gk_proc* gk_spawn(const char* name, const char* func_name, uint32_t arg0)
{
	/* PROPER-2: slot search runs twice -- first for an EMPTY
	 * slot (PROPER-0/1 behaviour), then for a DEAD slot
	 * (RETURNED / EXITED / THREW) to recycle. A live slot
	 * (READY / SUSPENDED) is never recycled: a spawn while
	 * all 8 slots are live still fails. Recycling re-runs
	 * the full fabrication below (fresh pool heap, fresh
	 * catch region), so the recycled process is
	 * indistinguishable from a first-use one. */
	for (int pass = 0; pass < 2; pass++)
	{
	for (int i = 0; i < GK_MAX_PROCS; i++)
	{
		gk_proc* p = &procs[i];
		if (pass == 0 && p->state != GK_PROC_EMPTY)
			continue;
		if (pass == 1 && p->state != GK_PROC_RETURNED &&
		    p->state != GK_PROC_EXITED && p->state != GK_PROC_THREW)
			continue;
		if (pass == 1)
		{
			stat_recycles++;
			gk_logf("GK spawn RECYCLE slot=%d prev=%s prev_name=%s",
			        i, gk_state_name(p->state), p->name);
		}
		uint32_t fv = gk_func_value(func_name);
		if (!fv)
		{
			gk_logf("GK spawn FAIL: no function %s", func_name);
			return NULL;
		}
		memset(p, 0, sizeof(*p));
		strncpy(p->name, name ? name : "?", sizeof(p->name) - 1);
		p->name[sizeof(p->name) - 1] = 0;
		p->func = fv;
		p->slot = i;
		p->pool_base = GK_POOL_OFF + (uint32_t)i * GK_POOL_SIZE;
		gk_heap_init(&p->heap, p->pool_base, GK_POOL_SIZE);
		p->pool_used = 0;
		p->catch_top = 0;
		p->catch_next = catch_region_base(p);
		p->ctx.r0 = arg0;
		p->ctx.r9 = p->pool_base; /* process stand-in: its pool base */
		p->ctx.r10 = (uint32_t)(uintptr_t)gk_ee_base;
		p->ctx.r11 = GK_SYMTAB_OFF;
		p->ctx.sp = (uint32_t)(uintptr_t)(gk_ee_base + GK_STACK_OFF +
		                                  (uint32_t)(i + 1) * GK_STACK_SIZE) & ~7u;
		p->ctx.lr = (uint32_t)(uintptr_t)gk_proc_finish;
		p->ctx.pc = (uint32_t)(uintptr_t)(gk_ee_base + fv);
		p->state = GK_PROC_READY;
		gk_logf("GK spawn proc=%s func=%s arg0=0x%lx sp=0x%lx pool=0x%lx",
		        name, func_name, (unsigned long)arg0,
		        (unsigned long)p->ctx.sp, (unsigned long)p->pool_base);
		return p;
	}
	}
	gk_logf("GK spawn FAIL: no free process slot");
	return NULL;
}

void gk_run_all(void)
{
	int switches = 0;
	for (;;)
	{
		int live = 0;
		for (int i = 0; i < GK_MAX_PROCS; i++)
		{
			gk_proc* p = &procs[i];
			if (p->state != GK_PROC_READY && p->state != GK_PROC_SUSPENDED)
				continue;
			live = 1;
			cur_proc = p;
			gk_switch(&sched_ctx, &p->ctx);
			cur_proc = NULL;
			switches++;
			stat_switches++;
			gk_logf("GK sched proc=%s -> %s", p->name, gk_state_name(p->state));
			if (switches > 1000)
			{
				gk_logf("GK sched BAIL: switch budget exhausted");
				return;
			}
		}
		if (!live)
			return;
	}
}

const char* gk_state_name(gk_proc_state s)
{
	switch (s)
	{
	case GK_PROC_EMPTY: return "EMPTY";
	case GK_PROC_READY: return "READY";
	case GK_PROC_SUSPENDED: return "SUSPENDED";
	case GK_PROC_RETURNED: return "RETURNED";
	case GK_PROC_EXITED: return "EXITED";
	case GK_PROC_THREW: return "THREW";
	}
	return "?";
}

/* ---------------- init + census ---------------- */

void gk_init(void)
{
	if (!gk_ee_base)
	{
		gk_ee_base = (unsigned char*)memalign(4096, GK_EE_SIZE);
		if (!gk_ee_base)
		{
			gk_logf("GK init FAIL: EE block alloc (%lu bytes) from the app heap",
			        (unsigned long)GK_EE_SIZE);
			return;
		}
		gk_logf("GK init EE block %lu bytes at %p (app heap)",
		        (unsigned long)GK_EE_SIZE, (void*)gk_ee_base);
	}
	memset(gk_ee_base, 0, GK_EE_SIZE);
	memset(procs, 0, sizeof(procs));
	cur_proc = NULL;
	stat_suspends = stat_throws = stat_exits = stat_catch_hits = 0;
	stat_switches = stat_recycles = 0;
	gk_heap_init(&common_heap, GK_COMMON_OFF, GK_COMMON_SIZE);
	gk_heap_init(&global_heap, GK_GLOBAL_OFF, GK_GLOBAL_SIZE);

	/* fixed symbols: #f's value cell is slot 0, #t's is slot 1;
	 * each holds its own pointer, as in GOAL. */
	*(uint32_t*)(gk_ee_base + GK_SYMTAB_OFF) = GK_SYMTAB_OFF;
	*(uint32_t*)(gk_ee_base + GK_SYMTAB_OFF + GK_SYM_SLOT) = GK_SYMTAB_OFF + GK_SYM_SLOT;

	/* function symbols from the generated tables */
	for (int i = 0; i < GK_FUNC_COUNT; i++)
		gk_set_sym_value(gk_func_names[i], gk_func_value(gk_func_names[i]));
	for (int i = 0; i < GK_FUNC1_COUNT; i++)
		gk_set_sym_value(gk_func1_names[i], gk_func_value(gk_func1_names[i]));

	/* types, then statics (fixups resolve against both) */
	types_build();
	/* Build 75: every symbol's type tag lives in its slot's second word
	 * (+4); goalc reads (-> sym type) there (a symbol's +0 word is its
	 * value). gkernel's process new method tests
	 * (eq? (-> allocation type) symbol) on every process allocation. */
	{
		uint32_t symt = gk_type_offset("symbol");
		for (uint32_t i = 0; i < GK_SYM_RESERVED + GK_SYM_COUNT; i++)
			*(uint32_t*)(gk_ee_base + GK_SYMTAB_OFF + i * GK_SYM_SLOT + 4u) = symt;
		/* Build 76: dispatch on #f reads the word before slot 0 */
		*(uint32_t*)(gk_ee_base + GK_SYMTAB_OFF - 4u) = symt;
		gk_logf("GK symtype stamped=%lu type=0x%lx",
		        (unsigned long)(GK_SYM_RESERVED + GK_SYM_COUNT), (unsigned long)symt);
	}
	statics_build();

	/* kernel primitives */
	uint32_t base = (uint32_t)(uintptr_t)gk_ee_base;
	gk_set_sym_value("gk-suspend", (uint32_t)(uintptr_t)bridge_suspend - base);
	gk_set_sym_value("gk-throw", (uint32_t)(uintptr_t)bridge_throw - base);
	gk_set_sym_value("gk-pool-alloc", (uint32_t)(uintptr_t)bridge_pool_alloc - base);
	gk_set_sym_value("gk-exit-process", (uint32_t)(uintptr_t)bridge_exit - base);
	gk_set_sym_value("gk-catch-begin", (uint32_t)(uintptr_t)gk_catch_begin_wrap - base);
	gk_set_sym_value("gk-catch-end", (uint32_t)(uintptr_t)bridge_catch_end - base);
	gk_set_sym_value("gk-catch-depth", (uint32_t)(uintptr_t)bridge_catch_depth - base);
	gk_set_sym_value("gk-throw2", (uint32_t)(uintptr_t)bridge_throw2 - base);
	gk_set_sym_value("gk-format", (uint32_t)(uintptr_t)bridge_format - base);
	gk_set_sym_value("gk-kmalloc", (uint32_t)(uintptr_t)bridge_kmalloc - base);
	gk_set_sym_value("kmalloc", (uint32_t)(uintptr_t)bridge_kmalloc4 - base); /* Build 62 */
	gk_set_sym_value("malloc", (uint32_t)(uintptr_t)bridge_malloc2 - base);   /* Build 62 */
	gk_set_sym_value("__pc-get-mips2c", (uint32_t)(uintptr_t)bridge_pc_get_mips2c - base); /* Build 62 */
	gk_set_sym_value("gk-kfree", (uint32_t)(uintptr_t)bridge_kfree - base);
	gk_set_sym_value("gk-pool-free", (uint32_t)(uintptr_t)bridge_pool_free - base);
	gk_set_sym_value("gk-new", (uint32_t)(uintptr_t)bridge_new - base);
	gk_set_sym_value("method-set!", (uint32_t)(uintptr_t)bridge_method_set - base);
	/* PROPER-2 primitives */
	gk_set_sym_value("gk-catch-arm", (uint32_t)(uintptr_t)gk_catch_arm_wrap - base);
	gk_set_sym_value("gk-catch-disarm", (uint32_t)(uintptr_t)bridge_catch_disarm - base);
	gk_set_sym_value("format", (uint32_t)(uintptr_t)gk_format_real_wrap - base);

	/* Build 69: the DGO load extern (kernel-defs.gc) */
	gk_dgo_register();

	gk_logf("GK init ee=0x%lx size=%lu symtab_off=0x%lx syms=%d funcs=%d types=%d statics=%lu fixups=%d",
	        (unsigned long)(uintptr_t)gk_ee_base, (unsigned long)GK_EE_SIZE,
	        (unsigned long)GK_SYMTAB_OFF, GK_SYM_COUNT,
	        GK_FUNC_COUNT + GK_FUNC1_COUNT, GK_TYPE_COUNT,
	        (unsigned long)statics_bytes, GK_FIXUP_COUNT);
	JakWitnessGKInit(GK_SYM_COUNT, GK_FUNC_COUNT + GK_FUNC1_COUNT,
	                 GK_TYPE_COUNT, statics_bytes, GK_FIXUP_COUNT); // Build 69 (Witness K2)
}

/* PROPER-2: run the compiler-emitted top-level function once.
 * This is how GOAL itself works: a file's top-level forms
 * (defines with computed values, set! forms on statics) are
 * code, executed at load. PROPER-1's hand-emitted slice baked
 * the *proper-rec* record words into the statics image and
 * resolved them with the fixup table instead; with the corpus
 * regenerated by goalc, the set! forms are real generated code
 * and running top-level performs the construction -- the
 * symbol / function / type records land in the statics object
 * with exactly the values the fixup pass used to write
 * (symbol value-cell offset, function value, type object
 * offset), because the generated loads produce those values. */
void gk_run_top_level(void)
{
	uint32_t fv = gk_func_value("top-level");
	if (!fv)
	{
		gk_logf("GK top-level MISSING");
		return;
	}
	gk_call1((const void*)(gk_ee_base + fv), gk_ee_base, 0,
	         GK_SYMTAB_OFF, 0);
	gk_logf("GK top-level ran fv=0x%lx", (unsigned long)fv);
}

void gk_census(const char* tag)
{
	uint32_t fb, lg, fs;
	gk_logf("GK CENSUS %s ee_size=%lu symtab_slots=%d symtab_bytes=%lu",
	        tag, (unsigned long)GK_EE_SIZE, GK_SYM_COUNT + GK_SYM_RESERVED,
	        (unsigned long)((GK_SYM_COUNT + GK_SYM_RESERVED) * GK_SYM_SLOT));
	gk_logf("GK CENSUS %s types count=%d region=0x%lx bytes=%lu statics off=0x%lx bytes=%lu fixups=%d",
	        tag, GK_TYPE_COUNT, (unsigned long)GK_TYPE_OFF,
	        (unsigned long)(GK_TYPE_COUNT * GK_TYPE_OBJSZ),
	        (unsigned long)GK_STATIC_OFF, (unsigned long)statics_bytes,
	        GK_FIXUP_COUNT);
	gk_heap_stats(&common_heap, &fb, &lg, &fs);
	gk_logf("GK CENSUS %s common_heap off=0x%lx size=%lu used=%lu free=%lu free_blocks=%lu largest_free=%lu",
	        tag, (unsigned long)GK_COMMON_OFF, (unsigned long)GK_COMMON_SIZE,
	        (unsigned long)common_heap.used_span,
	        (unsigned long)(GK_COMMON_SIZE - common_heap.used_span),
	        (unsigned long)fb, (unsigned long)lg);
	for (int i = 0; i < GK_MAX_PROCS; i++)
	{
		if (procs[i].state == GK_PROC_EMPTY)
			continue;
		gk_heap_stats(&procs[i].heap, &fb, &lg, &fs);
		gk_logf("GK CENSUS %s pool proc=%s base=0x%lx size=%lu used=%lu free=%lu free_blocks=%lu largest_free=%lu",
		        tag, procs[i].name, (unsigned long)procs[i].pool_base,
		        (unsigned long)GK_POOL_SIZE,
		        (unsigned long)procs[i].heap.used_span,
		        (unsigned long)(GK_POOL_SIZE - procs[i].heap.used_span),
		        (unsigned long)fb, (unsigned long)lg);
	}
	gk_logf("GK CENSUS %s stacks region=0x%lx bytes=%lu ee_headroom=%lu",
	        tag, (unsigned long)GK_STACK_OFF,
	        (unsigned long)(GK_MAX_PROCS * GK_STACK_SIZE),
	        (unsigned long)(GK_EE_SIZE - (GK_STACK_OFF + GK_MAX_PROCS * GK_STACK_SIZE)));
}
