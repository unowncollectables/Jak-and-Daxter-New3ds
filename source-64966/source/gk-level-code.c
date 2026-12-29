/* See gk-level-code.h; the file format is described in
 * ../../tools/level-code/pack.py, which writes it. */
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef __3DS__
#include <3ds.h>
#else
#include <sys/mman.h>
#endif
#include "gklite.h"
#include "gk-level-code.h"

#define LC_VERSION 3u /* 3: rounded numbers kept (tools/opengoal/repair_lanes.py) */
/* The two kinds of file (make-level-code.sh): the engine code and the levels'
 * have to be compiled the same way, or a process's number or an object's
 * property is lost in half of the calls. A file of the other kind is refused. */
#if defined(JAK_WIDE_ARGS) && JAK_WIDE_ARGS
#define LC_WIDE 1u
#define LC_FILE "LEVELS-WIDE.GKM"
#else
#define LC_WIDE 0u
#define LC_FILE "LEVELS.GKM"
#endif
#define LC_USE_ONLY 0x8000u

typedef struct { char name[48]; uint32_t offset, size, body, types; } lc_entry;
typedef struct {
	char magic[4];
	uint32_t body, top, names, types, code, stat, tref, base, host, name_bytes;
} lc_record;
typedef struct { uint32_t name, parent, size; uint16_t heap_base, methods; } lc_type;

static FILE* lc_file;
static lc_entry* lc_dir;
static uint32_t lc_count;
static int lc_state; /* 0 not opened yet, 1 open, -1 missing or refused */

/* Level objects the slice already holds, whose functions the port's title,
 * opening and warp gate code looks up by name: the slice's stay. Only a type
 * the slice left out (sequenceA, which has no fields or methods of its own)
 * is taken from the file. */
static const char* const lc_in_slice[] = {
	"static-screen", "title-obs", "evilbro", "villagep-obs", "assistant", "sage",
	"fishermans-boat", "sequence-a-village1", "sidekick-human",
};

/* The level code's integer divisions call the compiler's own routines. */
extern int __aeabi_idiv(int, int);
extern unsigned __aeabi_uidiv(unsigned, unsigned);
extern void __aeabi_idivmod(void);
extern void __aeabi_uidivmod(void);

/* Two functions of the PS2's own kernel that only level code calls, so the
 * slice never named them. zero-func returns zero and nothing else (the
 * pelican's think slot). aybabtu is sceCdMmode under another name: it tells
 * the disc drive which kind of disc to expect after a cutscene has streamed,
 * answers 1, and has no drive to tell here. */
static uint32_t lc_zero_func(void) { return 0; }
static uint32_t lc_cd_media_mode(void) { return 1; }

static void lc_kernel_functions(void)
{
	static const struct { const char* name; uint32_t (*fn)(void); } own[] = {
		{ "zero-func", lc_zero_func }, { "aybabtu", lc_cd_media_mode },
	};
	for (unsigned i = 0; i < 2; i++)
	{
		const uint32_t cell = gk_dgo_symbol(own[i].name);
		if (cell && !*(uint32_t*)(gk_ee_base + cell))
			*(uint32_t*)(gk_ee_base + cell) =
				(uint32_t)(uintptr_t)own[i].fn - (uint32_t)(uintptr_t)gk_ee_base;
	}
}

static uint32_t lc_host(uint32_t i)
{
	switch (i)
	{
	case 0: return (uint32_t)(uintptr_t)&__aeabi_idiv;
	case 1: return (uint32_t)(uintptr_t)&__aeabi_idivmod;
	case 2: return (uint32_t)(uintptr_t)&__aeabi_uidiv;
	case 3: return (uint32_t)(uintptr_t)&__aeabi_uidivmod;
	}
	return 0;
}

