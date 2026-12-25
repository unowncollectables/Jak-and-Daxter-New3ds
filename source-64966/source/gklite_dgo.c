/* gklite_dgo.c -- DGO load + link for gk-lite (Build 69).
 * See gklite_dgo.h for the design summary. The link-table
 * processors are translations of the upstream kernel linker
 * (game/kernel/jak1/klink.cpp: jak1_work_v2's OFFSETS and
 * GOAL-object states, and common/klink.cpp's c_symlink2), with
 * upstream's intern calls replaced by gk-lite's manifest tables
 * plus the runtime intern tables below, and upstream's asserts
 * replaced by counted misses -- on device, a bad link word must
 * mark the object PARTIAL, never abort the boot.
 *
 * Execution policy: no top-level segment of any retail object is
 * ever executed here. V4/V2 objects are data (their "link and
 * exec" on the retail kernel runs a relocation method, not user
 * code; that call is deferred -- see the report). V3 objects are
 * MIPS code: placed, counted, never run.
 */
#include "gklite_dgo.h"
#include "gk-native-options.h"
#include "gk-cinema-voice.h"
#include "gk-native-gameplay-audio.h"
#if JAK_SFX
#include "gk-native-sfx.h"
#endif
#if JAK_MUSIC
#include "gk-native-music.h"
#endif
#include "gkmanifest.h" /* GK_SYM_COUNT / GK_TYPE_COUNT (as gklite.c) */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <errno.h>
#include <3ds.h>

/* ---------------------------------------------------------------- */
/* EE accessors (all addressing is EE offsets, as everywhere here)  */

static uint32_t training_platform_art;
static uint32_t ee_rd32(uint32_t off)
{
	return *(const uint32_t*)(gk_ee_base + off);
}

static void ee_wr32(uint32_t off, uint32_t v)
{
	*(uint32_t*)(gk_ee_base + off) = v;
}

/* ---------------------------------------------------------------- */
/* Runtime intern tables. gk-lite's symbol and type tables are
 * manifest-fixed, but a DGO load legitimately names symbols and
 * types the GAME image never interned: the loaded objects' own
 * login names (title-vis, village1-vis), level-local content
 * names, and types defined by gap/deferred GAME objects
 * (joint-anim-compressed, texture, collide-frag-mesh -- measured
 * in the census). Upstream interns both at link time; here,
 * symbols take spare value cells in the symtab region's tail
 * (slots GK_SYM_COUNT+GK_SYM_RESERVED .. 5631 -- the region runs
 * to GK_STATIC_OFF) and types take spare objects in the type
 * region (GK_TYPE_COUNT .. 743). Interned types are stubs: a
 * type object with zeroed methods. Data can reference them;
 * behaviour arrives when the defining code is ARM-compiled. */

#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
#include "gk-level-code.h"
#define DGO_MAX_INTERN_SYMS ((GK_SYM2_END - GK_SYM2_OFF) / GK_SYM_SLOT)
#define DGO_MAX_INTERN_TYPES (GK_TYPE_REGION / GK_TYPE_OBJSZ - GK_TYPE_COUNT)
#else
#define DGO_MAX_INTERN_SYMS 512
#define DGO_MAX_INTERN_TYPES 192
#endif

_Static_assert(GK_STATIC_OFF+GK_STATIC_REGION<=GK_TYPE_OFF,"static/type overlap");
#if !(defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE)
_Static_assert(GK_TYPE_OFF+GK_TYPE_REGION<=GK_COMMON_OFF,"type/shared heap overlap");
#endif
_Static_assert(GK_COMMON_OFF+GK_COMMON_SIZE<=GK_SYMSTR_STR_OFF,"shared heap/name overlap");
_Static_assert(GK_SYMSTR_STR_OFF<GK_SYMSTR_STR_END,"missing name storage");
_Static_assert(GK_SYMSTR_STR_END<GK_POOL_OFF,"name/pool overlap");
_Static_assert(GK_TYPE_COUNT+DGO_MAX_INTERN_TYPES<=GK_TYPE_REGION/GK_TYPE_OBJSZ,
               "the entire dynamic intern table must fit in its native arena");

#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
#if !(defined(JAK_ONE_SYMBOL) && JAK_ONE_SYMBOL)
#error "JAK_LEVEL_CODE needs JAK_ONE_SYMBOL: level code and level data must name the same symbols"
#endif
#if !(defined(JAK_LEVEL_ACTORS) && JAK_LEVEL_ACTORS)
#error "JAK_LEVEL_CODE needs JAK_LEVEL_ACTORS: the levels give birth to their actors through it"
#endif
/* Found by name through a hash (a level's code names a few hundred); the
 * name itself is the symbol's own GOAL string. */
#define DGO_SYM_HASH 16384u
static uint32_t intern_cells[DGO_MAX_INTERN_SYMS];
static uint16_t intern_hash[DGO_SYM_HASH];
static uint32_t intern_sym2_next = GK_SYM2_OFF;
static int intern_for_code; /* level code's names go to the second table */
static const char* intern_cell_name(uint32_t cell)
{
	return (const char*)(gk_ee_base + ee_rd32(cell + GK_SYMSTR_DELTA) + GK_STR_CHARS);
}
/* the name's place in the hash: its entry, or the empty slot it would take */
static uint32_t intern_find(const char* name)
{
	uint32_t h = 2166136261u;
	for (const char* c = name; *c; c++) h = (h ^ (unsigned char)*c) * 16777619u;
	h &= DGO_SYM_HASH - 1u;
	while (intern_hash[h] && strcmp(intern_cell_name(intern_cells[intern_hash[h] - 1u]), name))
		h = (h + 1u) & (DGO_SYM_HASH - 1u);
	return h;
}
#else
static struct { char name[128]; uint32_t cell_off; } intern_syms[DGO_MAX_INTERN_SYMS];
#endif
static int intern_sym_count = 0;
static uint32_t intern_sym_next_slot = 0; /* lazily initialised */

#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
#define DGO_TYPE_NAME 64 /* the longest the level files define has 38 letters */
#else
#define DGO_TYPE_NAME 128
#endif
static struct { char name[DGO_TYPE_NAME]; uint32_t type_off; } intern_types[DGO_MAX_INTERN_TYPES];
static int intern_type_count = 0;
static uint32_t intern_type_next = 0; /* lazily initialised */

static uint32_t sym_cell_intern(const char* name, int* created)
{
	*created = 0;
	if (strcmp(name, "#f") == 0)
		return GK_SYMTAB_OFF;
	if (strcmp(name, "#t") == 0)
		return GK_SYMTAB_OFF + GK_SYM_SLOT;
	int si = gk_sym_index(name);
	if (si >= 0)
		return GK_SYMTAB_OFF + (GK_SYM_RESERVED + (uint32_t)si) * GK_SYM_SLOT;
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
	const uint32_t at = intern_find(name);
	if (intern_hash[at])
		return intern_cells[intern_hash[at] - 1u];
#else
	for (int i = 0; i < intern_sym_count; i++)
		if (strcmp(intern_syms[i].name, name) == 0)
			return intern_syms[i].cell_off;
#endif
	/* A name the static data already interned (level nicknames and VIS
	 * names, 'bea, 'village1-vis ...) is that symbol, not a second one:
	 * run 4 found the Beach's and Jungle's continue points naming one
	 * cell and their levels another, so the game never loaded their VIS
	 * strings and held Jak in target-continue. And the DGO's own cells
	 * start after the static ones: both tables used to start at the
	 * same slot, so the first DGO symbols shared cells with them. */
#if defined(JAK_ONE_SYMBOL) && JAK_ONE_SYMBOL
	{
		const uint32_t st = gk_find_static_data_symbol(name);
		if (st) return st;
	}
	{
		const uint32_t first = GK_SYM_COUNT + GK_SYM_RESERVED + gk_static_data_symbol_count();
		if (intern_sym_next_slot < first)
			intern_sym_next_slot = first;
	}
#else
	if (!intern_sym_next_slot)
		intern_sym_next_slot = GK_SYM_COUNT + GK_SYM_RESERVED;
#endif
	uint32_t max_slot = (GK_STATIC_OFF - GK_SYMTAB_OFF) / GK_SYM_SLOT;
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
	{
		const int second = intern_for_code || intern_sym_next_slot >= max_slot;
		const uint32_t cell = second ? intern_sym2_next : GK_SYMTAB_OFF + intern_sym_next_slot * GK_SYM_SLOT;
		if (intern_sym_count >= (int)DGO_MAX_INTERN_SYMS || cell + GK_SYM_SLOT > (second ? GK_SYM2_END : GK_SYMTAB_END))
			return 0;
		ee_wr32(cell + GK_SYMSTR_DELTA, 0);
		gk_symstr_set(cell, name);
		if (!ee_rd32(cell + GK_SYMSTR_DELTA))
			return 0; /* no room for its name: refuse rather than lose it */
		if (second) intern_sym2_next += GK_SYM_SLOT; else intern_sym_next_slot++;
		ee_wr32(cell, 0);
		intern_cells[intern_sym_count++] = cell;
		intern_hash[at] = (uint16_t)intern_sym_count;
		*created = 1;
		return cell;
	}
#else
	if (intern_sym_next_slot >= max_slot || intern_sym_count >= DGO_MAX_INTERN_SYMS)
		return 0;
	if (strlen(name) >= sizeof(intern_syms[0].name))
		return 0; /* over-long name: refuse rather than alias a prefix */
	uint32_t cell = GK_SYMTAB_OFF + intern_sym_next_slot * GK_SYM_SLOT;
	intern_sym_next_slot++;
	snprintf(intern_syms[intern_sym_count].name,
	         sizeof(intern_syms[0].name), "%s", name);
	intern_syms[intern_sym_count].cell_off = cell;
	intern_sym_count++;
	ee_wr32(cell, 0);
	gk_symstr_set(cell, name); /* Build 81: symbol->string */
	*created = 1;
	return cell;
#endif
}

/* gsound.gc starts with two empty sound banks:
 *     (sound-bank-load (static-sound-name "empty1"))     and "empty2"
 *     (define *sound-bank-1* 'empty1)                    and 2
 * The slice lost those lines (its *sound-bank-1* and 2 start as #f). The game
 * loads no music while either is #f, and Sandover alone needs one bank only:
 * started there from a save, it never asked for its music (run 7). Runs once,
 * after the top level. */
void gk_sound_banks_start(void)
{
	static const char* const vars[2] = { "*sound-bank-1*", "*sound-bank-2*" };
	static const char* const names[2] = { "empty1", "empty2" };
	for (unsigned i = 0; i < 2u; i++)
	{
		if (gk_sym_index(vars[i]) < 0 || gk_sym_value(vars[i]) != GK_SYMTAB_OFF)
			continue; /* a slice that has them */
#if defined(JAK_ONE_SYMBOL) && JAK_ONE_SYMBOL
		int created = 0;
		const uint32_t cell = sym_cell_intern(names[i], &created);
#else
		/* the last two places of the table: here the level files' names
		 * start in the first free one, which must not move */
		const uint32_t cell = GK_STATIC_OFF - (i + 1u) * GK_SYM_SLOT;
		if (!ee_rd32(cell)) gk_symstr_set(cell, names[i]);
#endif
		uint8_t load[80] = { 0 }; /* command 0: load a bank */
		memcpy(load + 16, names[i], 6);
		gk_native_sfx_loader(load, sizeof load);
		if (cell) gk_set_sym_value(vars[i], cell);
	}
	gk_logf("SOUND banks at the start: %lx %lx", (unsigned long)gk_sym_value(vars[0]), (unsigned long)gk_sym_value(vars[1]));
}

/* Look up a DGO-linked data type, without allocating a new record. */
/* Only the known, linked Training art layout. Revalidate the tags and
 * vertex range on each birth because level storage is reusable. */
uint32_t gk_training_platform_art(void)
{
    const uint32_t a=training_platform_art,geo=a+0x100,mesh=a+0x2c0;
    if(!a||a>=GK_EE_SIZE-21600u||ee_rd32(a-4)!=gk_type_offset("art-group")||
       ee_rd32(geo-4)!=gk_type_offset("art-joint-geo")||
       ee_rd32(mesh-4)!=gk_type_offset("collide-mesh")||
       ee_rd32(mesh)!=0xfffffffdu||ee_rd32(mesh+4)!=52||ee_rd32(mesh+8)!=32||
       ee_rd32(mesh+12)!=a+0x47cu)return 0;
    return a;
}
uint32_t gk_dgo_find_linked_type(const char *name)
{
    uint32_t t=gk_type_offset(name);
    if(t)return t;
    for(int i=0;i<intern_type_count;++i)
        if(!strcmp(intern_types[i].name,name))return intern_types[i].type_off;
    return 0;
}

/* The name of a type that only a level's data named, for logs. */
const char *gk_dgo_type_name(uint32_t off)
{
    for(int i=0;i<intern_type_count;++i)
        if(intern_types[i].type_off==off)return intern_types[i].name;
    return "?";
}

