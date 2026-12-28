/* gklite_dgo.h -- DGO load + link for gk-lite (Build 69).
 *
 * The kernel surface the compiled GAME image expects but gk-lite
 * never provided: kernel-defs.gc declares four load externs --
 * link, dgo-load, link-begin, link-resume. This unit implements
 * the blocking whole-file path, `dgo-load`
 *   (function string kheap link-flag int none)
 * as a C bridge in the exact pattern of bridge_kmalloc4, backed by
 * a from-C entry point (gk_dgo_load_c) that gameBoot uses for the
 * boot-time receipt. The streaming RPC path (dgo-load-begin /
 * get-next / continue + link-begin, driven by level.gc through
 * *load-dgo-rpc*) is a later build; both paths share this linker
 * core, exactly as upstream kdgo's blocking loader and the RPC
 * loader both end at link_and_exec.
 *
 * Object formats handled (measured on Nate's own TIT.DGO/VI1.DGO;
 * see phase1/dgo-linker-report.md):
 *   V4 (link-first): 16-byte LinkHeaderV4, code_size bytes of data
 *     segment, then `length` bytes of V2 link data. 56 of 58
 *     objects in TIT+VI1 are this class -- all of the data bulk.
 *   V2 (link-first, version 2): link data first, data after.
 *     Implemented; no specimen in the census set.
 *   V3 (code-first): MIPS code objects (title-obs, static-screen,
 *     the level actors). Placed and header-parsed; link tables
 *     deferred (their segment-table layout is the one field set
 *     not yet pinned -- see the report) and the code is MIPS:
 *     never executable on ARM, never executed here.
 *
 * Memory: objects are placed in a dedicated level arena carved
 * from the EE block's unallocated span,
 *   [GK_DGO_LEVEL_OFF, GK_EE_SIZE) = [0xD00000, 0x2000000),
 * 19 MiB above the global heap. The boot census's ee_headroom
 * figure (28,835,840) counts from the stacks region; the span
 * this arena takes is the part of it no allocator owns. The
 * largest DGO payload (VI1, 11,328,784 B) plus the game's own
 * 2 x 2 MiB staging reservation fits with ~3.6 MiB to spare.
 */
#ifndef GKLITE_DGO_H
#define GKLITE_DGO_H

#include <stdint.h>
#include "gklite.h"

void gk_dgo_startup_str_prime(void);
void gk_dgo_startup_str_clear(void);

#define GK_DGO_LEVEL_OFF  0x2D00000u /* Build 77: above the 40 MiB global heap (arena stays 19 MiB) */
#if defined(JAK_ARENA_HEAP) && JAK_ARENA_HEAP
#define GK_DGO_LEVEL_SIZE (GK_ARENA_HOLE_OFF - GK_DGO_LEVEL_OFF) /* ART.CGO and COMMON.CGO; the C heap has the rest */
#elif defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
#define GK_DGO_LEVEL_SIZE (GK_LEVEL_CODE_OFF - GK_DGO_LEVEL_OFF) /* the level code's symbols and types above it */
#else
#define GK_DGO_LEVEL_SIZE (GK_SCRATCH_OFF - GK_DGO_LEVEL_OFF) /* 19 MiB - 128 KiB (Build 77: scratchpad + dram stack at the top) */
#endif

/* link-flag bitfield (goal_src/jak1/engine/load/load-dgo.gc) */
#define GK_DGO_FLAG_OUTPUT_LOAD       0x1u
#define GK_DGO_FLAG_OUTPUT_LOAD_TRUE  0x2u
#define GK_DGO_FLAG_EXECUTE           0x4u
#define GK_DGO_FLAG_PRINT_LOGIN       0x8u
#define GK_DGO_FLAG_FORCE_DEBUG       0x10u
#define GK_DGO_FLAG_FAST_LINK         0x20u

/* A kheap cursor over EE offsets, mirroring jak1's kheapinfo
 * {base, current, top_base, top}. For the GOAL bridge the four
 * words are read from (and current written back to) the EE heap
 * struct the game passes; for the C entry they live in the
 * arena's own static instance. */