static int lc_open(void)
{
	static const char* const paths[] = { "sdmc:/jak3ds/" LC_FILE, "jak3ds-gate/" LC_FILE };
	uint32_t head[4];
	if (lc_state) return lc_state > 0;
	lc_state = -1;
	for (unsigned i = 0; i < 2 && !lc_file; i++) lc_file = fopen(paths[i], "rb");
	if (!lc_file)
	{
		gk_logf("LEVELCODE REFUSED: " LC_FILE " is missing: the levels' own villagers, enemies and scenery cannot appear");
		return 0;
	}
	const int read = fread(head, 1, 16, lc_file) == 16 && !memcmp(head, "GKLC", 4) && head[1] == LC_VERSION;
	if (!read || head[3] != LC_WIDE || !head[2] || head[2] > 1024u || !(lc_dir = malloc(head[2] * sizeof(lc_entry))) ||
	    fread(lc_dir, sizeof(lc_entry), head[2], lc_file) != head[2])
	{
		if (read && head[3] != LC_WIDE)
			gk_logf("LEVELCODE REFUSED: " LC_FILE " was compiled %s the wide-argument repair and this build's "
			        "engine code %s it: put the matching file on the card", head[3] ? "with" : "without",
			        LC_WIDE ? "with" : "without");
		else
			gk_logf("LEVELCODE REFUSED: " LC_FILE " is not a whole version %u file: make it again with "
			        "tools/level-code/make-level-code.sh", LC_VERSION);
		free(lc_dir);
		lc_dir = NULL;
		fclose(lc_file);
		lc_file = NULL;
		return 0;
	}
	lc_count = head[2];
	for (uint32_t i = 0; i < lc_count; i++) lc_dir[i].name[47] = 0;
	lc_state = 1;
	lc_kernel_functions();
	gk_logf("LEVELCODE " LC_FILE " objects=%lu wide=%u", (unsigned long)lc_count, LC_WIDE);
	return 1;
}

/* Memory that code is written to, then run.
 *
 * The app heap (where the EE block lies) is mapped read-write and execute
 * never; svcControlMemory cannot change that. svcControlProcessMemory can, on
 * a real handle of this process (not the alias). The CIA's rsf grants it
 * (SystemCallAccess 112, with 84 and 39), and Luma3DS lets every process make
 * any call. All of the block a level heap can lie in is opened in one go: a
 * call per object would cut the heap's memory into dozens of small blocks. */
#define LC_SPAN_FROM GK_GLOBAL_OFF
#define LC_SPAN_TO   GK_LEVEL_CODE_OFF
_Static_assert(!(LC_SPAN_FROM & 0xfffu) && !(LC_SPAN_TO & 0xfffu), "whole pages");

static long lc_open_pages(void)
{
	const uint32_t from = (uint32_t)(uintptr_t)gk_ee_base + LC_SPAN_FROM, bytes = LC_SPAN_TO - LC_SPAN_FROM;
#ifdef __3DS__
	Handle self = 0;
	if (from & 0xfffu) return -1;
	Result rc = svcDuplicateHandle(&self, CUR_PROCESS_HANDLE);
	if (R_FAILED(rc)) return rc;
	rc = svcControlProcessMemory(self, from, 0, bytes, MEMOP_PROT, MEMPERM_READ | MEMPERM_WRITE | MEMPERM_EXECUTE);
	svcCloseHandle(self);
	return R_FAILED(rc) ? rc : 0;
#else
	return mprotect((void*)(uintptr_t)from, bytes, PROT_READ | PROT_WRITE | PROT_EXEC);
#endif
}

/* 1: the kernel says all of it may run; 0: it says not. The emulator does not
 * have svcControlProcessMemory and runs code from any page: -1. */
static int lc_pages_run(void)
{
#ifdef __3DS__
	s64 emulator = 0;
	if (R_SUCCEEDED(svcGetSystemInfo(&emulator, 0x20000, 0)) && emulator) return -1;
	uint32_t p = (uint32_t)(uintptr_t)gk_ee_base + LC_SPAN_FROM;
	const uint32_t end = (uint32_t)(uintptr_t)gk_ee_base + LC_SPAN_TO;
	while (p < end)
	{
		MemInfo info = { 0 };
		PageInfo page;
		if (R_FAILED(svcQueryMemory(&info, &page, p)) || !(info.perm & MEMPERM_EXECUTE) ||
		    info.base_addr + info.size <= p) return 0;
		p = info.base_addr + info.size;
	}
#endif
	return 1;
}

