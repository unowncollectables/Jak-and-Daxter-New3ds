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
#include <math.h>

#include "gklite.h"
#include "gk-native-edge-work.h"
#include "gs_ps2.h" /* Build 79 */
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
	char buf[512];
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
		else
			buf[sizeof(buf) - 2] = '\n'; /* a cut line still ends its line (run 3: lines ran together) */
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

/* The type objects a live object can have: the slice's own, and with the
 * levels' own code those its files define, which take the slots after them. */
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
#include "gk-level-code.h"
#define GK_TYPE_BOUND (GK_TYPE_REGION / GK_TYPE_OBJSZ)
#else
#define GK_TYPE_BOUND GK_TYPE_COUNT
#endif

/* A type's name for a log or a method lookup, for the slice's own types and,
 * with JAK_LEVEL_CODE, those a level's code or data defines (which lie past
 * the slice's name table). */
extern const char *gk_dgo_type_name(uint32_t off);
const char *gk_type_name_any(uint32_t kind)
{
	if (kind >= GK_TYPE_OFF && kind < GK_TYPE_OFF + GK_TYPE_COUNT * GK_TYPE_OBJSZ &&
	    !((kind - GK_TYPE_OFF) % GK_TYPE_OBJSZ))
		return gk_type_names[(kind - GK_TYPE_OFF) / GK_TYPE_OBJSZ];
	return gk_dgo_type_name(kind);
}

/* ---------------- symbol table ---------------- */

#if defined(JAK_SHORT_CODE)
/* gkslice-short.s has the symbol table's place in its addresses (ST in
 * tools/opengoal/shorten_slice.py) */
_Static_assert(GK_SYMTAB_OFF == 0x1000u, "change ST in shorten_slice.py too");
#endif

static uint32_t* sym_cell(int idx)
{
	return (uint32_t*)(gk_ee_base + GK_SYMTAB_OFF +
	                   (GK_SYM_RESERVED + (uint32_t)idx) * GK_SYM_SLOT);
}

static uint32_t sym_cell_off(int idx)
{
	return GK_SYMTAB_OFF + (GK_SYM_RESERVED + (uint32_t)idx) * GK_SYM_SLOT;
}

/* Index the immutable name lists once. Store only the first manifest
 * index, never a mutable symbol value or an arena-relative address. */
enum { SYM_SLOTS=8192, FUNC_SLOTS=8192, TYPE_SLOTS=1024 };
_Static_assert(GK_SYM_COUNT<SYM_SLOTS && GK_FUNC_COUNT<FUNC_SLOTS &&
               GK_TYPE_COUNT<TYPE_SLOTS,"increase name index capacity");
static uint16_t sym_slots[SYM_SLOTS],func_slots[FUNC_SLOTS],type_slots[TYPE_SLOTS];
static bool names_ready;
static unsigned name_hash(const char *s)
{
    unsigned h=2166136261u;
    while(*s)h=(h^(unsigned char)*s++)*16777619u;
    return h;
}
static void index_names(const char *const *names,unsigned count,uint16_t *slots,unsigned mask)
{
    for(unsigned i=0;i<count;i++){
        unsigned j=name_hash(names[i])&mask;
        while(slots[j] && strcmp(names[slots[j]-1u],names[i]))j=(j+1u)&mask;
        if(!slots[j])slots[j]=(uint16_t)(i+1u);
    }
}
static void prepare_name_indexes(void)
{
    if(names_ready)return;
    index_names(gk_sym_names,GK_SYM_COUNT,sym_slots,SYM_SLOTS-1);
    index_names(gk_func_names,GK_FUNC_COUNT,func_slots,FUNC_SLOTS-1);
    index_names(gk_type_names,GK_TYPE_COUNT,type_slots,TYPE_SLOTS-1);
    names_ready=true;
}
static int name_index(const char *name,const char *const *names,unsigned count,
                      const uint16_t *slots,unsigned mask)
{
    if(!names_ready){
        for(unsigned i=0;i<count;i++)if(!strcmp(name,names[i]))return (int)i;
        return -1;
    }
    unsigned j=name_hash(name)&mask;
    while(slots[j]){
        const int i=(int)slots[j]-1;
        if(!strcmp(names[i],name))return i;
        j=(j+1u)&mask;
    }
    return -1;
}
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
/* Run 10's New Game ended in Sandover's evil plant (village-obs, its idle
 * state): it called joint-control-channel-group-eval! through that symbol and
 * jumped to the block's base, so the symbol held 0. The engine's top level
 * gives every function of the slice its symbol, and the game itself never
 * empties one. This only looks: the first time an engine symbol that held one
 * of the port's functions holds no function (0, #f or any other value), it
 * logs which, what it holds, and between which two of its looks that
 * happened. A change to another function is not logged. */
#define GK_WATCH_MAX 6144u
static uint32_t watch_was[GK_WATCH_MAX];
static uint16_t watch_idx[GK_WATCH_MAX];
static unsigned watch_n, watch_told;
static char watch_last[80];
void gk_engine_symbols_watch(const char* when)
{
#if !JAK_LEVEL_CODE_WATCH
	(void)0;
	return;
#endif
	if (!gk_ee_base) return;
	const uintptr_t base = (uintptr_t)gk_ee_base;
	if (!watch_n)
	{
		for (unsigned i = 0; i < GK_SYM_COUNT && watch_n < GK_WATCH_MAX; i++)
		{
			const uint32_t v = *sym_cell((int)i);
			const uintptr_t host = (uintptr_t)(uint32_t)(v + (uint32_t)base);
			if (v && host >= 0x00100000u && host < base) { watch_was[watch_n] = v; watch_idx[watch_n++] = (uint16_t)i; }
		}
		gk_logf("ENGINE SYMBOLS watched from %s: %u hold functions; joint-control-channel-group-eval!=0x%lx num-func-seek!=0x%lx",
		        when, watch_n, (unsigned long)gk_sym_value("joint-control-channel-group-eval!"),
		        (unsigned long)gk_sym_value("num-func-seek!"));
	}
	else
		for (unsigned k = 0; k < watch_n; k++)
		{
			const uint32_t v = *sym_cell(watch_idx[k]);
			if (v == watch_was[k]) continue;
			/* another function, the port's or a level file's (an EE offset), is
			   the game's own doing: *draw-hook* changes every frame (run 11
			   spent all its lines on it), a level file defines bird-bob-func */
			const uintptr_t host = (uintptr_t)(uint32_t)(v + (uint32_t)base);
			const int function = (host >= 0x00100000u && host < base) || (v >= GK_STATIC_OFF && v < GK_EE_SIZE);
			if (function) { watch_was[k] = v; continue; }
			if (watch_told++ < 16)
			{
				const uint32_t cell = GK_SYMTAB_OFF + (GK_SYM_RESERVED + watch_idx[k]) * GK_SYM_SLOT;
				const uint32_t* w = (const uint32_t*)(gk_ee_base + (cell & ~15u) - 16u);
				gk_logf("ENGINE SYMBOL %s changed 0x%lx -> 0x%lx (cell 0x%lx) after %s, by %s; around it %08lx %08lx %08lx %08lx"
				        " %08lx %08lx %08lx %08lx %08lx %08lx %08lx %08lx",
				        gk_sym_names[watch_idx[k]], (unsigned long)watch_was[k], (unsigned long)v, (unsigned long)cell,
				        watch_last, when, (unsigned long)w[0], (unsigned long)w[1], (unsigned long)w[2], (unsigned long)w[3],
				        (unsigned long)w[4], (unsigned long)w[5], (unsigned long)w[6], (unsigned long)w[7],
				        (unsigned long)w[8], (unsigned long)w[9], (unsigned long)w[10], (unsigned long)w[11]);
			}
			watch_was[k] = v; /* told once */
		}
	gk_level_code_watch(watch_last, when);
	snprintf(watch_last, sizeof watch_last, "%s", when);
}
/* The two symbols the evil plant read as 0 (run 12), after each process
 * runs: the watch above looks only between frames. */
static uint32_t quick_cell[2], quick_was[2];
static unsigned quick_told;
static void gk_engine_symbols_quick(uint32_t proc, uint32_t pid)
{
#if !JAK_LEVEL_CODE_WATCH
	(void)0;
	return;
#endif
	if (!quick_cell[0])
	{
		static const char* const names[2] = { "joint-control-channel-group-eval!", "num-func-seek!" };
		for (int i = 0; i < 2; i++)
		{
			const int si = gk_sym_index(names[i]);
			if (si < 0) return;
			quick_cell[i] = GK_SYMTAB_OFF + (GK_SYM_RESERVED + (uint32_t)si) * GK_SYM_SLOT;
			quick_was[i] = *(const uint32_t*)(gk_ee_base + quick_cell[i]);
		}
		return;
	}
	for (int i = 0; i < 2; i++)
	{
		const uint32_t v = *(const uint32_t*)(gk_ee_base + quick_cell[i]);
		if (v == quick_was[i]) continue;
		if (quick_told++ < 8)
			gk_logf("ENGINE SYMBOL %s changed 0x%lx -> 0x%lx while process pid=%lu (%s, at 0x%lx) ran",
			        i ? "num-func-seek!" : "joint-control-channel-group-eval!", (unsigned long)quick_was[i],
			        (unsigned long)v, (unsigned long)pid, proc ? gk_type_name_any(*(const uint32_t*)(gk_ee_base + proc - 4u)) : "?",
			        (unsigned long)proc);
		quick_was[i] = v;
	}
}
#endif

int gk_sym_index(const char* name)
{
    return name_index(name,gk_sym_names,GK_SYM_COUNT,sym_slots,SYM_SLOTS-1);
}

/* Build 81: a GOAL string per symbol at cell + GK_SYMSTR_DELTA */
static uint32_t symstr_cur, symstr_overflow;
void gk_symstr_set(uint32_t cell_off, const char* name)
{
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
	if (!gk_is_symbol_cell(cell_off) || !name)
#else
	if (cell_off < GK_SYMTAB_OFF || cell_off >= GK_SYMTAB_END || !name)
#endif
		return;
	uint32_t len = (uint32_t)strlen(name);
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
	if (cell_off >= GK_SYM2_OFF)
	{
		static uint32_t next = GK_SYM2_STR_OFF;
		const uint32_t at = next + 4u, end = (at + GK_STR_CHARS + len + 1u + 15u) & ~15u;
		if (end > GK_SYM2_STR_END) { symstr_overflow++; return; }
		*(uint32_t*)(gk_ee_base + next) = gk_type_offset("string");
		*(uint32_t*)(gk_ee_base + at + GK_STR_LEN) = len;
		memcpy(gk_ee_base + at + GK_STR_CHARS, name, len + 1u);
		*(uint32_t*)(gk_ee_base + cell_off - 4u) = gk_type_offset("symbol");
		*(uint32_t*)(gk_ee_base + cell_off + GK_SYMSTR_DELTA) = at;
		next = end;
		return;
	}
#endif
	uint32_t hdr = (symstr_cur + 15u) & ~15u;            /* type word, 16-aligned */
	uint32_t need = 4u + GK_STR_CHARS + len + 1u;
	if (hdr + need > GK_SYMSTR_STR_END) { symstr_overflow++; return; }
	static uint32_t strt;
	if (!strt) strt = gk_type_offset("string");
	uint32_t obj = hdr + 4u;
	*(uint32_t*)(gk_ee_base + hdr) = strt;
	*(uint32_t*)(gk_ee_base + obj + GK_STR_LEN) = len;
	memcpy(gk_ee_base + obj + GK_STR_CHARS, name, len + 1u);
	symstr_cur = hdr + need;
	*(uint32_t*)(gk_ee_base + cell_off + GK_SYMSTR_DELTA) = obj;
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
    int idx=name_index(name,gk_func_names,GK_FUNC_COUNT,func_slots,FUNC_SLOTS-1);
    if(idx>=0)return gk_func_table[idx]-(uint32_t)(uintptr_t)gk_ee_base;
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
	if (h->align16)
	{
		/* Build 79: GOAL's kernel puts every basic's type word on a
		 * 16-byte boundary, so (-> dma-buffer data-buffer) and other
		 * quadword fields land aligned for DMA. Blocks start at 8 mod
		 * 16 (payload at 0 mod 16) and span multiples of 16. */
		uint32_t b = (base & 15u) <= 8u ? (base & ~15u) + 8u : (base & ~15u) + 24u;
		size -= b - base;
		size &= ~15u;
		base = b;
		h->base = base;
		h->size = size;
	}
	h->free_head = base;
	*blk_word(base, 0) = (size - 8u) & ~GK_BLK_USED; /* payload, free */
	*blk_word(base, 1) = 0;
}