static uint32_t type_off_intern(const char* name, int* created)
{
	*created = 0;
	uint32_t t = gk_type_offset(name);
	if (t)
		return t;
	for (int i = 0; i < intern_type_count; i++)
		if (strcmp(intern_types[i].name, name) == 0)
			return intern_types[i].type_off;
	if (!intern_type_next)
		intern_type_next = GK_TYPE_COUNT;
	uint32_t max_types = GK_TYPE_REGION / GK_TYPE_OBJSZ;
    if(intern_type_next>=max_types||intern_type_count>=DGO_MAX_INTERN_TYPES){
        static unsigned errors;
        if(errors++<12)
            gk_logf("DGO original type space full for %s: used=%lu limit=%lu",
                    name,(unsigned long)intern_type_next,(unsigned long)max_types);
        return 0;
    }
	if (strlen(name) >= sizeof(intern_types[0].name))
		return 0;
	uint32_t off = GK_TYPE_OFF + intern_type_next * GK_TYPE_OBJSZ;
	intern_type_next++;
	gk_type_obj* obj = (gk_type_obj*)(gk_ee_base + off);
	memset(obj, 0, sizeof(*obj));
	*gk_type_tag(off) = gk_type_offset("type"); /* Build 75: tag at ptr-4 */
	int created_sym = 0;
	obj->name_cell = sym_cell_intern(name, &created_sym);
	snprintf(intern_types[intern_type_count].name,
	         sizeof(intern_types[0].name), "%s", name);
	intern_types[intern_type_count].type_off = off;
	intern_type_count++;
	*created = 1;
	return off;
}

#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
uint32_t gk_dgo_symbol(const char* name)
{
	int created = 0;
	if (strcmp(name, "_empty_") == 0) return GK_SYMTAB_OFF - 10u;
	intern_for_code = 1;
	const uint32_t cell = sym_cell_intern(name, &created);
	intern_for_code = 0;
	return cell;
}
uint32_t gk_dgo_type(const char* name)
{
	int created = 0;
	intern_for_code = 1;
	const uint32_t t = type_off_intern(name, &created);
	/* The slice knows a few level types only as a type (robotboss,
	 * sage-finalboss, ...): nothing in it names their symbol, so the type
	 * object has no name cell yet. Level code reads the type through it. */
	if (t)
	{
		gk_type_obj* obj = (gk_type_obj*)(gk_ee_base + t);
		if (!obj->name_cell)
		{
			obj->name_cell = sym_cell_intern(name, &created);
			if (obj->name_cell && gk_type_is_defined(t))
				*(uint32_t*)(gk_ee_base + obj->name_cell) = t;
		}
	}
	intern_for_code = 0;
	return t;
}
#endif

/* ---------------------------------------------------------------- */
/* The level arena: the EE span no allocator owns.                 */

static gk_dgo_heap arena;

void gk_dgo_arena_init(void)
{
    training_platform_art=0;
	arena.base = GK_DGO_LEVEL_OFF;
	arena.current = GK_DGO_LEVEL_OFF;
	arena.top_base = GK_DGO_LEVEL_OFF + GK_DGO_LEVEL_SIZE;
	arena.top = GK_DGO_LEVEL_OFF + GK_DGO_LEVEL_SIZE;
}

const gk_dgo_heap* gk_dgo_arena_heap(void)
{
	if (!arena.base)
		gk_dgo_arena_init();
	return &arena;
}

static uint32_t heap_alloc_bottom(gk_dgo_heap* h, uint32_t bytes, uint32_t align)
{
	uint32_t at = (h->current + (align - 1)) & ~(align - 1);
	if (at + bytes > h->top_base)
		return 0;
	h->current = at + bytes;
	return at;
}

/* ---------------------------------------------------------------- */
/* Streaming file IO: 32 KiB host bounce, objects land in EE.       */

#define DGO_BOUNCE 32768u
static uint8_t bounce[DGO_BOUNCE];

static int read_to_ee(FILE* f, uint32_t ee_off, uint32_t n)
{
	while (n)
	{
		uint32_t chunk = n > DGO_BOUNCE ? DGO_BOUNCE : n;
		if (fread(bounce, 1, chunk, f) != chunk)
			return -1;
		memcpy(gk_ee_base + ee_off, bounce, chunk);
		ee_off += chunk;
		n -= chunk;
	}
	return 0;
}

/* Use the same stock guest-write frontier if a single large request
 * reaches EOF: the last incomplete 32 KiB bounce was never committed. */
static int read_d2_str_chunk_to_ee(FILE *f,uint32_t addr,uint32_t size)
{
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
    gk_level_code_landing(addr,size,"a streamed file's read");
#endif
    if(size>256u*1024u)return read_to_ee(f,addr,size);
    uint8_t *copy=malloc(size);
    if(!copy)return read_to_ee(f,addr,size);
    const size_t got=fread(copy,1,size,f);
    const size_t committed=(got==size)?got:(got/DGO_BOUNCE)*DGO_BOUNCE;
    if(committed)memcpy(gk_ee_base+addr,copy,committed);
    free(copy);
    return got==size?0:-1;
}

static int read_to_host(FILE* f, uint8_t* dst, uint32_t n)
{
	return fread(dst, 1, n, f) == n ? 0 : -1;
}

static int skip_bytes(FILE* f, uint32_t n)
{
	return fseek(f, (long)n, SEEK_CUR) == 0 ? 0 : -1;
}

/* ---------------------------------------------------------------- */
/* V2 link table processing. `lb`/`lb_len` are the link data in a
 * host buffer; `data_off`/`data_size` are the placed data segment
 * in EE. Mirrors upstream jak1_work_v2 states OFFSETS then
 * SYMBOLS (with c_symlink2 chains). Returns 0 clean, 1 partial.  */

#define DGO_LINK_BOUNCE_MAX (256u * 1024u)
static uint8_t* link_bounce = NULL; /* malloc'd once, DGO_LINK_BOUNCE_MAX */

typedef struct {
	uint32_t data_off, data_size;
	gk_dgo_result* res;
	int partial;
	const char* obj_name;
	char top_type[48]; /* Build 78: the type linked into the object's first word */
} link_ctx;

/* One pass over the whole table (offsets + symbols), as upstream's
 * state machine is sequential over one cursor. */
static int link_table(link_ctx* c, const uint8_t* lb, uint32_t lb_len)
{
	const uint8_t* end = lb + lb_len;
	const uint8_t* p = lb + 12;
	if (lb_len < 12 || p > end)
		return 1;

	/* ---- OFFSETS state (upstream jak1_work_v2) ---- */
	uint32_t loc = c->data_off;
	if (*p == 0)
	{
		p++;
	}
	else
	{
		int toggle = 0; /* 0 = seek, 1 = fix */
		for (;;)
		{
			for (;;)
			{
				if (p >= end)
					return 1;
				uint8_t count = *p++;
				if (toggle)
				{
					for (uint32_t i = 0; i < count; i++)
					{
						if (loc + 4 > c->data_off + c->data_size)
							return 1;
						ee_wr32(loc, ee_rd32(loc) + c->data_off);
						loc += 4;
						c->res->ptr_fixups++;
					}
				}
				else
				{
					loc += 4u * count;
				}
				if (count != 0xff)
					break;
				if (p < end && *p == 0)
				{
					p++;
					toggle ^= 1;
				}
			}
			toggle ^= 1;
			if (p >= end)
				return 1;
			if (*p == 0)
				break;
		}
		p++; /* consume the terminating 0 */
	}

	/* ---- SYMBOLS state (upstream state 2 + c_symlink2) ---- */
	while (p < end && *p != 0)
	{
		uint8_t flag = *p++;
		int is_type = (flag & 0x80) != 0;
		if (!is_type && flag > 9)
			p--; /* upstream quirk: the byte was the name's first char */
		const uint8_t* nul = memchr(p, 0, (size_t)(end - p));
		if (!nul || nul - p > 250)
			return 1;
		char name[256];
		memcpy(name, p, (size_t)(nul - p));
		name[nul - p] = 0;
		p = nul + 1;

		int created = 0;
		uint32_t target;
		if (is_type)
		{
			target = type_off_intern(name, &created);
			if (created)
				c->res->interned_types++;
		}
		else
		{
			target = sym_cell_intern(name, &created);
			if (created)
				c->res->interned_syms++;
		}
		if (!target)
			return 1; /* intern space exhausted: named in the summary */

		/* c_symlink2 delta chain */
		uint32_t obj_ptr = c->data_off;
		for (;;)
		{
			if (p >= end)
				return 1;
			uint32_t v = *p;
			const uint8_t* next = p + 1;
			uint32_t result = v;
			if (result & 3)
			{
				if (p + 1 >= end) return 1;
				result = ((uint32_t)p[1] << 8) | v;
				next = p + 2;
				if (result & 2)
				{
					if (p + 2 >= end) return 1;
					result = ((uint32_t)p[2] << 16) | result;
					next = p + 3;
					if (result & 1)
					{
						if (p + 3 >= end) return 1;
						result = ((uint32_t)p[3] << 24) | result;
						next = p + 4;
					}
				}
			}
			p = next;
			obj_ptr += result & 0xfffffffc;
			if (obj_ptr + 4 > c->data_off + c->data_size)
				return 1;
			if (ee_rd32(obj_ptr) == 0xffffffffu)
			{
				ee_wr32(obj_ptr, target);
				if (is_type) c->res->type_links++; else c->res->sym_links++;
				if (is_type && obj_ptr == c->data_off)
					snprintf(c->top_type, sizeof(c->top_type), "%s", name);
			}
			else
			{
				/* upstream asserts here ("something has overwritten
				 * the object data"); we count and mark partial. */
				c->res->sym_miss++;
				c->partial = 1;
			}
			if (p >= end)
				return 1;
			if (*p == 0)
			{
				p++; /* consume chain terminator */
				break;
			}
		}
	}
	return c->partial;
}

/* ---------------------------------------------------------------- */
/* Per-object processing. The file cursor is at the payload.        */

