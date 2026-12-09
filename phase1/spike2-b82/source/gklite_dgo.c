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
#include "gkmanifest.h" /* GK_SYM_COUNT / GK_TYPE_COUNT (as gklite.c) */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------------------------------------------------------------- */
/* EE accessors (all addressing is EE offsets, as everywhere here)  */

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

#define DGO_MAX_INTERN_SYMS 512
#define DGO_MAX_INTERN_TYPES 192

static struct { char name[128]; uint32_t cell_off; } intern_syms[DGO_MAX_INTERN_SYMS];
static int intern_sym_count = 0;
static uint32_t intern_sym_next_slot = 0; /* lazily initialised */

static struct { char name[128]; uint32_t type_off; } intern_types[DGO_MAX_INTERN_TYPES];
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
	for (int i = 0; i < intern_sym_count; i++)
		if (strcmp(intern_syms[i].name, name) == 0)
			return intern_syms[i].cell_off;
	if (!intern_sym_next_slot)
		intern_sym_next_slot = GK_SYM_COUNT + GK_SYM_RESERVED;
	uint32_t max_slot = (GK_STATIC_OFF - GK_SYMTAB_OFF) / GK_SYM_SLOT;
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
	if (intern_type_next >= max_types || intern_type_count >= DGO_MAX_INTERN_TYPES)
		return 0;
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

/* ---------------------------------------------------------------- */
/* The level arena: the EE span no allocator owns.                 */

static gk_dgo_heap arena;

void gk_dgo_arena_init(void)
{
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
		    (strcmp(c.top_type, "texture-page") == 0 || strcmp(c.top_type, "texture-page-dir") == 0))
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

void gk_dgo_register(void)
{
	uint32_t base = (uint32_t)(uintptr_t)gk_ee_base;
	gk_set_sym_value("dgo-load",
	                 (uint32_t)(uintptr_t)bridge_dgo_load - base);
	gk_logf("GK dgo-load bridge registered");
}