uint32_t gk_heap_alloc(gk_heap* h, uint32_t bytes)
{
	uint32_t need = (bytes + 7u) & ~7u;
	if (need < 8u)
		need = 8u;
	if (h->align16)
		need = ((need + 8u + 15u) & ~15u) - 8u; /* span 8 + need is a multiple of 16 */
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
uint32_t gk_global_used(void) { return global_heap.used_span; } /* Build 83 */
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
    int i=name_index(name,gk_type_names,GK_TYPE_COUNT,type_slots,TYPE_SLOTS-1);
    return i<0?0:GK_TYPE_OFF+(uint32_t)i*GK_TYPE_OBJSZ;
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
uint32_t gk_stack_news; /* Build 83: (new 'stack ...) calls served from the frame */
static uint32_t new_object_sized(uint32_t type_off, uint32_t req, uint32_t allocation, uint32_t owner);
extern uint32_t bridge_new_method(uint32_t allocation,uint32_t type_off);
extern uint32_t bridge_object_new(uint32_t allocation,uint32_t type_off,uint32_t size);
extern uint32_t bridge_basic_copy(uint32_t obj,uint32_t heap);
uint32_t gk_new_method_owned(uint32_t allocation,uint32_t type_off,uint32_t owner)
{
	return new_object_sized(type_off,0u,allocation,owner);
}

/* Build 76: `object`'s new method is the GOAL kernel's alloc_heap_object
 * (heap type SIZE): (object-new alloc type size) -- dead-pool-heap,
 * process, and every other dynamic-size new -- passes the real size.
 * B75 sized everything from the type, so *nk-dead-pool*'s record
 * array ran past its block and cut the global free list into a cycle
 * (play then hung in gk_heap_alloc). basic/structure keep the 2-arg
 * bridge (new_basic ignores its size arg, as in the GOAL kernel). */
uint32_t gk_object_new_owned(uint32_t allocation,uint32_t type_off,uint32_t size,uint32_t owner)
{
	return new_object_sized(type_off,size,allocation,owner);
}

static int type_is_a(uint32_t child_off, uint32_t parent_off);
static uint32_t process_heap_cell(void)
{
	static uint32_t cell;
	if(!cell){
		const int i=gk_sym_index("process");
		if(i>=0)cell=sym_cell_off(i);
	}
	return cell;
}
/* The original relocate assumes that 'process shapes, particles and
 * skeletons are inline in this owner. Global allocations appeared to
 * work until that relocation added the same offset to their pointers. */
static uint32_t new_object_sized(uint32_t type_off,uint32_t req,uint32_t allocation,uint32_t owner)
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
	if(allocation==process_heap_cell()&&allocation!=0u&&
	   owner>=GK_STATIC_OFF+4u&&owner<=GK_EE_SIZE-88u&&!(owner&3u))
	{
		uint32_t kind,base,top,cur;
		memcpy(&kind,gk_ee_base+owner-4u,4);
		memcpy(&base,gk_ee_base+owner+76u,4);
		memcpy(&top,gk_ee_base+owner+80u,4);
		memcpy(&cur,gk_ee_base+owner+84u,4);
		static uint32_t process;
		if(!process)process=gk_type_offset("process");
		if(process&&kind>=GK_TYPE_OFF&&kind<GK_TYPE_OFF+GK_TYPE_BOUND*GK_TYPE_OBJSZ&&
		   !( (kind-GK_TYPE_OFF)%GK_TYPE_OBJSZ )&&type_is_a(kind,process)&&
		   base>=owner+88u&&base<=cur&&cur<=top&&top<=GK_EE_SIZE)
		{
			const uint32_t span=size<=GK_EE_SIZE-15u?(size+15u)&~15u:0u;
			if(size<4u||!span||span>=top-cur){
				static unsigned refused;
				if(refused++<16u)gk_logf("SOURCE process heap full owner=%lx size=%lu remain=%lu",
				    (unsigned long)owner,(unsigned long)size,(unsigned long)(top-cur));
				return 0;
			}
#if JAK_MIPS2C
			/* A structure starts on a quadword, as the PS2 kernel's heaps
			 * place it: the mips2c functions load and store whole quadwords
			 * of it (lqc2/sqc2, and lq/sq, which drop the low four address
			 * bits). The port's tag word stays just before it. */
			static uint32_t basic_t;
			if(!basic_t)basic_t=gk_type_offset("basic");
			if(basic_t&&!type_is_a(type_off,basic_t)){
				const uint32_t at=(cur+4u+15u)&~15u;
				if(at+span<at||at+span>top)return 0;
				const uint32_t end=at+span;
				memset(gk_ee_base+cur,0,end-cur);
				memcpy(gk_ee_base+at-4u,&type_off,4);
				memcpy(gk_ee_base+owner+84u,&end,4);
				return at;
			}
#endif
			const uint32_t end=cur+span;
			memset(gk_ee_base+cur,0,span);
			memcpy(gk_ee_base+cur,&type_off,4);
			memcpy(gk_ee_base+owner+84u,&end,4);
			static unsigned reported;
			if(reported++<30u)gk_logf("SOURCE original process heap owner=%lx obj=%lx size=%lu",
			    (unsigned long)owner,(unsigned long)(cur+4u),(unsigned long)span);
			return cur+4u;
		}
	}
	/* Build 83: (new 'stack ...) passes the address of a frame variable as
	 * the allocation, not a heap symbol (goalc compile_stack_new; the
	 * kernel's alloc_from_heap falls through to "treat it as a stack
	 * address": zero it, hand it back). B82 sent every one of them to the
	 * global heap: font-context, sphere, view-frustum, discord-info... each
	 * frame (~600 B), until the heap hit the level arena (~5,000 frames,
	 * ~80 s in) and the game stopped. */
	/* (the kernel tests nothing else: every non-symbol is a frame address;
	 * the host stack is only 8-byte aligned here, so no 16-byte test) */
	if (allocation >= GK_STATIC_OFF)
	{
		/* a frame address is host stack, outside the EE block: compiled
		 * code reaches it as base + 32-bit offset (it wraps) */
		uint8_t* mem = (uint8_t*)(uintptr_t)((uint32_t)(uintptr_t)gk_ee_base + allocation);
		static uint32_t basic_type_st;
		if (!basic_type_st)
			basic_type_st = gk_type_offset("basic");
		memset(mem, 0, size);
		gk_stack_news++;
		if (basic_type_st && type_is_a(type_off, basic_type_st))
		{
			*(uint32_t*)mem = type_off; /* tag; object = +4 */
			return allocation + 4u;
		}
		return allocation; /* structure: no tag */
	}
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
#if JAK_MIPS2C
	/* A structure lands on a quadword, as the PS2 kernel's malloc places
	 * it, with the port's tag word just before it: the block (16-aligned
	 * here) gets 12 more bytes and the object starts 16 in. The mips2c
	 * functions read and write such structures (*sp-frame-time*, the
	 * particle and sky work areas) a quadword at a time; at block + 4
	 * their lqc2/sqc2 fail and lq/sq, which drop the low four address
	 * bits, would read the wrong bytes. */
	static uint32_t basic_t;
	if (!basic_t)
		basic_t = gk_type_offset("basic");
	const uint32_t lead = basic_t && !type_is_a(type_off, basic_t) ? 12u : 0u;
#else
	const uint32_t lead = 0u;
#endif
	HEAP_CHECK("new", 0, 0, 0);
	uint32_t obj = gk_heap_alloc(&global_heap, size + 4u + pad + lead);
	HEAP_CHECK("new-post", obj, size + 4u + pad + lead, type_off);
	if (!obj)
	{
		gk_logf("GK new-method OOM size=%lu",
		        (unsigned long)size);
		return 0;
	}
	memset(gk_ee_base + obj, 0, size + 4u + pad + lead);
	obj += lead;
	*(uint32_t*)(gk_ee_base + obj) = type_off;
	/* Build 75: also fill the object's own `type` field (ptr+0). Under
	 * header addressing goalc reads (-> x type) / rtype-of / type? at
	 * ptr+0, while dispatch reads the tag at ptr-4; until B74 that word
	 * was left 0, so every type test on a bridge-allocated basic said
	 * "not a <type>". */
	/* Build 77: only for basics. A structure ('global texscroll-globals,
	 * blerc-globals...) has data at +0: the type there became its first
	 * field (texscroll requests = 0x13d7d0 -> display-loop crash). */
	static uint32_t basic_type;
	if (!basic_type)
		basic_type = gk_type_offset("basic");
	if (!GK_STD_LAYOUT && basic_type && type_is_a(type_off, basic_type))
		*(uint32_t*)(gk_ee_base + obj + 4u) = type_off;

	gk_logf("GK new-method size=%lu -> off=0x%lx alloc=0x%lx type=%s",
	        (unsigned long)size, (unsigned long)obj + 4u, (unsigned long)allocation,
	        gk_type_name_any(type_off));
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

/* The stock birth request owns all timing, permissions and placement.
 * Its two valid? checks cannot recognize linked ARM text as a GOAL
 * function. Admit only a real actor with a registered native initializer
 * after matching the original Training entity, link, and active level. */
static int source_actor_span(uint32_t p,size_t n)
{
	return gk_ee_base && p>=0x10000u && !(p&3u) && n<=GK_EE_SIZE && p<=GK_EE_SIZE-n;
}
static uint32_t source_actor_word(uint32_t p)
{
	uint32_t v=0;
	if(source_actor_span(p,4))memcpy(&v,gk_ee_base+p,4);
	return v;
}
uint32_t gk_qa_report_fg_primitive(uint32_t prim,uint32_t cache,uint32_t pp,uint32_t caller)
{
	static uint32_t calls,seen[16],count;
	const uint32_t tag=source_actor_word(prim-4u);
	bool report=(++calls<=4u||!(calls&0x3fffu));
	unsigned i;
	for(i=0;i<count&&seen[i]!=tag;++i){}
	if(i==count&&count<16u){seen[count++]=tag;report=true;}
	if(report){
		const char *name="?";
		if(tag>=GK_TYPE_OFF&&tag<GK_TYPE_OFF+GK_TYPE_BOUND*GK_TYPE_OBJSZ&&!( (tag-GK_TYPE_OFF)%GK_TYPE_OBJSZ ))
			name=gk_type_name_any(tag);
		gk_logf("QA FG illegal primitive count=%lu obj=%lx type=%s:%lx shape=%lx cache=%lx pp=%lx caller=%lx core=%lx/%lx",
		    (unsigned long)calls,(unsigned long)prim,name,(unsigned long)tag,
		    (unsigned long)source_actor_word(prim),(unsigned long)cache,(unsigned long)pp,(unsigned long)caller,
		    (unsigned long)source_actor_word(prim+44u),(unsigned long)source_actor_word(prim+48u));
	}
	return GK_SYMTAB_OFF;
}

#include "gk-entity-deactivate.h"

/* The stock kernel first sets this symbol to nothing, then the entity
 * module replaces it. The ARM corpus omitted the latter definition:
 * returning an actor to its pool left the level link permanently occupied. */
static void gt_entity_process_retiring(uint32_t proc);

static void gk_source_entity_deactivate_handler(uint32_t proc,uint32_t ent)
{
    const uint32_t kind=source_actor_word(ent-4u), actor=gk_type_offset("entity-actor");
    const uint32_t link=source_actor_word(ent+20u);
    if(!actor||!source_actor_span(ent,56u)||!source_actor_span(link,64u)||
       kind<GK_TYPE_OFF||kind>=GK_TYPE_OFF+GK_TYPE_BOUND*GK_TYPE_OBJSZ||
       (kind-GK_TYPE_OFF)%GK_TYPE_OBJSZ||!type_is_a(kind,actor))return;
    if(gk_entity_unlink_process(gk_ee_base+link,64u,ent,proc,GK_SYMTAB_OFF)){
        /* A repaired stale entity link may point at a healthy process
         * recycled for a different entity. Never retire that owner. */
        if(source_actor_span(proc,52u)&&source_actor_word(proc+48u)==ent)
            gt_entity_process_retiring(proc);
        const uint32_t aid=source_actor_word(ent+44u);
        static unsigned track_count;
        if(aid>=17601u&&aid<=17610u&&track_count++<24u){
            const uint32_t info=gk_sym_value("*game-info*");
            gk_logf("SOURCE original Orb cleanup aid=%lu proc=%lx cleared link=%lx perm=%lx wallet=%08lx total=%08lx",
                    (unsigned long)aid,(unsigned long)proc,(unsigned long)link,
                    (unsigned long)source_actor_word(link+56u),(unsigned long)source_actor_word(info+16u),
                    (unsigned long)source_actor_word(info+20u));
        }
    }
}

/* A level link must still own its native process before dispatch.
 * Recycled slots and stale links are cleared by the original
 * entity-deactivate-handler, never executed as callbacks. */
uint32_t gk_source_actor_deactivate(uint32_t proc,uint32_t ent)
{
	const uint32_t link=source_actor_word(ent+20u);
	const uint32_t process=gk_type_offset("process"),type=gk_type_offset("type");
	uint32_t kind=source_actor_word(proc-4u);
	const uint32_t holder=source_actor_word(proc+20u),back=source_actor_word(proc+48u);
	const uint32_t first=kind;
	uint32_t result=0;
	if(source_actor_span(ent,56u)&&source_actor_span(proc,52u)&&
	   source_actor_span(link,64u)&&source_actor_word(link+8u)==ent&&
	   source_actor_word(link+12u)==proc&&back==ent&&source_actor_word(holder)==proc)
	{
		for(unsigned depth=0;depth<32u;++depth)
		{
			if(!process||!type||kind<GK_TYPE_OFF||
			   kind>=GK_TYPE_OFF+GK_TYPE_BOUND*GK_TYPE_OBJSZ||
			   (kind-GK_TYPE_OFF)%GK_TYPE_OBJSZ||
			   source_actor_word(kind-4u)!=type||!type_is_a(kind,process))break;
			const char *class_name=gk_type_name_any(kind);
			char name[128];
			const int n=snprintf(name,sizeof name,"(method deactivate %s)",class_name);
			if(n>0&&(size_t)n<sizeof name)result=gk_func_value(name);
			if(result)break;
			const uint32_t parent=type_obj(kind)->parent;
			if(parent==kind)break;
			kind=parent;
		}
	}
	static unsigned reports;
	if(!result&&reports++<24u)
		gk_logf("SOURCE stale native actor link aid=%lu owner=%lx type=%lx holder=%lx back=%lx ent=%lx",
		        (unsigned long)source_actor_word(ent+44u),(unsigned long)proc,
		        (unsigned long)first,(unsigned long)holder,(unsigned long)back,(unsigned long)ent);
	return result;
}

/* Narrow replay provenance for the material tag that replaced a
 * neighboring process header. Never write to the process or its pool. */
void gk_source_crate_layout_probe(uint32_t proc,uint32_t ent,unsigned phase)
{
	static unsigned reports;
	const uint32_t crate=gk_type_offset("crate");
	const uint32_t kind=source_actor_word(proc-4u);
	if(reports>=48u||!crate||!source_actor_span(proc,256u)||
	   !source_actor_span(ent,56u)||source_actor_word(proc+48u)!=ent||
	   kind<GK_TYPE_OFF||kind>=GK_TYPE_OFF+GK_TYPE_BOUND*GK_TYPE_OBJSZ||
	   (kind-GK_TYPE_OFF)%GK_TYPE_OBJSZ||!type_is_a(kind,crate))return;
	const uint32_t holder=source_actor_word(proc+20u);
	if(!source_actor_span(holder,12u)||source_actor_word(holder)!=proc)return;
	const uint32_t next=source_actor_word(source_actor_word(holder+8u));
	const uint32_t prev=source_actor_word(source_actor_word(holder+4u));
	++reports;
	gk_logf("TRACE native crate aid=%lu phase=%u self=%lx prev=%lx next=%lx next-tag=%lx bytes=%lu base=%lx cur=%lx end=%lx material=%lx",
	        (unsigned long)source_actor_word(ent+44u),phase,(unsigned long)proc,
	        (unsigned long)prev,(unsigned long)next,(unsigned long)source_actor_word(next-4u),
	        (unsigned long)source_actor_word(proc+68u),(unsigned long)source_actor_word(proc+76u),
	        (unsigned long)source_actor_word(proc+84u),(unsigned long)source_actor_word(proc+80u),
	        (unsigned long)source_actor_word(proc+220u));
}
/* Watch the original two Orb process records across native compaction.
 * These hooks only observe copies and owner identity. */
static struct {uint32_t aid,home,holder,ent;} gk_qa_orb_slots[2];
static void gk_qa_orb_watch(uint32_t proc,uint32_t ent)
{
    const uint32_t aid=source_actor_word(ent+44u);
    if(aid!=17601u&&aid!=17603u)return;
    const unsigned i=aid==17603u;
    gk_qa_orb_slots[i].aid=aid;
    gk_qa_orb_slots[i].home=proc;
    gk_qa_orb_slots[i].holder=source_actor_word(proc+20u);
    gk_qa_orb_slots[i].ent=ent;
}
uint32_t gk_qa_orb_holder(uint32_t aid)
{
    if(aid!=17601u&&aid!=17603u)return 0;
    return gk_qa_orb_slots[aid==17603u].holder;
}
void gk_qa_orb_relocate(uint32_t proc,int32_t delta,uint32_t lr)
{
    static unsigned reports;
    if(reports>=32u)return;
    for(unsigned i=0;i<2u;++i){
        const uint32_t home=gk_qa_orb_slots[i].home;
        const uint32_t current=source_actor_word(gk_qa_orb_slots[i].holder);
        if(!home||(proc!=home&&proc!=current))continue;
        ++reports;
        gk_logf("QA Orb relocate aid=%lu proc=%lx before-owner=%lx delta=%ld rec=%lx link-p=%lx kind=%lx lr=%lx",
            (unsigned long)gk_qa_orb_slots[i].aid,(unsigned long)proc,(unsigned long)current,(long)delta,
            (unsigned long)gk_qa_orb_slots[i].holder,
            (unsigned long)source_actor_word(source_actor_word(gk_qa_orb_slots[i].ent+20u)+12u),
            (unsigned long)source_actor_word(proc-4u),(unsigned long)lr);
    }
}
void gk_qa_orb_copy(uint32_t dst,uint32_t src,uint32_t size,uint32_t lr)
{
    static unsigned reports;
    if(!size||reports>=48u)return;
    for(unsigned i=0;i<2u;++i){
        const uint32_t home=gk_qa_orb_slots[i].home;
        const uint32_t current=source_actor_word(gk_qa_orb_slots[i].holder);
        if(!home)continue;
        /* Qword copies round to the next 16 bytes. Observe conservatively. */
        const uint64_t end=(uint64_t)dst+size+15u;
        const bool writes_home=(uint64_t)dst<=home+52u&&end>home-4u;
        const bool writes_current=current>=0x10000u&&(uint64_t)dst<=current+52u&&end>current-4u;
        if(!writes_home&&!writes_current)continue;
        ++reports;
        gk_logf("QA Orb copy aid=%lu dst=%lx src=%lx size=%lu home=%lx rec-current=%lx lr=%lx",
            (unsigned long)gk_qa_orb_slots[i].aid,(unsigned long)dst,(unsigned long)src,(unsigned long)size,
            (unsigned long)home,(unsigned long)current,(unsigned long)lr);
    }
}
extern uint32_t gk_dgo_find_linked_type(const char *);
extern uint32_t gk_training_platform_art(void);
uint32_t gk_platform_geo(uint32_t actor)
{
    if(!source_actor_span(actor,120))return 0;
    const uint32_t ent=source_actor_word(actor+48),rt=source_actor_word(actor+108);
    if(!source_actor_span(rt,160))return 0;
    const uint32_t prim=source_actor_word(rt+156),a=gk_training_platform_art();
    if(!a||source_actor_word(actor-4)!=gk_type_offset("rigid-body-platform")||
       !source_actor_span(ent,56)||source_actor_word(ent+52)!=gk_dgo_find_linked_type("tra-pontoon")||
       source_actor_word(ent+44)<20721u||source_actor_word(ent+44)>20723u||
       !source_actor_span(prim,88)||source_actor_word(prim-4)!=gk_type_offset("collide-shape-prim-mesh")||
       source_actor_word(prim)!=rt||source_actor_word(rt+136)!=actor||
       source_actor_word(actor+112)||source_actor_word(actor+116)||
       source_actor_word(prim+68)!=GK_SYMTAB_OFF)return 0;
    /* Fresh process, before the first broad-phase pass. Do not replace a
       native mesh, an existing draw control or a previously cached pose. */
    uint32_t mesh=a+0x2c0;
    memcpy(gk_ee_base+prim+68,&mesh,4);
    gk_logf("SOURCE Training platform mesh bound aid=%lu",(unsigned long)source_actor_word(ent+44));
    return a+0x100;
}
uint32_t gk_training_platform_kind(uint32_t entity,uint32_t kind)
{
    /* Keep the level entity intact. Resolve only the missing linked
       subtype before allocation so the parent gets its full process size. */
    if(!source_actor_span(entity,56)||source_actor_word(entity+52)!=kind)return kind;
    const uint32_t aid=source_actor_word(entity+44);
    if(aid<20721u||aid>20723u)return kind;
    const uint32_t link=source_actor_word(entity+20),lv=source_actor_word(link+16);
    const int train=gk_sym_index("training"),active=gk_sym_index("active");
    const uint32_t platform=gk_type_offset("rigid-body-platform");
    if(!gk_training_platform_art()||!platform||train<0||active<0||source_actor_word(entity-4)!=gk_type_offset("entity-actor")||
       !source_actor_span(link,64)||source_actor_word(link+8)!=entity||source_actor_word(link+60)!=aid||
       !source_actor_span(lv,48)||source_actor_word(lv-4)!=gk_type_offset("level")||
       source_actor_word(lv)!=sym_cell_off(train)||source_actor_word(lv+16)!=sym_cell_off(active)||
       !kind||kind!=gk_dgo_find_linked_type("tra-pontoon")||source_actor_word(kind+60)||
       !source_actor_word(platform+60))return kind;
    return platform;
}

/* The shipped GOAL birth! fallback creates a debug viewer on this
 * native slice for unqualified types, consuming actor memory and process
 * slots. The additional Beach update must not populate those viewers.
 * Scope the admission to the already-active Beach table and leave the
 * original visibility, positioning, persistence and valid birth intact. */
static uint32_t source_beach_birth_level;
static uint32_t source_beach_birth_types[3];

uint32_t gk_source_scope_beach_actor_births(uint32_t level)
{
    const uint32_t previous=source_beach_birth_level;
    if(level&&!source_beach_birth_types[0]){
        source_beach_birth_types[0]=gk_type_offset("crate");
        source_beach_birth_types[1]=gk_type_offset("money");
        source_beach_birth_types[2]=gk_type_offset("eco");
    }
    source_beach_birth_level=level;
    return previous;
}

#if JAK_LEVEL_ACTORS
/* The game's birth! asks valid? whether the actor's initializer is a GOAL
 * function. A function of the compiled slice is ARM text and never looks like
 * one, so off Geyser Rock every actor failed that and became a debug viewer:
 * no crate, Orb or Scout Fly in Sandover, on the Beach or in the Jungle.
 * Answer from the slice's own tables instead. An actor whose type has no code
 * in the slice is refused and named once in the log. */
static uint32_t source_refused_births;
extern const char *gk_dgo_type_name(uint32_t off);

static const char *source_actor_type_name(uint32_t kind)
{
    return kind>=GK_TYPE_OFF&&kind<GK_TYPE_OFF+GK_TYPE_COUNT*GK_TYPE_OBJSZ?
        gk_type_names[(kind-GK_TYPE_OFF)/GK_TYPE_OBJSZ]:gk_dgo_type_name(kind);
}

/* The compiled init-from-entity! this type would run, or 0. */
static const char *source_actor_initializer(uint32_t kind)
{
    static const char *known[GK_TYPE_BOUND];
    static uint32_t known_init[GK_TYPE_BOUND];
    static const char prefix[]="(method init-from-entity! ";
    if(kind<GK_TYPE_OFF||kind>=GK_TYPE_OFF+GK_TYPE_BOUND*GK_TYPE_OBJSZ||
       (kind-GK_TYPE_OFF)%GK_TYPE_OBJSZ||!type_is_a(kind,gk_type_offset("process")))return 0;
    const uint32_t index=(kind-GK_TYPE_OFF)/GK_TYPE_OBJSZ,init=type_obj(kind)->methods[11];
    if(!init)return 0;
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
    /* A level file's function lies on the level heap and carries GOAL's own
     * function tag, which is what valid? looks for. */
    if(init>=GK_GLOBAL_OFF&&init<GK_LEVEL_CODE_OFF&&source_actor_word(init-4u)==gk_type_offset("function"))
        return "(the level's own init-from-entity!)";
#endif
    if(known_init[index]!=init){
        const uint32_t addr=(uint32_t)(uintptr_t)gk_ee_base+init;
        known_init[index]=init;
        known[index]=0;
        for(int i=0;i<GK_FUNC_COUNT;++i)
            if(gk_func_table[i]==addr&&!strncmp(gk_func_names[i],prefix,sizeof(prefix)-1u)){
                known[index]=gk_func_names[i];
                break;
            }
    }
    return known[index];
}

/* The active level an entity-actor stands in, by its level's name symbol. */
static uint32_t source_actor_level(uint32_t entity)
{
    const int active=gk_sym_index("active");
    if(active<0||!source_actor_span(entity,56)||
       source_actor_word(entity-4)!=gk_type_offset("entity-actor"))return 0;
    const uint32_t link=source_actor_word(entity+20);
    if(!source_actor_span(link,64)||source_actor_word(link+8)!=entity)return 0;
    const uint32_t level=source_actor_word(link+16);
    if(!source_actor_span(level,48)||source_actor_word(level-4)!=gk_type_offset("level")||
       source_actor_word(level+16)!=sym_cell_off(active))return 0;
    return source_actor_word(level);
}

/* How many births were refused since the last call: actors-update counts each
 * against the frame's births, and they come round again every frame. */
uint32_t gk_source_take_refused_births(void)
{
    const uint32_t n=source_refused_births;
    source_refused_births=0;
    return n;
}

static bool source_level_actor_compiled(uint32_t entity)
{
    const int train=gk_sym_index("training");
    const uint32_t local=source_actor_level(entity);
    if(!local||(train>=0&&local==sym_cell_off(train)))return true;
    const uint32_t kind=source_actor_word(entity+52);
    if(source_actor_initializer(kind))return true;
    ++source_refused_births;
    static uint32_t told[256];
    static unsigned count;
    for(unsigned i=0;i<count;++i)if(told[i]==kind)return false;
    if(count<256u){
        told[count++]=kind;
        gk_logf("SOURCE actor type not in this build: %s (%s, first AID %lu); it stays out",
                source_actor_type_name(kind),
                gk_symbol_name(local),
                (unsigned long)source_actor_word(entity+44));
    }
    return false;
}
#endif

uint32_t gk_source_stock_actor_birth_allowed(uint32_t entity)
{
#if JAK_LEVEL_ACTORS
    if(!source_level_actor_compiled(entity))return 0;
#endif
    if(!source_beach_birth_level)return 1;
    if(!source_actor_span(entity,56)||
       source_actor_word(entity-4)!=gk_type_offset("entity-actor"))return 0;
    const uint32_t link=source_actor_word(entity+20);
    if(!source_actor_span(link,64)||source_actor_word(link+8)!=entity||
       source_actor_word(link+16)!=source_beach_birth_level||
       source_actor_word(link+60)!=source_actor_word(entity+44))return 0;
    const uint32_t kind=source_actor_word(entity+52);
    return kind&&(kind==source_beach_birth_types[0]||
                  kind==source_beach_birth_types[1]||
                  kind==source_beach_birth_types[2]);
}

#include "gk-training-water-logic-visible.h"
uint32_t gk_source_training_water_logic_visible(uint32_t level, uint32_t link)
{
    /* Only a stock authored Training water link may bypass an invalid
     * render visibility hint. Do not invoke birth here, alter its flags,
     * or write water control/position: keep native birth and water logic. */
    if (!source_actor_span(link,64u)||!source_actor_span(level,284u)||
        source_actor_word(link+60u)!=20816u||source_actor_word(link+16u)!=level)
        return 0;
    const int train=gk_sym_index("training"), active=gk_sym_index("active");
    if(train<0||active<0||source_actor_word(level)!=sym_cell_off(train)||
       source_actor_word(level+16u)!=sym_cell_off(active)||
       source_actor_word(level-4u)!=gk_type_offset("level"))
        return 0;
    const uint32_t ent=source_actor_word(link+8u), target=gk_sym_value("*target*");
    const uint32_t water=gk_type_offset("training-water");
    if(!water||!type_is_a(water,gk_type_offset("water-vol"))||
       !source_actor_span(ent,56u)||!source_actor_span(target,476u)||
       source_actor_word(ent-4u)!=gk_type_offset("entity-actor")||
       source_actor_word(ent+20u)!=link||source_actor_word(ent+44u)!=20816u||
       source_actor_word(ent+52u)!=water||
       source_actor_word(target-4u)!=gk_type_offset("target")||
       source_actor_word(target+472u)!=level)
        return 0;
    const uint32_t root=source_actor_word(target+108u);
    if(!source_actor_span(root,24u))return 0;
    float player[3], origin[3];
    memcpy(player,gk_ee_base+root+12u,sizeof(player));
    memcpy(origin,gk_ee_base+link+32u,sizeof(origin));
    return gk_training_water_logic_near(player,origin);
}

#if JAK_LEVEL_ACTORS
/* A birth says only that the actor's initializer was called. Up to four of a
 * type are looked at again 90 frames later: the state it settled in, its art
 * (an actor whose art is not found waits in process-drawable-art-error, which
 * draws nothing), its place, and for a particle spawner which group it runs. */
static struct { uint32_t proc,pid,entity,level,kind,due; } source_watch[64];
static uint32_t source_watch_frame;
static void source_watch_actor(uint32_t kind,uint32_t proc,uint32_t entity,uint32_t level)
{
    static uint8_t seen[GK_TYPE_BOUND];
    uint8_t *n=&seen[(kind-GK_TYPE_OFF)/GK_TYPE_OBJSZ];
    if(*n>=4u)return;
    for(unsigned i=0;i<64u;++i)if(!source_watch[i].proc){
        ++*n;
        source_watch[i].proc=proc;source_watch[i].pid=0;source_watch[i].entity=entity;
        source_watch[i].level=level;source_watch[i].kind=kind;source_watch[i].due=source_watch_frame+90u;
        return;
    }
}
static const char *source_watch_string(uint32_t s,char out[48])
{
    const uint32_t n=source_actor_span(s,8)&&source_actor_word(s-4)==gk_type_offset("string")?source_actor_word(s):0;
    out[0]=0;
    if(n)snprintf(out,48,"%.*s",(int)(n<47u?n:47u),(const char*)gk_ee_base+s+4u);
    return n?out:"none";
}
void gk_source_watch_step(void)
{
    ++source_watch_frame;
    for(unsigned i=0;i<64u;++i){
        const uint32_t p=source_watch[i].proc;
        if(!p)continue;
        const bool there=source_actor_span(p,160)&&source_actor_word(p-4)==source_watch[i].kind&&
                         source_actor_word(p+48)==source_watch[i].entity;
        if(!source_watch[i].pid){ /* the id is there once birth! has activated it */
            source_watch[i].pid=there&&source_actor_word(p+36)?source_actor_word(p+36):1u;
            continue;
        }
        if((int32_t)(source_watch_frame-source_watch[i].due)<0)continue;
        source_watch[i].proc=0;
        const char *type_name=source_actor_type_name(source_watch[i].kind),*level=gk_symbol_name(source_watch[i].level);
        const unsigned long aid=source_actor_span(source_watch[i].entity,56)?source_actor_word(source_watch[i].entity+44):0;
        if(!there||source_actor_word(p+36)!=source_watch[i].pid){
            gk_logf("SOURCE level actor gone after 90 frames: %s AID=%lu %s",level,aid,type_name);
            continue;
        }
        const uint32_t st=source_actor_word(p+52),root=source_actor_word(p+108),draw=source_actor_word(p+116),
                       part=source_actor_word(p+148);
        const char *state=source_actor_span(st,4)&&source_actor_word(st-4)==gk_type_offset("state")?
            gk_symbol_name(source_actor_word(st)):"none";
        char art[48],group[48];
        const bool drawable=type_is_a(source_watch[i].kind,gk_type_offset("process-drawable"));
        const bool drawn=drawable&&source_actor_span(draw,184)&&source_actor_word(draw-4)==gk_type_offset("draw-control");
        const uint32_t ag=drawn?source_actor_word(draw+4):0;
        float at[3]={0.f,0.f,0.f};
        if(drawable&&source_actor_span(root,24))memcpy(at,gk_ee_base+root+12u,sizeof at);
        /* the launch control's group is the one word near its start that is one */
        uint32_t pg=0;
        if(drawable&&source_actor_span(part,32))for(uint32_t o=8u;o<=16u&&!pg;o+=4u){
            const uint32_t v=source_actor_word(part+o);
            if(source_actor_span(v,16)&&source_actor_word(v-4)==gk_type_offset("sparticle-launch-group"))pg=v;
        }
        gk_logf("SOURCE level actor settled: %s AID=%lu %s state=%s art=%s status=%02x lod=%d at %.1f %.1f %.1f particles=%s%s",
                level,aid,type_name,state,ag&&source_actor_span(ag,8)?source_watch_string(source_actor_word(ag+4),art):"none",
                drawn?(unsigned)gk_ee_base[draw]:0u,drawn?(int)(int8_t)gk_ee_base[draw+58u]:-1,
                (double)(at[0]/4096.f),(double)(at[1]/4096.f),(double)(at[2]/4096.f),
                pg?source_watch_string(source_actor_word(pg+8),group):"none",
                strstr(state,"art-error")?" ART NOT FOUND":"");
    }
}
#endif

uint32_t gk_source_training_valid_actor(uint32_t kind,uint32_t proc,uint32_t entity)
{
	const uint32_t process=gk_type_offset("process"),type=gk_type_offset("type");
	const uint32_t et=gk_type_offset("entity-actor"),lv=gk_type_offset("level");
	const int train=gk_sym_index("training"),beach=gk_sym_index("beach"),active=gk_sym_index("active");
	if(!process||!type||!et||!lv||train<0||beach<0||active<0||
	   kind<GK_TYPE_OFF||kind>=GK_TYPE_OFF+GK_TYPE_BOUND*GK_TYPE_OBJSZ||
	   (kind-GK_TYPE_OFF)%GK_TYPE_OBJSZ||source_actor_word(kind-4)!=type||
	   !type_is_a(kind,process)||!source_actor_span(proc,112)||
	   source_actor_word(proc-4)!=kind||!source_actor_span(entity,56)||
	   source_actor_word(entity-4)!=et||
       (source_actor_word(entity+52)!=kind&&gk_training_platform_kind(entity,source_actor_word(entity+52))!=kind))
	  return 0;
	const uint32_t link=source_actor_word(entity+20),level=source_actor_word(link+16);
	if(!source_actor_span(link,64)||source_actor_word(link+8)!=entity||
	   source_actor_word(link+60)!=source_actor_word(entity+44)||
	   !source_actor_span(level,48)||source_actor_word(level-4)!=lv||
	   source_actor_word(level+16)!=sym_cell_off(active))
	  return 0;
	const uint32_t local=source_actor_word(level);
	const bool is_beach=local==sym_cell_off(beach);
#if JAK_LEVEL_ACTORS
	/* Every level but Geyser Rock, and but the Beach while only its
	 * crates, Orbs and eco are let in. */
	if(local!=sym_cell_off(train)&&!(is_beach&&source_beach_birth_level))
	{
		const char *name=source_actor_word(entity+52)==kind?source_actor_initializer(kind):0;
		if(!name)return 0;
		source_watch_actor(kind,proc,entity,local);
		static uint8_t seen[GK_TYPE_BOUND];
		uint8_t *n=&seen[(kind-GK_TYPE_OFF)/GK_TYPE_OBJSZ];
		if(*n<4u)
		{
			++*n;
			gk_logf("SOURCE level actor born: %s AID=%lu %s %s proc=%lx%s",gk_symbol_name(local),
			        (unsigned long)source_actor_word(entity+44),source_actor_type_name(kind),name,
			        (unsigned long)proc,*n==4u?" (no more of this type logged)":"");
		}
		return 1;
	}
#endif
	if(local!=sym_cell_off(train)&&!is_beach)return 0;
	if(is_beach&&(level!=source_beach_birth_level||
	   (kind!=source_beach_birth_types[0]&&kind!=source_beach_birth_types[1]&&
	    kind!=source_beach_birth_types[2])))return 0;
	const uint32_t init=type_obj(kind)->methods[11];
	if(!init)return 0;
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
	/* Geyser Rock's own doors, pontoons and water, from its own file */
	if(init>=GK_GLOBAL_OFF&&init<GK_LEVEL_CODE_OFF&&source_actor_initializer(kind))
	{
		source_watch_actor(kind,proc,entity,local);
		return 1;
	}
#endif
	const uint32_t addr=(uint32_t)(uintptr_t)gk_ee_base+init;
	const char prefix[]="(method init-from-entity! ";
	for(int i=0;i<GK_FUNC_COUNT;++i)
	  if(gk_func_table[i]==addr&&!strncmp(gk_func_names[i],prefix,sizeof(prefix)-1u))
	  {
	    if(is_beach)return 1;
	    gk_qa_orb_watch(proc,entity);
	    static unsigned reports;
	    if(reports++<64u)gk_logf("SOURCE original Training actor admitted: AID=%lu %s proc=%lx alloc=%lu end=%lx",
	                             (unsigned long)source_actor_word(entity+44),gk_func_names[i],
	                             (unsigned long)proc,(unsigned long)source_actor_word(proc+68u),
	                             (unsigned long)source_actor_word(proc+80u));
	    return 1;
	  }
	return 0;
}

/* Original packed GOAL handle transported as independent ARM32 words.
 * Re-read the ppointer, check native PID and HUD ancestry, and do not
 * dispatch an event to a process that took over the recycled slot. */
uint32_t gk_source_hud_handle(uint32_t slot,uint32_t pid)
{
	const uint32_t hud=gk_type_offset("hud"), type=gk_type_offset("type");
	if(!hud||!type||!pid||!source_actor_span(slot,4))return GK_SYMTAB_OFF;
	const uint32_t p=source_actor_word(slot);
	if(!source_actor_span(p,40)||source_actor_word(p+20)!=slot||
	   source_actor_word(p+36)!=pid)return GK_SYMTAB_OFF;
	const uint32_t k=source_actor_word(p-4);
	if(k<GK_TYPE_OFF||k>=GK_TYPE_OFF+GK_TYPE_BOUND*GK_TYPE_OBJSZ||
	   (k-GK_TYPE_OFF)%GK_TYPE_OBJSZ||source_actor_word(k-4)!=type||!type_is_a(k,hud))
		return GK_SYMTAB_OFF;
	return p;
}

/* The native ABI now transports the original collector's low and
 * high handle words separately. Validate the existing process rather
 * than extracting a new PID from whatever reused the same slot. The
 * stock game-info method below this bridge still owns both counts. */
uint32_t gk_source_money_process_handle(uint32_t slot,uint32_t pid)
{
    if(!pid||!source_actor_span(slot,4))return GK_SYMTAB_OFF;
    const uint32_t p=source_actor_word(slot);
    if(!source_actor_span(p,52)||source_actor_word(p+20u)!=slot||
       source_actor_word(p+36u)!=pid)return GK_SYMTAB_OFF;
    const uint32_t kind=source_actor_word(p-4u);
    const uint32_t type=gk_type_offset("type"),process=gk_type_offset("process");
    if(!type||!process||kind<GK_TYPE_OFF||kind>=GK_TYPE_OFF+GK_TYPE_BOUND*GK_TYPE_OBJSZ||
       (kind-GK_TYPE_OFF)%GK_TYPE_OBJSZ||source_actor_word(kind-4u)!=type||
       !type_is_a(kind,process))return GK_SYMTAB_OFF;
    return p;
}


/* plat-eco's original idle eco-blue event enters notice-blue with a
 * process handle. Keep the original pair in that platform's target field
 * through ARM state dispatch, just as the stock state does on the EE. */
uint32_t gk_source_plat_eco_prepare_handle(uint32_t self, uint32_t sender)
{
    const uint32_t type = gk_type_offset("plat-eco");
    if (!type || !source_actor_span(self,284u) ||
        source_actor_word(self-4u) != type ||
        !source_actor_word(self+36u))
        return GK_SYMTAB_OFF;

    uint32_t handle[2] = {GK_SYMTAB_OFF, 0};
    if (source_actor_span(sender,40u)) {
        const uint32_t slot = source_actor_word(sender+20u);
        const uint32_t pid = source_actor_word(sender+36u);
        if (gk_source_money_process_handle(slot,pid) == sender) {
            handle[0] = slot;
            handle[1] = pid;
        }
    }
    memcpy(gk_ee_base+self+276u,handle,sizeof handle);
    return handle[0];
}

/* The pickup event has the native handle's ppointer AND PID. The ARM
 * state-call ABI carries only the low word. Carry the pair in this
 * collectable's own handle field, never in a global "last target". */
static bool blue_pickup_actor(uint32_t self)
{
    /* Every eco pickup runs these states, not only the blue one: the others
     * lost who picked them up, so Jak never got the power-up move and their
     * effects had no one to follow. */
    if(!source_actor_span(self,324)||!source_actor_word(self+36))return false;
    const uint32_t eco=gk_type_offset("eco-collectable"),kind=source_actor_word(self-4);
    return eco&&kind>=GK_TYPE_OFF&&kind<GK_TYPE_OFF+GK_TYPE_COUNT*GK_TYPE_OBJSZ&&
           !((kind-GK_TYPE_OFF)%GK_TYPE_OBJSZ)&&type_is_a(kind,eco);
}
#if JAK_WIDE_ARGS
/* lookup-tag-idx's two tag indices for make-property-data: a call returns
 * and passes only the first (tools/wide-args, gkslice-wide.s). */
uint32_t gk_tag_pair[2];
#endif
/* The process id that belongs in a handle whose upper word a call dropped:
 * that of the process its lower word points to. 0 when it points to none. */
uint32_t gk_source_handle_pid(uint32_t slot)
{
    if(!source_actor_span(slot,4))return 0;
    const uint32_t p=source_actor_word(slot);
    if(!source_actor_span(p,52)||source_actor_word(p+20u)!=slot)return 0;
    const uint32_t pid=source_actor_word(p+36u);
    return gk_source_money_process_handle(slot,pid)==p?pid:0;
}
void gk_blue_prepare(uint32_t self,uint32_t slot,uint32_t pid)
{
    if(!blue_pickup_actor(self))return;
    const uint32_t owner=gk_source_money_process_handle(slot,pid);
    uint32_t pair[2]={GK_SYMTAB_OFF,0};
    if(owner!=GK_SYMTAB_OFF&&owner==gk_sym_value("*target*")){
        pair[0]=slot;pair[1]=pid;
    }
    memcpy(gk_ee_base+self+300,pair,sizeof pair);
}
uint32_t gk_blue_enter_pid(uint32_t self,uint32_t slot)
{
    if(!blue_pickup_actor(self))return 0;
    /* Not every way into the state prepares the pair (a crate's contents that
     * go straight to Jak don't): then ask the process itself. */
    if(slot!=source_actor_word(self+300))return gk_source_handle_pid(slot);
    const uint32_t pid=source_actor_word(self+304);
    const uint32_t actor=gk_source_money_process_handle(slot,pid);
    return actor!=GK_SYMTAB_OFF&&actor==gk_sym_value("*target*")?pid:0;
}

/* A bounded receipt for the original gameplay event, not an event injector. */
void gk_qa_original_orb_award(uint32_t proc,uint32_t kind,uint32_t amount)
{
    static unsigned n;
    const uint32_t money=gk_type_offset("money");
    if(n>=24u||!money||!source_actor_span(proc,52u)||source_actor_word(proc-4u)!=money)return;
    const uint32_t entity=source_actor_word(proc+48u),info=gk_sym_value("*game-info*");
    if(!source_actor_span(entity,48u))return;
    ++n;
    gk_logf("QA Orb native award aid=%lu kind=%lu amount=%08lx wallet=%08lx total=%08lx",
            (unsigned long)source_actor_word(entity+44u),(unsigned long)kind,(unsigned long)amount,
            (unsigned long)source_actor_word(info+16u),(unsigned long)source_actor_word(info+20u));
}

/* A shipped logo transition can leave the active previous part ahead of
 * the now-needed adjacent part at equal playback priority. We repair
 * only that proven stale queue ordering and let the stock buffer update
 * do the eviction, unlock, and art link. No chunk is skipped or forged. */

/* The real early-START trace exposed all three stock records: rendered
 * part, previous locked part, then the newly demanded part. Preserve
 * the active slot and move only the demanded request ahead of stale data. */
static bool source_logo_expose_demanded_part(uint32_t ctl,uint32_t nm)
{
    const uint32_t r0=ctl+12u,r1=ctl+60u,r2=ctl+108u;
    const uint32_t record=gk_type_offset("spool-anim");
    const uint32_t bc=gk_type_offset("external-art-control");
    const uint32_t bt=gk_type_offset("external-art-buffer");
    const int act=gk_sym_index("active"),locked=gk_sym_index("locked");
    if(!record||!bc||!bt||act<0||locked<0||source_actor_word(ctl-4u)!=bc)return false;
    const uint32_t current=source_actor_word(r0+24u);
    if(current<1u||current>=14u||source_actor_word(r1+24u)!=current-1u||
       source_actor_word(r2+24u)!=current+1u)return false;
    const uint32_t slot=source_actor_word(ctl+156u),pid=source_actor_word(ctl+160u);
    if(gk_source_money_process_handle(slot,pid)==GK_SYMTAB_OFF)return false;
    for(unsigned i=0;i<3u;++i){
        const uint32_t r=ctl+12u+48u*i;
        if(source_actor_word(r)!=record||source_actor_word(r+16u)!=nm||
           source_actor_word(r+28u)!=0xc1a00000u||
           source_actor_word(r+32u)!=slot||source_actor_word(r+36u)!=pid)return false;
    }
    uint32_t active_buffer=0,stale_buffer=0;
    for(unsigned i=0;i<2u;++i){
        const uint32_t b=source_actor_word(ctl+4u*i);
        if(!source_actor_span(b,104u)||source_actor_word(b-4u)!=bt||
           source_actor_word(b+44u)!=nm||source_actor_word(b+64u)!=nm||
           source_actor_word(b+52u)!=slot||source_actor_word(b+56u)!=pid||
           source_actor_word(b+76u)!=slot||source_actor_word(b+80u)!=pid)continue;
        const uint32_t part=source_actor_word(b+68u),state=source_actor_word(b+8u);
        if(part!=source_actor_word(b+48u)||!source_actor_span(source_actor_word(b+96u),32))continue;
        if(part==current&&state==sym_cell_off(act)&&
           source_actor_word(b+12u)==GK_SYMTAB_OFF)active_buffer=b;
        if(part==current-1u&&state==sym_cell_off(locked)&&
           source_actor_word(b+12u)==GK_SYMTAB_OFF+8u)stale_buffer=b;
    }
    if(!active_buffer||!stale_buffer||source_actor_word(active_buffer+4u)!=stale_buffer||
       source_actor_word(stale_buffer+4u)!=active_buffer)return false;
    uint8_t old[48];
    memcpy(old,gk_ee_base+r1,sizeof old);
    memcpy(gk_ee_base+r1,gk_ee_base+r2,sizeof old);
    memcpy(gk_ee_base+r2,old,sizeof old);
    gk_logf("SOURCE original logo demand exposed: active=%lu stale=%lu needed=%lu",
            (unsigned long)current,(unsigned long)(current-1u),(unsigned long)(current+1u));
    return true;
}

void gk_source_logo_playback_queue(uint32_t ctl)
{
    if(!source_actor_span(ctl,192)||source_actor_word(ctl+168u))return;
    const uint32_t nm=source_actor_word(ctl+172u);
    if(!source_actor_span(nm,17)||source_actor_word(nm)!=12u||
       memcmp(gk_ee_base+nm+4u,"logo-intro-2",12)!=0)return;
    if(source_logo_expose_demanded_part(ctl,nm))return;
    const uint32_t rec0=ctl+12u, rec1=ctl+60u;
    const uint32_t old_part=source_actor_word(rec0+24u);
    const uint32_t next_part=source_actor_word(rec1+24u);
    /* The original logo-intro-2 has 15 parts, numbered 0..14.
     * After repairing 1->2 the same live obstruction recurred at 2->3.
     * Accept only in-range sequential parts of this exact stream.
     * The full typed owner, reservation, status and priority checks below still apply. */
    if(old_part>=14u||next_part!=old_part+1u)return;
    if(source_actor_word(rec0+16u)!=nm||source_actor_word(rec1+16u)!=nm||
       source_actor_word(rec0+28u)!=0xc1a00000u||source_actor_word(rec1+28u)!=0xc1a00000u)return;
    const uint32_t slot=source_actor_word(ctl+156u), pid=source_actor_word(ctl+160u);
    if(source_actor_word(rec0+32u)!=slot||source_actor_word(rec1+32u)!=slot||
       source_actor_word(rec0+36u)!=pid||source_actor_word(rec1+36u)!=pid||
       gk_source_money_process_handle(slot,pid)==GK_SYMTAB_OFF)return;
    const uint32_t bc=gk_type_offset("external-art-control"), bt=gk_type_offset("external-art-buffer");
    const uint32_t record=gk_type_offset("spool-anim");
    const int active=gk_sym_index("active"), locked=gk_sym_index("locked");
    if(!bc||!bt||!record||active<0||locked<0||source_actor_word(ctl-4u)!=bc||
       source_actor_word(rec0)!=record||source_actor_word(rec1)!=record)return;
    uint32_t prev=0, next=0;
    for(unsigned i=0;i<2;++i){
        const uint32_t bf=source_actor_word(ctl+4u*i);
        if(!source_actor_span(bf,104)||source_actor_word(bf-4u)!=bt||
           source_actor_word(bf+44u)!=nm||source_actor_word(bf+64u)!=nm||
           source_actor_word(bf+52u)!=slot||source_actor_word(bf+56u)!=pid||
           source_actor_word(bf+76u)!=slot||source_actor_word(bf+80u)!=pid)continue;
        const uint32_t part=source_actor_word(bf+68u), status=source_actor_word(bf+8u);
        if(part!=source_actor_word(bf+48u)||!source_actor_span(source_actor_word(bf+96u),32))continue;
        if(part==old_part&&status==sym_cell_off(active)&&source_actor_word(bf+12u)==GK_SYMTAB_OFF)prev=bf;
        if(part==next_part&&status==sym_cell_off(locked)&&source_actor_word(bf+12u)==GK_SYMTAB_OFF+8u)next=bf;
    }
    if(!prev||!next||source_actor_word(prev+4u)!=next||source_actor_word(next+4u)!=prev)return;
    uint8_t old[48];
    memcpy(old,gk_ee_base+rec0,sizeof old);
    memcpy(gk_ee_base+rec0,gk_ee_base+rec1,sizeof old);
    memcpy(gk_ee_base+rec1,old,sizeof old);
    gk_logf("SOURCE original logo chunk %lu promoted ahead of its stale older playback part",
            (unsigned long)next_part);
}

/* Let a genuine stock next-part request replace an older, no
 * longer buffered record when the original three-slot queue is full
 * of equal-priority prior parts. The stock spool-push still inserts it. */
void gk_source_logo_make_request_space(uint32_t ctl,uint32_t name,uint32_t next,
                                      uint32_t proc,uint32_t priority)
{
    if(priority!=0xc1a00000u||next<3u||next>=15u||
       !source_actor_span(ctl,192u)||!source_actor_span(name,17u)||
       source_actor_word(name)!=12u||memcmp(gk_ee_base+name+4u,"logo-intro-2",13u)||
       source_actor_word(ctl+172u)!=name||source_actor_word(ctl+168u))return;
    const uint32_t owner=source_actor_word(ctl+156u),pid=source_actor_word(ctl+160u);
    if(!source_actor_span(proc,52)||gk_source_money_process_handle(owner,pid)!=proc)return;
    const uint32_t kind=gk_type_offset("external-art-control"),
                   record=gk_type_offset("spool-anim"),buffer=gk_type_offset("external-art-buffer");
    const int active=gk_sym_index("active"),locked=gk_sym_index("locked");
    if(!kind||!record||!buffer||active<0||locked<0||
       source_actor_word(ctl-4u)!=kind)return;
    for(unsigned i=0;i<3u;++i){
        const uint32_t q=ctl+12u+48u*i;
        if(source_actor_word(q)!=record||source_actor_word(q+16u)!=name||
           source_actor_word(q+24u)!=next-1u-i||source_actor_word(q+28u)!=priority||
           source_actor_word(q+32u)!=owner||source_actor_word(q+36u)!=pid)return;
    }
    uint32_t current=0,previous=0;
    for(unsigned i=0;i<2u;++i){
        const uint32_t buf=source_actor_word(ctl+i*4u);
        if(!source_actor_span(buf,104u)||source_actor_word(buf-4u)!=buffer||
           source_actor_word(buf+44u)!=name||source_actor_word(buf+64u)!=name||
           source_actor_word(buf+52u)!=owner||source_actor_word(buf+56u)!=pid||
           source_actor_word(buf+76u)!=owner||source_actor_word(buf+80u)!=pid||
           !source_actor_span(source_actor_word(buf+96u),32u))return;
        const uint32_t part=source_actor_word(buf+68u);
        if(part!=source_actor_word(buf+48u))return;
        if(part==next-1u&&source_actor_word(buf+8u)==sym_cell_off(active)&&
           source_actor_word(buf+12u)==GK_SYMTAB_OFF)current=buf;
        if(part==next-2u&&source_actor_word(buf+8u)==sym_cell_off(locked)&&
           source_actor_word(buf+12u)==GK_SYMTAB_OFF+8u)previous=buf;
    }
    if(!current||!previous||source_actor_word(current+4u)!=previous||
       source_actor_word(previous+4u)!=current)return;
    const uint32_t r2=ctl+108u;
    const uint32_t faux=GK_SYMTAB_OFF,lowest=0x4cbebc20u,zero=0;
    memcpy(gk_ee_base+r2+16u,&faux,4);
    memcpy(gk_ee_base+r2+28u,&lowest,4);
    memcpy(gk_ee_base+r2+32u,&faux,4);
    memcpy(gk_ee_base+r2+36u,&zero,4);
    gk_logf("SOURCE title art slot freed for original requested part %lu",(unsigned long)next);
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
#ifdef GK_HAVE_TYPE_HEAP_BASES
		t->heap_alloc |= gk_type_heap_bases[i]; /* Build 77 */
#endif
		for (uint32_t m = 1; m < GK_TYPE_NMETHODS - 1u; m++)
			t->methods[m] = (uint32_t)(uintptr_t)bridge_unset_method - (uint32_t)(uintptr_t)gk_ee_base;
	}
	/* Build 75: type tags at ptr-4 (second pass: the memset above
	 * clears the previous slot's last word). */
	for (int i = 0; i < GK_TYPE_COUNT; i++)
		*gk_type_tag(GK_TYPE_OFF + (uint32_t)i * GK_TYPE_OBJSZ) = type_of_type;
	/* The original process-tree slot 13 is an entity-info cache, not
	 * a default callable method. entity-info-lookup treats any nonzero
	 * word as a cached record and reads its heap-size. A generic ARM
	 * unset-method address here makes it read instruction bytes as the
	 * actor's allocation size. Keep this slot empty until the original
	 * lookup caches a real record or GOAL false. Other types may use
	 * slot 13 as an ordinary virtual method. */
	const uint32_t process_tree = gk_type_offset("process-tree");
	if(process_tree)
	{
		for(int i=0;i<GK_TYPE_COUNT;++i)
		{
			const uint32_t off=GK_TYPE_OFF+(uint32_t)i*GK_TYPE_OBJSZ;
			if(type_is_a(off,process_tree))
				type_obj(off)->methods[13]=0;
		}
	}
}