/* What was written as data becomes what the processor fetches: write the data
 * cache back to memory, then drop the whole instruction cache, which may still
 * hold the level that lay here before. The second call is Luma3DS's own
 * (svcInvalidateEntireInstructionCache, also in Azahar); it returns nothing. */
static long lc_sync(uint32_t at, uint32_t bytes)
{
#ifdef __3DS__
	const Result rc = svcFlushProcessDataCache(CUR_PROCESS_HANDLE, (uint32_t)(uintptr_t)(gk_ee_base + at), bytes);
	__asm__ volatile("svc 0x94" ::: "r0", "r1", "r2", "r3", "r12", "lr", "cc", "memory");
	return R_FAILED(rc) ? rc : 0;
#else
	__builtin___clear_cache((char*)gk_ee_base + at, (char*)gk_ee_base + at + bytes);
	return 0;
#endif
}

/* One line on the engine's vector functions, which level code calls through
 * their symbols: do they give the game's results, or those of the port's first
 * rewrites (tools/wide-args/game_math.py)? With the old ones a bone could get
 * a fourth number and the Jungle's snake was a million units long, and Jak,
 * once he leaned, stayed on his side. */
int gk_game_math(void)
{
	static float v[8] __attribute__((aligned(16)));
	const uint32_t at = (uint32_t)(uintptr_t)v - (uint32_t)(uintptr_t)gk_ee_base;
	static const char* const fn[] = {"vector+!", "vector+*!", "vector-cross!", "vector-normalize!", "quaternion*!"};
	uint32_t f[5];
	for (int i = 0; i < 5; i++)
		if (!(f[i] = gk_func_value(fn[i]))) { gk_logf("GAMEMATH no function %s", fn[i]); return 0; }
	int bad = 0;
	float two = 2.f;
	uint32_t twobits;
	memcpy(&twobits, &two, 4);
#define LC_CALL(i, ...) gk_callv(gk_ee_base + f[i], gk_ee_base, 0, GK_SYMTAB_OFF, (uint32_t[8]){__VA_ARGS__})
#define LC_SET(...) memcpy(v, (const float[8]){__VA_ARGS__}, sizeof v)
#define LC_IS(k, a, b, c, d) (v[k] == (a) && v[(k) + 1] == (b) && v[(k) + 2] == (c) && v[(k) + 3] == (d))
	LC_SET(1, 2, 3, 5, 10, 20, 30, 7);
	LC_CALL(0, at, at, at + 16);
	if (!LC_IS(0, 11, 22, 33, 1)) bad |= 1;
	LC_SET(1, 2, 3, 5, 10, 20, 30, 7);
	LC_CALL(1, at, at, at + 16, twobits);
	if (!LC_IS(0, 21, 42, 63, 1)) bad |= 2;
	LC_SET(1, 2, 3, 5, 4, 5, 7, 9); /* the result over the first, then over the second */
	LC_CALL(2, at, at, at + 16);
	if (!LC_IS(0, -1, 5, -3, 0)) bad |= 4;
	LC_SET(1, 2, 3, 5, 4, 5, 7, 9);
	LC_CALL(2, at + 16, at, at + 16);
	if (!LC_IS(4, -1, 5, -3, 0)) bad |= 4;
	LC_SET(0, 4, 0, 5);
	LC_CALL(3, at, twobits);
	if (!LC_IS(0, 0, 2, 0, 5)) bad |= 8;
	LC_SET(1, 2, 3, 4, 5, 6, 7, 8); /* the second over itself, as rotate-toward-orientation! has it */
	LC_CALL(4, at + 16, at, at + 16);
	if (!LC_IS(4, 24, 48, 48, -6)) bad |= 16;
#undef LC_IS
#undef LC_SET
#undef LC_CALL
	gk_logf("GAMEMATH vector functions: %s (add %s, add scaled %s, cross %s, normalize %s, two turns %s)",
	        bad ? "THE PORT'S OLD REWRITES, make gkslice-wide.s again" : "the game's results", bad & 1 ? "old" : "ok",
	        bad & 2 ? "old" : "ok", bad & 4 ? "old" : "ok", bad & 8 ? "old" : "ok", bad & 16 ? "old" : "ok");
	return !bad;
}