static int load_object(FILE* f, const char* dgo_name, uint32_t idx,
                       const char* obj_name, uint32_t size,
                       gk_dgo_heap* heap, uint32_t flags,
                       gk_dgo_result* res)
{
	uint32_t head[4];
	if (read_to_host(f, (uint8_t*)head, 16) != 0)
		return -3;

	if (head[0] == 0xffffffffu && (head[2] == 4 || head[2] == 2))
	{
		/* ---- V4 / V2 link-first (data) object ---- */
		uint32_t link_len, data_at, data_size, link_at;
		if (head[2] == 4)
		{
			link_len = head[1];
			data_size = head[3];              /* code_size */
			data_at = 16;
			link_at = 16 + data_size;
			if (link_at + link_len > size)
				return -3;
		}
		else
		{
			link_len = head[1];
			data_size = size - link_len;
			data_at = link_len;
			link_at = 0;
			if (link_len > size)
				return -3;
		}
		if (link_len > DGO_LINK_BOUNCE_MAX)
			return -5;
		if (!link_bounce)
			link_bounce = (uint8_t*)malloc(DGO_LINK_BOUNCE_MAX);
		if (!link_bounce)
			return -5;

		/* Link data first when it precedes the data (V2), else
		 * after streaming the data segment (V4). The file cursor
		 * is at payload+16 (head consumed). */
		if (head[2] == 2 && link_len < 16)
		{
			/* Degenerate V2 table smaller than the head read:
			 * no specimen exists in the census set; skip the
			 * object and mark it partial rather than guess. */
			if (skip_bytes(f, size - 16) != 0)
				return -3;
			res->partial++;
			gk_logf("DGOOBJ %s i=%lu name=%s class=V2-DATA verdict=PARTIAL-TINYLINK",
			        dgo_name, (unsigned long)idx, obj_name);
			return 0;
		}
		uint32_t placed = heap_alloc_bottom(heap, data_size, 64);
		if (!placed)
			return -4;
		if (head[2] == 2)
		{
			/* cursor is inside the link data (16 of link_len read) */
			memcpy(link_bounce, head, 16);
			if (read_to_host(f, link_bounce + 16, link_len - 16) != 0)
				return -3;
			if (read_to_ee(f, placed, data_size) != 0)
				return -3;
		}
		else
		{
			if (data_at > 16 && skip_bytes(f, data_at - 16) != 0)
				return -3;
			if (read_to_ee(f, placed, data_size) != 0)
				return -3;
			if (read_to_host(f, link_bounce, link_len) != 0)
				return -3;
		}
		/* skip any payload remainder (none by construction) */
		uint32_t consumed = (head[2] == 4) ? (16 + data_size + link_len) : size;
		if (consumed < size && skip_bytes(f, size - consumed) != 0)
			return -3;

		/* verify the V2 header inside the link data */
		uint32_t ltag = *(const uint32_t*)(link_bounce + 0);
		uint32_t lver = *(const uint32_t*)(link_bounce + 8);
		uint32_t fx0 = res->ptr_fixups, sy0 = res->sym_links, ty0 = res->type_links;
		link_ctx c;
		memset(&c, 0, sizeof(c));
		c.data_off = placed;
		c.data_size = data_size;
		c.res = res;
		c.obj_name = obj_name;
		int partial = 0;
		if (ltag != 0xffffffffu || lver != 2)
		{
			gk_logf("DGOOBJ %s i=%lu name=%s BADLINKHDR tag=0x%lx ver=%lu",
			        dgo_name, (unsigned long)idx, obj_name,
			        (unsigned long)ltag, (unsigned long)lver);
			partial = 1;
		}
		else
		{
			partial = link_table(&c, link_bounce, link_len);
		}

		/* login: the object's name symbol takes the object. Build 78:
		 * the GOAL layout -- a data object's top-level basic is
		 * placed + 4 (its type word at placed + 0), as the PS2
		 * kernel's link entry (data + BASIC_OFFSET). */
		uint32_t top = placed + 4u;
		int top_ok = c.top_type[0] != 0 &&
		             ee_rd32(placed) >= GK_TYPE_OFF &&
		             ee_rd32(placed) < GK_TYPE_OFF + GK_TYPE_REGION;
		if (top_ok) res->typed_tops++;
		res->last_obj = top;
		int created = 0;
		uint32_t cell = sym_cell_intern(obj_name, &created);
		/* Build 82: only an empty symbol takes the object. GAME.CGO's
		 * art groups are named money, crate, buzzer, fuel-cell...: the
		 * names of the game's own types and functions. The PS2 kernel
		 * stores no data object in a symbol; the object's relocate
		 * method registers it where the game looks. */
		if (cell && (created || ee_rd32(cell) == 0 || ee_rd32(cell) == GK_SYMTAB_OFF))
			ee_wr32(cell, top);
		if (created)
			res->interned_syms++;

		res->bytes += data_size;
		if (partial) res->partial++; else res->linked++;
		/* Build 79: run the object's relocate method (method 7), as the
		 * PS2 kernel's linker does for data objects it executes. Only
		 * for texture pages and the tpage directory this build: their
		 * relocate is what registers a page with the game's texture
		 * system and uploads it (the font comes from here). */
		if ((flags & GK_DGO_FLAG_EXECUTE) && top_ok && !partial &&
		    (strcmp(c.top_type, "texture-page") == 0 || strcmp(c.top_type, "texture-page-dir") == 0 ||
		     strcmp(c.top_type, "game-count-info") == 0)) /* the Orbs and Scout Flies there are */
		{
			uint32_t type_off = ee_rd32(placed);
			uint32_t m7 = ee_rd32(type_off + 16u + 4u * 7u);
			if (m7)
			{
				gk_call3((const void*)(gk_ee_base + m7), gk_ee_base, 0, GK_SYMTAB_OFF,
				         top, gk_sym_value("global"), GK_SYMTAB_OFF);
				res->relocated++;
			}
		}
		/* Build 84 Attempt 2: art-group tops on this path too. The
		 * game's own load path (link path below) already runs their
		 * relocate; the loado path skipped it, so ART.CGO's art
		 * groups (eichar, sidekick, ...) linked but never registered
		 * into *level* loading-level's load-dir -- and the target's
		 * initialize-skeleton then found no eichar and went to
		 * process-drawable-art-error before target-title-wait.
		 * Retail's linker runs relocate for every executed data
		 * object; the art-group relocate is the registration step
		 * (joint.gc: login + set-loaded-art). It needs the object's
		 * name as an EE char pointer, so stage the name in the
		 * destination heap first. */
		if ((flags & GK_DGO_FLAG_EXECUTE) && top_ok && !partial &&
		    strcmp(c.top_type, "art-group") == 0)
		{
			uint32_t type_off = ee_rd32(placed);
			uint32_t m7 = ee_rd32(type_off + 16u + 4u * 7u);
			if (m7)
			{
				uint32_t name_off = heap_alloc_bottom(heap, 64, 16);
				if (name_off)
				{
					memset(gk_ee_base + name_off, 0, 64);
					memcpy(gk_ee_base + name_off, obj_name, strlen(obj_name) < 63 ? strlen(obj_name) : 63);
					gk_call3((const void*)(gk_ee_base + m7), gk_ee_base, 0, GK_SYMTAB_OFF,
					         top, gk_sym_value("global"), name_off);
					res->relocated++;
				}
			}
		}
		gk_logf("DGOOBJ %s i=%lu name=%s class=%s place=0x%lx obj=0x%lx top=%s size=%lu fixups=%lu sym=%lu typ=%lu verdict=%s",
		        dgo_name, (unsigned long)idx, obj_name,
		        head[2] == 4 ? "V4-DATA" : "V2-DATA",
		        (unsigned long)placed, (unsigned long)top,
		        top_ok ? c.top_type : "?",
		        (unsigned long)data_size,
		        (unsigned long)(res->ptr_fixups - fx0),
		        (unsigned long)(res->sym_links - sy0),
		        (unsigned long)(res->type_links - ty0),
		        partial ? "PARTIAL" : "LINKED");
		return 0;
	}

	/* ---- V3 code-first object: place whole, parse the header
	 * words, defer the link tables (see the report). ---- */
	{
		uint32_t link_len = head[1];
		char name[60];
		memset(name, 0, sizeof(name));
		/* name sits at payload+16; we have 16 bytes, read 44 more */
		uint8_t rest[44];
		if (read_to_host(f, rest, sizeof(rest)) != 0)
			return -3;
		memcpy(name, rest, 44);
		name[59] = 0;
		uint32_t placed = heap_alloc_bottom(heap, size, 16);
		if (!placed)
			return -4;
		/* write back the 60 header bytes already consumed, then
		 * stream the remainder */
		memcpy(gk_ee_base + placed, head, 16);
		memcpy(gk_ee_base + placed + 16, rest, sizeof(rest));
		if (read_to_ee(f, placed + 60, size - 60) != 0)
			return -3;
		/* Build 82: no login for code objects. Their name is the source
		 * file's (depth-cue.o, texture-upload.o...), which is often also
		 * the name of a function the ARM slice already defines. B81
		 * wrote the MIPS object's address into that symbol: GAME.CGO's
		 * depth-cue object replaced the ARM (depth-cue) and the next
		 * display-loop frame jumped into MIPS data (prefetch abort). The
		 * PS2 linker never stores a code object in its name symbol
		 * either: running its top-level is what defines things. */
		res->bytes += size;
		res->code_objs++;
		gk_logf("DGOOBJ %s i=%lu name=%s class=V3-CODE place=0x%lx size=%lu linklen=%lu verdict=CODE-MIPS-NOT-EXEC",
		        dgo_name, (unsigned long)idx, obj_name,
		        (unsigned long)placed, (unsigned long)size,
		        (unsigned long)link_len);
		return 0;
	}
}

/* ---------------------------------------------------------------- */

int gk_dgo_load_file(const char* sd_path, gk_dgo_heap* heap,
                     uint32_t flags, gk_dgo_result* res)
{
	memset(res, 0, sizeof(*res));
	FILE* f = fopen(sd_path, "rb");
	if (!f && strncmp(sd_path, "sdmc:/jak3ds/", 13) == 0)
	{
		/* Build 84: host-gate fallback -- the qemu gate has no sdmc:;
		 * hostgate.sh stages the same files under jak3ds-gate/. The
		 * device always takes the sdmc: path above. */
		char alt[128];
		snprintf(alt, sizeof(alt), "jak3ds-gate/%s", sd_path + 13);
		f = fopen(alt, "rb");
		if (!f)
			f = fopen(sd_path + 13, "rb");
	}
	if (!f)
	{
		gk_logf("DGO open FAIL path=%s", sd_path);
		return -1;
	}
	uint8_t hdr[64];
	if (read_to_host(f, hdr, sizeof(hdr)) != 0)
	{
		fclose(f);
		gk_logf("DGO hdr FAIL path=%s", sd_path);
		return -2;
	}
	uint32_t nobj = *(const uint32_t*)hdr;
	char dgo_name[60];
	memset(dgo_name, 0, sizeof(dgo_name));
	memcpy(dgo_name, hdr + 4, 60);
	dgo_name[59] = 0;
	gk_logf("DGO open %s objs=%lu heap_base=0x%lx heap_cur=0x%lx",
	        dgo_name, (unsigned long)nobj,
	        (unsigned long)heap->base, (unsigned long)heap->current);

	int rc = 0;
	for (uint32_t i = 0; i < nobj; i++)
	{
		uint8_t oh[64];
		if (read_to_host(f, oh, sizeof(oh)) != 0)
		{
			rc = -3;
			break;
		}
		uint32_t size = *(const uint32_t*)oh;
		char obj_name[60];
		memset(obj_name, 0, sizeof(obj_name));
		memcpy(obj_name, oh + 4, 60);
		obj_name[59] = 0;
		res->objs++;
		rc = load_object(f, dgo_name, i, obj_name, size, heap, flags, res);
		if (rc != 0)
			break;
		uint32_t pad = ((size + 15u) & ~15u) - size;
		if (pad && skip_bytes(f, pad) != 0)
		{
			rc = -3;
			break;
		}
	}
	fclose(f);
	if (rc == 0)
	{
		gk_logf("DGO verdict %s layout=GOAL objs=%lu typed=%lu linked=%lu partial=%lu code=%lu bytes=%lu fixups=%lu sym=%lu typ=%lu miss=%lu intern_sym=%lu intern_typ=%lu heap_cur=0x%lx",
		        dgo_name, (unsigned long)res->objs, (unsigned long)res->typed_tops,
		        (unsigned long)res->linked,
		        (unsigned long)res->partial, (unsigned long)res->code_objs,
		        (unsigned long)res->bytes, (unsigned long)res->ptr_fixups,
		        (unsigned long)res->sym_links, (unsigned long)res->type_links,
		        (unsigned long)res->sym_miss, (unsigned long)res->interned_syms,
		        (unsigned long)res->interned_types, (unsigned long)heap->current);
	}
	else
	{
		gk_logf("DGO verdict %s FAIL rc=%d objs_done=%lu", dgo_name, rc,
		        (unsigned long)res->objs);
	}
	return rc;
}

/* Upstream's filename rule (kdgo.cpp): uppercase; append .CGO
 * when the name carries no extension. */
static int dgo_make_path(const char* name, char* path, size_t cap)
{
	char file_name[64];
	size_t n = strlen(name);
	if (n >= sizeof(file_name) - 8)
		return -2;
	for (size_t i = 0; i <= n; i++)
	{
		char ch = name[i];
		if (ch >= 'a' && ch <= 'z')
			ch = (char)(ch - 'a' + 'A');
		file_name[i] = ch;
	}
	if (n < 4 || file_name[n - 4] != '.')
		strcat(file_name, ".CGO");
	snprintf(path, cap, "sdmc:/jak3ds/%s", file_name);
	return 0;
}

int gk_dgo_load_c(const char* name, uint32_t flags, gk_dgo_result* res)
{
	char path[96];
	if (dgo_make_path(name, path, sizeof(path)) != 0)
		return -2;
	if (!arena.base)
		gk_dgo_arena_init();
	return gk_dgo_load_file(path, &arena, flags, res);
}

/* ---------------------------------------------------------------- */
/* The GOAL bridge.                                                 */

/* GOAL string data: regenerated string objects carry their chars
 * at +8 (the convention gk_str_data documents); the PROPER-1 raw
 * form is a bare char array. Try the object form first. */
static const char* dgo_str_data(uint32_t off)
{
	if (off + GK_STR_CHARS >= GK_EE_SIZE)
		return NULL;
	const char* obj_form = (const char*)(gk_ee_base + off + GK_STR_CHARS); /* Build 78: +4 */
	int printable = 1;
	for (int i = 0; i < 48 && obj_form[i]; i++)
		if (obj_form[i] < 32 || obj_form[i] > 126)
			printable = 0;
	if (printable && obj_form[0])
		return obj_form;
	const char* raw = (const char*)(gk_ee_base + off);
	for (int i = 0; i < 48 && raw[i]; i++)
		if (raw[i] < 32 || raw[i] > 126)
			return NULL;
	return raw;
}

uint32_t bridge_dgo_load(uint32_t name_off, uint32_t heap_off,
                         uint32_t flag, uint32_t buffer_size)
{
	(void)buffer_size; /* streaming loader: no staging buffers */
	const char* name = dgo_str_data(name_off);
	if (!name)
	{
		gk_logf("DGO bridge BADNAME off=0x%lx", (unsigned long)name_off);
		return 0;
	}
	/* Choose the heap first; the file loads exactly once. A sane
	 * EE-resident kheap (the play-era case: the game's own level
	 * heap) wins; anything else -- including every boot-period
	 * call, before any GOAL kheap exists -- falls back to the
	 * level arena. */
	char path[96];
	if (dgo_make_path(name, path, sizeof(path)) != 0)
		return 0;
	gk_dgo_heap local;
	int ee_resident = 0;
	if (heap_off && heap_off + 16 <= GK_EE_SIZE)
	{
		local.base = ee_rd32(heap_off + 0);
		local.current = ee_rd32(heap_off + 4);
		local.top_base = ee_rd32(heap_off + 8);
		local.top = ee_rd32(heap_off + 12);
		if (local.base <= local.current && local.current <= local.top_base &&
		    local.top_base <= local.top && local.top <= GK_EE_SIZE &&
		    local.base >= GK_COMMON_OFF)
			ee_resident = 1;
	}
	gk_dgo_result res;
	if (ee_resident)
	{
		if (gk_dgo_load_file(path, &local, flag, &res) == 0)
			ee_wr32(heap_off + 4, local.current); /* write cursor back */
	}
	else
	{
		if (!arena.base)
			gk_dgo_arena_init();
		gk_dgo_load_file(path, &arena, flag, &res);
	}
	return 0; /* (function ... none) */
}