/* ---------------- statics (Build 35) ---------------- */

static uint32_t statics_bytes;

/* Build 62: layout guards -- fail the build, not the device. */
_Static_assert(GK_TYPE_COUNT * GK_TYPE_OBJSZ <= GK_TYPE_REGION, "type region overflow");
_Static_assert(GK_SYMTAB_OFF + (GK_SYM_RESERVED + GK_SYM_COUNT) * GK_SYM_SLOT <= GK_SYMTAB_END, "symtab overflow");
_Static_assert(GK_STATIC_OFF + GK_STATIC_REGION <= GK_TYPE_OFF, "statics overlap types");
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
_Static_assert(GK_STATIC_OFF + GK_STATIC_REGION <= GK_SYM2_STR_OFF && GK_SYM2_STR_END <= GK_COMMON_OFF, "level symbol names overlap");
_Static_assert(GK_SYM2_END < GK_TYPE_OFF && GK_TYPE_OFF + GK_TYPE_REGION <= GK_SYM2_OFF + GK_SYMSTR_DELTA, "level symbols, types and name table overlap");
_Static_assert(GK_SYM2_END + GK_SYMSTR_DELTA <= GK_STR_BUF_OFF, "level symbol names reach the cutscene stream buffers");
_Static_assert(GK_TYPE_OFF + GK_TYPE_REGION <= GK_STR_BUF_OFF, "types reach the cutscene stream buffers");
#else
_Static_assert(GK_TYPE_OFF + GK_TYPE_REGION <= GK_COMMON_OFF, "types overlap common heap");
#endif
_Static_assert(GK_STR_BUF_END <= GK_SCRATCH_OFF, "the cutscene stream buffers reach the scratchpad");
_Static_assert(GK_COMMON_OFF + GK_COMMON_SIZE <= GK_POOL_OFF, "common overlaps pools");
_Static_assert(GK_COMMON_OFF + GK_COMMON_SIZE <= GK_SYMSTR_STR_OFF, "common overlaps symbol names");
_Static_assert(GK_SYMTAB_END + GK_SYMSTR_DELTA <= GK_POOL_OFF, "symbol-name table overlaps pools");
/* Build 74: catch stacks sit between the process stacks and the
 * global heap, inside neither (PR #2 fix f, adopted). */
_Static_assert(GK_STACK_OFF + GK_MAX_PROCS * GK_STACK_SIZE <= GK_CATCH_OFF, "stacks overlap catch frames");
_Static_assert(GK_CATCH_OFF + GK_MAX_PROCS * GK_CATCH_PER_PROC <= GK_GLOBAL_OFF, "catch frames overlap global heap");
#if defined(JAK_ARENA_HEAP) && JAK_ARENA_HEAP
_Static_assert(GK_GLOBAL_OFF + GK_GLOBAL_SIZE + 3132112u + 191856u + 64u * 1024u <= GK_ARENA_HOLE_OFF, "ART.CGO and COMMON.CGO fit below the C heap's part");
_Static_assert(GK_ARENA_HOLE_END <= GK_STR_BUF_OFF && !((GK_ARENA_HOLE_OFF | GK_ARENA_HOLE_END) & 0xfffu), "the C heap's part ends below the stream buffers, on whole pages");
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
_Static_assert(GK_ARENA_HOLE_END <= GK_LEVEL_CODE_OFF, "the C heap's part ends below the level code's symbols");
#endif
#endif
/* Build 66: fixup word index is u32 (manifest), no 256 KiB cap */

/* Build 77: #f and #t live at fixed symbol-table slots (st, st+8) and are
 * not in the manifest's name list: their lookups returned 0. Static
 * #f fields (*hud-parts-pc* battle-enemy) read as 0, which GOAL treats
 * as true -- deactivate on (ppointer->process 0). */
static int gk_special_symoff(const char* n, uint32_t* out)
{
	if (strcmp(n, "#f") == 0) { *out = GK_SYMTAB_OFF; return 1; }
	if (strcmp(n, "#t") == 0) { *out = GK_SYMTAB_OFF + 8u; return 1; }
	/* Build 84 attempt 2: '() is not a symbol to intern -- it is the
	 * kernel's empty pair at st - 10 (car/cdr are itself, set up in
	 * gk_threads_register). 209 static fixups name it; interning it
	 * as a fresh symbol (attempt 1's repair 5 path) made every '()
	 * field in every static a bogus symbol cell, so null? failed
	 * on them all (level-info packages/tasks/list fields). */
	if (strcmp(n, "_empty_") == 0) { *out = GK_SYMTAB_OFF - 10u; return 1; }
	return 0;
}

/* Build 84: dynamic symbol interning. 144 symbol names are
 * referenced by static-data fixups but were never interned into
 * the manifest's symbol table (they occur only as quoted data --
 * every level nickname/visname: 'tit, 'title-vis, 'bea, ...).
 * statics_build resolved those fixups to 0, so the title info's
 * nickname and visname fields were both 0 and load-begin built
 * the file name "0.DGO". On the PS2 the kernel interns such
 * symbols at load; here they get fresh cells appended after the
 * manifest's table (the region has room: the static assert caps
 * the named table well below GK_STATIC_OFF). */
#define GK_DYN_SYM_MAX 256
static struct { const char* name; uint32_t cell; } gk_dyn_syms[GK_DYN_SYM_MAX];
static int gk_dyn_sym_count;

static uint32_t gk_intern_sym(const char* name)
{
	for (int i = 0; i < gk_dyn_sym_count; i++)
		if (strcmp(gk_dyn_syms[i].name, name) == 0)
			return gk_dyn_syms[i].cell;
	if (gk_dyn_sym_count >= GK_DYN_SYM_MAX)
		return 0;
	uint32_t cell = sym_cell_off(GK_SYM_COUNT + gk_dyn_sym_count);
	if (cell + GK_SYM_SLOT > GK_STATIC_OFF)
		return 0;
	gk_dyn_syms[gk_dyn_sym_count].name = name;
	gk_dyn_syms[gk_dyn_sym_count].cell = cell;
	gk_dyn_sym_count++;
	return cell;
}

/* Resolve an original symbol already interned by static-data fixups.
   The caller should use it for identity-bearing fields such as level-info. */
uint32_t gk_find_static_data_symbol(const char *name)
{
    if(!name)return 0;
    for(int i=0;i<gk_dyn_sym_count;++i)
        if(!strcmp(gk_dyn_syms[i].name,name))return gk_dyn_syms[i].cell;
    return 0;
}

/* Slots the static-data symbols took after the manifest's table: DGO
 * interning (gklite_dgo.c) starts after them, so that one name is one
 * symbol whoever interns it first. */
uint32_t gk_static_data_symbol_count(void) { return (uint32_t)gk_dyn_sym_count; }

static const char* gk_sym_name_for_cell(uint32_t cell)
{
	for (int i = 0; i < gk_dyn_sym_count; i++)
		if (gk_dyn_syms[i].cell == cell)
			return gk_dyn_syms[i].name;
	return NULL;
}

#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
/* The name a loader-interned symbol was given (gk_symstr_set), or NULL. */
static const char* gk_symbol_string(uint32_t v)
{
	if (!gk_is_symbol_cell(v)) return NULL;
	const uint32_t s = *(const uint32_t*)(gk_ee_base + v + GK_SYMSTR_DELTA);
	return s ? (const char*)(gk_ee_base + s + GK_STR_CHARS) : NULL;
}
#endif

/* A symbol's name from its value (the EE offset of its cell), for logs:
 * "#f" for the symbol table base, "?" for a value that is no symbol. */
const char* gk_symbol_name(uint32_t v)
{
	if (v == GK_SYMTAB_OFF) return "#f";
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
	if (v >= GK_SYMTAB_END) { const char* s = gk_symbol_string(v); return s ? s : "?"; }
#endif
	if (v < GK_SYMTAB_OFF || (v - GK_SYMTAB_OFF) % GK_SYM_SLOT) return "?";
	const uint32_t slot = (v - GK_SYMTAB_OFF) / GK_SYM_SLOT;
	if (slot >= GK_SYM_RESERVED && slot - GK_SYM_RESERVED < GK_SYM_COUNT)
		return gk_sym_names[slot - GK_SYM_RESERVED];
	const char* d = gk_sym_name_for_cell(v);
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
	if (!d) d = gk_symbol_string(v);
#endif
	return d ? d : "?";
}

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
			if (si < 0 && !gk_special_symoff(gk_fixups[i].target, word))
				*word = gk_intern_sym(gk_fixups[i].target);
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

/* Build 84 attempt 2: rebuild every level-load-info's `continues`
 * pair chain. The slice compiler drops StaticPair pointer records
 * for structure references, so static pair chains whose elements
 * are structures have zeroed car/cdr in the image (the pair cells
 * are placed, their contents are not): get-continue-by-name walked
 * test-zone's continues forever (14.8M iterations in the gate) and
 * initialize! never returned. The continue-point statics are
 * intact; this rebuilds the chains that link them, in the spare
 * statics area past the image, from the generated table
 * (tools/rung3/mkb84_infofix.py, from the manifest layout + the
 * retail level-info.gc). Same runtime-rebuild shape as the B84
 * *level-load-list* repair. */