/* Once, before the first level's code: open the pages, ask the kernel whether
 * they may run, then run a two-word function here and rewrite it in place a
 * few times. A stale answer means the caches are not kept in step, and level
 * code would run whatever the last level left. `at` is where the first object
 * is about to go. */
static int lc_ready(uint32_t at)
{
	static int ready; /* 0 not tried, 1 yes, -1 no */
	if (ready) return ready > 0;
	ready = -1;
	const long rc = lc_open_pages();
	const int runs = lc_pages_run();
	if (!runs || (rc && runs > 0))
	{
		gk_logf("LEVELCODE REFUSED: the system does not let loaded code run (rc=0x%lx, executable=%d)",
		        (unsigned long)rc, runs);
		return 0;
	}
	volatile uint32_t* w = (volatile uint32_t*)(gk_ee_base + at);
	for (uint32_t i = 1; i <= 8u; i++)
	{
		w[0] = 0xe3a00000u | i; /* mov r0, #i */
		w[1] = 0xe12fff1eu;     /* bx lr */
		const long flush = lc_sync(at, 8);
		const uint32_t got = ((uint32_t(*)(void))(uintptr_t)(gk_ee_base + at))();
		if (flush || got != i)
		{
			gk_logf("LEVELCODE REFUSED: rewritten code runs stale (wrote %lu, ran %lu, flush=0x%lx)",
			        (unsigned long)i, (unsigned long)got, (unsigned long)flush);
			return 0;
		}
	}
	gk_logf("LEVELCODE loaded code runs: rc=0x%lx executable=%s, rewritten 8 times", (unsigned long)rc,
	        runs > 0 ? "yes" : "emulator");
	ready = 1;
	gk_game_math();
	return 1;
}

/* With JAK_ARENA_HEAP the code goes to its own room (gklite.h), one part for
 * each of the game's two level heaps, told apart by where the heap ends. A
 * part starts over when its heap starts a new level: another DGO, or the
 * heap's end of data below where it was. */
#if defined(GK_LEVEL_CODE_REGION_OFF)
#define LC_OWN_ROOM 1
typedef struct { uint32_t heap_end, last_current, used; char dgo[32]; } lc_slot;
static lc_slot lc_slots[2];
static char lc_dgo_now[32];
void gk_level_code_dgo(const char* dgo) { snprintf(lc_dgo_now, sizeof lc_dgo_now, "%s", dgo ? dgo : ""); }
static lc_slot* lc_slot_for(uint32_t heap_end, uint32_t current)
{
	lc_slot* s = NULL;
	for (unsigned i = 0; i < 2 && !s; i++) if (lc_slots[i].heap_end == heap_end) s = &lc_slots[i];
	for (unsigned i = 0; i < 2 && !s; i++) if (!lc_slots[i].heap_end) { s = &lc_slots[i]; s->heap_end = heap_end; s->dgo[0] = 1; }
	if (!s)
	{
		gk_logf("LEVELCODE: a third level heap (ending at 0x%lx); the game has two", (unsigned long)heap_end);
		return NULL;
	}
	if (strcmp(s->dgo, lc_dgo_now) || current < s->last_current)
	{
		s->used = 0;
		snprintf(s->dgo, sizeof s->dgo, "%s", lc_dgo_now);
	}
	s->last_current = current;
	return s;
}
#else
#define LC_OWN_ROOM 0
void gk_level_code_dgo(const char* dgo) { (void)dgo; }
#endif