/* ================================================================ */
/* Build 84: the title hookup.                                       */
/*                                                                   */
/* (1) A synchronous OVERLORD shim behind rpc-call for RPC-DGO (3)   */
/*     and RPC-LOAD-STR (4): dgo-load-begin's call loads the whole    */
/*     DGO file on the spot and stages each object's raw entry       */
/*     (64-byte header + payload) in the game's own staging          */
/*     buffers (the last object at the heap-current address the      */
/*     game passes as bt, where load-continue's loading-bt path      */
/*     looks for it). Each dgo-load-continue call stages the next    */
/*     object and fabricates the more/done response in the call's    */
/*     own receive buffer, which is exactly what                     */
/*     dgo-load-get-next pops.                                       */
/* (2) link-begin / link-resume: link-begin links the staged object  */
/*     from EE memory into the level heap the game passed, reusing   */
/*     the proven link_table core; data objects run their relocate   */
/*     method (method 7) under the EXECUTE flag, as retail does --   */
/*     that is what registers texture pages and the level's          */
/*     bsp-header. V3 code objects are not placed: their ARM forms   */
/*     are compiled into the game image (corpus, Build 84 step 1).   */
/* (3) Pad + memcard bridges: cpad-get-data writes the harness's     */
/*     current 3DS pad state into the cpad-info the game passed;     */
/*     mc-get-slot-info reports a known, formatted, inited card so   */
/*     target-title's memcard gate passes.                           */
/* ================================================================ */

/* Harness pad state, written by main.c's LIVE loop (and by the host
 * gate's pad probe) once per frame; read by bridge_cpad_get_data. */
uint32_t gk_pad_mask_held = 0; /* pad-buttons bitfield */
uint8_t gk_pad_leftx = 128, gk_pad_lefty = 128;
uint8_t gk_pad_rightx = 128, gk_pad_righty = 128;

/* The kheap struct link-begin was handed (EE offset), kept so the
 * relocate call in load_object_mem can pass the real dest-heap. */
static uint32_t gk_dgo_link_heap_off = 0;

static int load_object_mem(uint32_t payload, uint32_t size,
                           const char* obj_name, const char* dgo_name,
                           gk_dgo_heap* heap, uint32_t flags,
                           uint32_t name_ptr, gk_dgo_result* res,
                           uint32_t* top_out)
{
	const uint8_t* src = gk_ee_base + payload;
	uint32_t head[4];
	memcpy(head, src, 16);

	if (head[0] == 0xffffffffu && (head[2] == 4 || head[2] == 2))
	{
		uint32_t link_len, data_at, data_size, link_at;
		if (head[2] == 4)
		{
			link_len = head[1];
			data_size = head[3];
			data_at = 16;
			link_at = 16 + data_size;
			if (link_at + link_len > size)
				return -3;
		}
		else
		{
			link_len = head[1];
			data_size = size - link_len;
			data_at = link_len;
			link_at = 0;
			if (link_len > size)
				return -3;
		}
		if (link_len > DGO_LINK_BOUNCE_MAX)
			return -5;
		if (!link_bounce)
			link_bounce = (uint8_t*)malloc(DGO_LINK_BOUNCE_MAX);
		if (!link_bounce)
			return -5;
		uint32_t placed = heap_alloc_bottom(heap, data_size, 64);
		if (!placed)
			return -4;
		/* Build 84 attempt 5: save the link table BEFORE copying the
		 * data segment. On the STR spool path the destination heap
		 * IS the buffer the chunk was streamed into (placed == the
		 * chunk's own address, data segment shifted down by
		 * link_len), so copying data first would overwrite the
		 * link table in place. memmove for the same reason. */
		memcpy(link_bounce, src + link_at, link_len);
		memmove(gk_ee_base + placed, src + data_at, data_size);

		uint32_t ltag = *(const uint32_t*)(link_bounce + 0);
		uint32_t lver = *(const uint32_t*)(link_bounce + 8);
		uint32_t fx0 = res->ptr_fixups, sy0 = res->sym_links, ty0 = res->type_links;
		link_ctx c;
		memset(&c, 0, sizeof(c));
		c.data_off = placed;
		c.data_size = data_size;
		c.res = res;
		c.obj_name = obj_name;
		int partial = 0;
		if (ltag != 0xffffffffu || lver != 2)
		{
			gk_logf("DGOOBJ %s name=%s BADLINKHDR tag=0x%lx ver=%lu (link path)",
			        dgo_name, obj_name, (unsigned long)ltag, (unsigned long)lver);
			partial = 1;
		}
		else
		{
			partial = link_table(&c, link_bounce, link_len);
		}
		uint32_t top = placed + 4u;
		if (top_out) *top_out = top;
		int top_ok = c.top_type[0] != 0 &&
		             ee_rd32(placed) >= GK_TYPE_OFF &&
		             ee_rd32(placed) < GK_TYPE_OFF + GK_TYPE_REGION;
		if (top_ok) res->typed_tops++;
		res->last_obj = top;
		int created = 0;
		uint32_t cell = sym_cell_intern(obj_name, &created);
		if (cell && (created || ee_rd32(cell) == 0 || ee_rd32(cell) == GK_SYMTAB_OFF))
			ee_wr32(cell, top);
		if (created)
			res->interned_syms++;
		res->bytes += data_size;
		if (partial) res->partial++; else res->linked++;
		/* Build 84: on the game's own load path, EXECUTE runs the
		 * object's relocate (method 7) -- texture pages register and
		 * upload, the bsp-header sets *level* log-in-level-bsp, art
		 * groups register. dest-heap is the level heap link-begin
		 * was handed, as retail passes it. */
		if ((flags & GK_DGO_FLAG_EXECUTE) && top_ok && !partial &&
		    (strcmp(c.top_type, "texture-page") == 0 ||
		     strcmp(c.top_type, "texture-page-dir") == 0 ||
		     strcmp(c.top_type, "game-count-info") == 0 || /* the Orbs and Scout Flies there are */
		     strcmp(c.top_type, "bsp-header") == 0 ||
		     strcmp(c.top_type, "art-group") == 0))
		{
			uint32_t type_off = ee_rd32(placed);
			uint32_t m7 = ee_rd32(type_off + 16u + 4u * 7u);
			if (m7)
			{
				/* The relocate runs with the game's own kheap, as on the
				 * PS2, where the linker has already moved the heap's
				 * current end past the object. It may move it again: a
				 * level's TFRAG page sends its near segment to VRAM and
				 * gives that memory back (texture-page-near-allocate-0/1),
				 * and a page's texture links are allocated after it. So
				 * the cursor goes to the game before the call and comes
				 * back from it after. Until now the bridge wrote its own
				 * copy back over the game's, and every level kept up to
				 * 589,824 bytes the PS2 frees (Misty's run 13 overrun). */
				const uint32_t before = heap->current;
				if (gk_dgo_link_heap_off)
					ee_wr32(gk_dgo_link_heap_off + 8, before);
				gk_call3((const void*)(gk_ee_base + m7), gk_ee_base, 0, GK_SYMTAB_OFF,
				         top, gk_dgo_link_heap_off, name_ptr);
				res->relocated++;
				if (gk_dgo_link_heap_off)
				{
					const uint32_t after = ee_rd32(gk_dgo_link_heap_off + 8);
					if (after >= heap->base && after <= heap->top_base)
					{
						heap->current = after;
						if (after != before)
							gk_logf("DGOHEAP %s %s %s moved the heap's end %s %lu bytes (0x%lx -> 0x%lx)",
							        dgo_name, obj_name, c.top_type,
							        after < before ? "back" : "on",
							        (unsigned long)(after < before ? before - after : after - before),
							        (unsigned long)before, (unsigned long)after);
					}
					else
						gk_logf("DGOHEAP %s %s %s left the heap's end outside the heap (0x%lx), kept 0x%lx",
						        dgo_name, obj_name, c.top_type,
						        (unsigned long)after, (unsigned long)before);
				}
			}
		}
        if(!strcmp(obj_name,"pontoonfive"))
            training_platform_art=top_ok&&!partial&&data_size==21600u&&top==placed+4u?top:0;
        gk_logf("DGOOBJ %s name=%s class=%s place=0x%lx obj=0x%lx top=%s size=%lu fixups=%lu sym=%lu typ=%lu verdict=%s (link path)",
		        dgo_name, obj_name,
		        head[2] == 4 ? "V4-DATA" : "V2-DATA",
		        (unsigned long)placed, (unsigned long)top,
		        top_ok ? c.top_type : "?",
		        (unsigned long)data_size,
		        (unsigned long)(res->ptr_fixups - fx0),
		        (unsigned long)(res->sym_links - sy0),
		        (unsigned long)(res->type_links - ty0),
		        partial ? "PARTIAL" : "LINKED");
		return 0;
	}

	/* V3 code-first: MIPS code, never executed; the ARM corpus holds
	 * these objects' compiled forms. Success without placement. */
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
	if (gk_level_code_link(obj_name, &heap->current, heap->top_base) == 1)
	{
		res->code_objs++;
		res->bytes += size;
		return 0;
	}
#endif
	res->code_objs++;
	res->bytes += size;
	gk_logf("DGOOBJ %s name=%s class=V3-CODE size=%lu verdict=CODE-ARM-IN-IMAGE (link path)",
	        dgo_name, obj_name, (unsigned long)size);
	return 0;
}

static uint32_t bridge_link_begin(uint32_t data_off, uint32_t name_off,
                                  uint32_t len, uint32_t heap_off,
                                  uint32_t flags_in)
{
	/* Build 84 attempt 2: the 5th argument does not survive this
	 * harness's GOAL->C boundary (same class as the rpc-call recv
	 * pointer, repair 8): it arrives holding a stale spill value
	 * (in the event, the object's own placed address, bit 2 clear),
	 * so the EXECUTE relocate never ran on the game load path --
	 * no texture page registered and the bsp-header never set the
	 * level's bsp, and login-begin killed the level into unload!.
	 * Retail's only link-begin caller (dgo-load-link, load-dgo.gc)
	 * ALWAYS passes execute-login, in both its branches; the other
	 * link-flags only gate log output. So the flag retail always
	 * sends is the flag this bridge uses. */
	uint32_t flags = GK_DGO_FLAG_EXECUTE;
	(void)flags_in;
	if (data_off < 64u || data_off >= GK_EE_SIZE || !heap_off)
		return 0;
	uint32_t entry_off = data_off - 64u;
	if (ee_rd32(entry_off) != len)
	{
		gk_logf("LINK-BEGIN bad entry len got=%lu want=%lu data=0x%lx",
		        (unsigned long)ee_rd32(entry_off), (unsigned long)len,
		        (unsigned long)data_off);
		return 0;
	}
	/* kheap field order (compiler builtin type system): base +0,
	 * top +4, current +8, top-base +12. The link core's placement
	 * ceiling is its top_base field, which must be the kheap's
	 * real TOP here -- the DGO staging buffers live between top
	 * and top-base and linked objects must not grow into them. */
	gk_dgo_heap heap;
	heap.base = ee_rd32(heap_off + 0);
	heap.top_base = ee_rd32(heap_off + 4); /* real top: placement ceiling */
	heap.current = ee_rd32(heap_off + 8);
	heap.top = ee_rd32(heap_off + 12);     /* real top-base */
	if (!(heap.base <= heap.current && heap.current <= heap.top_base &&
	      heap.top_base <= heap.top && heap.top <= GK_EE_SIZE))
	{
		gk_logf("LINK-BEGIN bad heap struct at 0x%lx", (unsigned long)heap_off);
		return 0;
	}
	gk_dgo_link_heap_off = heap_off;
	char obj_name[60];
	memset(obj_name, 0, sizeof(obj_name));
	memcpy(obj_name, gk_ee_base + entry_off + 4, 59);
	gk_dgo_result res;
	memset(&res, 0, sizeof(res));
	gk_cinema_voice_loading_yield();
	int rc = load_object_mem(data_off, len, obj_name, "DGO-RPC", &heap,
	                         flags, name_off, &res, NULL);
	gk_cinema_voice_loading_yield();
	if (rc == 0)
	{
		ee_wr32(heap_off + 8, heap.current); /* write cursor back (current at +8) */
		return 1;
	}
	gk_logf("LINK-BEGIN FAIL rc=%d data=0x%lx", rc, (unsigned long)data_off);
	return 0;
}