#include "b84_infofix.h"
static uint32_t gk_b84_pair_pool;
uint32_t gk_b84_fix_infos(void)
{
	uint32_t img_bytes = (uint32_t)(gk_static_image_end - gk_static_image);
	uint32_t pool = GK_STATIC_OFF + ((img_bytes + 15u) & ~15u);
	uint32_t pool_end = GK_STATIC_OFF + GK_STATIC_REGION;
	uint32_t fixed = 0;
	if (!gk_b84_pair_pool) gk_b84_pair_pool = pool;
	for (int li = 0; li < GK_B84_INFOFIX_COUNT; li++)
	{
		const gk_b84_infofix_row* row = &gk_b84_infofix[li];
		uint32_t info = gk_sym_value(row->level);
		if (!info) continue;
		uint32_t next = GK_SYMTAB_OFF - 10u; /* '() */
		for (int i = row->n - 1; i >= 0; i--)
		{
			if (gk_b84_pair_pool + 8u > pool_end) return fixed;
			uint32_t cell = gk_b84_pair_pool;
			gk_b84_pair_pool += 8u;
			*(uint32_t*)(gk_ee_base + cell) = row->cont[i];     /* car */
			*(uint32_t*)(gk_ee_base + cell + 4u) = next;        /* cdr */
			next = cell + 2u; /* pair value: data + PAIR_OFFSET */
		}
		/* level-load-info continues field: data + 56 (info = data + 4) */
		*(uint32_t*)(gk_ee_base + info + 52u) = next;
		fixed++;
	}
	gk_logf("GK B84 infofix: rebuilt continues chains for %lu levels",
	        (unsigned long)fixed);
	return fixed;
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
	(void)name;
	/* Build 84: honour a real kheap argument. Through B83 this
	 * bridge served every kmalloc from the GOAL global heap,
	 * ignoring the heap -- fine while only small top-level
	 * allocations used it, fatal for level load-begin, whose two
	 * 2 MB top allocations must come out of the LEVEL heap (the
	 * second one OOM'd the global heap and the load died).
	 * kheap layout (structure, fields at +0): base, current, top,
	 * top-base. kmalloc-flags: align-64 = 0x40, top = 0x2000.
	 * Sanity-checked against the words read; on any doubt the
	 * historical global-heap behaviour is kept. */
	if (heap >= GK_STATIC_OFF && heap + 16u <= GK_EE_SIZE)
	{
		/* kheap field order per the compiler's builtin type
		 * system: base, top, current, top-base. */
		uint32_t base    = *(uint32_t*)(gk_ee_base + heap + 0);
		uint32_t top     = *(uint32_t*)(gk_ee_base + heap + 4);
		uint32_t current = *(uint32_t*)(gk_ee_base + heap + 8);
		uint32_t topbase = *(uint32_t*)(gk_ee_base + heap + 12);
		if (base >= GK_STATIC_OFF && base <= current && current <= top &&
		    top <= topbase && topbase - base >= bytes &&
		    topbase - base <= 64u * 1024u * 1024u)
		{
			uint32_t align = (flags & 0x40u) ? 64u : 16u;
			if (flags & 0x2000u)
			{
				uint32_t nt = (top - bytes) & ~(align - 1u);
				if (nt < current)
				{
					gk_logf("GK kmalloc4 kheap-top OOM bytes=%lu", (unsigned long)bytes);
					return 0;
				}
				*(uint32_t*)(gk_ee_base + heap + 4) = nt;
				memset(gk_ee_base + nt, 0, bytes);
				gk_logf("GK kmalloc4 kheap-top bytes=%lu -> off=0x%lx (heap=0x%lx)",
				        (unsigned long)bytes, (unsigned long)nt, (unsigned long)heap);
				return nt;
			}
			uint32_t nc = (current + align - 1u) & ~(align - 1u);
			if (nc + bytes > top)
			{
				gk_logf("GK kmalloc4 kheap OOM bytes=%lu", (unsigned long)bytes);
				return 0;
			}
			*(uint32_t*)(gk_ee_base + heap + 8) = nc + bytes;
			memset(gk_ee_base + nc, 0, bytes);
			gk_logf("GK kmalloc4 kheap bytes=%lu -> off=0x%lx (heap=0x%lx)",
			        (unsigned long)bytes, (unsigned long)nc, (unsigned long)heap);
			return nc;
		}
	}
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
	/* Build 78: GOAL layout -- the C struct (type, tag, code, prev,
	 * ctx) starts at the type word, frame_off - 4. */
	if (GK_STD_LAYOUT)
	{
		frame_off -= 4u;
		fr = (gk_catch_frame*)(gk_ee_base + frame_off);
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
	if (GK_STD_LAYOUT && frame_off >= 4u)
		frame_off -= 4u; /* Build 78: GOAL pointer -> type word */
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
 * game code uses with make-string buffers. The directives are in
 * native-format.inc. Returns the character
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
	if (off + GK_STR_CHARS <= GK_EE_SIZE)
	{
		uint32_t len = *(uint32_t*)(gk_ee_base + off + GK_STR_LEN);
		if (len <= 4096u && off + GK_STR_CHARS + len <= GK_EE_SIZE &&
		    (len == 0 || gk_ee_base[off + GK_STR_CHARS + len] == 0 ||
		     memchr(gk_ee_base + off + GK_STR_CHARS, 0, len) != NULL))
		{
			if (len_out) *len_out = len;
			return (const char*)(gk_ee_base + off + GK_STR_CHARS);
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
	uint32_t len = *(uint32_t*)(gk_ee_base + off + GK_STR_LEN);
	return len <= 4096u && off + GK_STR_CHARS + len <= GK_EE_SIZE &&
	       (len == 0 || gk_ee_base[off + GK_STR_CHARS + len] == 0 ||
	        memchr(gk_ee_base + off + GK_STR_CHARS, 0, len) != NULL);
}

#include "native-format.inc"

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
    static const char repeated_probe[]=
        "ERROR: Illegal collide-shape-prim type passed to collide-shape-prim::add-fg-prim-using-y-probe!~%";
    /* One stock probe can emit this same text thousands of times per
       visit. Keep the first failures and periodic counts, omit formatting
       and SD traffic for duplicates. Preserve the original return value. */
    if((dest==0||dest==GK_SYMTAB_OFF+GK_SYM_SLOT)&&
       fmt_len==sizeof(repeated_probe)-1u&&!memcmp(fmt,repeated_probe,sizeof(repeated_probe)-1u)){
        static uint32_t repeated;
        if(++repeated>4u){
            if(!(repeated&1023u))
                gk_logf("ERROR: unresolved foreground y-probe; cumulative repeats=%lu",(unsigned long)repeated);
            return (uint32_t)sizeof(repeated_probe)-2u;
        }
    }
	const uint32_t args[6] = { a0, a1, a2, a3, a4, a5 };
	struct fmt_out text = { fmt_text, 0 };
	char* const out = fmt_text;
	size_t o = fmt_run(&text, fmt, fmt_len, args);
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
		/* Build 84: retail format APPENDS to a string destination
		 * (the write position is the string's current length).
		 * Through B83 this bridge overwrote, which broke the
		 * standard (format (clear s) "~S" x) / (format s ".DGO")
		 * two-step the level loader uses to build a file name:
		 * the suffix replaced the name. The string's capacity is
		 * not stored in the object (length word only), so the
		 * append is bounded by a fixed 1024-char scratch cap --
		 * every retail scratch string on this path is <= 256. */
		/* The slice's builtin string type is (allocated-length
		 * int32) + (data uint8 :dynamic): word 0 is the
		 * ALLOCATION size, not a character count, and the
		 * logical length is strlen(data). The append position
		 * is therefore the NUL scan of the current contents --
		 * which is also what the (clear s) idiom resets. Word 0
		 * is never written here. */
		uint32_t alloc = *(uint32_t*)(gk_ee_base + dest + GK_STR_LEN);
		if (alloc == 0u || alloc > 65536u)
			alloc = 1024u;
		char* d = (char*)(gk_ee_base + dest + GK_STR_CHARS);
		size_t cur = 0;
		while (cur < alloc && d[cur])
			cur++;
		size_t room = alloc > cur ? alloc - cur : 0;
		size_t n = o < room ? o : room;
		memcpy(d + cur, out, n);
		d[cur + n] = 0;
		o = cur + n;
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
	 * "not a <type>". Build 78: GOAL layout, +0 is the first field. */
	if (!GK_STD_LAYOUT)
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
		for (int i = 0; i < (int)GK_TYPE_BOUND; i++)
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

#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
int gk_type_is_defined(uint32_t type_off)
{
	return type_obj(type_off)->parent != 0u;
}
/* The PS2 kernel's new_type: the parent's methods, then the type's own
 * sizes; the file's top level sets the type's own methods over them. A type
 * defined again (its level loaded again) starts over the same way. */
void gk_type_define(uint32_t type_off, uint32_t parent_off, uint32_t size, uint32_t heap_base)
{
	gk_type_obj* t = type_obj(type_off);
	if (type_off == parent_off) return;
	memcpy(t->methods, type_obj(parent_off)->methods, (GK_TYPE_NMETHODS - 1u) * 4u);
	t->parent = parent_off;
	t->size = size;
	t->heap_alloc = (uint32_t)GK_TYPE_NMETHODS << 16 | heap_base;
	*gk_type_tag(type_off) = gk_type_offset("type");
	/* process-tree's slot 13 is entity-info's cache (see types_build): the
	 * parent's record is not the child's */
	if (type_is_a(parent_off, gk_type_offset("process-tree"))) t->methods[13] = 0;
	if (t->name_cell) *(uint32_t*)(gk_ee_base + t->name_cell) = type_off;
}
#endif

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


/* ================================================================
 * Build 77: GOAL threads on ARM.
 *
 * The GOAL kernel switches between the kernel and process threads
 * with eight x86/arm64 asm functions that the ARMv6 slice cannot
 * compile (boot gaps). Here each GOAL cpu-thread gets its own host
 * stack and a gk_ctx; gk_switch moves between them. The GOAL-side
 * contract is kept: thread-resume runs the thread until it suspends,
 * returns, or deactivates; thread-suspend saves the thread and
 * returns to whoever resumed it; set-to-run's (pc = bootstrap,
 * rreg 0..6 = func + args) starts a thread fresh; reset-and-call runs
 * a function on a temporary thread and returns its value; catch
 * frames are setjmp points that throw-dispatch longjmps to.
 * ================================================================ */
#include <setjmp.h>

/* Actor resumes are now driven by the original visibility list. Geyser Rock
 * has 152 authored objects before kernel/player/ambient threads. Slots are
 * metadata only; each 64 KiB ARM stack is still allocated on its first use.
 *
 * JAK_SHARED_STACKS: threads take turns on a few stacks, as the PS2 kernel's
 * do. cpu-thread's own suspend copies the used part of the one kernel stack
 * into the process and its resume copies it back to the same addresses; here
 * the used part (some hundred bytes) goes to a block of its size. Without it
 * every thread that ever ran keeps 64 KiB, and a level with a hundred actors
 * holds 6 MB of stacks: the app heap ran out in run 7 (GK thread STACK-OOM),
 * and a process that finds no stack never runs. */
#ifndef JAK_SHARED_STACKS
#define JAK_SHARED_STACKS 0
#endif
#if JAK_SHARED_STACKS
#define GT_MAX        512
#else
#define GT_MAX        256
#endif
/* Only the isolated 3DSX needs the smaller per-thread budget.
 * Preserve the title stack size and allocator by default. */
#if defined(JAK_QA_SMALL_HEAP) && JAK_QA_SMALL_HEAP
#define GT_STACK      (40u * 1024u)
#else
#define GT_STACK      (64u * 1024u)
#endif
/* A process's host stack. With JAK_ARENA_HEAP the C heap starts inside the
 * game's block, and a stack there reads to the game's own suspend check
 * (gkernel-h.gc) as deeper than its size on every suspend ("suspend called
 * without enough stack", run 9), so stacks come from above the block, where
 * they lie without that switch. They are never freed. */
#if defined(JAK_ARENA_HEAP) && JAK_ARENA_HEAP
void* gk_host_stack_alloc(size_t bytes); /* main.c */
#define GT_STACK_ALLOC(n) gk_host_stack_alloc(n)
#else
#define GT_STACK_ALLOC(n) memalign(16, (n))
#endif
#define TH_PROCESS    GKF(8u)   /* thread fields (type-relative, Build 78: GKF) */
#define TH_PC         GKF(24u)
#define TH_SP         GKF(28u)
#define TH_STACK_TOP  GKF(32u)
#define TH_RREG       GKF(40u)  /* cpu-thread rreg[7], uint64 */
#define PR_STATUS     GKF(36u)  /* process fields */
#define PR_PID        GKF(40u)
#define PR_MAIN       GKF(44u)
#define PR_TOP        GKF(48u)
#define PR_SFT        GKF(92u)  /* stack-frame-top */
#define SF_NEXT       GKF(8u)  /* stack-frame next */

typedef struct {
	uint32_t thread;      /* EE offset of the cpu-thread; 0 = free */
	gk_ctx ctx;           /* suspended thread state */
	gk_ctx caller;        /* resumer, returned to on suspend/exit */
#if JAK_SHARED_STACKS
	uint8_t* saved;       /* the used part of its stack while suspended */
	uint32_t saved_len, saved_cap;
	int on;               /* the shared stack its addresses belong to */
	int in_place;         /* suspended with its frames left on that stack */
#else
	uint8_t* stack;
#endif
	int live;             /* ctx holds a suspended thread */
	int running;
	uint32_t retval;
	uint32_t fn, pp, dead_on_return, owner_pid, owner_slot;
	uint32_t args[8];
} gt_rec;

static gt_rec gt_recs[GT_MAX];
static gt_rec* gt_stack[32];
static int gt_depth;
static unsigned gt_live_peak;
static unsigned gt_live_now; /* Cooperative kernel dispatch owns live transitions. */

#if JAK_SHARED_STACKS
/* The stacks threads run on: the first for what the dispatcher starts, the
 * next ones for a thread that starts another. `rec` is the last thread put
 * on it, `held` one that suspended there without being copied out. */
enum { GT_STACKS = 12 };
typedef struct { uint8_t* mem; gt_rec *rec, *held; } gt_shared;
static gt_shared gt_shared_stacks[GT_STACKS];
static uint32_t gt_saved_peak, gt_saved_bytes;
static uint32_t gt_keys[GT_MAX];    /* gt_recs[i].thread, close together */
static uint8_t gt_taken[GT_MAX];    /* running or live */
#define GT_NOTE(r) (gt_taken[(r)-gt_recs]=(r)->running||(r)->live)

static void gt_unhold(gt_rec* r)
{
	if (r->in_place && gt_shared_stacks[r->on].held == r) gt_shared_stacks[r->on].held = NULL;
	r->in_place = 0;
}
/* The stacks in use, one bit each: the one this code runs on, the one its
 * thread was resumed from and so on down to the host's own, and those a
 * suspended thread still lies on. Read from the stack pointers themselves,
 * so a record left behind by an unwound thread does not count. */
static __attribute__((noinline)) uint32_t gt_stacks_in_use(int* nested)
{
	uint32_t sp = (uint32_t)(uintptr_t)__builtin_frame_address(0), used = 0;
	for (;;)
	{
		int k = 0;
		while (k < GT_STACKS && !(gt_shared_stacks[k].mem && sp - (uint32_t)(uintptr_t)gt_shared_stacks[k].mem < GT_STACK)) k++;
		if (k == GT_STACKS || (used >> k & 1u)) break;
		used |= 1u << k;
		sp = gt_shared_stacks[k].rec->caller.sp;
	}
	*nested = used != 0;
	for (int k = 0; k < GT_STACKS; k++)
		if (gt_shared_stacks[k].held) used |= 1u << k;
	return used;
}
static int gt_make_stack(int k)
{
	gt_shared* s = &gt_shared_stacks[k];
	if (!s->mem && (s->mem = (uint8_t*)GT_STACK_ALLOC(GT_STACK))) *(uint32_t*)s->mem = 0xa5a5a5a5u;
	return s->mem != NULL;
}
#else
#define GT_NOTE(r) ((void)0)
#endif

static inline void gt_set_live(gt_rec *r, int live)
{
#if JAK_SHARED_STACKS
    if (!live) gt_unhold(r);
#endif
    if (r->live == live)
        return;
    if (live)
        ++gt_live_now;
    else
        --gt_live_now;
    r->live = live;
    GT_NOTE(r);
}

uint32_t gk_thread_starts, gk_thread_suspends, gk_thread_resumes;
static uint32_t gt_bootstrap_val, gt_deactivate_id = 10u;

static uint32_t ee32(uint32_t off) { return *(uint32_t*)(gk_ee_base + off); }
static void ee32w(uint32_t off, uint32_t v) { *(uint32_t*)(gk_ee_base + off) = v; }
static uint32_t gk_symval(const char* n)
{
	int i = gk_sym_index(n);
	return i >= 0 ? *sym_cell(i) : 0u;
}
static uint32_t gk_symoff(const char* n)
{
	uint32_t sp;
	if (gk_special_symoff(n, &sp))
		return sp;
	int i = gk_sym_index(n);
	return i >= 0 ? sym_cell_off(i) : 0u;
}

/* gk_symoff for a name asked for at every switch between threads: where a
 * symbol's cell is never changes, so it is looked up once. */
#define GT_SYM(n) (__extension__({ static uint32_t cell; if(!cell)cell=gk_symoff(n); cell; }))

static bool gt_valid_word(uint32_t offset)
{
    return !(offset&3u)&&offset>=0x10000u&&offset<=GK_EE_SIZE-4u;
}

/* A host stack is disposable only after the real GOAL process died or
   the original kernel reused that process slot for a new nonzero PID. */
static bool gt_stale_record(const gt_rec *r)
{
    if(r->running||!r->live||!r->thread||!r->pp||
       !gt_valid_word(r->thread+TH_PROCESS)||r->thread>=GK_EE_SIZE||
       !gt_valid_word(r->pp+PR_PID)||r->pp>=GK_EE_SIZE)return false;
    if(r->owner_pid&&gt_valid_word(r->owner_slot)){
        const uint32_t current=ee32(r->owner_slot);
        if(source_actor_span(current,40u)){
            const uint32_t pid=ee32(current+PR_PID);
            const uint32_t status=ee32(current+PR_STATUS);
            if((!pid&&status==GT_SYM("dead"))||
               (pid&&source_actor_word(current+20u)==r->owner_slot&&pid!=r->owner_pid))
                return true;
        }
    }
    const uint32_t actual=ee32(r->thread+TH_PROCESS);
    if(actual!=r->pp)return false;  /* Do not guess about a repurposed pointer. */
    const uint32_t pid=ee32(r->pp+PR_PID);
    return (!pid&&ee32(r->pp+PR_STATUS)==GT_SYM("dead"))||
           (pid&&r->owner_pid&&pid!=r->owner_pid);
}

/* A native entity is retiring through its real handler, not just leaving
 * camera view while suspended. Only discard non-running host contexts
 * owned by this exact still-valid PID. Running/stacked contexts unwind
 * normally; other native actors and their stacks stay untouched. */
static void gt_entity_process_retiring(uint32_t proc)
{
    if(!source_actor_span(proc,40u))return;
    const uint32_t pid=ee32(proc+PR_PID),slot=source_actor_word(proc+20u);
    if(!pid||!gt_valid_word(slot)||ee32(slot)!=proc)return;
    static unsigned reports;
    for(unsigned i=0;i<GT_MAX;++i){
        gt_rec *r=gt_recs+i;
        if(r->live&&!r->running&&r->owner_pid==pid&&(r->pp==proc||r->owner_slot==slot)){
            gt_set_live(r,0);
            if(reports++<12u)
                gk_logf("GK thread released retired native entity pid=%lu",(unsigned long)pid);
        }
    }
}

#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
/* Where the game's own time goes, by the type of the process whose thread
 * runs (WORLDPERF ... processes, native-world-time.inc). A thread that runs
 * another has its own clock stopped meanwhile, so the parts add up. A plain
 * process is told apart by its name. */
uint64_t svcGetSystemTick(void);
enum { GT_TIMES=192 };
static struct { uint32_t kind,name,runs; uint64_t ticks; } gt_times[GT_TIMES];
static unsigned gt_times_n;
static uint64_t gt_clock;
static uint8_t gt_time_at[32]; /* gt_stack's entries' places in gt_times */
static unsigned gt_time_slot(uint32_t pp)
{
    uint32_t kind=0,name=0;
    if(gt_valid_word(pp)&&gt_valid_word(pp-4u)){
        kind=ee32(pp-4u);
        if(kind==gk_type_offset("process"))name=ee32(pp+GKF(4u));
    }
    static uint8_t hint[64];
    uint8_t *const h=&hint[((kind>>4)^(kind>>10)^(name>>3))&63u];
    if(*h<gt_times_n&&gt_times[*h].kind==kind&&gt_times[*h].name==name)return *h;
    for(unsigned i=0;i<gt_times_n;++i)
        if(gt_times[i].kind==kind&&gt_times[i].name==name){*h=(uint8_t)i;return i;}
    if(gt_times_n==GT_TIMES)return GT_TIMES-1u; /* the last one takes the rest */
    gt_times[gt_times_n].kind=kind;gt_times[gt_times_n].name=name;
    *h=(uint8_t)gt_times_n;
    return gt_times_n++;
}
/* Before gt_depth changes: the time since the last change goes to the
 * thread that ran. */
static void gt_time_charge(void)
{
    const uint64_t now=svcGetSystemTick();
    if(gt_depth>0)gt_times[gt_time_at[gt_depth-1]].ticks+=now-gt_clock;
    gt_clock=now;
}
#define GT_TIME_CHARGE() gt_time_charge()
/* The most costly first, as " type=us/runs" for each of `frames` frames,
 * as many as fit; returns all the ticks since the last call. */
uint64_t gk_process_times(char *line,size_t size,uint32_t frames);
uint64_t gk_process_times(char *line,size_t size,uint32_t frames)
{
    uint64_t all=0;
    size_t k=0;
    if(size)line[0]=0;
    if(!frames)frames=1;
    for(unsigned i=0;i<gt_times_n;++i)all+=gt_times[i].ticks;
    for(;;){
        unsigned best=0;
        for(unsigned i=1;i<gt_times_n;++i)if(gt_times[i].ticks>gt_times[best].ticks)best=i;
        if(!gt_times_n||!gt_times[best].ticks)break;
        const char *const type=gk_type_name_any(gt_times[best].kind);
        char name[40]="";
        const uint32_t n=gt_times[best].name;
        if(gk_symbol_name(n)[0]!='?')snprintf(name,sizeof name,"(%s)",gk_symbol_name(n));
        else if(gt_valid_word(n)&&gt_valid_word(n-4u)&&ee32(n-4u)==gk_type_offset("string"))
            snprintf(name,sizeof name,"(%.*s)",(int)(ee32(n)<37u?ee32(n):37u),(const char*)gk_ee_base+n+4u);
        char part[112];
        const int w=snprintf(part,sizeof part," %s%s=%lu/%lu.%lu",type&&type[0]?type:"?",n?name:"",
                             (unsigned long)(gt_times[best].ticks*1000000ull/268123480ull/frames),
                             (unsigned long)(gt_times[best].runs/frames),
                             (unsigned long)(gt_times[best].runs*10u/frames%10u));
        if(w<0||k+(size_t)w+1u>size)break;
        memcpy(line+k,part,(size_t)w+1u);k+=(size_t)w;
        gt_times[best].ticks=0;
    }
    /* the threads running now keep their places */
    for(unsigned i=0;i<gt_times_n;++i){gt_times[i].ticks=0;gt_times[i].runs=0;}
    if(!gt_depth)gt_times_n=0;
    return all;
}
#else
#define GT_TIME_CHARGE() ((void)0)
#endif

static void gt_abandon_to_depth(int depth)
{
    if(depth<0||depth>gt_depth)return;
    GT_TIME_CHARGE();
    static unsigned recovers;
    for(int i=gt_depth-1;i>=depth;--i){
        gt_rec *r=gt_stack[i];
        if(r){
            r->running=0;
            gt_set_live(r,0);
            GT_NOTE(r);
        }
        gt_stack[i]=NULL;
        if(recovers++<12u)gk_logf("GK thread released an unwound host context");
    }
    gt_depth=depth;
}

/* A hint only: the slot key is re-read on every hit. The canonical scan
 * still decides free/stale/overflow placement. Invariant: nonzero keys are
 * unique, because the only assignment is after a full exact-key scan. */
enum { GT_HINT_SLOTS=512 };
static uint16_t gt_find_hint[GT_HINT_SLOTS];
_Static_assert(GT_MAX < UINT16_MAX, "thread slot encoding");

static gt_rec* gt_find(uint32_t thread)
{
	const unsigned hash=((thread>>4)^(thread>>12)^(thread>>20))&(GT_HINT_SLOTS-1u);
    if(thread){
        const unsigned slot=gt_find_hint[hash];
        if(slot && gt_recs[slot-1u].thread==thread){
            gt_rec *const hit=gt_recs+slot-1u;
            if(gt_stale_record(hit))gt_set_live(hit,0);
            return hit;
        }
    }
    gt_rec* free_r = NULL;
#if JAK_SHARED_STACKS
	for (int i = 0; i < GT_MAX; i++)
		if (gt_keys[i] == thread && thread)
		{
			gt_find_hint[hash]=(uint16_t)(i+1u);
			if(gt_stale_record(&gt_recs[i]))gt_set_live(&gt_recs[i],0);
			return &gt_recs[i];
		}
	const uint8_t* const spare = memchr(gt_taken, 0, sizeof gt_taken);
	if (spare) free_r = &gt_recs[spare - gt_taken];
#else
	for (int i = 0; i < GT_MAX; i++)
	{
        if(gt_recs[i].thread==thread){
            if(thread)gt_find_hint[hash]=(uint16_t)(i+1u);
            if(gt_stale_record(&gt_recs[i]))gt_set_live(&gt_recs[i],0);
            return &gt_recs[i];
        }
		if (!free_r && !gt_recs[i].running &&
		    (gt_recs[i].thread == 0u || !gt_recs[i].live))
			free_r = &gt_recs[i];
	}
#endif
    if(!free_r)for(int i=0;i<GT_MAX;++i){
        if(gt_stale_record(&gt_recs[i])){
            free_r=gt_recs+i;
            static unsigned recovers;
            if(recovers++<16u)
                gk_logf("GK thread recovered retired GOAL process pid=%lu thread=%lx",
                        (unsigned long)free_r->owner_pid,(unsigned long)free_r->thread);
            break;
        }
    }
	if (!free_r)
	{
        static unsigned full;
        if(full++<8u||!(full&255u)){
            unsigned running=0,live=0;
            for(int i=0;i<GT_MAX;++i){running+=gt_recs[i].running!=0;live+=gt_recs[i].live!=0;}
            gk_logf("GK thread capacity thread=0x%lx active=%u running=%u depth=%d",
                    (unsigned long)thread,live,running,gt_depth);
        }
        if(full<=8u||!(full&255u))
            gk_logf("GK thread TABLE-FULL thread=0x%lx", (unsigned long)thread);
        return NULL;
	}
#if JAK_SHARED_STACKS
	gt_keys[free_r-gt_recs] = thread;
#else
	if (!free_r->stack)
	{
		free_r->stack = (uint8_t*)GT_STACK_ALLOC(GT_STACK);
		if (!free_r->stack)
		{
			/* No stack, no turn: the process (its own code, or the
			 * trans and post run on a spare thread) stands still. */
			static unsigned oom;
			if (oom++ < 8u || !(oom & 4095u))
				gk_logf("GK thread STACK-OOM n=%u live=%u peak=%u of %u, %u bytes each",
				        oom, gt_live_now, gt_live_peak, (unsigned)GT_MAX, (unsigned)GT_STACK);
			return NULL;
		}
	}
#if defined(JAK_QA_SMALL_HEAP) && JAK_QA_SMALL_HEAP
    *(uint32_t*)free_r->stack=0xa5a5a5a5u;
#endif
#endif
	free_r->thread = thread;
    if(thread)gt_find_hint[hash]=(uint16_t)(free_r-gt_recs+1);
	gt_set_live(free_r,0);
	return free_r;
}

static void gt_entry(gt_rec* r);

/* arrange r->ctx to start gt_entry(r) on r's own stack, or (`again`: r is
 * running and starts over) the one it is on. 0: there is no stack for it. */
static int gt_prepare(gt_rec* r, int again)
{
#if JAK_SHARED_STACKS
	if (!again)
	{
		int nested, k = 0;
		gt_unhold(r);
		const uint32_t used = gt_stacks_in_use(&nested);
		while (k < GT_STACKS && (used >> k & 1u)) k++;
		if (k == GT_STACKS || !gt_make_stack(k))
		{
			gk_logf(k == GT_STACKS ? "GK thread STACKS-FULL used=%lx" : "GK thread STACK-OOM used=%lx", (unsigned long)used);
			gt_set_live(r, 0);
			return 0;
		}
		r->on = k;
	}
	r->saved_len = 0;
#else
	(void)again;
#endif
	memset(&r->ctx, 0, sizeof(r->ctx));
	r->ctx.r0 = (uint32_t)(uintptr_t)r;
	r->ctx.r9 = r->pp;
	r->ctx.r10 = (uint32_t)(uintptr_t)gk_ee_base;
	r->ctx.r11 = GK_SYMTAB_OFF;
#if JAK_SHARED_STACKS
	r->ctx.sp = (uint32_t)(uintptr_t)(gt_shared_stacks[r->on].mem + GT_STACK - 16u);
#else
	r->ctx.sp = (uint32_t)(uintptr_t)(r->stack + GT_STACK - 16u);
#endif
	r->ctx.pc = (uint32_t)(uintptr_t)gt_entry;
	r->ctx.lr = 0;
    r->owner_pid=r->pp<GK_EE_SIZE&&gt_valid_word(r->pp+PR_PID)?ee32(r->pp+PR_PID):0u;
    r->owner_slot=0;
    if(r->owner_pid&&source_actor_span(r->pp,40u)){
        const uint32_t slot=source_actor_word(r->pp+20u);
        if(gt_valid_word(slot)&&ee32(slot)==r->pp)r->owner_slot=slot;
    }
	gt_set_live(r,1);
	const unsigned live=gt_live_now;
	if(live>gt_live_peak)
	{
		gt_live_peak=live;
		if(live>=64u&&!(live&15u))
			gk_logf("GK original actor host-thread peak %u/%u",live,(unsigned)GT_MAX);
	}
	gk_thread_starts++;
	return 1;
}

#if JAK_SHARED_STACKS
/* after r suspended: its frames off the shared stack, unless another thread
 * resumed it and may be asked for it while that one still runs */
static void gt_put_away(gt_rec* r, int nested)
{
	gt_shared* const s = &gt_shared_stacks[r->on];
	const uint32_t top = (uint32_t)(uintptr_t)s->mem + GT_STACK, len = top - r->ctx.sp;
	if (len > r->saved_cap && !nested)
	{
		const uint32_t cap = (len + 767u) & ~255u;
		uint8_t* const p = malloc(cap);
		if (p)
		{
			free(r->saved);
			gt_saved_bytes += cap - r->saved_cap;
			r->saved = p;
			r->saved_cap = cap;
			if (cap > gt_saved_peak)
			{
				gt_saved_peak = cap;
				gk_logf("GK thread largest saved stack %lu bytes, %lu for all, live=%u", (unsigned long)len,
				        (unsigned long)gt_saved_bytes, gt_live_now);
			}
		}
	}
	if (nested || len > r->saved_cap)
	{
		static unsigned nests;
		if (nested && nests++ < 8u) gk_logf("GK thread suspended below another: it keeps stack %d", r->on);
		if (!nested) gk_logf("GK thread SAVE-OOM %lu bytes: it keeps stack %d", (unsigned long)len, r->on);
		r->in_place = 1;
		r->saved_len = 0;
		s->held = r;
		return;
	}
	memcpy(r->saved, (const void*)(uintptr_t)r->ctx.sp, len);
	r->saved_len = len;
}
#endif

/* run r until it suspends or finishes; returns its value */
static uint32_t gt_run(gt_rec* r)
{
	if (gt_depth >= (int)(sizeof(gt_stack) / sizeof(gt_stack[0])))
	{
		gk_logf("GK thread NEST-OVERFLOW");
		return GK_SYMTAB_OFF;
	}
#if JAK_SHARED_STACKS
	gt_shared* const own = &gt_shared_stacks[r->on];
	int nested;
	if (r->in_place) gt_unhold(r);
	const uint32_t used = gt_stacks_in_use(&nested);
	if (r->saved_len)
	{
		if (used >> r->on & 1u)
		{
			/* the GOAL kernel resumes main threads only from its dispatcher */
			gk_logf("GK thread RESUME-BLOCKED thread=0x%lx: stack %d is in use (%lx)", (unsigned long)r->thread, r->on,
			        (unsigned long)used);
			return GK_SYMTAB_OFF;
		}
		memcpy((void*)(uintptr_t)r->ctx.sp, r->saved, r->saved_len);
		r->saved_len = 0;
	}
	own->rec = r;
#endif
	uint32_t proc = ee32(r->thread + TH_PROCESS);
	if (proc)
	{
		ee32w(proc + PR_TOP, r->thread);
		ee32w(proc + PR_STATUS, GT_SYM("running"));
	}
	GT_TIME_CHARGE();
#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
	gt_time_at[gt_depth] = (uint8_t)gt_time_slot(r->pp);
	gt_times[gt_time_at[gt_depth]].runs++;
#endif
	gt_stack[gt_depth++] = r;
	r->running = 1;
	GT_NOTE(r);
	gk_switch(&r->caller, &r->ctx);
	/* back here when the thread suspends, returns or dies */
	GT_TIME_CHARGE();
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
	gk_engine_symbols_quick(proc, r->owner_pid);
#endif
#if JAK_SHARED_STACKS
	if (*(const uint32_t*)own->mem != 0xa5a5a5a5u)
	{
		static unsigned overruns;
		*(uint32_t*)own->mem = 0xa5a5a5a5u;
		if (overruns++ < 8u) gk_logf("GK thread STACK-OVERRUN pid=%lu", (unsigned long)r->owner_pid);
	}
	if (r->live) gt_put_away(r, nested);
#else
#if defined(JAK_QA_SMALL_HEAP) && JAK_QA_SMALL_HEAP
    if(*(const uint32_t*)r->stack!=0xa5a5a5a5u){
        gk_logf("QA STACK GUARD failed pid=%lu",(unsigned long)r->owner_pid);
        __builtin_trap();
    }
#endif
#endif
	r->running = 0;
	GT_NOTE(r);
	gt_depth--;
	return r->retval;
}

/* leave the current thread; keep its state when suspending */
static void gt_leave(gt_rec* r, uint32_t value, int suspend)
{
	r->retval = value;
	if (suspend)
	{
		gk_switch(&r->ctx, &r->caller);
		return; /* resumed */
	}
	gt_set_live(r,0);
	gk_switch(NULL, &r->caller);
	__builtin_unreachable();
}

static gt_rec* gt_top(void)
{
	return gt_depth > 0 ? gt_stack[gt_depth - 1] : NULL;
}

static uint32_t gt_call_method(uint32_t obj, uint32_t id, uint32_t pp)
{
	uint32_t type_off = *(uint32_t*)(gk_ee_base + obj - 4u);
	if (type_off < GK_TYPE_OFF || type_off >= GK_TYPE_OFF + GK_TYPE_REGION)
		return GK_SYMTAB_OFF;
	uint32_t fn = type_obj(type_off)->methods[id];
	uint32_t a[8] = { obj, 0, 0, 0, 0, 0, 0, 0 };
	return gk_callv((const void*)(gk_ee_base + fn), gk_ee_base, pp, GK_SYMTAB_OFF, a);
}

static void gt_entry(gt_rec* r)
{
	uint32_t v = gk_callv((const void*)(gk_ee_base + r->fn), gk_ee_base,
	                      r->pp, GK_SYMTAB_OFF, r->args);
	if (r->dead_on_return && r->pp)
		gt_call_method(r->pp, gt_deactivate_id, r->pp); /* may not return */
	gt_leave(r, v, 0);
}

/* (return-from-thread): leave the current thread for good */
static uint32_t bridge_return_from_thread(uint32_t v)
{
	gt_rec* r = gt_top();
	if (!r)
	{
		gk_logf("GK return-from-thread with no thread");
		return v;
	}
	gt_leave(r, v, 0);
	return v;
}

/* (return-from-thread-dead): deactivate pp, then leave */
static uint32_t bridge_return_from_thread_dead(uint32_t v)
{
	gt_rec* r = gt_top();
	/* Build 84 attempt 11: same r9 hazard as bridge_state_jump's
	 * Build 77 note -- a C-side gk_read_pp() is only as good as the
	 * compiler's register allocation that day. A dead return always
	 * runs in the leaving thread's own process, so take pp from the
	 * thread record, exactly as bridge_state_jump does; the r9 read
	 * is only the no-thread fallback. */
	uint32_t pp = 0;
	if (r && r->thread)
		pp = ee32(r->thread + TH_PROCESS);
	if (!pp)
		pp = gk_read_pp();
	if (pp)
		gt_call_method(pp, gt_deactivate_id, pp);
	if (r)
		gt_leave(r, v, 0);
	return v;
}

/* (reset-and-call thread func): run func fresh on thread; return its value */
static uint32_t bridge_reset_and_call(uint32_t thread, uint32_t func)
{
	gt_rec* r = gt_find(thread);
	if (!r)
		return GK_SYMTAB_OFF;
	r->fn = func;
	r->pp = ee32(thread + TH_PROCESS);
	r->dead_on_return = 0;
	memset(r->args, 0, sizeof(r->args));
	return gt_prepare(r, 0) ? gt_run(r) : GK_SYMTAB_OFF;
}

/* (thread-resume thread): start (set-to-run) or continue a main thread */
static uint32_t bridge_thread_resume(uint32_t thread)
{
	gt_rec* r = gt_find(thread);
	if (!r)
		return GK_SYMTAB_OFF;
	uint32_t pc = ee32(thread + TH_PC);
	if (pc == gt_bootstrap_val && pc != 0u)
	{
		/* set-to-run: rreg0 = func, rreg1..6 = args */
		r->fn = ee32(thread + TH_RREG);
		for (int i = 0; i < 6; i++)
			r->args[i] = ee32(thread + TH_RREG + 8u * (uint32_t)(i + 1));
		r->args[6] = r->args[7] = 0;
		r->pp = ee32(thread + TH_PROCESS);
		r->dead_on_return = 1;
#if JAK_SHARED_STACKS
		if (!gt_prepare(r, 0)) return GK_SYMTAB_OFF; /* asked for again next frame */
		ee32w(thread + TH_PC, 0u); /* consumed */
#else
		ee32w(thread + TH_PC, 0u); /* consumed */
		gt_prepare(r, 0);
#endif
	}
	else if (!r->live)
	{
		gk_logf("GK thread-resume NOTHING-TO-RUN thread=0x%lx", (unsigned long)thread);
		return GK_SYMTAB_OFF;
	}
	gk_thread_resumes++;
	{
		static uint32_t resume_logs;
		if (resume_logs++ < 24u)
			gk_logf("GK thread-resume thread=0x%lx proc=0x%lx fn=0x%lx",
			        (unsigned long)thread, (unsigned long)r->pp, (unsigned long)r->fn);
	}
	return gt_run(r);
}

/* The original target can yield one frame before the ARM I/O bridge
 * finishes its PVS read. Its normal dispatcher is then not reentering the
 * blocked continuation. Wake only the registered stock waiter after its
 * exact PVS is present. Do not write visibility, camera, checkpoint, or
 * gameplay state. The original code still evaluates its own condition. */
volatile uint32_t gk_native_training_wait[3];

bool gk_resume_native_training_wait(void);
bool gk_resume_native_training_wait(void)
{
    const uint32_t p=gk_native_training_wait[0];
    const uint32_t cp=gk_native_training_wait[1],lv=gk_native_training_wait[2];
    /* This hook is only called at the outer native frame boundary after
     * kernel-dispatcher returns. The host's thread-dispatch bookkeeping can
     * retain a depth entry after the original cinematic continuation yields.
     * Depth alone is not ownership. gt_run supports nested callers; below
     * require this exact saved context to be live and not running, and do
     * not clear, restart or unwind any parent entry. */
    if(!p||!gk_ee_base||gt_depth<0||gt_depth>=(int)(sizeof(gt_stack)/sizeof(gt_stack[0]))||
       !gt_valid_word(p+472u)||
       !gt_valid_word(cp+8u)||!gt_valid_word(lv+436u))return false;
    const uint32_t info=gk_symval("*game-info*"),progress=gk_symval("*progress-process*");
    const uint32_t group=gk_symval("*level*"),train=gk_symoff("training");
    if(!gt_valid_word(info+104u)||!gt_valid_word(group+20u))return false;
    uint32_t reason=0u;
    if(p!=gk_symval("*target*")||ee32(p-4u)!=gk_type_offset("target"))reason|=1u;
    if(ee32(p+PR_STATUS)!=GT_SYM("suspended")||!ee32(p+PR_PID))reason|=2u;
    if(ee32(p+472u)!=lv||ee32(p+52u)!=ee32(p+72u))reason|=4u;
    if(ee32(info)!=gk_symoff("play")||ee32(info+104u)!=cp)reason|=8u;
    if(ee32(cp-4u)!=gk_type_offset("continue-point")||ee32(cp+8u)!=0x404u||
       ee32(cp+4u)!=train)reason|=16u;
    if(gt_valid_word(progress)&&gt_valid_word(ee32(progress)))reason|=32u;
    if(ee32(lv-4u)!=gk_type_offset("level")||ee32(lv)!=train||
       ee32(lv+16u)!=gk_symoff("active"))reason|=64u;
    /* The retail continuation does not require render display? or the
     * level group's global vis? toggle once its own PVS is installed.
     * Keep the stage's own completion flag and validate real PVS below. */
    if(ee32(lv+392u)!=GK_SYMTAB_OFF)reason|=128u;
    if(reason)return false;
    const uint32_t self_index=ee32(lv+436u),bsp=ee32(lv+44u);
    if(self_index>=7u||!gt_valid_word(bsp+124u))return false;
    const uint32_t vis=ee32(lv+404u+4u*self_index);
    if(!gt_valid_word(vis+48u)||ee32(vis+8u)!=bsp||
       (ee32(vis+12u)&0x60000000u)!=0x20000000u||!ee32(vis+36u)||
       ee32(vis+40u)!=ee32(lv+388u)||!gt_valid_word(ee32(lv+388u)))
        return false;
    const uint32_t sample=ee32(bsp+124u)&65535u,limit=ee32(vis+16u);
    if(sample>=limit||!gt_valid_word(vis+48u+4u*sample))return false;
    const uint32_t ready=ee32(vis+44u);
    if(ready==0xffffffffu||ready!=ee32(vis+48u+4u*sample))return false;
    const uint32_t thread=ee32(p+PR_MAIN);
    if(!gt_valid_word(thread+TH_PC)||ee32(thread+TH_PROCESS)!=p||
       ee32(p+PR_TOP)!=thread)return false;
    gt_rec *r=gt_find(thread);
    if(!r||!r->live||r->running||r->pp!=p||r->owner_pid!=ee32(p+PR_PID)||
       r->args[0]!=cp||ee32(thread+TH_PC)==gt_bootstrap_val)return false;
    gk_native_training_wait[0]=0u;
    (void)bridge_thread_resume(thread);
    gk_logf("SOURCE original target-continue resumed on authenticated Training VIS leaf=%lu",
            (unsigned long)sample);
    return true;
}

/* (thread-suspend): pp holds the thread (see the suspend macro) */
static uint32_t bridge_thread_suspend(uint32_t unused)
{
	(void)unused;
	gt_rec* r = gt_top();
	if (!r)
	{
		gk_logf("GK thread-suspend outside a thread");
		return GK_SYMTAB_OFF;
	}
	uint32_t proc = ee32(r->thread + TH_PROCESS);
	if (proc)
		ee32w(proc + PR_STATUS, GT_SYM("suspended"));
	gk_thread_suspends++;
	gt_leave(r, GK_SYMTAB_OFF, 1);
	/* resumed: the kernel convention is pp = the thread's process */
	return GK_SYMTAB_OFF;
}

/* Build 77: called by gk_thread_suspend_hook (gk_trampoline.s), which
 * loads the returned process into pp (r9) for the resumed GOAL code. */
uint32_t gk_thread_suspend_c(void);
uint32_t gk_thread_suspend_c(void)
{
	gt_rec* r = gt_top();
	uint32_t thread = r ? r->thread : 0u;
	bridge_thread_suspend(0);
	return thread ? ee32(thread + TH_PROCESS) : 0u;
}
void gk_thread_suspend_hook(void);

/* ---- catch frames ---- */
#define GC_MAX 64
typedef struct {
	uint32_t frame;
	uint32_t pp;
	int depth;
	jmp_buf jb;
	uint32_t value;
} gc_rec;
static gc_rec gc_recs[GC_MAX];
static int gc_n;

/* (new 'stack 'catch-frame name func param-block) */
/* Build 84 attempt 11: pp arrives as the first argument, captured
 * from r9 by gk_catch_new_wrap (gk_asm.s) at the GOAL->C boundary.
 * This bridge used to call gk_read_pp() here, but r9 is a plain
 * callee-saved register to the C compiler: the device build (-O2)
 * parked the incoming `name` argument in r9 before that call, so
 * pp read as a symbol value and run-function-in-process ran every
 * init in a bogus process (the B84 device-build boot crash at
 * EE+0x87C in init-time-of-day; hostgate's -O1 allocation read r9
 * first and never saw it). Non-static: the wrap calls it. */
uint32_t bridge_catch_new(uint32_t pp, uint32_t alloc, uint32_t type_off, uint32_t name,
                          uint32_t func, uint32_t params)
{
	/* Build 84 Attempt 2: the 5th argument (param-block) does not
	 * survive the GOAL->C boundary in this slice's ABI -- the slot
	 * arrives holding a stale spill (the caller's a0 in every
	 * observed spawn). run-function-in-process (the only caller)
	 * therefore stashes the array in *gk-rfip-params* on the GOAL
	 * side. The array object value the GOAL side stores is the
	 * element-0 address (its header sits below it), so the bridge
	 * can read the uint64 elements straight from the stash. */
	{
		uint32_t stash = gk_sym_value("*gk-rfip-params*");
		if (stash)
			params = stash;
	}
	/* Build 84 attempt 4: while *gk-rfip-active* is set, the six
	 * argument values come from the per-argument globals RFIP
	 * stashed (see b84-title-tests.gc). The param array's element 0
	 * is not readable from the array reference in this harness:
	 * gate receipts show the word at the reference reads as the
	 * reference itself, while elements 1+ read correctly -- so a
	 * one-argument init (init-target's continue-point) received a
	 * stack address instead of its argument, and every downstream
	 * reader of that argument (set-continue!, move-to-point!,
	 * target-continue's want slots) consumed garbage. */
	int rfip_active = 0;
	uint32_t rfip_args[6] = { 0, 0, 0, 0, 0, 0 };
	{
		uint32_t act = gk_sym_value("*gk-rfip-active*");
		if (act == 424242u)
		{
			static const char* names[6] = { "*gk-rfip-a0*", "*gk-rfip-a1*", "*gk-rfip-a2*",
			                                "*gk-rfip-a3*", "*gk-rfip-a4*", "*gk-rfip-a5*" };
			rfip_active = 1;
			for (int i = 0; i < 6; i++)
				rfip_args[i] = gk_sym_value(names[i]);
		}
	}
	if (gc_n >= GC_MAX)
	{
		gk_logf("GK catch-frame OVERFLOW");
		return GK_SYMTAB_OFF;
	}
	/* 'stack allocation: the frame lives at alloc (a basic: tag at -4) */
	/* Build 78: GOAL layout, (&+ allocation *gtype-basic-offset*) */
	uint32_t frame = alloc + 4u;
	ee32w(frame - 4u, type_off);
	ee32w(frame + GKF(4u), name);
	uint32_t prev = pp ? ee32(pp + PR_SFT) : 0u;
	ee32w(frame + SF_NEXT, prev);
	if (pp)
		ee32w(pp + PR_SFT, frame);
	gc_rec* c = &gc_recs[gc_n++];
	c->frame = frame;
	c->pp = pp;
	c->depth = gt_depth;
	uint32_t v;
	if (setjmp(c->jb) == 0)
	{
		uint32_t a[8];
		for (int i = 0; i < 8; i++)
			a[i] = params ? ee32(params + 8u * (uint32_t)i) : 0u;
		if (rfip_active)
			for (int i = 0; i < 6; i++)
				a[i] = rfip_args[i];
		v = gk_callv((const void*)(gk_ee_base + func), gk_ee_base, pp, GK_SYMTAB_OFF, a);
	}
	else
	{
		c = &gc_recs[gc_n - 1]; /* throw-dispatch popped down to us */
		v = c->value;
		gt_depth = c->depth;
	}
	gc_n--;
	if (pp)
		ee32w(pp + PR_SFT, prev);
	return v;
}

/* (throw-dispatch frame value) */
static uint32_t bridge_throw_dispatch(uint32_t frame, uint32_t value)
{
	for (int i = gc_n - 1; i >= 0; i--)
	{
		if (gc_recs[i].frame == frame)
		{
            gt_abandon_to_depth(gc_recs[i].depth);
			gc_n = i + 1;
			gc_recs[i].value = value;
			longjmp(gc_recs[i].jb, 1);
		}
	}
	gk_logf("GK throw-dispatch NO-FRAME frame=0x%lx", (unsigned long)frame);
	return GK_SYMTAB_OFF;
}

/* (gk-state-jump func a0 a1 a2 a3 a4 a5): enter-state's tail -- restart
 * the current main thread at the new state's code; on return the
 * process deactivates. */
static uint32_t bridge_state_jump(uint32_t func, uint32_t a0, uint32_t a1, uint32_t a2,
                                  uint32_t a3, uint32_t a4, uint32_t a5)
{
	uint32_t pp = gk_read_pp();
	gt_rec* r = gt_top();
	if (!r)
	{
		gk_logf("GK state-jump outside a thread");
		return GK_SYMTAB_OFF;
	}
	r->fn = func;
	r->args[0] = a0; r->args[1] = a1; r->args[2] = a2;
	r->args[3] = a3; r->args[4] = a4; r->args[5] = a5;
	r->args[6] = r->args[7] = 0;
	/* Build 77: the thread's own process. r9 read from C is not reliable
	 * (GCC may hold a callee-saved value in r9 before gk_read_pp runs),
	 * and a main-thread state jump always runs in that process. */
	{
		uint32_t tp = ee32(r->thread + TH_PROCESS);
		r->pp = tp ? tp : pp;
	}
	r->dead_on_return = 1;
	gt_prepare(r, 1);
	gk_thread_starts--; /* a restart, not a new thread */
	gk_switch(NULL, &r->ctx);
	__builtin_unreachable();
}

static void gt_set_method(const char* type, uint32_t id, void* fn)
{
	uint32_t t = gk_type_offset(type);
	if (!t)
		return;
	bridge_method_set(t, id, (uint32_t)(uintptr_t)fn - (uint32_t)(uintptr_t)gk_ee_base);
}

/* Build 77: pair's new method is the C kernel's new_pair (heap type car
 * cdr): an 8-byte cell, car at +0, cdr at +4, pointer = cell + 2
 * (PAIR_OFFSET). gk-lite gave pair the basic allocator, so every
 * (cons a b) built a zeroed basic: *kernel-packages* walked into
 * garbage inside alloc-levels!. */
static uint32_t bridge_new_pair(uint32_t heap, uint32_t type_off, uint32_t car, uint32_t cdr)
{
	(void)heap; (void)type_off;
	static uint32_t npairs;
	if (++npairs == 100000u)
		gk_logf("GK new-pair 100000 cells (caller=%p car=0x%lx cdr=0x%lx)", __builtin_return_address(0), (unsigned long)car, (unsigned long)cdr);
	uint32_t cell = gk_heap_alloc(&global_heap, 8u);
	if (!cell)
	{
		gk_logf("GK new-pair OOM");
		return 0;
	}
	ee32w(cell, car);
	ee32w(cell + 4u, cdr);
	return cell + 2u;
}

/* Build 78: basic's copy (method 6), as the GOAL kernel's copy-basic:
 * a new object of the same type on the global heap, fields copied.
 * B77 left it unset, so (copy *walk-mods* 'global) got #f back and the
 * following field stores landed in the symbol table (harmless under
 * header addressing, but in the PS2 layout they zeroed gk-catch-begin). */
uint32_t gk_basic_copy_owned(uint32_t obj,uint32_t heap,uint32_t owner)
{
	if (obj < 8u || obj >= GK_EE_SIZE)
		return GK_SYMTAB_OFF;
	uint32_t type_off = ee32(obj - 4u);
	const uint32_t allocation=heap==process_heap_cell()?heap:GK_SYMTAB_OFF+2u*GK_SYM_SLOT;
	uint32_t n = new_object_sized(type_off,0u,allocation,owner);
	if (!n)
		return GK_SYMTAB_OFF;
	uint32_t size = type_obj(type_off)->size;
	if (size > 4u)
		memcpy(gk_ee_base + n, gk_ee_base + obj, size - 4u);
	return n;
}

void gk_threads_register(void)
{
	gt_set_method("basic", 6u, (void*)bridge_basic_copy);
	/* the empty list '() is the pair at st - 10: car and cdr are itself */
	ee32w(GK_SYMTAB_OFF - 12u, GK_SYMTAB_OFF - 10u);
	ee32w(GK_SYMTAB_OFF - 8u, GK_SYMTAB_OFF - 10u);
	gt_set_method("pair", 0u, (void*)bridge_new_pair);
	uint32_t base = (uint32_t)(uintptr_t)gk_ee_base;
	gk_set_sym_value("return-from-thread", (uint32_t)(uintptr_t)bridge_return_from_thread - base);
	gk_set_sym_value("return-from-thread-dead", (uint32_t)(uintptr_t)bridge_return_from_thread_dead - base);
	gk_set_sym_value("reset-and-call", (uint32_t)(uintptr_t)bridge_reset_and_call - base);
	gk_set_sym_value("throw-dispatch", (uint32_t)(uintptr_t)bridge_throw_dispatch - base);
	gk_set_sym_value("gk-state-jump", (uint32_t)(uintptr_t)bridge_state_jump - base);
#if JAK_SHARED_STACKS
	for (int k = 0; k < 3; k++) (void)gt_make_stack(k);
#endif
	/* set-to-run stores this value in the thread's pc; resume detects it */
	gt_bootstrap_val = (uint32_t)(uintptr_t)bridge_return_from_thread_dead - base + 1u;
	gk_set_sym_value("set-to-run-bootstrap", gt_bootstrap_val);
	gt_set_method("thread", 10u, (void*)gk_thread_suspend_hook);
	gt_set_method("thread", 11u, (void*)bridge_thread_resume);
	gt_set_method("catch-frame", 0u, (void*)gk_catch_new_wrap); /* Build 84 attempt 11: asm wrap captures pp (r9) before C code runs */
	gk_logf("GK threads registered bootstrap=0x%lx", (unsigned long)gt_bootstrap_val);
}

/* Build 77: C-kernel functions (OpenGOAL kernel-defs.gc externs) that
 * gk-lite does not implement yet. Any still unbound after top-level gets
 * a logging stub so the engine runs on instead of calling EE+0. A name
 * ending in ? returns #f; the rest return 0. */
#include "gk-guest-memmove.h"

/* Native GOAL calls this after it updates the ppointer and entity link.
 * A stub here leaves those links pointing at a block that was never moved. */
static void gk_bridge_mem_move(uint32_t dst,uint32_t src,uint32_t count)
{
    if(!gk_guest_memmove(gk_ee_base,GK_EE_SIZE,dst,src,count)){
        static unsigned rejected;
        if(rejected++<8u)gk_logf("SOURCE rejected guest memmove dst=%lx src=%lx bytes=%lu",
                                 (unsigned long)dst,(unsigned long)src,(unsigned long)count);
    }else if(count>=2560u&&dst!=src){
        gk_qa_orb_copy(dst,src,count,0u);
        static unsigned copied;
        if(copied++<12u)gk_logf("SOURCE original GOAL memmove dst=%lx src=%lx bytes=%lu",
                                (unsigned long)dst,(unsigned long)src,(unsigned long)count);
    }
}

static const char* const gk_cstub_names[] = {
	"nothing",
	"delete-basic",
	"zero-func",
	"string->symbol",
	"print",
	"inspect",
	"load",
	"loado",
	"unload",
	"_format",
	"malloc",
	"kmalloc",
	"new-dynamic-structure",
	"method-set!",
	"link",
	"dgo-load",
	"link-begin",
	"link-resume",
	"mc-run",
	"mc-format",
	"mc-unformat",
	"mc-create-file",
	"mc-save",
	"mc-load",
	"mc-sync",
	"mc-get-slot-info",
	"mc-check-result",
	"kset-language",
	"put-display-env",
	"syncv",
	"sync-path",
	"reset-path",
	"reset-graph",
	"dma-sync",
	"gs-store-image",
	"flush-cache",
	"cpad-open",
	"cpad-get-data",
	"install-handler",
	"file-stream-open",
	"file-stream-close",
	"file-stream-length",
	"file-stream-seek",
	"file-stream-read",
	"file-stream-write",
	"scf-get-language",
	"scf-get-time",
	"scf-get-aspect",
	"scf-get-volume",
	"scf-get-territory",
	"scf-get-timeout",
	"scf-get-inactive-timeout",
	"kernel-shutdown",
	"aybabtu",
	"rpc-call",
	"rpc-busy?",
	"__read-ee-timer",
	"__mem-move",
	"__send-gfx-dma-chain",
	"__pc-texture-upload-now",
	"__pc-texture-relocate",
	"__pc-get-mips2c",
	"__pc-set-levels",
	"__pc-force-reload-all-levels",
	"__pc-force-reload-level",
	"__pc-force-reload-common-level",
	"pc-get-controller-count",
	"pc-get-controller-name",
	"pc-get-current-bind",
	"pc-waiting-for-bind?",
	"pc-set-waiting-for-bind!",
	"pc-stop-waiting-for-bind!",
	"pc-set-controller!",
	"pc-get-keyboard-enabled?",
	"pc-set-keyboard-enabled!",
	"pc-set-mouse-options!",
	"pc-set-mouse-camera-sens!",
	"pc-current-controller-has-led?",
	"pc-current-controller-has-rumble?",
	"pc-set-controller-led!",
	"pc-ignore-background-controller-events!",
	"pc-reset-bindings-to-defaults!",
	"pc-set-auto-hide-cursor!",
	"pc-get-pressure-sensitivity-enabled?",
	"pc-set-pressure-sensitivity-enabled!",
	"pc-get-axis-scale",
	"pc-set-axis-scale!",
	"pc-current-controller-has-pressure-sensitivity?",
	"pc-current-controller-has-trigger-effect-support?",
	"pc-get-trigger-effects-enabled?",
	"pc-set-trigger-effects-enabled!",
	"pc-clear-trigger-effect!",
	"pc-send-trigger-effect-feedback!",
	"pc-send-trigger-effect-vibrate!",
	"pc-send-trigger-effect-weapon!",
	"pc-send-trigger-rumble!",
	"pc-get-display-mode",
	"pc-get-active-display-size",
	"pc-get-active-display-refresh-rate",
	"pc-get-display-count",
	"pc-get-display-name",
	"pc-get-os",
	"pc-get-window-size",
	"pc-get-window-scale",
	"pc-set-window-size!",
	"pc-get-display-id",
	"pc-set-display-id!",
	"pc-set-display-mode!",
	"pc-get-num-resolutions",
	"pc-get-resolution",
	"pc-is-supported-resolution?",
	"pc-set-frame-rate",
	"pc-set-vsync",
	"pc-renderer-tree-set-lod",
	"pc-set-letterbox",
	"pc-set-collision",
	"pc-set-collision-wireframe",
	"pc-get-collision-mask",
	"pc-set-collision-mask",
	"pc-set-collision-mode",
	"pc-discord-rpc-update",
	"pc-discord-rpc-set",
	"pc-filepath-exists?",
	"pc-mkdir-file-path",
	"pc-sound-set-flava-hack",
	"pc-sound-set-fade-hack",
	"pc-set-window-lock",
	"pc-set-game-resolution",
	"pc-set-brightness-contrast",
	"pc-set-msaa",
	"pc-set-gfx-hack",
	"pc-get-unix-timestamp",
	"pc-filter-debug-string?",
	"pc-screen-shot",
	"pc-register-screen-shot-settings",
	"pc-prof",
	"pc-rand",
	"pc-encode-utf8-string",
	"vm-ptr",
};
#define GK_CSTUB_N ((int)(sizeof(gk_cstub_names) / sizeof(gk_cstub_names[0])))
static uint32_t gk_cstub_hits[GK_CSTUB_N];
static uint32_t gk_cstub_hit(int i)
{
	if (gk_cstub_hits[i]++ < 3u)
		gk_logf("GK C-STUB %s (call %lu)", gk_cstub_names[i], (unsigned long)gk_cstub_hits[i]);
	size_t n = strlen(gk_cstub_names[i]);
	/* rpc-busy? answers an int (0 = idle), callers test (nonzero? ...):
	 * #f there spun the sound-loader wait forever at load */
	if (strcmp(gk_cstub_names[i], "rpc-busy?") == 0)
		return 0u;
	return (n && gk_cstub_names[i][n - 1] == '?') ? GK_SYMTAB_OFF : 0u;
}
static uint32_t gk_cstub_0(void) { return gk_cstub_hit(0); }
static uint32_t gk_cstub_1(void) { return gk_cstub_hit(1); }
static uint32_t gk_cstub_2(void) { return gk_cstub_hit(2); }
static uint32_t gk_cstub_3(void) { return gk_cstub_hit(3); }
static uint32_t gk_cstub_4(void) { return gk_cstub_hit(4); }
static uint32_t gk_cstub_5(void) { return gk_cstub_hit(5); }
static uint32_t gk_cstub_6(void) { return gk_cstub_hit(6); }
static uint32_t gk_cstub_7(void) { return gk_cstub_hit(7); }
static uint32_t gk_cstub_8(void) { return gk_cstub_hit(8); }
static uint32_t gk_cstub_9(void) { return gk_cstub_hit(9); }
static uint32_t gk_cstub_10(void) { return gk_cstub_hit(10); }
static uint32_t gk_cstub_11(void) { return gk_cstub_hit(11); }
static uint32_t gk_cstub_12(void) { return gk_cstub_hit(12); }
static uint32_t gk_cstub_13(void) { return gk_cstub_hit(13); }
static uint32_t gk_cstub_14(void) { return gk_cstub_hit(14); }
static uint32_t gk_cstub_15(void) { return gk_cstub_hit(15); }
static uint32_t gk_cstub_16(void) { return gk_cstub_hit(16); }
static uint32_t gk_cstub_17(void) { return gk_cstub_hit(17); }
static uint32_t gk_cstub_18(void) { return gk_cstub_hit(18); }
static uint32_t gk_cstub_19(void) { return gk_cstub_hit(19); }
static uint32_t gk_cstub_20(void) { return gk_cstub_hit(20); }
static uint32_t gk_cstub_21(void) { return gk_cstub_hit(21); }
static uint32_t gk_cstub_22(void) { return gk_cstub_hit(22); }
static uint32_t gk_cstub_23(void) { return gk_cstub_hit(23); }
static uint32_t gk_cstub_24(void) { return gk_cstub_hit(24); }
static uint32_t gk_cstub_25(void) { return gk_cstub_hit(25); }
static uint32_t gk_cstub_26(void) { return gk_cstub_hit(26); }
static uint32_t gk_cstub_27(void) { return gk_cstub_hit(27); }
static uint32_t gk_cstub_28(void) { return gk_cstub_hit(28); }
static uint32_t gk_cstub_29(void) { return gk_cstub_hit(29); }
static uint32_t gk_cstub_30(void) { return gk_cstub_hit(30); }
static uint32_t gk_cstub_31(void) { return gk_cstub_hit(31); }
static uint32_t gk_cstub_32(void) { return gk_cstub_hit(32); }
static uint32_t gk_cstub_33(void) { return gk_cstub_hit(33); }
static uint32_t gk_cstub_34(void) { return gk_cstub_hit(34); }
static uint32_t gk_cstub_35(void) { return gk_cstub_hit(35); }
static uint32_t gk_cstub_36(void) { return gk_cstub_hit(36); }
static uint32_t gk_cstub_37(void) { return gk_cstub_hit(37); }
static uint32_t gk_cstub_38(void) { return gk_cstub_hit(38); }
static uint32_t gk_cstub_39(void) { return gk_cstub_hit(39); }
static uint32_t gk_cstub_40(void) { return gk_cstub_hit(40); }
static uint32_t gk_cstub_41(void) { return gk_cstub_hit(41); }
static uint32_t gk_cstub_42(void) { return gk_cstub_hit(42); }
static uint32_t gk_cstub_43(void) { return gk_cstub_hit(43); }
static uint32_t gk_cstub_44(void) { return gk_cstub_hit(44); }
static uint32_t gk_cstub_45(void) { return gk_cstub_hit(45); }
static uint32_t gk_cstub_46(void) { return gk_cstub_hit(46); }
static uint32_t gk_cstub_47(void) { return gk_cstub_hit(47); }
static uint32_t gk_cstub_48(void) { return gk_cstub_hit(48); }
static uint32_t gk_cstub_49(void) { return gk_cstub_hit(49); }
static uint32_t gk_cstub_50(void) { return gk_cstub_hit(50); }
static uint32_t gk_cstub_51(void) { return gk_cstub_hit(51); }
static uint32_t gk_cstub_52(void) { return gk_cstub_hit(52); }
static uint32_t gk_cstub_53(void) { return gk_cstub_hit(53); }
static uint32_t gk_cstub_54(void) { return gk_cstub_hit(54); }
static uint32_t gk_cstub_55(void) { return gk_cstub_hit(55); }
static uint32_t gk_cstub_56(void) { return gk_cstub_hit(56); }
static uint32_t gk_cstub_57(void) { return gk_cstub_hit(57); }
static uint32_t gk_cstub_58(void) { return gk_cstub_hit(58); }
static uint32_t gk_cstub_59(void) { return gk_cstub_hit(59); }
static uint32_t gk_cstub_60(void) { return gk_cstub_hit(60); }
static uint32_t gk_cstub_61(void) { return gk_cstub_hit(61); }
static uint32_t gk_cstub_62(void) { return gk_cstub_hit(62); }
static uint32_t gk_cstub_63(void) { return gk_cstub_hit(63); }
static uint32_t gk_cstub_64(void) { return gk_cstub_hit(64); }
static uint32_t gk_cstub_65(void) { return gk_cstub_hit(65); }
static uint32_t gk_cstub_66(void) { return gk_cstub_hit(66); }
static uint32_t gk_cstub_67(void) { return gk_cstub_hit(67); }
static uint32_t gk_cstub_68(void) { return gk_cstub_hit(68); }
static uint32_t gk_cstub_69(void) { return gk_cstub_hit(69); }
static uint32_t gk_cstub_70(void) { return gk_cstub_hit(70); }
static uint32_t gk_cstub_71(void) { return gk_cstub_hit(71); }
static uint32_t gk_cstub_72(void) { return gk_cstub_hit(72); }
static uint32_t gk_cstub_73(void) { return gk_cstub_hit(73); }
static uint32_t gk_cstub_74(void) { return gk_cstub_hit(74); }
static uint32_t gk_cstub_75(void) { return gk_cstub_hit(75); }
static uint32_t gk_cstub_76(void) { return gk_cstub_hit(76); }
static uint32_t gk_cstub_77(void) { return gk_cstub_hit(77); }
static uint32_t gk_cstub_78(void) { return gk_cstub_hit(78); }
static uint32_t gk_cstub_79(void) { return gk_cstub_hit(79); }
static uint32_t gk_cstub_80(void) { return gk_cstub_hit(80); }
static uint32_t gk_cstub_81(void) { return gk_cstub_hit(81); }
static uint32_t gk_cstub_82(void) { return gk_cstub_hit(82); }
static uint32_t gk_cstub_83(void) { return gk_cstub_hit(83); }
static uint32_t gk_cstub_84(void) { return gk_cstub_hit(84); }
static uint32_t gk_cstub_85(void) { return gk_cstub_hit(85); }
static uint32_t gk_cstub_86(void) { return gk_cstub_hit(86); }
static uint32_t gk_cstub_87(void) { return gk_cstub_hit(87); }
static uint32_t gk_cstub_88(void) { return gk_cstub_hit(88); }
static uint32_t gk_cstub_89(void) { return gk_cstub_hit(89); }
static uint32_t gk_cstub_90(void) { return gk_cstub_hit(90); }
static uint32_t gk_cstub_91(void) { return gk_cstub_hit(91); }
static uint32_t gk_cstub_92(void) { return gk_cstub_hit(92); }
static uint32_t gk_cstub_93(void) { return gk_cstub_hit(93); }
static uint32_t gk_cstub_94(void) { return gk_cstub_hit(94); }
static uint32_t gk_cstub_95(void) { return gk_cstub_hit(95); }
static uint32_t gk_cstub_96(void) { return gk_cstub_hit(96); }
static uint32_t gk_cstub_97(void) { return gk_cstub_hit(97); }
static uint32_t gk_cstub_98(void) { return gk_cstub_hit(98); }
static uint32_t gk_cstub_99(void) { return gk_cstub_hit(99); }
static uint32_t gk_cstub_100(void) { return gk_cstub_hit(100); }
static uint32_t gk_cstub_101(void) { return gk_cstub_hit(101); }
static uint32_t gk_cstub_102(void) { return gk_cstub_hit(102); }
static uint32_t gk_cstub_103(void) { return gk_cstub_hit(103); }
static uint32_t gk_cstub_104(void) { return gk_cstub_hit(104); }
static uint32_t gk_cstub_105(void) { return gk_cstub_hit(105); }
static uint32_t gk_cstub_106(void) { return gk_cstub_hit(106); }
static uint32_t gk_cstub_107(void) { return gk_cstub_hit(107); }
static uint32_t gk_cstub_108(void) { return gk_cstub_hit(108); }
static uint32_t gk_cstub_109(void) { return gk_cstub_hit(109); }
static uint32_t gk_cstub_110(void) { return gk_cstub_hit(110); }
static uint32_t gk_cstub_111(void) { return gk_cstub_hit(111); }
static uint32_t gk_cstub_112(void) { return gk_cstub_hit(112); }
static uint32_t gk_cstub_113(void) { return gk_cstub_hit(113); }
static uint32_t gk_cstub_114(void) { return gk_cstub_hit(114); }
static uint32_t gk_cstub_115(void) { return gk_cstub_hit(115); }
static uint32_t gk_cstub_116(void) { return gk_cstub_hit(116); }
static uint32_t gk_cstub_117(void) { return gk_cstub_hit(117); }
static uint32_t gk_cstub_118(void) { return gk_cstub_hit(118); }
static uint32_t gk_cstub_119(void) { return gk_cstub_hit(119); }
static uint32_t gk_cstub_120(void) { return gk_cstub_hit(120); }
static uint32_t gk_cstub_121(void) { return gk_cstub_hit(121); }
static uint32_t gk_cstub_122(void) { return gk_cstub_hit(122); }
static uint32_t gk_cstub_123(void) { return gk_cstub_hit(123); }
static uint32_t gk_cstub_124(void) { return gk_cstub_hit(124); }
static uint32_t gk_cstub_125(void) { return gk_cstub_hit(125); }
static uint32_t gk_cstub_126(void) { return gk_cstub_hit(126); }
static uint32_t gk_cstub_127(void) { return gk_cstub_hit(127); }
static uint32_t gk_cstub_128(void) { return gk_cstub_hit(128); }
static uint32_t gk_cstub_129(void) { return gk_cstub_hit(129); }
static uint32_t gk_cstub_130(void) { return gk_cstub_hit(130); }
static uint32_t gk_cstub_131(void) { return gk_cstub_hit(131); }
static uint32_t gk_cstub_132(void) { return gk_cstub_hit(132); }
static uint32_t gk_cstub_133(void) { return gk_cstub_hit(133); }
static uint32_t gk_cstub_134(void) { return gk_cstub_hit(134); }
static uint32_t gk_cstub_135(void) { return gk_cstub_hit(135); }
static uint32_t gk_cstub_136(void) { return gk_cstub_hit(136); }
static uint32_t gk_cstub_137(void) { return gk_cstub_hit(137); }
static uint32_t gk_cstub_138(void) { return gk_cstub_hit(138); }
static uint32_t (*const gk_cstub_fns[])(void) = {
	gk_cstub_0,
	gk_cstub_1,
	gk_cstub_2,
	gk_cstub_3,
	gk_cstub_4,
	gk_cstub_5,
	gk_cstub_6,
	gk_cstub_7,
	gk_cstub_8,
	gk_cstub_9,
	gk_cstub_10,
	gk_cstub_11,
	gk_cstub_12,
	gk_cstub_13,
	gk_cstub_14,
	gk_cstub_15,
	gk_cstub_16,
	gk_cstub_17,
	gk_cstub_18,
	gk_cstub_19,
	gk_cstub_20,
	gk_cstub_21,
	gk_cstub_22,
	gk_cstub_23,
	gk_cstub_24,
	gk_cstub_25,
	gk_cstub_26,
	gk_cstub_27,
	gk_cstub_28,
	gk_cstub_29,
	gk_cstub_30,
	gk_cstub_31,
	gk_cstub_32,
	gk_cstub_33,
	gk_cstub_34,
	gk_cstub_35,
	gk_cstub_36,
	gk_cstub_37,
	gk_cstub_38,
	gk_cstub_39,
	gk_cstub_40,
	gk_cstub_41,
	gk_cstub_42,
	gk_cstub_43,
	gk_cstub_44,
	gk_cstub_45,
	gk_cstub_46,
	gk_cstub_47,
	gk_cstub_48,
	gk_cstub_49,
	gk_cstub_50,
	gk_cstub_51,
	gk_cstub_52,
	gk_cstub_53,
	gk_cstub_54,
	gk_cstub_55,
	gk_cstub_56,
	gk_cstub_57,
	gk_cstub_58,
	gk_cstub_59,
	gk_cstub_60,
	gk_cstub_61,
	gk_cstub_62,
	gk_cstub_63,
	gk_cstub_64,
	gk_cstub_65,
	gk_cstub_66,
	gk_cstub_67,
	gk_cstub_68,
	gk_cstub_69,
	gk_cstub_70,
	gk_cstub_71,
	gk_cstub_72,
	gk_cstub_73,
	gk_cstub_74,
	gk_cstub_75,
	gk_cstub_76,
	gk_cstub_77,
	gk_cstub_78,
	gk_cstub_79,
	gk_cstub_80,
	gk_cstub_81,
	gk_cstub_82,
	gk_cstub_83,
	gk_cstub_84,
	gk_cstub_85,
	gk_cstub_86,
	gk_cstub_87,
	gk_cstub_88,
	gk_cstub_89,
	gk_cstub_90,
	gk_cstub_91,
	gk_cstub_92,
	gk_cstub_93,
	gk_cstub_94,
	gk_cstub_95,
	gk_cstub_96,
	gk_cstub_97,
	gk_cstub_98,
	gk_cstub_99,
	gk_cstub_100,
	gk_cstub_101,
	gk_cstub_102,
	gk_cstub_103,
	gk_cstub_104,
	gk_cstub_105,
	gk_cstub_106,
	gk_cstub_107,
	gk_cstub_108,
	gk_cstub_109,
	gk_cstub_110,
	gk_cstub_111,
	gk_cstub_112,
	gk_cstub_113,
	gk_cstub_114,
	gk_cstub_115,
	gk_cstub_116,
	gk_cstub_117,
	gk_cstub_118,
	gk_cstub_119,
	gk_cstub_120,
	gk_cstub_121,
	gk_cstub_122,
	gk_cstub_123,
	gk_cstub_124,
	gk_cstub_125,
	gk_cstub_126,
	gk_cstub_127,
	gk_cstub_128,
	gk_cstub_129,
	gk_cstub_130,
	gk_cstub_131,
	gk_cstub_132,
	gk_cstub_133,
	gk_cstub_134,
	gk_cstub_135,
	gk_cstub_136,
	gk_cstub_137,
	gk_cstub_138
};
/* Build 77: start the display process the way `on` does
 * (process-spawn-function process display-loop :name 'display
 *  :from *4k-dead-pool* :to *display-pool*). `on` kills it again while
 * no level is loaded, so the boot path spawns it directly until the
 * level loader is wired. Returns the process (EE offset) or 0. */
uint32_t gk_spawn_display(void)
{
	uint32_t a[8] = { 0 };
	uint32_t fn_str = gk_func_value("set-to-run");
	uint32_t fn_dl = gk_func_value("display-loop");
	uint32_t ptype = gk_type_offset("process");
	uint32_t pool = gk_symval("*4k-dead-pool*");
	if (!fn_str || !fn_dl || !ptype || !pool || pool == GK_SYMTAB_OFF)
	{
		gk_logf("GK spawn-display MISSING set-to-run=%lx display-loop=%lx pool=%lx",
		        (unsigned long)fn_str, (unsigned long)fn_dl, (unsigned long)pool);
		return 0;
	}
	uint32_t dproc = gk_symval("*dproc*");
	if (dproc != GK_SYMTAB_OFF && dproc != 0u)
		return dproc;
	/* (get-process pool process #x4000): the pool's own method */
	uint32_t pt = ee32(pool - 4u);
	uint32_t g1 = gk_func_value("(method get-process dead-pool)");
	uint32_t g2 = gk_func_value("(method get-process dead-pool-heap)");
	uint32_t gid = 0;
	for (uint32_t id = 9; id < GK_TYPE_NMETHODS - 1u && !gid; id++)
	{
		uint32_t m = type_obj(pt)->methods[id];
		if (m && (m == g1 || m == g2))
			gid = id;
	}
	if (!gid)
	{
		gk_logf("GK spawn-display no get-process on pool type 0x%lx", (unsigned long)pt);
		return 0;
	}
	a[0] = pool;
	a[1] = ptype;
	a[2] = 0x4000u;
	uint32_t proc = gk_callv((const void*)(gk_ee_base + type_obj(pt)->methods[gid]),
	                         gk_ee_base, 0, GK_SYMTAB_OFF, a);
	if (!proc || proc == GK_SYMTAB_OFF)
	{
		gk_logf("GK spawn-display get-process FAILED");
		return 0;
	}
	/* ((method-of-type process activate) proc *display-pool* 'display stack) */
	uint32_t act = type_obj(ptype)->methods[9];
	memset(a, 0, sizeof(a));
	a[0] = proc;
	a[1] = gk_symval("*display-pool*");
	a[2] = gk_symoff("display");
	a[3] = gk_symval("*scratch-memory-top*");
	gk_callv((const void*)(gk_ee_base + act), gk_ee_base, 0, GK_SYMTAB_OFF, a);
	/* run-next-time-in-process = (set-to-run (-> proc main-thread) func) */
	memset(a, 0, sizeof(a));
	a[0] = ee32(proc + PR_MAIN);
	a[1] = fn_dl;
	gk_callv((const void*)(gk_ee_base + fn_str), gk_ee_base, 0, GK_SYMTAB_OFF, a);
	int di = gk_sym_index("*dproc*");
	if (di >= 0)
		*sym_cell(di) = proc;
	/* (on) sets *run* #t before it spawns; display-loop is (while *run* ...) */
	int ri = gk_sym_index("*run*");
	if (ri >= 0)
		*sym_cell(ri) = gk_symoff("#t");
	gk_logf("GK spawn-display proc=0x%lx get-process-id=%lu main-thread=0x%lx",
	        (unsigned long)proc, (unsigned long)gid, (unsigned long)ee32(proc + PR_MAIN));
	return proc;
}

/* Build 84 attempt 3: setup-blerc-chains-for-one-fragment.
 *
 * merc-blend-shape.gc declares this def-mips2c (raw PS2 asm the ARM
 * slice cannot compile), so the ladder left it a gap stub returning
 * its first argument; setup-blerc-chains (compiled GOAL) stores the
 * return as the DMA buffer cursor, and with the stub's value the
 * title's frame-2 draw wrote the next chain tag at EE+0 (Attempt 2's
 * convicted blocker). This is a faithful C transcription of the
 * in-tree OpenGOAL mips2c reference
 * (jak-project/game/mips2c/jak1_functions/merc_blend_shape.cpp,
 * setup_blerc_chains_for_one_fragment::execute), register for
 * register, delay-slot stores included. It pulls in no sibling
 * mips2c helpers: the only external values are *blerc-globals* and
 * *fake-scratchpad-data*, read from their symbol cells the way the
 * reference's load_symbol / get_fake_spad_addr read them.
 *
 * GOAL arguments (goalc convention, r0..r5; gk_blerc_one_wrap in
 * gk_asm.s spills r4/r5 to the C stack):
 *   a0 = blend-target-count (merc-ctrl header field, raw int)
 *   a1 = (pointer int16) blend weights for this fragment
 *   a2 = DMA buffer cursor (EE offset), chains are written here
 *   a3 = blend-data pointer (EE offset)
 *   t0 = merc-blend-ctrl pointer (EE offset): byte 0 =
 *        blend-vtx-count, byte 1 = nonzero-index-count, bytes 2..
 *        the per-target bt-index array
 *   t1 = fragment lump-data address (raw int, an EE offset value)
 * Returns the advanced DMA cursor (EE offset).
 *
 * Per outer group it writes one blerc block at the cursor: a CNT
 * DMA tag qword (0x10000001), the blerc-block-header words
 * (vtx-count/overlap/lump-dest/lump-qwc at +16/+20/+24/+28), one
 * REF packet per committed target (tag 0x30000000|qwc at +0, data
 * address at +4, the target's blend weight in the packet's vif1
 * word at +12), a closing REF packet to the lump data, and the
 * fake-scratchpad address qword the blerc blocks end with. Blocks
 * are linked through *blerc-globals*: the previous block (globals
 * ->next, or the block before in this call) gets the new block's
 * address stored at its +12, and globals->next ends holding the
 * last block this call wrote -- exactly the reference's list
 * discipline. The 24-target restart is the reference's own scratch
 * block-overflow guard: when the size estimate for a full group
 * exceeds the block budget (457 qwords), the group is rewritten at
 * the same cursor capped to 24 targets. */
static void ee64w(uint32_t off, uint64_t v) { *(uint64_t*)(gk_ee_base + off) = v; }
static uint32_t gk_blerc_hits;
uint32_t bridge_blerc_one_fragment(uint32_t a0_, uint32_t a1_, uint32_t a2_,
                                   uint32_t a3_, uint32_t t0_, uint32_t t1_)
{
	int64_t a0 = (int64_t)a0_, a1 = (int64_t)a1_, a3 = (int64_t)a3_;
	int64_t t1 = (int64_t)t1_;
	uint32_t a2 = a2_;
	uint32_t globals = gk_symval("*blerc-globals*");
	uint32_t spad = gk_symval("*fake-scratchpad-data*");
	/* lb v1, 0(t0): blend-vtx-count (signed byte in the reference) */
	int64_t v1 = (int64_t)(int8_t) * (int8_t*)(gk_ee_base + t0_);
	int64_t t4 = v1; /* targets in the current group */
	int64_t t2 = 0;  /* index of the group's first target */
	/* lw t3, 4(*blerc-globals*): previous block, 0 if none */
	int64_t t3 = globals ? (int64_t)ee32(globals + 4u) : 0;
	if (gk_blerc_hits++ < 6u)
		gk_logf("GK BLERC-ONE call=%lu n=%ld w=0x%lx cur=0x%lx data=0x%lx ctrl=0x%lx lump=0x%lx vtx=%ld globals=0x%lx",
		        (unsigned long)gk_blerc_hits, (long)a0, (unsigned long)a1_,
		        (unsigned long)a2_, (unsigned long)a3_, (unsigned long)t0_,
		        (unsigned long)t1_, (long)v1, (unsigned long)globals);
	for (;;) /* block_1: one blerc block per outer iteration */
	{
		/* sq t7, 0(a2): CNT tag qword 0x10000001, high qword 0;
		 * sw a2, 12(t3): link the previous block to this one */
		ee64w(a2, 0x10000001ull);
		ee64w(a2 + 8u, 0u);
		if (t3 != 0)
			ee32w((uint32_t)t3 + 12u, a2);
		t3 = (int64_t)a2; /* block_3: this block is the new previous */
		int64_t stride = (6 * v1 + 15) & 0xFFF0;   /* t6: blend-data bytes per target */
		int64_t qwc_ref = (6 * t4 + 15) >> 4;      /* t5: REF packet qwc */
		int64_t qwc_lump = (12 * t4 + 15) >> 4;    /* t8: lump packet qwc */
		uint32_t tag = 0x30000000u | (uint32_t)qwc_ref; /* t7: REF tag word */
		int64_t s3 = (int64_t)a2 + 32;             /* packet cursor */
		int64_t s2 = a3 + 6 * t2;                  /* blend-data cursor */
		int64_t ra = t1 + 12 * t2;                 /* lump address for this group */
		int64_t gp = a0 - 1;                       /* inner loop tail count */
		int64_t s5 = a1;                           /* weights cursor */
		int64_t s4 = (int64_t)t0_ + 2;             /* bt-index cursor */
		int64_t t9 = 0;                            /* committed packet count */
		/* first packet is written before the loop (the reference
		 * stores the tag + first data address, then advances) */
		ee64w((uint32_t)s3, (uint64_t)tag);
		ee64w((uint32_t)s3 + 8u, 0u);
		ee32w((uint32_t)s3 + 4u, (uint32_t)s2);
		s2 += stride;
		s3 += 16;
		for (;;) /* block_4: one iteration per blend target */
		{
			int64_t s1 = (int64_t)(int8_t) * (int8_t*)(gk_ee_base + s4);
			s4 += 1;
			int64_t s0 = (int64_t)(int16_t) * (int16_t*)(gk_ee_base + s5);
			s5 += 2;
			/* sq t7, 0(s3) is the beq's delay slot: the tag is
			 * stored every iteration, committed or not */
			ee64w((uint32_t)s3, (uint64_t)tag);
			ee64w((uint32_t)s3 + 8u, 0u);
			if (s1 != 0)
			{
				ee32w((uint32_t)s3 + 4u, (uint32_t)s2);
				s2 += stride;
				/* sw s0, 12(s3) is also a delay-slot store:
				 * the weight lands in the packet's vif1 word
				 * whether or not the packet commits */
				ee32w((uint32_t)s3 + 12u, (uint32_t)s0);
				if (s0 != 0)
				{
					s3 += 16;
					t9 += 1;
				}
			}
			if (gp == 0)
				break;
			gp -= 1;
		}
		/* closing packet: REF to the group's lump data, then the
		 * fake-scratchpad qword the block ends with */
		ee64w((uint32_t)s3, (uint64_t)tag);
		ee64w((uint32_t)s3 + 8u, 0u);
		ee32w((uint32_t)s3 + 4u, (uint32_t)ra);
		*(gk_ee_base + s3) = (uint8_t)qwc_lump; /* sb t8, 0(s3) */
		ee64w((uint32_t)s3 + 16u, (uint64_t)spad);
		ee64w((uint32_t)s3 + 24u, 0u);
		uint32_t end = (uint32_t)(s3 + 32); /* t6: cursor past the block */
		/* blerc-block-header words */
		ee32w(a2 + 16u, (uint32_t)t4);
		ee32w(a2 + 20u, (uint32_t)t9);
		ee32w(a2 + 24u, (uint32_t)ra);
		ee32w(a2 + 28u, (uint32_t)qwc_lump);
		int64_t t5 = qwc_ref + 1; /* daddiu t5, t5, 1 (delay slot, always) */
		if (t4 == v1)
		{
			/* block-size estimate: if the full group overruns the
			 * scratch block budget, rewrite it capped at 24 */
			int64_t est = (int64_t)((uint64_t)t5 * (uint64_t)(t9 + 3)) - 457;
			if (est > 0)
			{
				t4 = 24;
				continue; /* block_1, same cursor */
			}
		}
		/* block_11: advance to the next group, or finish */
		a2 = end;
		t2 += t4;
		if (t2 == v1)
		{
			/* block_14: globals->next = last block written */
			if (globals)
				ee32w(globals + 4u, (uint32_t)t3);
			if (gk_blerc_hits <= 6u)
				gk_logf("GK BLERC-ONE done ret=0x%lx", (unsigned long)a2);
			return a2;
		}
		if (t2 + t4 - v1 <= 0)
			continue; /* block_1, group size unchanged */
		t4 = v1 - t2;     /* clamp the last group to what remains */
	}
}

/* Build 77: functions the corpus lost to compile gaps (gk_gapfns.h is
 * written by the ladder). Any still unbound at boot gets a stub that
 * names itself and returns #f, instead of a call to EE+0. */
#include "gk_gapfns.h"
static uint32_t gk_gapfn_hits[GK_GAPFN_COUNT + 1];
static uint32_t gk_gapfn_hit(int i, uint32_t a0)
{
	if (gk_gapfn_hits[i]++ < 3u)
		gk_logf("GK GAP-FN %s (call %lu)", gk_gapfn_names[i], (unsigned long)gk_gapfn_hits[i]);
	/* Build 77: hand back the first argument (predicates: #f). Many GOAL
	 * functions return the object they fill in, and callers keep it:
	 * math-camera's new method returned update-math-camera's value, and
	 * #f there made *math-camera* the #f symbol. */
	size_t n = strlen(gk_gapfn_names[i]);
	if ((n && gk_gapfn_names[i][n - 1] == '?') || a0 == 0u)
		return GK_SYMTAB_OFF;
	return a0;
}
#define GK_GAPFN_DEF(k) static uint32_t gk_gapfn_##k(uint32_t a0) { return gk_gapfn_hit(k, a0); }
GK_GAPFN_STUBS(GK_GAPFN_DEF)
#define GK_GAPFN_REF(k) gk_gapfn_##k,
static uint32_t (*const gk_gapfn_fns[GK_GAPFN_COUNT + 1])(uint32_t) = { GK_GAPFN_STUBS(GK_GAPFN_REF) 0 };

#if defined(JAK_MIPS2C) && JAK_MIPS2C
/* OpenGOAL's own mips2c translations of the game's assembly helpers, run
 * through tools/mips2c-gk (libmips2c_gk.a). Bound before the gap stubs, so
 * the functions it registers take their place. */
/* The game's symbol table holds only names that some compiled code uses, so
 * helpers called just by a function the compiler lost (the sky's, by
 * render-sky-tng) or by each other have none. They get a cell here. */
static struct { const char* name; uint32_t cell; } gk_m2c_extra[64];
static uint32_t gk_m2c_extras;
static uint32_t gk_m2c_extra_cell(const char* name, int make)
{
	for (uint32_t i = 0; i < gk_m2c_extras; i++)
		if (!strcmp(gk_m2c_extra[i].name, name)) return gk_m2c_extra[i].cell;
	if (!make) return 0u;
	const uint32_t cell = gk_m2c_extras < sizeof gk_m2c_extra / sizeof gk_m2c_extra[0] ? gk_kmalloc_common(4u) : 0u;
	if (!cell) { gk_logf("MIPS2C no cell for %s", name); return 0u; }
	*(uint32_t*)(gk_ee_base + cell) = 0u;
	gk_m2c_extra[gk_m2c_extras].name = name;
	gk_m2c_extra[gk_m2c_extras++].cell = cell;
	return cell;
}
uint32_t gk_m2c_symbol_cell(const char* name)
{
	if (!name) return 0u;
	const int si = gk_sym_index(name);
	return si >= 0 ? sym_cell_off(si) : gk_m2c_extra_cell(name, 1);
}
/* Bytes left below the ARM stack pointer on the game process stack it is
 * running on (GOAL processes, and the native code they call, run on their
 * 64 KiB stacks in game memory, which sit next to each other, so an overrun
 * writes into the neighbour's frames); 0xFFFFFFFF when not on one. */
uint32_t gk_m2c_stack_room(void)
{
	const uintptr_t sp = (uintptr_t)__builtin_frame_address(0);
	const uintptr_t base = (uintptr_t)gk_ee_base + GK_STACK_OFF;
	if (sp < base || sp >= base + (uintptr_t)GK_MAX_PROCS * GK_STACK_SIZE) return 0xFFFFFFFFu;
	return (uint32_t)((sp - base) % GK_STACK_SIZE);
}
extern int gk_m2c_init(void);
#if JAK_MIPS2C_FAST
extern int gk_m2c_fast;
#endif
extern const char* gk_m2c_name(int index);
#define GK_M2C_E(n) extern void gk_m2c_entry_##n(void);
GK_M2C_E(0) GK_M2C_E(1) GK_M2C_E(2) GK_M2C_E(3) GK_M2C_E(4) GK_M2C_E(5) GK_M2C_E(6) GK_M2C_E(7)
GK_M2C_E(8) GK_M2C_E(9) GK_M2C_E(10) GK_M2C_E(11) GK_M2C_E(12) GK_M2C_E(13) GK_M2C_E(14) GK_M2C_E(15)
GK_M2C_E(16) GK_M2C_E(17) GK_M2C_E(18) GK_M2C_E(19) GK_M2C_E(20) GK_M2C_E(21) GK_M2C_E(22) GK_M2C_E(23)
GK_M2C_E(24) GK_M2C_E(25) GK_M2C_E(26) GK_M2C_E(27) GK_M2C_E(28) GK_M2C_E(29) GK_M2C_E(30) GK_M2C_E(31)
GK_M2C_E(32) GK_M2C_E(33) GK_M2C_E(34) GK_M2C_E(35) GK_M2C_E(36) GK_M2C_E(37) GK_M2C_E(38) GK_M2C_E(39)
GK_M2C_E(40) GK_M2C_E(41) GK_M2C_E(42) GK_M2C_E(43) GK_M2C_E(44) GK_M2C_E(45) GK_M2C_E(46) GK_M2C_E(47)
GK_M2C_E(48) GK_M2C_E(49) GK_M2C_E(50) GK_M2C_E(51) GK_M2C_E(52) GK_M2C_E(53) GK_M2C_E(54) GK_M2C_E(55)
GK_M2C_E(56) GK_M2C_E(57) GK_M2C_E(58) GK_M2C_E(59) GK_M2C_E(60) GK_M2C_E(61) GK_M2C_E(62) GK_M2C_E(63)
#define GK_M2C_ENTRIES 64
static void (*const gk_m2c_entries[GK_M2C_ENTRIES])(void) = {
	gk_m2c_entry_0, gk_m2c_entry_1, gk_m2c_entry_2, gk_m2c_entry_3,
	gk_m2c_entry_4, gk_m2c_entry_5, gk_m2c_entry_6, gk_m2c_entry_7,
	gk_m2c_entry_8, gk_m2c_entry_9, gk_m2c_entry_10, gk_m2c_entry_11,
	gk_m2c_entry_12, gk_m2c_entry_13, gk_m2c_entry_14, gk_m2c_entry_15,
	gk_m2c_entry_16, gk_m2c_entry_17, gk_m2c_entry_18, gk_m2c_entry_19,
	gk_m2c_entry_20, gk_m2c_entry_21, gk_m2c_entry_22, gk_m2c_entry_23,
	gk_m2c_entry_24, gk_m2c_entry_25, gk_m2c_entry_26, gk_m2c_entry_27,
	gk_m2c_entry_28, gk_m2c_entry_29, gk_m2c_entry_30, gk_m2c_entry_31,
	gk_m2c_entry_32, gk_m2c_entry_33, gk_m2c_entry_34, gk_m2c_entry_35,
	gk_m2c_entry_36, gk_m2c_entry_37, gk_m2c_entry_38, gk_m2c_entry_39,
	gk_m2c_entry_40, gk_m2c_entry_41, gk_m2c_entry_42, gk_m2c_entry_43,
	gk_m2c_entry_44, gk_m2c_entry_45, gk_m2c_entry_46, gk_m2c_entry_47,
	gk_m2c_entry_48, gk_m2c_entry_49, gk_m2c_entry_50, gk_m2c_entry_51,
	gk_m2c_entry_52, gk_m2c_entry_53, gk_m2c_entry_54, gk_m2c_entry_55,
	gk_m2c_entry_56, gk_m2c_entry_57, gk_m2c_entry_58, gk_m2c_entry_59,
	gk_m2c_entry_60, gk_m2c_entry_61, gk_m2c_entry_62, gk_m2c_entry_63};
#ifndef JAK_MIPS2C_JOINT
#define JAK_MIPS2C_JOINT 0
#endif
#ifndef JAK_MIPS2C_TEXTURE
#define JAK_MIPS2C_TEXTURE 0
#endif
#ifndef JAK_MIPS2C_SKY
#define JAK_MIPS2C_SKY 0
#endif
#ifndef JAK_MIPS2C_SHADOW
#define JAK_MIPS2C_SHADOW 0
#endif
#ifndef JAK_MIPS2C_OCEAN
#define JAK_MIPS2C_OCEAN 0
#endif
#ifndef JAK_MIPS2C_RIPPLE
#define JAK_MIPS2C_RIPPLE 0
#endif
#ifndef JAK_MIPS2C_GENERIC
#define JAK_MIPS2C_GENERIC 0
#endif
/* Each group of the game's mips2c functions has its own switch:
 * JAK_MIPS2C the particle system, JAK_MIPS2C_JOINT the joint animation
 * (calc-animation-from-spr, cspace<-parented-transformq-joint!),
 * JAK_MIPS2C_TEXTURE adgif-shader<-texture-with-update! (what the art
 * login uses to point each shader at its texture), JAK_MIPS2C_SKY the sky
 * renderer's helpers (sky_tng.cpp) that render-sky-tng calls,
 * JAK_MIPS2C_SHADOW shadow-execute and shadow-xform-verts (shadow.cpp; its
 * other functions are its own helpers, with no symbols of their own),
 * JAK_MIPS2C_OCEAN the ocean's (ocean.cpp, ocean_vu0.cpp), JAK_MIPS2C_RIPPLE
 * the ripple helpers (ripple.cpp), JAK_MIPS2C_GENERIC mercneric and the
 * generic renderer's EE side (generic_merc.cpp, generic_effect.cpp). */
static int gk_m2c_enabled(const char* name)
{
	if (!strcmp(name, "calc-animation-from-spr") || !strcmp(name, "cspace<-parented-transformq-joint!"))
		return JAK_MIPS2C_JOINT;
	if (!strcmp(name, "adgif-shader<-texture-with-update!"))
		return JAK_MIPS2C_TEXTURE;
	static const char* const sky[] = {"init-sky-regs", "set-tex-offset", "draw-large-polygon",
	                                   "clip-polygon-against-positive-hyperplane",
	                                   "clip-polygon-against-negative-hyperplane",
	                                   "render-sky-quad", "render-sky-tri", "set-sky-vf27", "set-sky-vf23-value"};
	for (unsigned k = 0; k < sizeof sky / sizeof sky[0]; k++)
		if (!strcmp(name, sky[k])) return JAK_MIPS2C_SKY;
	if (!strncmp(name, "shadow-", 7)) return JAK_MIPS2C_SHADOW;
	if (!strncmp(name, "ocean-", 6) || !strcmp(name, "init-ocean-far-regs") || !strcmp(name, "render-ocean-quad") ||
	    !strcmp(name, "draw-large-polygon-ocean"))
		return JAK_MIPS2C_OCEAN;
	if (!strncmp(name, "ripple-", 7)) return JAK_MIPS2C_RIPPLE;
	if (!strncmp(name, "generic-", 8) || !strcmp(name, "mercneric-convert") || !strcmp(name, "high-speed-reject"))
		return JAK_MIPS2C_GENERIC;
	return 1;
}
static void gk_bind_mips2c(void)
{
#if JAK_MIPS2C_FAST
	gk_m2c_fast = 1; /* the library's own code for the particles' and the far sea's functions */
#endif
	const int n = gk_m2c_init();
	int bound = 0;
	if (n > GK_M2C_ENTRIES) gk_logf("MIPS2C %d functions, %d entry stubs: the rest stay stubs", n, GK_M2C_ENTRIES);
	for (int i = 0; i < n && i < GK_M2C_ENTRIES; i++)
	{
		const char* name = gk_m2c_name(i);
		if (name && !strncmp(name, "(method ", 8)) continue; /* gk_bind_mips2c_methods */
		if (name && !gk_m2c_enabled(name)) { gk_logf("MIPS2C %s left to its stub (switch off)", name); continue; }
		if (!name) continue;
		const int si = gk_sym_index(name);
		if (si < 0)
		{
			const uint32_t cell = gk_m2c_extra_cell(name, 1);
			if (!cell) continue;
			*(uint32_t*)(gk_ee_base + cell) = (uint32_t)(uintptr_t)gk_m2c_entries[i] - (uint32_t)(uintptr_t)gk_ee_base;
			bound++;
			continue;
		}
		if (*sym_cell(si) != 0u) { gk_logf("MIPS2C %s already bound, left as is", name); continue; }
		*sym_cell(si) = (uint32_t)(uintptr_t)gk_m2c_entries[i] - (uint32_t)(uintptr_t)gk_ee_base;
		bound++;
	}
	gk_logf("MIPS2C bound=%d of %d, %lu names beside the symbol table", bound, n, (unsigned long)gk_m2c_extras);
}
/* The ones that are methods, "(method 12 collide-mesh)", go into their type's
 * slot once the engine's types exist, where the port had nothing: whether
 * something stands on a moving mesh (12) or is pushed by one (11), and whether
 * spheres touch anything (collide-puss-work: may Jak stand up here). An empty
 * slot answers #f, which these callers read as a distance of almost 0. */
static void gk_bind_mips2c_methods(void)
{
	static const char* const want[] = {"(method 11 collide-mesh)", "(method 12 collide-mesh)", "(method 14 collide-mesh)",
	                                    "(method 15 collide-mesh)", "(method 9 collide-puss-work)", "(method 10 collide-puss-work)"};
	const uint32_t none = (uint32_t)(uintptr_t)bridge_unset_method - (uint32_t)(uintptr_t)gk_ee_base;
	int bound = 0;
	for (unsigned k = 0; k < sizeof want / sizeof want[0]; k++)
	{
		int at = -1;
		unsigned id = 0;
		char type[48] = "";
		for (int i = 0; at < 0 && i < GK_M2C_ENTRIES && gk_m2c_name(i); i++)
			if (!strcmp(gk_m2c_name(i), want[k])) at = i;
		if (at < 0 || sscanf(want[k], "(method %u %47[^)])", &id, type) != 2)
		{
			gk_logf("MIPS2C %s MISSING from the library: run tools/mips2c-gk/check.sh again", want[k]);
			continue;
		}
		const uint32_t t = gk_type_offset(type);
		if (!t || type_obj(t)->methods[id] != none)
		{
			gk_logf("MIPS2C %s %s", want[k], t ? "already there, left as is" : "has no type");
			continue;
		}
		gt_set_method(type, id, (void*)gk_m2c_entries[at]);
		bound++;
	}
	gk_logf("MIPS2C methods bound=%d of %d (standing on and pushed by moving meshes, spheres against anything)", bound,
	        (int)(sizeof want / sizeof want[0]));
}
#endif
/* A game function by name, whether or not the symbol table has the name. */
uint32_t gk_game_function(const char* name)
{
	uint32_t v = gk_sym_value(name);
#if defined(JAK_MIPS2C) && JAK_MIPS2C
	const uint32_t cell = v ? 0u : gk_m2c_extra_cell(name, 0);
	if (cell) v = *(uint32_t*)(gk_ee_base + cell);
#endif
	return v;
}

static void gk_bind_cstubs(void)
{
	/* Build 77: retail mode. *debug-segment* #f: no 2 x 16 MiB debug DMA
	 * buffers (they are 'debug-heap allocations on a PS2 dev kit) */
	{
		int ds = gk_sym_index("*debug-segment*");
		if (ds >= 0)
			*sym_cell(ds) = GK_SYMTAB_OFF;
	}
#if defined(JAK_MIPS2C) && JAK_MIPS2C
	gk_bind_mips2c();
#endif
	int gbound = 0;
	for (int i = 0; i < GK_GAPFN_COUNT; i++)
	{
		int si = gk_sym_index(gk_gapfn_names[i]);
		if (si >= 0 && *sym_cell(si) == 0u)
		{
			*sym_cell(si) = (uint32_t)(uintptr_t)gk_gapfn_fns[i] - (uint32_t)(uintptr_t)gk_ee_base;
			gbound++;
		}
	}
	gk_logf("GK GAP-FN stubs bound=%d of %d", gbound, GK_GAPFN_COUNT);
	int bound = 0;
	for (int i = 0; i < GK_CSTUB_N; i++)
	{
		int si = gk_sym_index(gk_cstub_names[i]);
		if (si >= 0 && *sym_cell(si) == 0u)
		{
			*sym_cell(si) = (uint32_t)(uintptr_t)gk_cstub_fns[i] - (uint32_t)(uintptr_t)gk_ee_base;
			bound++;
		}
	}
	gk_logf("GK C-STUBS bound=%d of %d", bound, GK_CSTUB_N);
}

#if defined(JAK_REAL_CLOCK) && JAK_REAL_CLOCK
#include "game_clock.h"
/* The game's timer-count and timer-reset, on the console's clock. */
static GameClock game_clock;
static uint64_t game_clock_told_at;
static uint32_t game_clock_frames, game_clock_sum, game_clock_most;
static uint32_t gk_timer_count(uint32_t bank)
{
	(void)bank; /* the game asks for timer 1 alone */
	return game_clock_count(&game_clock, svcGetSystemTick());
}
static uint32_t gk_timer_reset(uint32_t bank)
{
	(void)bank;
	const uint64_t now = svcGetSystemTick();
	/* what the frame counted for, as display-frame-start works it out */
	const uint32_t steps = game_clock_count(&game_clock, now) / 9765u + 1u;
	game_clock_reset(&game_clock, now);
	game_clock_sum += steps;
	if (steps > game_clock_most) game_clock_most = steps;
	game_clock_frames++;
	return 0;
}
/* Since the last call: the real time and what the game made of it. */
uint32_t gk_game_clock_since(uint32_t* real_ms, uint32_t* game_ms, uint32_t* most)
{
	const uint64_t now = svcGetSystemTick();
	const uint32_t frames = game_clock_frames;
	*real_ms = (uint32_t)((now - game_clock_told_at) / 268123ull);
	*game_ms = (uint32_t)((uint64_t)game_clock_sum * 100000ull / 5994ull);
	*most = game_clock_most;
	game_clock_told_at = now;
	game_clock_frames = game_clock_sum = game_clock_most = 0;
	return frames;
}
#endif

/* deactivate's method id: find it from the compiled process method */
void gk_threads_late(void)
{
#if defined(JAK_REAL_CLOCK) && JAK_REAL_CLOCK
	game_clock_told_at = svcGetSystemTick();
	game_clock_reset(&game_clock, game_clock_told_at);
	gk_set_sym_value("timer-count", (uint32_t)(uintptr_t)gk_timer_count - (uint32_t)(uintptr_t)gk_ee_base);
	gk_set_sym_value("timer-reset", (uint32_t)(uintptr_t)gk_timer_reset - (uint32_t)(uintptr_t)gk_ee_base);
	gk_logf("GAMECLOCK the game's timer runs on the console's clock");
#endif
	/* Kernel initialization has already installed its 'nothing' default.
	 * Bind the entity module's original cleanup before gameplay dispatch. */
	gk_set_sym_value("entity-deactivate-handler",
	    (uint32_t)(uintptr_t)gk_source_entity_deactivate_handler-(uint32_t)(uintptr_t)gk_ee_base);
	gk_logf("SOURCE original entity-deactivate-handler installed");

	/* the C kernel (klisten.cpp) starts *listener-function* as #f; 0 is
	 * true in GOAL, so kernel-dispatcher ran (reset-and-call ... 0). */
	{
		int li = gk_sym_index("*listener-function*");
		if (li >= 0 && *sym_cell(li) == 0u)
			*sym_cell(li) = GK_SYMTAB_OFF;
	}
	uint32_t fv = gk_func_value("(method deactivate process)");
	uint32_t t = gk_type_offset("process");
	if (fv && t)
		for (uint32_t id = 1; id < GK_TYPE_NMETHODS - 1u; id++)
			if (type_obj(t)->methods[id] == fv)
			{
				gt_deactivate_id = id;
				break;
			}
	gk_logf("GK threads deactivate-id=%lu", (unsigned long)gt_deactivate_id);
}

void gk_init(void)
{
    prepare_name_indexes();
	if (!gk_ee_base)
	{
#if defined(JAK_ARENA_HEAP) && JAK_ARENA_HEAP
		gk_ee_base = gk_ee_reserved;
#else
		gk_ee_base = (unsigned char*)memalign(4096, GK_EE_SIZE);
#endif
		if (!gk_ee_base)
		{
			gk_logf("GK init FAIL: EE block alloc (%lu bytes) from the app heap",
			        (unsigned long)GK_EE_SIZE);
			return;
		}
		gk_logf("GK init EE block %lu bytes at %p (app heap)",
		        (unsigned long)GK_EE_SIZE, (void*)gk_ee_base);
	}
#if defined(JAK_ARENA_HEAP) && JAK_ARENA_HEAP
	memset(gk_ee_base, 0, GK_ARENA_HOLE_OFF); /* the hole is the C heap's */
	memset(gk_ee_base + GK_ARENA_HOLE_END, 0, GK_EE_SIZE - GK_ARENA_HOLE_END);
#else
	memset(gk_ee_base, 0, GK_EE_SIZE);
#endif
	memset(procs, 0, sizeof(procs));
	cur_proc = NULL;
	stat_suspends = stat_throws = stat_exits = stat_catch_hits = 0;
	stat_switches = stat_recycles = 0;
	gk_heap_init(&common_heap, GK_COMMON_OFF, GK_COMMON_SIZE);
	global_heap.align16 = 1; /* Build 79 */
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
	/* Build 81: symbol names (symbol->string), and the type stamp for the
	 * symtab tail that DGO loads intern into (name= reads sym-4). */
	{
		uint32_t symt = gk_type_offset("symbol");
		for (uint32_t c = GK_SYMTAB_OFF; c + GK_SYM_SLOT <= GK_SYMTAB_END; c += GK_SYM_SLOT)
			*(uint32_t*)(gk_ee_base + c + 4u) = symt;
		symstr_cur = GK_SYMSTR_STR_OFF;
		gk_symstr_set(GK_SYMTAB_OFF, "#f");
		gk_symstr_set(GK_SYMTAB_OFF + GK_SYM_SLOT, "#t");
		for (int i = 0; i < GK_SYM_COUNT; i++)
			gk_symstr_set(sym_cell_off(i), gk_sym_names[i]);
		/* the symbols only static data names ('bea, 'village1-vis ...):
		   symbol->string reads them as well */
#if defined(JAK_ONE_SYMBOL) && JAK_ONE_SYMBOL
		for (int i = 0; i < gk_dyn_sym_count; i++)
			gk_symstr_set(gk_dyn_syms[i].cell, gk_dyn_syms[i].name);
#endif
		gk_logf("GK symstr names=%lu bytes=%lu delta=0x%lx overflow=%lu",
		        (unsigned long)(GK_SYM_COUNT + 2), (unsigned long)(symstr_cur - GK_SYMSTR_STR_OFF),
		        (unsigned long)GK_SYMSTR_DELTA, (unsigned long)symstr_overflow);
	}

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
	/* Build 77: GOAL thread primitives, then stubs for unbound C-kernel
	 * functions (top-level init forms call scf-get-volume and friends) */
	gk_threads_register();
	/* Build 79: the game's draw commands and texture uploads go to the
	 * GS model (gs_ps2.c) instead of C stubs */
	gk_set_sym_value("__mem-move", (uint32_t)(uintptr_t)gk_bridge_mem_move - base);
	gk_set_sym_value("__send-gfx-dma-chain", (uint32_t)(uintptr_t)bridge_send_gfx_dma_chain - base);
	gk_set_sym_value("__pc-texture-relocate", (uint32_t)(uintptr_t)bridge_pc_texture_relocate - base);
	gk_set_sym_value("put-draw-env", (uint32_t)(uintptr_t)bridge_put_draw_env - base);
	gk_set_sym_value("__pc-texture-upload-now", (uint32_t)(uintptr_t)bridge_pc_texture_upload_now - base);
	/* Build 84 attempt 3: the real blerc chain builder (a def-mips2c
	 * gap in the slice) pre-empts its gap stub -- bound here, before
	 * gk_bind_cstubs, which only fills cells still 0. */
	gk_set_sym_value("setup-blerc-chains-for-one-fragment", (uint32_t)(uintptr_t)gk_blerc_one_wrap - base);
	gk_bind_cstubs();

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
/* The static ARM slice initializes money's three state objects before
 * their eco-collectable parents. GOAL normally copies the linked parent
 * handlers and then installs money's own code callback. Redo just that
 * inheritance after the static top level, retaining the stock override. */
static int source_linked_state_handler(uint32_t fn)
{
	if(fn==GK_SYMTAB_OFF)return 1;
	if(!fn)return 0;
	const uint32_t addr=(uint32_t)(uintptr_t)gk_ee_base+fn;
	for(int i=0;i<GK_FUNC_COUNT;++i)
		if(gk_func_table[i]==addr)return 1;
	return 0;
}
#include "link-original-native-edge-work.inc"
#include "link-original-ledge-exit-inheritance.inc"
static void source_link_money_states(void)
{
	const uint32_t money=gk_type_offset("money");
	const uint32_t eco=gk_type_offset("eco-collectable");
	const uint32_t state=gk_type_offset("state");
	const unsigned ids[]={22,23,26};
	uint32_t copies[3][6], dst[3];
	if(!money||!eco||!state||!type_is_a(money,eco))return;
	for(unsigned i=0;i<3;++i)
	{
		const uint32_t src=type_obj(eco)->methods[ids[i]];
		dst[i]=type_obj(money)->methods[ids[i]];
		if(src==dst[i]||!source_actor_span(src,32)||
		   !source_actor_span(dst[i],32)||source_actor_word(src-4)!=state||
		   source_actor_word(dst[i]-4)!=state)goto reject;
		for(unsigned k=0;k<6;++k)
		{
			/* The exact money top level overrides state.code at +12. */
			const uint32_t f=source_actor_word((k==1?dst[i]:src)+8+4*k);
			if(!source_linked_state_handler(f))goto reject;
			copies[i][k]=f;
		}
	}
	for(unsigned i=0;i<3;++i)memcpy(gk_ee_base+dst[i]+8,copies[i],sizeof(copies[i]));
	gk_logf("SOURCE original money states linked after eco-collectable");
	return;
reject:
	gk_logf("SOURCE original money state inheritance failed validation");
}


/* The generated slice registers fuel-cell.wait/pickup before the parent's
 * pickup state exists (method 23). Replay GOAL's exact inheritance after link:
 * preserve the authored wait code/event and pickup code/trans/post/enter.
 * In particular, a missing parent's exit is GOAL #f, not an ARM code word. */
static void source_link_collectable_state_pair(const char *name, unsigned wait_overrides,
                                               unsigned pickup_overrides)
{
	const uint32_t subtype=gk_type_offset(name);
	const uint32_t eco=gk_type_offset("eco-collectable");
	const uint32_t state=gk_type_offset("state");
	const unsigned methods[]={22,23};
	const unsigned overrides[]={wait_overrides,pickup_overrides};
	const char *const names[]={"wait","pickup"};
	uint32_t hooks[2][6], child[2];
	if(!subtype||!eco||!state||!type_is_a(subtype,eco))goto reject;
	for(unsigned i=0;i<2;++i)
	{
		const int sid=gk_sym_index(names[i]);
		const uint32_t parent=type_obj(eco)->methods[methods[i]];
		child[i]=type_obj(subtype)->methods[methods[i]];
		if(sid<0||parent==child[i]||!source_actor_span(parent,32)||
		   !source_actor_span(child[i],32)||source_actor_word(parent-4)!=state||
		   source_actor_word(child[i]-4)!=state||
		   source_actor_word(parent)!=sym_cell_off(sid)||
		   source_actor_word(child[i])!=sym_cell_off(sid))goto reject;
		for(unsigned k=0;k<6;++k)
		{
			const uint32_t from=(overrides[i]&(1u<<k))?child[i]:parent;
			const uint32_t handler=source_actor_word(from+8+4*k);
			if(!source_linked_state_handler(handler))goto reject;
			hooks[i][k]=handler;
		}
	}
	for(unsigned i=0;i<2;++i)
		memcpy(gk_ee_base+child[i]+8,hooks[i],sizeof(hooks[i]));
	gk_logf("SOURCE original %s states linked after eco-collectable; pickup exit 0x%lx event 0x%lx",
	        name,(unsigned long)hooks[1][0],(unsigned long)hooks[1][5]);
	return;
reject:
	gk_logf("SOURCE original %s state inheritance failed validation",name);
}

static void source_link_fuel_cell_states(void)
{
	source_link_collectable_state_pair("fuel-cell",(1u<<1)|(1u<<5),
	                                  (1u<<1)|(1u<<2)|(1u<<3)|(1u<<4));
}

/* The slice also registers Scout Fly pickup before its eco-collectable
 * parent. Keep the earlier, genuine authored code, enter and event hooks. */
static void source_link_buzzer_states(void)
{
	source_link_collectable_state_pair("buzzer",1u<<1,(1u<<1)|(1u<<4)|(1u<<5));
}


/* Crate's special-contents-die explicitly takes die.trans. In the
 * linked ARM top level the former initializes before crate's die method 21
 * is installed. Resolve that one edge again when both authored states are
 * present, before a process can open any contents-bearing crate. */
static int source_link_crate_contents_transition(void)
{
    const uint32_t crate = gk_type_offset("crate");
    const uint32_t state = gk_type_offset("state");
    if (!crate || !state)
        return 0;
    const uint32_t die = type_obj(crate)->methods[21];
    const uint32_t contents = type_obj(crate)->methods[22];
    const int die_id = gk_sym_index("die");
    const int contents_id = gk_sym_index("special-contents-die");
    /* Some state names appear only in the static fixups, and already have
     * an interned symbol there rather than in the generated function table. */
    const uint32_t die_name = die_id >= 0 ? sym_cell_off(die_id) :
        gk_find_static_data_symbol("die");
    const uint32_t contents_name = contents_id >= 0 ? sym_cell_off(contents_id) :
        gk_find_static_data_symbol("special-contents-die");
    if (!die_name || !contents_name || die == contents ||
        !source_actor_span(die, 32) || !source_actor_span(contents, 32) ||
        source_actor_word(die - 4) != state ||
        source_actor_word(contents - 4) != state ||
        source_actor_word(die) != die_name ||
        source_actor_word(contents) != contents_name)
        return 0;
    /* Keep the child code and notification handler. The only inherited
     * callback is the explicit transition; it must be a linked function. */
    const uint32_t transition = source_actor_word(die + 16);
    const uint32_t enter_code = source_actor_word(contents + 12);
    const uint32_t event = source_actor_word(contents + 28);
    if (transition == GK_SYMTAB_OFF || enter_code == GK_SYMTAB_OFF ||
        event == GK_SYMTAB_OFF || !source_linked_state_handler(transition) ||
        !source_linked_state_handler(enter_code) ||
        !source_linked_state_handler(event))
        return 0;
    memcpy(gk_ee_base + contents + 16, &transition, sizeof transition);
    return 1;
}



/* The cumulative AOT top level installs projectile-blue.impact and
 * .dissipate before projectile installs the matching virtual states.
 * Both original overrides specify only :code. Repeat inherit-state
 * after the parents exist, keeping the two original blue code callbacks.
 * This leaves live particles, shapes and door timing entirely stock. */
static int source_link_blue_projectile_states(void)
{
    const uint32_t blue = gk_type_offset("projectile-blue");
    const uint32_t projectile = gk_type_offset("projectile");
    const uint32_t state = gk_type_offset("state");
    const unsigned methods[] = {21, 22};
    const char *const names[] = {"projectile-dissipate", "projectile-impact"};
    uint32_t dst[2], hooks[2][6];
    if (!blue || !projectile || !state || !type_is_a(blue, projectile))
        return 0;
    for (unsigned i = 0; i < 2; ++i) {
        const unsigned method = methods[i];
        const uint32_t parent = type_obj(projectile)->methods[method];
        dst[i] = type_obj(blue)->methods[method];
        const int name_id = gk_sym_index(names[i]);
        const uint32_t name = name_id >= 0 ? sym_cell_off(name_id) :
            gk_find_static_data_symbol(names[i]);
        if (!name || parent == dst[i] ||
            !source_actor_span(parent - 4, 36) || !source_actor_span(dst[i] - 4, 36) ||
            source_actor_word(parent - 4) != state || source_actor_word(dst[i] - 4) != state ||
            source_actor_word(parent) != name || source_actor_word(dst[i]) != name)
            return 0;
        for (unsigned k = 0; k < 6; ++k) {
            /* GOAL state +12 = code; +24 is enter, which was unlinked. */
            const uint32_t from = k == 1 ? dst[i] : parent;
            const uint32_t fn = source_actor_word(from + 8 + 4*k);
            if (!source_linked_state_handler(fn) || (k == 1 && fn == GK_SYMTAB_OFF))
                return 0;
            hooks[i][k] = fn;
        }
    }
    /* Validate both states before changing either one. */
    for (unsigned i = 0; i < 2; ++i)
        memcpy(gk_ee_base + dst[i] + 8, hooks[i], sizeof hooks[i]);
    return 1;
}

#if !JAK_LEVEL_ACTORS
#include "link-stock-training-water-parent-states.inc"
#endif

/* The compiled slice holds the game's files in load order, but the forms that
 * first failed to compile stand at its end. A state that ran before the one it
 * takes handlers from (its parent type's, or one it names) read nothing, and
 * stayed without them: no way to jump out of the water, nothing leaving a
 * water surface, no reminder box camera. Take those handlers again, now that every
 * state exists. The list comes from the game's source and the slice's own
 * order; tools/state-order/check.py makes it. */
struct source_late_link
{
	const char *type, *state;        /* type 0: the state is a global */
	int handler;                     /* exit code trans post enter event */
	const char *from_type, *from_state;
	int from_handler;
};
#include "link-late-parent-states.inc"

static uint32_t source_find_state(const char *type, const char *name)
{
	const uint32_t state = gk_type_offset("state");
	const int id = gk_sym_index(name);
	const uint32_t cell = id >= 0 ? sym_cell_off(id) : gk_find_static_data_symbol(name);
	if (!state || !cell)
		return 0;
	if (!type)
	{
		const uint32_t s = gk_sym_value(name);
		return source_actor_span(s, 32) && source_actor_word(s - 4) == state &&
		       source_actor_word(s) == cell ? s : 0;
	}
	const uint32_t t = gk_type_offset(type);
	if (!t)
		return 0;
	for (uint32_t m = 9; m < GK_TYPE_NMETHODS - 1u; ++m)
	{
		const uint32_t s = type_obj(t)->methods[m];
		if (source_actor_span(s, 32) && source_actor_word(s - 4) == state &&
		    source_actor_word(s) == cell)
			return s;
	}
	return 0;
}

/* Blue eco pulls Orbs, eco and crates to Jak through a handle in their target
 * field. notice-blue gets that handle as an argument, a call carries only its
 * lower word (tools/opengoal/armv6-goalc-target.patch), and without the
 * process id the game finds no one to fly to. Put the id back right after the
 * game's own handler: enter for the collectables, which store it there, and
 * trans for crates, whose code stores it before its first suspend. */
extern void gk_notice_blue_enter(void);
static uint32_t source_notice_eco, source_notice_crate;

uint32_t gk_source_target_stock_handler(uint32_t self)
{
	return type_is_a(source_actor_word(self - 4u), gk_type_offset("crate")) ?
	       source_notice_crate : source_notice_eco;
}

void gk_source_keep_target(uint32_t self)
{
	if (!source_actor_span(self, 356u))
		return;
	/* offsets of (-> crate target) and (-> eco-collectable target) */
	const uint32_t at = self + (type_is_a(source_actor_word(self - 4u), gk_type_offset("crate")) ? 236u : 348u);
	const uint32_t slot = source_actor_word(at);
	if (source_actor_word(at + 4u))
		return;
	const uint32_t pid = gk_source_handle_pid(slot);
	if (!pid)
		return;
	memcpy(gk_ee_base + at + 4u, &pid, sizeof pid);
	static unsigned told;
	if (told < 8u)
	{
		++told;
		gk_logf("SOURCE blue eco pulls %s aid=%lu",
		        gk_type_name_any(source_actor_word(self - 4u)),
		        (unsigned long)source_actor_word(source_actor_word(self + 48u) + 44u));
	}
}

static void source_link_notice_blue(void)
{
	const uint32_t mine = (uint32_t)(uintptr_t)gk_notice_blue_enter - (uint32_t)(uintptr_t)gk_ee_base;
	const uint32_t eco = source_find_state("eco-collectable", "notice-blue");
	const uint32_t money = source_find_state("money", "notice-blue");
	const uint32_t crate = source_find_state("crate", "notice-blue");
	if (!eco || !money || !crate ||
	    !source_linked_state_handler(source_actor_word(eco + 24u)) ||
	    source_actor_word(eco + 24u) != source_actor_word(money + 24u) ||
	    !source_linked_state_handler(source_actor_word(crate + 16u)) ||
	    source_actor_word(eco + 24u) == GK_SYMTAB_OFF || source_actor_word(crate + 16u) == GK_SYMTAB_OFF)
	{
		gk_logf("SOURCE blue eco pull not linked: eco 0x%lx money 0x%lx crate 0x%lx",
		        (unsigned long)eco, (unsigned long)money, (unsigned long)crate);
		return;
	}
	source_notice_eco = source_actor_word(eco + 24u);
	source_notice_crate = source_actor_word(crate + 16u);
	memcpy(gk_ee_base + eco + 24u, &mine, sizeof mine);
	memcpy(gk_ee_base + money + 24u, &mine, sizeof mine);
	memcpy(gk_ee_base + crate + 16u, &mine, sizeof mine);
	gk_logf("SOURCE blue eco pull linked: Orbs, eco and crates keep who pulls them");
}

static void source_link_late_parent_states(void)
{
	unsigned changed = 0, same = 0, bad = 0;
	const unsigned count = sizeof(source_late_links) / sizeof(source_late_links[0]);
	for (unsigned i = 0; i < count; ++i)
	{
		const struct source_late_link *l = &source_late_links[i];
		const uint32_t to = source_find_state(l->type, l->state);
		const uint32_t from = source_find_state(l->from_type, l->from_state);
		const uint32_t fn = from ? source_actor_word(from + 8u + 4u * l->from_handler) : 0;
		if (!to || !from || to == from || !source_linked_state_handler(fn))
		{
			++bad;
			gk_logf("SOURCE late state %s %s handler %d not linked: state 0x%lx from 0x%lx value 0x%lx",
			        l->type ? l->type : "-", l->state, l->handler,
			        (unsigned long)to, (unsigned long)from, (unsigned long)fn);
			continue;
		}
		const uint32_t at = to + 8u + 4u * l->handler;
		if (source_actor_word(at) == fn)
		{
			++same;
			continue;
		}
		memcpy(gk_ee_base + at, &fn, sizeof fn);
		++changed;
	}
	gk_logf("SOURCE late states: %u handlers linked, %u already right, %u not found, of %u",
	        changed, same, bad, count);
}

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
#if defined(JAK_MIPS2C) && JAK_MIPS2C
	gk_bind_mips2c_methods();
#endif
    if (source_link_blue_projectile_states())
        gk_logf("SOURCE original Blue projectile states linked after projectile");
    else
        gk_logf("SOURCE Blue projectile state inheritance failed validation");
    const uint32_t authored_iris = gk_func_value("training-iris::top-level");
    if (authored_iris)
        gk_call1((const void*)(gk_ee_base + authored_iris),
                 gk_ee_base, 0, GK_SYMTAB_OFF, 0);
	source_restore_original_edge_search();
	(void)source_link_original_ledge_exit_inheritance();
    const uint32_t authored_pond = gk_func_value("training-water::top-level");
    if (authored_pond) {
        gk_call1((const void*)(gk_ee_base + authored_pond),
                 gk_ee_base, 0, GK_SYMTAB_OFF, 0);
#if !JAK_LEVEL_ACTORS
        (void)source_link_training_water_parent_states();
#endif
        /* With the game's own actors drawn, the pond keeps the water-anim
         * states it inherits in the game, which pose and draw its surface;
         * source_link_late_parent_states completes them below. */
    }
	source_link_money_states();
	source_link_fuel_cell_states();
	source_link_buzzer_states();
	if(source_link_crate_contents_transition())
		gk_logf("SOURCE original special-contents-die linked to crate die transition");
	else
		gk_logf("SOURCE original special-contents-die transition failed validation");
	source_link_late_parent_states();
	source_link_notice_blue();
	gk_sound_banks_start();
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