/* Run 12's New Game: Sandover's evil plant read two engine symbols as 0 while
 * the symbols held their functions just before. Either they were emptied
 * inside a frame, or this copy of its code reads other cells because its
 * words changed. Each placed file's code (its words up to its top level) is
 * kept as linked; the first word that differs is logged with what changed it
 * and when, and so is any file read that lands on placed code. It only looks. */
#define LC_WATCH_MAX 96u
static struct { char name[40]; uint32_t at, bytes; uint32_t* copy; } lc_watch[LC_WATCH_MAX];
static unsigned lc_watch_n, lc_watch_told;
static void lc_watch_drop(unsigned i)
{
	free(lc_watch[i].copy);
	lc_watch[i] = lc_watch[--lc_watch_n];
}
static void lc_watch_add(const char* name, uint32_t at, uint32_t bytes)
{
#if !JAK_LEVEL_CODE_WATCH
	(void)0;
	return;
#endif
	for (unsigned i = 0; i < lc_watch_n;) /* a level's code that is gone: its heap holds a new level */
		if (at < lc_watch[i].at + lc_watch[i].bytes && lc_watch[i].at < at + bytes) lc_watch_drop(i); else i++;
	if (lc_watch_n == LC_WATCH_MAX || !bytes) return;
	uint32_t* copy = malloc(bytes);
	if (!copy) return;
	memcpy(copy, gk_ee_base + at, bytes);
	snprintf(lc_watch[lc_watch_n].name, sizeof lc_watch[0].name, "%s", name);
	lc_watch[lc_watch_n].at = at;
	lc_watch[lc_watch_n].bytes = bytes;
	lc_watch[lc_watch_n++].copy = copy;
}
void gk_level_code_watch(const char* last, const char* when)
{
#if !JAK_LEVEL_CODE_WATCH
	(void)0;
	return;
#endif
	for (unsigned i = 0; i < lc_watch_n;)
	{
		const uint32_t* w = (const uint32_t*)(gk_ee_base + lc_watch[i].at);
		const uint32_t n = lc_watch[i].bytes / 4u;
		uint32_t first = n, last_word = 0, changed = 0;
		if (memcmp(w, lc_watch[i].copy, lc_watch[i].bytes))
			for (uint32_t k = 0; k < n; k++)
				if (w[k] != lc_watch[i].copy[k]) { if (first == n) first = k; last_word = k; changed++; }
		if (first == n) { i++; continue; }
		if (lc_watch_told++ < 16)
			gk_logf("LEVELCODE %s's code changed: %lu words from +0x%lx to +0x%lx (0x%lx..0x%lx), first 0x%08lx -> 0x%08lx, "
			        "after %s, by %s", lc_watch[i].name, (unsigned long)changed, (unsigned long)(first * 4u),
			        (unsigned long)(last_word * 4u), (unsigned long)(lc_watch[i].at + first * 4u),
			        (unsigned long)(lc_watch[i].at + last_word * 4u), (unsigned long)lc_watch[i].copy[first],
			        (unsigned long)w[first], last, when);
		lc_watch_drop(i);
	}
}
void gk_level_code_landing(uint32_t at, uint32_t bytes, const char* what)
{
#if !JAK_LEVEL_CODE_WATCH
	(void)0;
	return;
#endif
	for (unsigned i = 0; i < lc_watch_n;)
	{
		if (at < lc_watch[i].at + lc_watch[i].bytes && lc_watch[i].at < at + bytes)
		{
			if (lc_watch_told++ < 16)
				gk_logf("LEVELCODE %s's code (0x%lx..0x%lx) lies under %s at 0x%lx..0x%lx", lc_watch[i].name,
				        (unsigned long)lc_watch[i].at, (unsigned long)(lc_watch[i].at + lc_watch[i].bytes),
				        what, (unsigned long)at, (unsigned long)(at + bytes));
			lc_watch_drop(i);
		}
		else i++;
	}
}