/* Build 84 attempt 5: the kernel `link` (link_and_exec) behind the
 * external-art-buffer's loaded check. The object sits directly at
 * obj_off (a streamed STR chunk: no 64-byte DGO entry header), its
 * size is the delivered length, and retail's callers pass flags 0
 * (no EXECUTE -- the buffer update logins the art-group itself).
 * Returns the linked object's top, as retail link_and_exec does. */
static uint32_t bridge_link(uint32_t obj_off, uint32_t name_off,
                            uint32_t len, uint32_t heap_off,
                            uint32_t flags_in)
{
	(void)flags_in; /* 5th arg unreliable past r3; retail sends 0 here */
	if (!obj_off || obj_off + 16 > GK_EE_SIZE || !heap_off || !len)
		return 0;
	gk_dgo_heap heap;
	heap.base = ee_rd32(heap_off + 0);
	heap.top_base = ee_rd32(heap_off + 4);
	heap.current = ee_rd32(heap_off + 8);
	heap.top = ee_rd32(heap_off + 12);
	if (!(heap.base <= heap.current && heap.current <= heap.top_base &&
	      heap.top_base <= heap.top && heap.top <= GK_EE_SIZE))
	{
		gk_logf("LINK bad heap struct at 0x%lx", (unsigned long)heap_off);
		return 0;
	}
	gk_dgo_link_heap_off = heap_off;
	/* The name argument is a (pointer uint8): a raw char pointer
	 * (the load-file string's data), NOT a string object -- read it
	 * raw. (dgo_str_data's object-form probe at +4 would land
	 * mid-string and return "intro" for "ndi-intro".) */
	char obj_name[60];
	memset(obj_name, 0, sizeof(obj_name));
	if (name_off && name_off < GK_EE_SIZE)
	{
		const char* raw = (const char*)(gk_ee_base + name_off);
		size_t k = 0;
		while (k < 59 && raw[k] >= 32 && raw[k] <= 126)
		{
			obj_name[k] = raw[k];
			k++;
		}
		obj_name[k] = 0;
	}
	gk_dgo_result res;
	memset(&res, 0, sizeof(res));
	uint32_t top = 0;
	int rc = load_object_mem(obj_off, len, obj_name, "STR-LINK", &heap,
	                         0, name_off, &res, &top);
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
	{
		char when[64];
		snprintf(when, sizeof when, "linking streamed %s", obj_name);
		gk_engine_symbols_watch(when);
	}
#endif
	if (rc == 0)
	{
		ee_wr32(heap_off + 8, heap.current);
		return top;
	}
	gk_logf("LINK FAIL rc=%d obj=0x%lx len=%lu", rc,
	        (unsigned long)obj_off, (unsigned long)len);
	return 0;
}

static uint32_t bridge_link_resume(void)
{
	return 1; /* linking is synchronous in link-begin */
}

/* ---- the OVERLORD shim state ---- */
#define DGORPC_MAX_OBJS 64
static struct {
    bool native_vi1;
    uint32_t file_size;
	int active;
	FILE* file;             /* Build 84 attempt 5: streamed, not a
	                         * whole-file host copy -- VI1.DGO is
	                         * 11 MB and the whole-file malloc failed
	                         * under the gate (DGORPC read FAIL), which
	                         * silently blocked the village1 load the
	                         * title sequence waits on. Entries are
	                         * staged by seek+read, like
	                         * gk_dgo_load_file's streaming IO. */
	uint32_t nobj;
	uint32_t off[DGORPC_MAX_OBJS];   /* entry offset within file */
	uint32_t size[DGORPC_MAX_OBJS];  /* entry payload size */
	uint32_t next;          /* next object index to stage */
	uint32_t b1, b2, bt;
	char name[24];
} dgorpc;

static int dgorpc_stage(uint32_t idx, uint32_t dest)
{
	uint32_t entry_bytes = 64u + dgorpc.size[idx];
	if (!dgorpc.file)
		return -1;
	if (fseek(dgorpc.file, (long)dgorpc.off[idx], SEEK_SET) != 0)
		return -1;
	gk_cinema_voice_loading_yield();
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
	{
		char what[64];
		snprintf(what, sizeof what, "%s object %lu's read", dgorpc.name, (unsigned long)(idx + 1));
		gk_level_code_landing(dest, entry_bytes, what);
	}
#endif
	const int rc=read_to_ee(dgorpc.file, dest, entry_bytes);
	gk_cinema_voice_loading_yield();
	return rc;
}

/* An object is read whole where the game says: into one of its two 2 MiB
 * buffers, or, the last one, at the end of the level heap's data. The game
 * took both buffers from the heap's top, so the heap ends 2 MiB above the
 * higher one. A read that would pass that is not made: run 13 read Misty's
 * last object 67,872 bytes into Sandover's code. The load is told it was
 * aborted, as the PS2's overlord tells it of a failed read. */
static int dgorpc_fits(uint32_t idx, uint32_t dest, int last)
{
	const uint32_t bytes = 64u + dgorpc.size[idx];
	const uint32_t top = (dgorpc.b1 > dgorpc.b2 ? dgorpc.b1 : dgorpc.b2) + 0x200000u;
	const uint32_t end = last ? top : dest + 0x200000u;
	if (dest && dest <= end && bytes <= end - dest) return 1;
	gk_logf("DGORPC %s object %lu/%lu (%lu bytes) DOES NOT FIT: it would end at 0x%lx, %s ends at 0x%lx, %lu bytes over; "
	        "not read, the load stops here",
	        dgorpc.name, (unsigned long)(idx + 1), (unsigned long)dgorpc.nobj, (unsigned long)bytes,
	        (unsigned long)(dest + bytes), last ? "the level heap" : "its load buffer", (unsigned long)end,
	        (unsigned long)(dest + bytes - end));
	return 0;
}
static void dgorpc_refuse(uint32_t msg)
{
	dgorpc.active = 0;
	if (dgorpc.file) { fclose(dgorpc.file); dgorpc.file = NULL; }
	*(uint16_t*)(gk_ee_base + msg + 2) = 3u; /* aborted */
	ee_wr32(msg + 4, 0);
}

static void dgorpc_respond(uint32_t msg, uint32_t idx, uint32_t dest)
{
	uint16_t result = (idx + 1 >= dgorpc.nobj) ? 0u /* done */ : 2u /* more */;
	*(uint16_t*)(gk_ee_base + msg + 2) = result;
	ee_wr32(msg + 4, dest);
	gk_logf("DGORPC %s obj %lu/%lu -> 0x%lx result=%s",
	        dgorpc.name, (unsigned long)(idx + 1), (unsigned long)dgorpc.nobj,
	        (unsigned long)dest, result == 0 ? "done" : "more");
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
	{
		char when[64];
		snprintf(when, sizeof when, "%s object %lu", dgorpc.name, (unsigned long)(idx + 1));
		gk_engine_symbols_watch(when);
		if (result == 0)
			gk_logf("ENGINE SYMBOLS after %s: joint-control-channel-group-eval!=0x%lx num-func-seek!=0x%lx", dgorpc.name,
			        (unsigned long)gk_sym_value("joint-control-channel-group-eval!"), (unsigned long)gk_sym_value("num-func-seek!"));
	}
#endif
}


/* Final Sandover startup receipt from 64896. Ownership stays with port 3:
 * only its final reserved guest staging span is handed to the worker.
 * The worker never touches the main FILE, reply, counters, link, or audio.
 * Its immutable destination cannot be reused until a real join returns. */
enum {
    SOURCE_VI1_SIZE=11332368u, SOURCE_VI1_TAIL_BYTES=7479472u,
    SOURCE_VI1_TAIL_OFFSET=3852896u, SOURCE_VI1_OBJECTS=55u
};
static struct {
    Thread worker;
    uint8_t *dest_ptr;
    uint32_t dest, msg, idx, offset;
    bool complete;
} source_vi1_tail;
static int source_vi1_core=-1;

void gk_dgo_tail_set_core(int core){source_vi1_core=core;}

static void source_vi1_work(void *unused)
{
    (void)unused;
    Handle h=0;
    Result rc=FSUSER_OpenFileDirectly(&h,ARCHIVE_SDMC,fsMakePath(PATH_EMPTY,""),
        fsMakePath(PATH_ASCII,"/jak3ds/VI1.DGO"),FS_OPEN_READ,0);
    if(R_FAILED(rc))return;
    uint32_t n=0;
    rc=FSFILE_Read(h,&n,source_vi1_tail.offset,source_vi1_tail.dest_ptr,SOURCE_VI1_TAIL_BYTES);
    FSFILE_Close(h);
    source_vi1_tail.complete=R_SUCCEEDED(rc)&&n==SOURCE_VI1_TAIL_BYTES;
}

/* True means idle. Cancel/new DGO/exit drain without replying to a stale
 * command; only an actual port-3 completion may publish the staged span. */
static bool source_vi1_join(bool block,bool publish)
{
    if(!source_vi1_tail.worker)return true;
    if(threadJoin(source_vi1_tail.worker,block?UINT64_MAX:0)!=0)return false;
    threadFree(source_vi1_tail.worker);
    source_vi1_tail.worker=NULL;
    if(!publish)return true;

    const uint32_t idx=source_vi1_tail.idx,dest=source_vi1_tail.dest,msg=source_vi1_tail.msg;
    const bool got=source_vi1_tail.complete;
    /* Main still owns the same FILE and index, so synchronous fallback
     * keeps the existing voice yield and rewrites the complete span. */
    if(!got&&dgorpc_stage(idx,dest)!=0){
        *(uint16_t*)(gk_ee_base+msg+2)=1u;
        ee_wr32(msg+4,0);
    }else{
        dgorpc_respond(msg,idx,dest);
        ++dgorpc.next;
    }
    gk_logf("START DGO ASYNC VI1 completed=%u",(unsigned)got);
    return true;
}

void gk_dgo_tail_shutdown(void)
{
    source_vi1_core=-1;
    if(source_vi1_join(true,false)){
        dgorpc.active=0;
        if(dgorpc.file){fclose(dgorpc.file);dgorpc.file=NULL;}
    }
}

static uint32_t bridge_source_rpc_busy(uint32_t port)
{
    return port==3u&&!source_vi1_join(false,true);
}

static bool source_vi1_begin(uint32_t msg,uint32_t idx,uint32_t dest)
{
    if(source_vi1_core<0||source_vi1_tail.worker||!dgorpc.file||
       !dgorpc.native_vi1||dgorpc.file_size!=SOURCE_VI1_SIZE||
       dgorpc.nobj!=SOURCE_VI1_OBJECTS||idx+1u!=dgorpc.nobj||
       dgorpc.size[idx]!=SOURCE_VI1_TAIL_BYTES-64u||
       dgorpc.off[idx]!=SOURCE_VI1_TAIL_OFFSET||
       !dest||dest>GK_EE_SIZE-SOURCE_VI1_TAIL_BYTES||!gk_ee_base||
       (msg<dest+SOURCE_VI1_TAIL_BYTES&&dest<msg+32u))return false;
    source_vi1_tail.dest_ptr=gk_ee_base+dest;
    source_vi1_tail.dest=dest;source_vi1_tail.msg=msg;source_vi1_tail.idx=idx;
    source_vi1_tail.offset=dgorpc.off[idx];source_vi1_tail.complete=false;
    source_vi1_tail.worker=threadCreate(source_vi1_work,NULL,48u*1024u,0x31,source_vi1_core,false);
    if(!source_vi1_tail.worker)return false;
    gk_logf("START DGO ASYNC VI1 bytes=%u",SOURCE_VI1_TAIL_BYTES);
    return true;
}

/* Build 84 attempt 5: helpers for the RPC-LOAD-STR server. */

/* Open a game data file the same way the DGO shim does: the
 * device path sdmc:/jak3ds/<name> first, then the host gate's
 * staged copy, then the bare name. */
static uint32_t source_opening_a_voice,source_opening_bc_voice;
static unsigned source_opening_bc_voice_part;
/* This only reports ownership of supplementary gameplay services.
 * The native movie code still owns its original transitions. */
bool gk_source_intro_owns_level_boundaries(void)
{
    return source_opening_a_voice||source_opening_bc_voice;
}
bool gk_source_opening_bc_position(unsigned *part,uint32_t *out)
{
    const uint32_t info=gk_sym_value("*sound-iop-info*");
    if(!part||!out||!source_opening_bc_voice||info<0x10000u||
       info+24u>=GK_EE_SIZE||ee_rd32(info+20)!=source_opening_bc_voice)return false;
    const uint32_t p=ee_rd32(info+16);
    if(p>100u*1024u)return false;
    *part=source_opening_bc_voice_part;*out=p;
    return true;
}
bool gk_source_opening_a_position(uint32_t *out)
{
    const uint32_t info=gk_sym_value("*sound-iop-info*");
    if(!out||!source_opening_a_voice||info<0x10000u||info+24u>=GK_EE_SIZE||
       ee_rd32(info+20)!=source_opening_a_voice)return false;
    const uint32_t pos=ee_rd32(info+16);
    if(pos>100u*1024u)return false;
    *out=pos;
    return true;
}

#include "native-startup-clock.inc"