typedef struct {
	uint32_t base;     /* EE offset of heap base */
	uint32_t current;  /* EE offset of bottom-allocation cursor */
	uint32_t top_base; /* EE offset of the top region's floor */
	uint32_t top;      /* EE offset of heap top */
} gk_dgo_heap;

typedef struct {
	uint32_t objs;       /* objects in the container */
	uint32_t linked;     /* objects fully linked (V4/V2) */
	uint32_t partial;    /* objects placed but with unresolved links */
	uint32_t code_objs;  /* V3 objects placed, links deferred (MIPS) */
	uint32_t ptr_fixups; /* V2 OFFSETS-state pointer fixups applied */
	uint32_t sym_links;  /* symbol words patched */
	uint32_t type_links; /* type words patched */
	uint32_t sym_miss;   /* symbol links whose word was not the -1 sentinel */
	uint32_t type_miss;  /* (reserved; type misses intern instead) */
	uint32_t bytes;      /* payload bytes placed */
	uint32_t interned_syms;
	uint32_t interned_types;
	uint32_t relocated;  /* Build 79: relocate methods run (texture pages) */
	uint32_t last_obj;   /* Build 78: EE pointer of the last data object logged in (placed + 4) */
	uint32_t typed_tops; /* Build 78: objects whose first word linked to a type (a GOAL basic at +4) */
} gk_dgo_result;

/* Build 84: harness pad state for the cpad bridge (pad-buttons
 * bitfield + analog bytes, centre 128). Written once per frame by
 * the harness (main.c LIVE loop / host gate probe). */
extern uint32_t gk_pad_mask_held;
extern uint8_t gk_pad_leftx, gk_pad_lefty, gk_pad_rightx, gk_pad_righty;

/* Reset the level arena cursor (does not clear EE memory). */
void gk_dgo_arena_init(void);

/* The arena's heap, for callers that want the numbers. */
const gk_dgo_heap* gk_dgo_arena_heap(void);

/* Load + link one DGO/CGO file from an explicit SD path into the
 * given heap cursor. heap->current is advanced past the placed
 * objects. Returns 0 on success (per-object detail in *res and
 * the log), negative on a named failure (also logged):
 *   -1 open fail, -2 header fail, -3 truncated container,
 *   -4 heap overflow, -5 link data too big for the bounce buffer.
 * Objects are processed in container order; a failure mid-file
 * leaves earlier objects placed (same as upstream). */
int gk_dgo_load_file(const char* sd_path, gk_dgo_heap* heap,
                     uint32_t flags, gk_dgo_result* res);

/* From-C convenience: build the SD path for a bare name the way
 * upstream load_and_link_dgo does (uppercase; append .CGO when
 * the name carries no extension) under sdmc:/jak3ds/, and load
 * into the level arena. */
int gk_dgo_load_c(const char* name, uint32_t flags, gk_dgo_result* res);

/* GOAL-visible bridge for `dgo-load`:
 *   (function string kheap link-flag int none)
 * Registered by gk_dgo_register() (called from gk_init in the
 * integration patch). Args arrive as EE offsets, as with every
 * gk-lite bridge. The heap argument is the EE offset of the
 * game's kheap struct; its {base,current,top_base,top} words are
 * read in place and current is written back. A heap struct whose
 * base/top fall outside the EE block (or a null heap) falls back
 * to the level arena -- the boot-period case, before any GOAL
 * kheap exists. */
uint32_t bridge_dgo_load(uint32_t name_off, uint32_t heap_off,
                         uint32_t flag, uint32_t buffer_size);

/* Register the dgo-load bridge symbol. Call once from gk_init
 * after the other bridge registrations. */
void gk_dgo_register(void);
/* The two empty sound banks the game starts with; after the top level. */
void gk_sound_banks_start(void);
void gk_dgo_tail_set_core(int core);
void gk_dgo_tail_shutdown(void);

#endif