int gk_level_code_link(const char* name, uint32_t* current, uint32_t ceiling)
{
	int held = 0;
	for (unsigned i = 0; i < sizeof lc_in_slice / sizeof lc_in_slice[0]; i++)
		if (!strcmp(name, lc_in_slice[i])) held = 1;
	if (!lc_open()) return 0;
	const lc_entry* e = NULL;
	for (uint32_t i = 0; i < lc_count && !e; i++)
		if (!strcmp(lc_dir[i].name, name)) e = &lc_dir[i];
	if (!e)
	{
		gk_logf("LEVELCODE %s: not in LEVELS.GKM", name);
		return 0;
	}
	const char* why = "read";
	uint32_t* cells = NULL;
	uint8_t* buf = malloc(e->size);
	if (!buf) { why = "memory"; goto fail; }
	if (fseek(lc_file, (long)e->offset, SEEK_SET) || fread(buf, 1, e->size, lc_file) != e->size) goto fail;
	{
		const lc_record* h = (const lc_record*)buf;
		why = "record";
		if (e->size < sizeof *h || memcmp(h->magic, "GKLM", 4) || (h->body & 15u) || (h->name_bytes & 3u) ||
		    h->names > 4096u || h->top >= h->body / 4u) goto fail;
		{
			const uint64_t need = sizeof *h + (uint64_t)h->body + h->name_bytes + (uint64_t)h->types * sizeof(lc_type) +
			                      4ull * ((uint64_t)h->code + h->stat + h->tref + h->host + h->base);
			if (need != e->size) goto fail;
		}
		const uint8_t* body = buf + sizeof *h;
		const char* names = (const char*)body + h->body;
		const lc_type* types = (const lc_type*)(names + h->name_bytes);
		const uint32_t* row = (const uint32_t*)(types + h->types);

		/* the PS2 linker aligns code objects to 16; functions and static
		 * basics count on it */
#if LC_OWN_ROOM
		lc_slot* const slot = lc_slot_for(ceiling, *current);
		why = "its level's code room";
		if (!slot) goto fail;
		const uint32_t room = GK_LEVEL_CODE_REGION_OFF + (uint32_t)(slot - lc_slots) * GK_LEVEL_CODE_SLOT;
		const uint32_t at = (room + slot->used + 15u) & ~15u;
		if (!held && at + h->body > room + GK_LEVEL_CODE_SLOT)
		{
			gk_logf("LEVELCODE %s does not fit its level's code room: %lu bytes used of %lu, it needs %lu", name,
			        (unsigned long)slot->used, (unsigned long)GK_LEVEL_CODE_SLOT, (unsigned long)h->body);
			goto fail;
		}
#else
		const uint32_t at = (*current + 15u) & ~15u;
		why = "level heap";
		if (!held && (at < *current || at + h->body > ceiling || at + h->body > GK_EE_SIZE)) goto fail;
#endif
		why = "permission to run loaded code";
		if (!held && (at < LC_SPAN_FROM || at + h->body > LC_SPAN_TO || !lc_ready(at))) goto fail;

		/* names[] -> symbol, and -> type for the ones used as one */
		why = "symbols";
		if (!(cells = calloc(h->names, 2u * sizeof *cells))) goto fail;
		uint32_t* tcells = cells + h->names;
		const char* p = names;
		const char** text = malloc(h->names * sizeof *text);
		if (!text) goto fail;
		for (uint32_t i = 0; i < h->names; i++)
		{
			text[i] = p;
			p += strlen(p) + 1u;
			if (p > names + h->name_bytes || !(cells[i] = gk_dgo_symbol(text[i]))) { free(text); goto fail; }
		}
		uint32_t* w = (uint32_t*)(gk_ee_base + at);

		/* types before the words that point at them; a parent defined in
		 * this file comes before its children */
		why = "types";
		uint32_t made = 0;
		for (uint32_t i = 0; i < h->types; i++)
		{
			const uint32_t t = gk_dgo_type(text[types[i].name]);
			const uint32_t up = gk_dgo_type(text[types[i].parent]);
			if (!t || !up) { free(text); goto fail; }
			if (((types[i].methods & LC_USE_ONLY) || held) && gk_type_is_defined(t)) continue;
			if (!gk_type_is_defined(up))
				gk_logf("LEVELCODE %s: type %s before its parent %s", name, text[types[i].name], text[types[i].parent]);
			gk_type_define(t, up, types[i].size, types[i].heap_base);
			made++;
		}
		if (held)
		{
			gk_logf("LEVELCODE %s: the slice's own copy, types added=%lu", name, (unsigned long)made);
			free(text);
			free(cells);
			free(buf);
			return 0;
		}
		/* every fix-up inside the body, naming a name the file has */
		why = "fix-ups";
		{
			const uint32_t words = h->body / 4u, n = h->code + h->stat + h->tref + h->host;
			for (uint32_t i = 0; i < n; i++)
			{
				const uint32_t k = row[i] & 4095u;
				if ((row[i] >> 12) >= words || (i < h->code + h->stat + h->tref ? k >= h->names : !lc_host(k)))
				{ free(text); goto fail; }
			}
			for (uint32_t i = 0; i < h->base; i++)
				if (row[n + i] >= words) { free(text); goto fail; }
		}
		memcpy(w, body, h->body);
		for (uint32_t i = 0; i < h->code; i++, row++) w[*row >> 12] = cells[*row & 4095u] - GK_SYMTAB_OFF;
		for (uint32_t i = 0; i < h->stat; i++, row++) w[*row >> 12] = cells[*row & 4095u];
		for (uint32_t i = 0; i < h->tref; i++, row++)
		{
			const uint32_t k = *row & 4095u;
			if (!tcells[k]) tcells[k] = gk_dgo_type(text[k]);
			if (!tcells[k]) { free(text); goto fail; }
			w[*row >> 12] = tcells[k];
		}
		free(text);
		for (uint32_t i = 0; i < h->host; i++, row++) w[*row >> 12] = lc_host(*row & 4095u);
		for (uint32_t i = 0; i < h->base; i++, row++) w[*row] += at;
		const uint32_t body_bytes = h->body, top = at + 4u * h->top;
		why = "writing back the caches";
		if (lc_sync(at, body_bytes)) goto fail;
		free(cells);
		free(buf);
#if LC_OWN_ROOM
		slot->used = at + body_bytes - room; /* the level heap keeps its room for the game's data */
#else
		*current = at + body_bytes;
#endif
		{
			char when[64];
			snprintf(when, sizeof when, "linking level code %s", name);
			gk_engine_symbols_watch(when);
			gk_call1((const void*)(gk_ee_base + top), gk_ee_base, 0, GK_SYMTAB_OFF, 0);
			snprintf(when, sizeof when, "level code %s's top level", name);
			gk_engine_symbols_watch(when);
			lc_watch_add(name, at, top - at); /* its code, up to its top level */
			/* the two symbol offsets the evil plant's idle code loads (runs 10 to 12) */
			if (!strcmp(name, "village-obs") && body_bytes > 0x16b8u)
				gk_logf("LEVELCODE village-obs words +0x16a4=0x%lx +0x16b4=0x%lx (symbol offsets of num-func-seek! "
				        "and joint-control-channel-group-eval! are 0x%lx and 0x%lx)",
				        (unsigned long)w[0x16a4u / 4u], (unsigned long)w[0x16b4u / 4u],
				        (unsigned long)(gk_dgo_symbol("num-func-seek!") - GK_SYMTAB_OFF),
				        (unsigned long)(gk_dgo_symbol("joint-control-channel-group-eval!") - GK_SYMTAB_OFF));
		}
		gk_logf("LEVELCODE %s place=0x%lx bytes=%lu types=%lu ran", name, (unsigned long)at,
		        (unsigned long)body_bytes, (unsigned long)made);
		return 1;
	}
fail:
	gk_logf("LEVELCODE %s FAILED at %s: its actors cannot appear", name, why);
	free(cells);
	free(buf);
	return -1;
}
#endif