static unsigned source_startup_audio_pending;
static uint32_t source_opening_audio_pending;
static unsigned source_opening_audio_part;
static const char *const source_opening_audio_names[]={"A","B","C","D1","D2","E"};

static void source_opening_audio_release(const char *trigger)
{
    if(!source_opening_audio_pending)return;
    const uint32_t id=source_opening_audio_pending;
    source_opening_audio_pending=0;
    const bool played=gk_cinema_voice_play_prepared();
    gk_logf("CINE %s audio trigger=%s id=%lx started=%u",
            source_opening_audio_names[source_opening_audio_part],trigger,
            (unsigned long)id,(unsigned)played);
}

void gk_source_opening_picture_submitted(unsigned part,unsigned artist)
{
    if(part==source_opening_audio_part&&artist==0u)
        source_opening_audio_release("first-picture");
}

void gk_source_startup_audio_frame_submitted(unsigned seq)
{
    if(seq>1u||source_startup_audio_pending!=seq+1u)return;
    source_startup_audio_pending=0;
    if(gk_cinema_voice_play_prepared())
        gk_logf("START AUDIO seq=%u trigger=first-picture",seq);
}


static FILE* str_open_file(const char* file_name)
{
	char path[128];
	snprintf(path, sizeof(path), "sdmc:/jak3ds/%s", file_name);
	FILE* f = fopen(path, "rb");
	if (f)
		return f;
	snprintf(path, sizeof(path), "jak3ds-gate/%s", file_name);
	f = fopen(path, "rb");
	if (f)
		return f;
	return fopen(file_name, "rb");
}

#include "native-stock-common-text.inc"

#include "native-str-layout.inc"
#include "startup-str-prime.inc"
void gk_dgo_startup_str_prime(void)
{
    const uint64_t start=svcGetSystemTick();
    const unsigned count=gk_startup_str_prime();
    gk_logf("START QA prime archives=%u/2 ms=%.3f",count,(svcGetSystemTick()-start)/268123.48);
}
void gk_dgo_startup_str_clear(void){gk_startup_str_clear();}

/* file_util::ISONameFromAnimationName (jak1), transcribed: the
 * 8-char ISO name for an animation name ("ndi-intro" -> "NDINTRO ",
 * "logo-intro-2" -> "LOI2    "). dst must hold 16 bytes; the
 * extension the caller wants is appended by the caller. */
static void str_iso_name_from_anim(char* dst, const char* src)
{
	dst[0] = src[0];
	dst[1] = src[1];
	int i = 2;
	const char* src_ptr = src;
	while (*src_ptr && *src_ptr != '-')
		src_ptr++;
	const char* next_ptr = src_ptr;
	if (*src_ptr)
	{
		while ((src_ptr = next_ptr + 1), i < 8)
		{
			next_ptr = src_ptr;
			while (*next_ptr && *next_ptr != '-')
				next_ptr++;
			if (!*next_ptr)
				break;
			char char_to_add;
			if (next_ptr[-1] < '0' || next_ptr[-1] > '9')
			{
				if (next_ptr - src_ptr == 10 && memcmp(src_ptr, "resolution", 10) == 0)
					char_to_add = 'z';
				else if (next_ptr - src_ptr == 6 && memcmp(src_ptr, "accept", 6) == 0)
					char_to_add = 'y';
				else if (next_ptr - src_ptr == 6 && memcmp(src_ptr, "reject", 6) == 0)
					char_to_add = 'n';
				else if (next_ptr - src_ptr == 5 && memcmp(src_ptr, "keira", 5) == 0)
					char_to_add = 'i';
				else
					char_to_add = *src_ptr;
			}
			else
			{
				char_to_add = next_ptr[-1];
			}
			dst[i++] = char_to_add;
		}
		while (*src_ptr && i < 8)
			dst[i++] = *src_ptr++;
	}
	while (i < 8)
		dst[i++] = ' ';
	for (i = 0; i < 8; i++)
		if (dst[i] >= 'a' && dst[i] <= 'z')
			dst[i] = (char)(dst[i] - 'a' + 'A');
	dst[8] = 0;
}

/* Build 84 attempt 8: the RAMDISK server state. Retail OVERLORD
 * (game/overlord/jak1/ramdisk.cpp) keeps up to 16 files in a
 * 0xcac00-byte IOP buffer; every FILL resets the table, and in
 * practice one file is ever live. The harness mirrors that with
 * a single open file whose real bytes LOADs stream from. */
#define RAMDISK_CAP 0xcac00u /* retail RAMDISK_SIZE */
#define RAMDISK_RETURN_MAX 0x2000u /* retail return buffer size */
static struct {
	FILE* file;      /* the loaded file, kept open: LOADs are
	                  * served by seek+read (the dgorpc streaming
	                  * pattern), because the gate's semihosting
	                  * host heap cannot hold a second large
	                  * allocation -- an 830 KB calloc for the
	                  * ramdisk buffer failed with ENOMEM in
	                  * a8run11, the same wall Attempt 5 hit with
	                  * the whole-file DGO malloc. Reads past the
	                  * file's end are served as zeros, which is
	                  * what retail's zero-initialised ramdisk
	                  * memory holds there (TIT.VIS is 16 bytes;
	                  * its vis strings read past EOF). */
	uint32_t size;   /* file size in bytes */
	uint32_t id;     /* the ee-id the game assigned at FILL */
	int active;
} ramdisk;

/* Read a filename for a ramdisk command: the sound-name chars at
 * msg+16, or -- when the uint128 string->sound-name return did
 * not survive this slice's ABI and the field arrives empty (the
 * Attempt-1 DGO class) -- recovered from the string global the
 * game built the name in immediately before the call. Returns
 * the recovered-from name of the global used, or NULL when the
 * msg carried the name itself. */
static const char* ramdisk_cmd_name(uint32_t msg, char* name, size_t cap)
{
	memset(name, 0, cap);
	const char* raw = (const char*)(gk_ee_base + msg + 16);
	size_t k = 0;
	while (k + 1 < cap && k < 16 && raw[k] >= 32 && raw[k] <= 126)
	{
		name[k] = raw[k];
		k++;
	}
	name[k] = 0;
	if (k)
		return NULL;
	const char* globals[2] = { "*file-temp-string*", "*temp-string*" };
	for (int g = 0; g < 2; g++)
	{
		uint32_t ts = gk_sym_value(globals[g]);
		if (ts && ts + 8u <= GK_EE_SIZE)
		{
			const char* chars = (const char*)(gk_ee_base + ts + 4);
			k = 0;
			while (k + 1 < cap && chars[k])
			{
				name[k] = chars[k];
				k++;
			}
			name[k] = 0;
			if (k)
				return globals[g];
		}
	}
	return NULL;
}

/* A quoted symbol from a separately linked DGO can be formatted as its
 * decimal EE cell. Recover the *actual* interned filename stem at this
 * specialized VIS bridge, never guess a level or accept a numeric alias. */
static int ramdisk_restore_vis_symbol(char *name,size_t capacity)
{
	if (!gk_ee_base || !name || capacity<6u)
		return 0;
	const size_t length=strlen(name);
	if (length<5u || strcasecmp(name+length-4u,".VIS"))
		return 0;
	uint32_t cell=0;
	for (size_t i=0;i<length-4u;++i) {
		const unsigned d=(unsigned char)name[i]-'0';
		if (d>9u || cell>(GK_SYMTAB_END-d)/10u)
			return 0;
		cell=10u*cell+d;
	}
	if (cell<GK_SYMTAB_OFF+GK_SYM_RESERVED*GK_SYM_SLOT ||
	    cell>=GK_SYMTAB_END || (cell&(GK_SYM_SLOT-1u)))
		return 0; /* a level's nickname is static data's: always in the first table */
	const uint32_t str=ee_rd32(cell+GK_SYMSTR_DELTA);
	const uint32_t tag=gk_type_offset("string");
	if (!tag || str<GK_SYMSTR_STR_OFF+4u || str>=GK_SYMSTR_STR_END-4u ||
	    (str&3u) || ee_rd32(str-4u)!=tag)
		return 0;
	const uint32_t n=ee_rd32(str+GK_STR_LEN);
	if (!n || n>8u || n+5u>capacity || str+GK_STR_CHARS+n>=GK_SYMSTR_STR_END)
		return 0;
	const char *stem=(const char *)(gk_ee_base+str+GK_STR_CHARS);
	if (stem[n])
		return 0;
	for (uint32_t i=0;i<n;++i) {
		const unsigned char c=(unsigned char)stem[i];
		if (!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')))
			return 0;
	}
	memcpy(name,stem,n);
	memcpy(name+n,".VIS",5);
	gk_logf("RAMDISK original visibility name %s restored from interned symbol %lx",
	        name,(unsigned long)cell);
	return 1;
}

uint32_t bridge_rpc_call(uint32_t port, uint32_t fno, uint32_t async_,
                         uint32_t send_off, uint32_t send_size,
                         uint32_t recv_off, uint32_t recv_size)
{
	(void)async_;
	if (port == 2)
	{
		/* Build 84 attempt 8: RPC-RAMDISK server ("Server" in
		 * IOP code), mirroring retail OVERLORD's RPC_Ramdisk
		 * (game/overlord/jak1/ramdisk.cpp). The pair's element
		 * is 32 bytes in the SEND buffer, answered in place
		 * like the DGO shim; the LOAD reply is the exception
		 * that proves the ramdisk.gc comment ("ramdisk
		 * actually uses the response buffer of the RPC"):
		 * GET_DATA's bytes land at the call's recv address,
		 * exactly where retail's SIF reply DMA puts them.
		 *   FILL (fno 1, ramdisk-rpc-fill): rsvd @0, ee-id @4,
		 *     rsvd @8/+12, filename sound-name @16. Resets the
		 *     ramdisk and loads the named file whole.
		 *   LOAD (fno 0, ramdisk-rpc-load): rsvd @0, ee-id @4,
		 *     offset @8, length @12. Copies that slice of the
		 *     loaded file to the recv buffer (recv_size bytes
		 *     were promised; a request over retail's 0x2000
		 *     return buffer fails, as retail's does).
		 *   BYPASS (fno 4, ramdisk-rpc-load-to-ee): addr @4,
		 *     offset @8, length @12, filename @16. Loads the
		 *     named file slice directly to the EE address.
		 * Synchronous: rpc-busy? reports not-busy, so the
		 * game's waiting-for-iop-to-ee path in update-vis!
		 * completes on its next frame, as designed. */
		uint32_t msg = send_off ? send_off : recv_off;
		if (!msg || msg + 32 > GK_EE_SIZE)
			return 0;
		if (fno == 1)
		{
			uint32_t ee_id = ee_rd32(msg + 4);
			char name[24];
			const char* recovered = ramdisk_cmd_name(msg, name, sizeof(name));
			if (recovered)
				gk_logf("RAMDISK name recovered from %s: %s", recovered, name);
			/* The uint128 sound-name value can also arrive as
			 * unrelated stale bytes (a8run9: title's fill carried
			 * "plat-startup.VI", a process-state name, where
			 * "tit.VIS" belonged). vis-load built the real name
			 * with make-file-name into *file-temp-string*
			 * immediately before the call and nothing rewrites
			 * that buffer in between, so a *file-temp-string*
			 * holding a .VIS name outranks the msg bytes. */
			{
				uint32_t fts_off = gk_sym_value("*file-temp-string*");
				if (fts_off && fts_off + 8u <= GK_EE_SIZE)
				{
					const char* chars = (const char*)(gk_ee_base + fts_off + 4);
					size_t fl = strlen(chars);
					if (fl >= 4 && fl < sizeof(name) &&
					    strcasecmp(chars + fl - 4, ".VIS") == 0 &&
					    strcmp(chars, name) != 0)
					{
						gk_logf("RAMDISK name from *file-temp-string*: %s (msg had: %s)",
						        chars, name);
						snprintf(name, sizeof(name), "%s", chars);
					}
				}
			}
			(void)ramdisk_restore_vis_symbol(name, sizeof(name));
			/* staged files carry the uppercase ISO name
			 * (vi1.VIS -> VI1.VIS), as dgo_make_path does */
			char file_name[64];
			size_t n = strlen(name);
			if (n >= sizeof(file_name))
				n = sizeof(file_name) - 1;
			for (size_t i = 0; i <= n; i++)
			{
				char ch = name[i];
				if (ch >= 'a' && ch <= 'z')
					ch = (char)(ch - 'a' + 'A');
				file_name[i] = ch;
			}
			/* FILL resets the ramdisk, success or failure */
			if (ramdisk.file) { fclose(ramdisk.file); ramdisk.file = NULL; }
			ramdisk.size = 0;
			ramdisk.id = 0;
			ramdisk.active = 0;
			FILE* f = file_name[0] ? str_open_file(file_name) : NULL;
			int ok = 0;
			long fsz_log = -1;
			if (!f)
				gk_logf("RAMDISK open FAIL %s errno=%d", file_name, errno);
			if (f)
			{
				fseek(f, 0, SEEK_END);
				long fsz = ftell(f);
				fseek(f, 0, SEEK_SET);
				fsz_log = fsz;
				if (fsz > 0 && (uint32_t)fsz <= RAMDISK_CAP)
				{
					ramdisk.file = f;
					ramdisk.size = (uint32_t)fsz;
					ramdisk.id = ee_id;
					ramdisk.active = 1;
					ok = 1;
					f = NULL; /* owned by the ramdisk now */
				}
				if (f)
					fclose(f);
			}
			gk_logf("RAMDISK fill name=%s file=%s id=%lu -> %s size=%lu fsz=%ld errno=%d",
			        name, file_name, (unsigned long)ee_id,
			        ok ? "ok" : "ERROR", (unsigned long)ramdisk.size,
			        fsz_log, errno);
			return 0;
		}
		if (fno == 0)
		{
			uint32_t ee_id = ee_rd32(msg + 4);
			uint32_t off = ee_rd32(msg + 8);
			uint32_t len = ee_rd32(msg + 12);
			int ok = 0;
			if (ramdisk.active && ramdisk.file && ee_id == ramdisk.id &&
			    len && len <= RAMDISK_RETURN_MAX &&
			    off + len <= RAMDISK_CAP &&
			    recv_off && recv_off + len <= GK_EE_SIZE &&
			    (!recv_size || len <= recv_size))
			{
				uint32_t from_file = 0;
				if (off < ramdisk.size)
				{
					from_file = ramdisk.size - off;
					if (from_file > len)
						from_file = len;
				}
				ok = 1;
				if (from_file &&
				    (fseek(ramdisk.file, (long)off, SEEK_SET) != 0 ||
				     read_to_ee(ramdisk.file, recv_off, from_file) != 0))
					ok = 0;
				if (ok && from_file < len)
					memset(gk_ee_base + recv_off + from_file, 0,
					       len - from_file);
			}
			gk_logf("RAMDISK load id=%lu off=%lu len=%lu dest=0x%lx -> %s",
			        (unsigned long)ee_id, (unsigned long)off,
			        (unsigned long)len, (unsigned long)recv_off,
			        ok ? "ok" : "ERROR");
			return 0;
		}
		if (fno == 4)
		{
			uint32_t addr = ee_rd32(msg + 4);
			uint32_t off = ee_rd32(msg + 8);
			uint32_t len = ee_rd32(msg + 12);
			char name[24];
			const char* recovered = ramdisk_cmd_name(msg, name, sizeof(name));
			if (recovered)
				gk_logf("RAMDISK name recovered from %s: %s", recovered, name);
			char file_name[64];
			size_t n = strlen(name);
			if (n >= sizeof(file_name))
				n = sizeof(file_name) - 1;
			for (size_t i = 0; i <= n; i++)
			{
				char ch = name[i];
				if (ch >= 'a' && ch <= 'z')
					ch = (char)(ch - 'a' + 'A');
				file_name[i] = ch;
			}
			FILE* f = file_name[0] ? str_open_file(file_name) : NULL;
			int ok = 0;
			if (f && addr && addr + len <= GK_EE_SIZE &&
			    fseek(f, (long)off, SEEK_SET) == 0)
			{
				ok = (read_to_ee(f, addr, len) == 0);
			}
			if (f)
				fclose(f);
			gk_logf("RAMDISK bypass name=%s file=%s off=%lu len=%lu addr=0x%lx -> %s",
			        name, file_name, (unsigned long)off,
			        (unsigned long)len, (unsigned long)addr,
			        ok ? "ok" : "ERROR");
			return 0;
		}
		gk_logf("RAMDISK unsupported fno=%lu", (unsigned long)fno);
		return 0;
	}
	if (port == 4)
	{
		/* Build 84 attempt 5: RPC-LOAD-STR server, mirroring retail
		 * OVERLORD's RPC_STR (game/overlord/jak1/stream.cpp). The
		 * msg is the game's load-chunk-msg in the pair's SEND
		 * buffer (same in-place answer as the DGO shim below):
		 *   +0 rsvd, +2 result, +4 EE address, +8 chunk-id,
		 *   +12 maxlen (in) / bytes delivered (out), +16 name[48].
		 * chunk-id >= 0: the name is an animation name; convert it
		 * with ISONameFromAnimationName to the chunked .STR file,
		 * read its StrFileHeaderJ1 (sectors[64]/sizes[64] in the
		 * first sector) and stream chunk chunk-id's bytes to the
		 * EE address. chunk-id < 0: stream the whole named file.
		 * result: 0 = done, 1 = error (load-msg-result). */
		uint32_t msg = send_off ? send_off : recv_off;
		if (!msg || msg + 64 > GK_EE_SIZE)
			return 0;
		uint32_t addr = ee_rd32(msg + 4);
		int32_t chunk = (int32_t)ee_rd32(msg + 8);
		uint32_t maxlen = ee_rd32(msg + 12);
		char name[49];
		memset(name, 0, sizeof(name));
		memcpy(name, gk_ee_base + msg + 16, 48);
		/* the file to serve, and where it was found */
		char file_name[64];
		if (chunk >= 0)
		{
			char iso[16];
			str_iso_name_from_anim(iso, name);
			/* iso is space-padded to 8; the staged file name is
			 * the trimmed name + ".STR" (NDINTRO.STR). */
			int n = 8;
			while (n > 0 && iso[n - 1] == ' ')
				n--;
			iso[n] = 0;
			snprintf(file_name, sizeof(file_name), "%s.STR", iso);
		}
		else
		{
			snprintf(file_name, sizeof(file_name), "%s", name);
		}
        const uint64_t io_start=svcGetSystemTick();
        uint32_t delivered=0;
        const bool cached=chunk>=0&&gk_startup_str_read(file_name,chunk,addr,maxlen,&delivered);
        FILE* f=cached?NULL:str_open_chunk_file(file_name);
        int ok=delivered!=0;
        const bool d2_contiguous=(chunk==9||chunk==10)&&!strcmp(file_name,"SAISD2.STR");
		if (f && addr && addr < GK_EE_SIZE)
		{
			if (chunk >= 0)
			{
				uint32_t hdr[128];
				if (read_to_host(f, (uint8_t*)hdr, sizeof(hdr)) == 0 &&
				    chunk < 64)
				{
					uint32_t sector = hdr[chunk];
					uint32_t size = hdr[64 + chunk];
					if (size && size <= maxlen &&
					    addr + size <= GK_EE_SIZE &&
					    fseek(f, (long)sector * 2048L, SEEK_SET) == 0 &&
					    (d2_contiguous?read_d2_str_chunk_to_ee(f,addr,size):
					                   read_to_ee(f,addr,size))==0)
					{
						delivered = size;
						ok = 1;
					}
				}
			}
			else
			{
				fseek(f, 0, SEEK_END);
				long fsz = ftell(f);
				fseek(f, 0, SEEK_SET);
				uint32_t size = fsz > 0 ? (uint32_t)fsz : 0;
				if (size > maxlen)
					size = maxlen;
				if (size && addr + size <= GK_EE_SIZE &&
				    read_to_ee(f, addr, size) == 0)
				{
					delivered = size;
					ok = 1;
				}
			}
		}
		if (f)
			fclose(f);
        if(!strcmp(file_name,"NDINTRO.STR")||!strcmp(file_name,"LOINTRO.STR"))
            gk_logf("START QA read name=%s chunk=%ld bytes=%lu ms=%.3f source=%s",
                    file_name,(long)chunk,(unsigned long)delivered,
                    (svcGetSystemTick()-io_start)/268123.48,cached?"ram":"file");
		*(uint16_t*)(gk_ee_base + msg + 2) = ok ? 0u : 1u;
		ee_wr32(msg + 12, delivered);
		gk_logf("STRRPC name=%s file=%s chunk=%ld addr=0x%lx maxlen=%lu -> %s len=%lu",
		        name, file_name, (long)chunk, (unsigned long)addr,
		        (unsigned long)maxlen, ok ? "done" : "ERROR",
		        (unsigned long)delivered);
		return 0;
	}
	/* Build 84 attempt 5: RPC-PLAY-STR server (the other half of
	 * OVERLORD streaming). ja-play-spooled-anim drives the
	 * animation from the streamed SOUND position: it reads
	 * *sound-iop-info* strpos/str-id, which retail's IOP updates
	 * by DMA every frame. With no server, strpos stays -1 and
	 * ja-play-spooled-anim aborts every spool anim 4 seconds in
	 * (its no-audio timeout) -- the ndi-intro abort then lets
	 * art-control evict the anim's live part buffer for
	 * logo-intro, and the title sequence faults. This server
	 * keeps a simulated stream clock: port 5 messages start a
	 * stream (result = done, name not '$'-prefixed; the
	 * message's address field is the sound-id) or end it
	 * (result = error), and the port 0 branch below ticks the
	 * clock once per display frame (swap-sound-buffers calls
	 * the sound-player RPC every frame), writing str-id and
	 * strpos (1024 units/sec, the rate the game's own anim math
	 * expects: anim frame = pos * 0.05859375 at 60 fps) into
	 * *sound-iop-info*, exactly where retail's DMA puts them.
	 * The source VAG service provides the real clock when its audio is available. */
	static struct { int active; uint32_t id; uint32_t frames; } playstr;
	if (port == 5)
	{
		uint32_t msg = send_off;
		uint32_t nmsg = send_size / 64u;
		if (nmsg > 2)
			nmsg = 2; /* the play-str pair holds at most 2 elements */
		for (uint32_t i = 0; i < nmsg && msg && msg + 64 <= GK_EE_SIZE; i++, msg += 64)
		{
			uint16_t result = *(const uint16_t*)(gk_ee_base + msg + 2);
			char nm[49]={0};
			memcpy(nm,gk_ee_base+msg+16,48);
			if (result == 0 && nm[0] && nm[0] != '$')
			{
				playstr.active = 1;
				playstr.id = ee_rd32(msg + 4);
                source_startup_note_play(nm,48u,playstr.id);
                source_startup_audio_pending=0;
                source_opening_audio_pending=0;
                const unsigned startup_audio=!strcmp(nm,"ndi-intro")?1u:!strcmp(nm,"logo-intro")?2u:0u;
                source_opening_a_voice=!strcmp(nm,"sage-intro-sequence-a")?playstr.id:0;
                const bool opening_b=!strcmp(nm,"sidekick-human-intro-sequence-b");
                const bool opening_c=!strcmp(nm,"sidekick-human-intro-sequence-c");
                const bool opening_d1=!strcmp(nm,"sage-intro-sequence-d1");
                const bool opening_d2=!strcmp(nm,"sage-intro-sequence-d2");
                const bool opening_e=!strcmp(nm,"sage-intro-sequence-e");
                source_opening_bc_voice=(opening_b||opening_c||opening_d1||opening_d2||opening_e)?playstr.id:0;
                source_opening_bc_voice_part=opening_e?4u:opening_d2?3u:opening_d1?2u:opening_c?1u:0u;
				playstr.frames = 0;
                if(nm[1]&&!memchr(nm,'/',sizeof nm)&&!memchr(nm,'\\',sizeof nm))
                {
                    char stem[16], voice_name[24];
                    str_iso_name_from_anim(stem,nm);
                    int k=8;
                    while(k&&stem[k-1]==' ')--k;
                    stem[k]=0;
                    snprintf(voice_name,sizeof voice_name,"%s.VAG",stem);
                    char voice_path[32];
                    snprintf(voice_path,sizeof voice_path,"VAG/%s",voice_name);
                    FILE *voice_file=NULL;
#if JAK_SFX
                    voice_file=gk_native_sfx_movie_file(stem,false);
#endif
                    if(!voice_file)voice_file=str_open_file(voice_path);
                    if(!voice_file)voice_file=str_open_file(voice_name);
#if JAK_SFX
                    if(!voice_file)voice_file=gk_native_sfx_movie_file(stem,true);
#endif
                    if(voice_file&&startup_audio){
                        source_startup_audio_pending=startup_audio;
                        gk_cinema_voice_prepare(voice_file,stem);
                    }else if(voice_file&&(source_opening_a_voice||source_opening_bc_voice)){
                        source_opening_audio_pending=playstr.id;
                        source_opening_audio_part=source_opening_a_voice?0u:1u+source_opening_bc_voice_part;
                        gk_cinema_voice_prepare(voice_file,stem);
                    }else gk_cinema_voice_start(voice_file,stem);
                }
				gk_logf("PLAYSTR start id=0x%lx name=%s",
				        (unsigned long)playstr.id, nm);
			}
			else if (result == 1 && nm[0] && nm[0] != '$')
			{
				playstr.active = 0;
                source_startup_note_stop();
                source_startup_audio_pending=0;
                source_opening_audio_pending=0;
                source_opening_a_voice=0;
                source_opening_bc_voice=0;
                gk_cinema_voice_stop();
				gk_logf("PLAYSTR stop name=%s", nm);
			}
		}
		return 0;
	}
    if ((port==0 || port==1) && fno==0 && send_off>=GK_SYMTAB_OFF &&
        send_off<GK_EE_SIZE && send_size<=GK_EE_SIZE-send_off) {
#if JAK_SFX
        gk_native_sfx_movie(playstr.active!=0);
#endif
        if(port==0)gk_native_sfx_player(gk_ee_base+send_off,send_size);
        else gk_native_sfx_loader(gk_ee_base+send_off,send_size);
#if JAK_MUSIC
        gk_native_music_rpc((unsigned)port,gk_ee_base+send_off,send_size);
#endif
    }
#if JAK_SFX
	if(port==0&&!playstr.active&&gk_native_sfx_publish(gk_sym_value("*sound-iop-info*"))){}
	else
#endif
	if(port==0&&!playstr.active)gk_training_hint_publish(gk_sym_value("*sound-iop-info*"),playstr.id);
    
if (port == 0 && playstr.active)
	{
		playstr.frames++;
		uint32_t info = gk_sym_value("*sound-iop-info*");
		if (info && info + 32 <= GK_EE_SIZE)
		{
			/* sound-iop-info: strpos @+16, str-id @+20 (offsets
			 * from the basic's value, verified against the
			 * boot-time -1 sitting in strpos). */
			ee_wr32(info + 20, playstr.id);
            uint32_t position=0;
            /* An authored shot starts speech only after its first picture
             * submits. Resolve missing art without deadlocking native GOAL:
             * timeout still starts speech and is not a visual pass. */
            if(source_opening_audio_pending==playstr.id&&source_opening_audio_pending&&playstr.frames>=180u)
                source_opening_audio_release("picture-timeout");
            if(!source_opening_audio_pending||source_opening_audio_pending!=playstr.id)
                if(!gk_cinema_voice_clock(&position))position=(playstr.frames*1024u)/60u;
            ee_wr32(info+16,position);
		}
	}
	if (port != 3)
		return 0; /* every other port: discard, as the stub did */

	/* Build 84: the msg is read from the SEND buffer, not the
	 * recv pointer. The GOAL->C boundary in this harness does not
	 * reliably deliver rpc-call arguments past r3 (the recv_off
	 * slot arrived holding a stale spill value), but the command
	 * element the game filled lives in the pair's send buffer --
	 * and in GOAL-land pop-last-received also reads the response
	 * from that same element, so answering in place is exactly
	 * the retail shape. recv_off is ignored. */
	uint32_t msg = send_off ? send_off : recv_off;
	if (!msg || msg > GK_EE_SIZE-32u)
		return 0;
    /* Replacing/cancelling a pending request must not publish its reply
     * or release either its file or reserved destination before join. */
    if(!source_vi1_join(true,fno==1))return 0;
	if (fno == 0)
	{
		/* dgo-load-begin: name chars at +16, buffers at +4/+8/+12 */
		char name[24];
		memset(name, 0, sizeof(name));
		memcpy(name, gk_ee_base + msg + 16, 16);
		name[16] = 0;
		if (!name[0])
		{
			/* Build 84: the name reaches the msg through
			 * string->sound-name, whose uint128 RETURN value
			 * does not survive this slice's ABI (it arrives as
			 * zero), so an empty msg name here means the ABI
			 * ate it, not that the game asked for "". The game
			 * built the name in *temp-string* immediately
			 * before the call; recover it from there. */
			uint32_t ts = gk_sym_value("*temp-string*");
			if (ts && ts + 8u <= GK_EE_SIZE)
			{
				const char* chars = (const char*)(gk_ee_base + ts + 4);
				size_t k = 0;
				while (k < 16 && chars[k])
				{
					name[k] = chars[k];
					k++;
				}
				name[k] = 0;
				if (k)
					gk_logf("DGORPC name recovered from *temp-string*: %s", name);
			}
		}
		dgorpc.b1 = ee_rd32(msg + 4);
		dgorpc.b2 = ee_rd32(msg + 8);
		dgorpc.bt = ee_rd32(msg + 12);
		snprintf(dgorpc.name, sizeof(dgorpc.name), "%s", name);
		if (dgorpc.file) { fclose(dgorpc.file); dgorpc.file = NULL; }
		dgorpc.active = 0;
		dgorpc.nobj = 0;
		dgorpc.next = 0;
		char path[96];
		if (dgo_make_path(name, path, sizeof(path)) != 0)
		{
			*(uint16_t*)(gk_ee_base + msg + 2) = 1u; /* error */
			return 0;
		}
		FILE* f = fopen(path, "rb");
        dgorpc.native_vi1=f&&!strcmp(path,"sdmc:/jak3ds/VI1.DGO");
		if (!f && strncmp(path, "sdmc:/jak3ds/", 13) == 0)
		{
			char alt[128];
			snprintf(alt, sizeof(alt), "jak3ds-gate/%s", path + 13);
			f = fopen(alt, "rb");
			if (!f) f = fopen(path + 13, "rb");
		}
		if (!f)
		{
			gk_logf("DGORPC open FAIL %s", path);
			*(uint16_t*)(gk_ee_base + msg + 2) = 1u; /* error */
			ee_wr32(msg + 4, 0);
			return 0;
		}
		/* Build 84 attempt 5: keep the file open and scan the entry
		 * table by seeking (bounded to the file size, as Attempt
		 * 2's walk bound required); objects are staged from the
		 * open file in dgorpc_stage. */
		fseek(f, 0, SEEK_END);
		long fsz = ftell(f);
		fseek(f, 0, SEEK_SET);
		uint32_t nobj = 0;
		uint8_t dhdr[4];
		if (fsz < 64 || read_to_host(f, dhdr, 4) != 0)
		{
			fclose(f);
			gk_logf("DGORPC read FAIL %s", path);
			*(uint16_t*)(gk_ee_base + msg + 2) = 1u;
			return 0;
		}
		nobj = *(const uint32_t*)dhdr;
		if (nobj > DGORPC_MAX_OBJS)
			nobj = DGORPC_MAX_OBJS;
		uint32_t off = 64;
		for (uint32_t i = 0; i < nobj; i++)
		{
			if ((long)off + 4 > fsz ||
			    fseek(f, (long)off, SEEK_SET) != 0 ||
			    read_to_host(f, dhdr, 4) != 0)
			{
				gk_logf("DGORPC walk overflow %s at obj %lu off=%lu size=%ld",
				        name, (unsigned long)i, (unsigned long)off, fsz);
				nobj = i;
				break;
			}
			uint32_t sz = *(const uint32_t*)dhdr;
			dgorpc.off[i] = off;
			dgorpc.size[i] = sz;
			off += 64u + ((sz + 15u) & ~15u);
		}
		dgorpc.file = f;
        dgorpc.file_size=(uint32_t)fsz;
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
		gk_level_code_dgo(name); /* a level heap that starts this DGO gives its code room back */
#endif
		dgorpc.nobj = nobj;
		dgorpc.active = 1;
		gk_logf("DGORPC begin %s objs=%lu b1=0x%lx b2=0x%lx bt=0x%lx",
		        name, (unsigned long)nobj, (unsigned long)dgorpc.b1,
		        (unsigned long)dgorpc.b2, (unsigned long)dgorpc.bt);
		if (nobj == 0)
		{
			*(uint16_t*)(gk_ee_base + msg + 2) = 0u; /* done, nothing */
			ee_wr32(msg + 4, 0);
			return 0;
		}
		if (!dgorpc_fits(0, dgorpc.b1, nobj == 1)) { dgorpc_refuse(msg); return 0; }
		dgorpc_stage(0, dgorpc.b1);
		dgorpc_respond(msg, 0, dgorpc.b1);
		dgorpc.next = 1;
		return 0;
	}
	if (fno == 1)
	{
		/* dgo-load-continue: stage the next object. The last object
		 * goes to bt (the game's heap-current address), where the
		 * loading-bt path links it from. */
		if (!dgorpc.active || dgorpc.next >= dgorpc.nobj)
		{
			*(uint16_t*)(gk_ee_base + msg + 2) = 0u; /* done */
			ee_wr32(msg + 4, 0);
			return 0;
		}
		uint32_t bt = ee_rd32(msg + 12);
		if (bt) dgorpc.bt = bt;
		uint32_t idx = dgorpc.next;
		int last = (idx + 1 >= dgorpc.nobj);
		uint32_t dest = last ? dgorpc.bt : ((idx & 1) ? dgorpc.b2 : dgorpc.b1);
		if (!dgorpc_fits(idx, dest, last)) { dgorpc_refuse(msg); return 0; }
        if(last&&async_&&source_vi1_begin(msg,idx,dest))return 0;
		dgorpc_stage(idx, dest);
		dgorpc_respond(msg, idx, dest);
		dgorpc.next++;
		return 0;
	}
	/* fno 2: cancel */
	dgorpc.active = 0;
	if (dgorpc.file) { fclose(dgorpc.file); dgorpc.file = NULL; }
	*(uint16_t*)(gk_ee_base + msg + 2) = 3u; /* aborted */
	return 0;
}

static uint32_t bridge_cpad_open(uint32_t port)
{
	(void)port;
	return 1;
}

static uint32_t bridge_cpad_get_data(uint32_t pad_off)
{
	if (!pad_off || pad_off + 32 > GK_EE_SIZE)
		return 0;
	uint8_t* p = gk_ee_base + pad_off; /* hw-cpad fields at +0 */
	p[0] = 0;          /* valid: 0 = success (bit 7 clear) */
	p[1] = 0x79;       /* status: DualShock (high nibble 7) */
	*(uint16_t*)(p + 2) = (uint16_t)gk_pad_mask_held;
	p[4] = gk_pad_rightx;
	p[5] = gk_pad_righty;
	p[6] = gk_pad_leftx;
	p[7] = gk_pad_lefty;
	for (int i = 0; i < 12; i++)
		p[8 + i] = (gk_pad_mask_held >> i) & 1 ? 255 : 0; /* pressure bytes, rough order */
	return 0;
}

static uint32_t bridge_mc_get_slot_info(uint32_t slot, uint32_t info_off)
{
	(void)slot;
	/* The game passes a 'stack-no-clear mc-slot-info. GOAL pointer
	 * values are ALWAYS EE-base-relative in this harness -- stack
	 * objects included: the process stacks are host blocks outside
	 * the 64 MiB EE image, addressed by GOAL as (host - EE base),
	 * which is how this argument arrives (0x401c19f4 in the gate).
	 * So the one correct translation is gk_ee_base + value, with
	 * a sanity bound instead of the EE-size guard attempt 1 had
	 * (which rejected the pointer and wrote nothing). */
	uint8_t* p;
	if (!info_off || info_off >= 0xC0000000u)
		return 0;
	p = gk_ee_base + info_off;
	memset(p, 0, 28);
	*(uint32_t*)(p + 0) = 1;    /* handle */
	*(uint32_t*)(p + 4) = 1;    /* known */
	*(uint32_t*)(p + 8) = 1;    /* formatted */
	*(uint32_t*)(p + 12) = 1;   /* inited */
	*(uint32_t*)(p + 16) = 0;   /* last-file */
	*(uint32_t*)(p + 20) = 100; /* mem-required */
	*(uint32_t*)(p + 24) = 8000;/* mem-actual */
	return 0;
}

void gk_dgo_register(void)
{
	uint32_t base = (uint32_t)(uintptr_t)gk_ee_base;
	gk_set_sym_value("dgo-load",
	                 (uint32_t)(uintptr_t)bridge_dgo_load - base);
	/* Build 84: the title hookup bridges */
	gk_set_sym_value("link-begin",
	                 (uint32_t)(uintptr_t)bridge_link_begin - base);
	gk_set_sym_value("link-resume",
	                 (uint32_t)(uintptr_t)bridge_link_resume - base);
	/* Build 84 attempt 5: the kernel link (link_and_exec) for
	 * streamed objects (STR spool chunks), pre-empting the stub. */
	gk_set_sym_value("link",
	                 (uint32_t)(uintptr_t)bridge_link - base);
	/* Build 84 attempt 8: GOAL reaches rpc-call through the
	 * gk_asm.s wrap, which delivers arguments 5..7 (send-size,
	 * recv, recv-size) from GOAL's r4..r6 -- registered
	 * directly, the C bridge read those from the stack. */
	gk_set_sym_value("rpc-call",
	                 (uint32_t)(uintptr_t)gk_rpc_call_wrap - base);
    gk_set_sym_value("rpc-busy?",(uint32_t)(uintptr_t)bridge_source_rpc_busy-base);
	gk_set_sym_value("cpad-open",
	                 (uint32_t)(uintptr_t)bridge_cpad_open - base);
	gk_set_sym_value("cpad-get-data",
	                 (uint32_t)(uintptr_t)bridge_cpad_get_data - base);
	gk_set_sym_value("mc-get-slot-info",
	                 (uint32_t)(uintptr_t)bridge_mc_get_slot_info - base);
    gk_native_options_register();
    memset(stock_text_banks,0,sizeof stock_text_banks);
    stock_text_live=stock_text_missing=stock_text_live_object=0;
    stock_text_language=STOCK_TEXT_LANGUAGES;
    gk_set_sym_value("load-level-text-files",
                     (uint32_t)(uintptr_t)bridge_load_level_disc_text-base);
	gk_logf("GK dgo-load bridge registered (+ B84 rpc/link/pad/mc bridges)");
}
