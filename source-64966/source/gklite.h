/* gklite.h -- PROPER-0 (Build 33) + PROPER-1 (Build 35): gk-lite,
 * a minimal GOAL kernel alive inside the harness process. See
 * gklite.c for the design notes. The generated GOAL code
 * (source/gkslice.s, produced by goalc's ARMv6 text target, plus
 * the hand-emitted rung-1 unit source/gkslice1.s) runs against
 * this kernel: symbol values, heaps, types, statics, and the
 * process model all live in the 32 MiB EE block below.
 */
#ifndef GKLITE_H
#define GKLITE_H

#include <stdint.h>
#include <stddef.h>

/* The EE block: generated code addresses it by offset; the asm
 * symbol name is load-bearing (the generated .s references
 * gk_ee_base for function values and the function table). */
extern unsigned char* gk_ee_base; /* Build 40: app-heap block, set by gk_init */
/* Build 77: the top 128 KiB of the EE block: the PC port's fake
 * scratchpad (64 KiB aligned, mkcorpus_boot.py defines it there) and
 * the 32 KiB *dram-stack* (temp threads of the kernel dispatcher). */
/* Build 78: GOAL's own basic layout -- an object pointer is its type
 * word + 4 (the layout of the PS2 data in the user's DGO files). Field
 * offsets from the type system count from the type word; GKF() turns one
 * into a pointer-relative offset. Until B77 gk-lite pointed at the type
 * word itself (header addressing). */
#define GK_STD_LAYOUT 1
#define GKF(o) ((uint32_t)(o) - 4u)
#define GK_STR_LEN   0u /* string allocated-length (B77: +4) */
#define GK_STR_CHARS 4u /* string data (B77: +8) */
#define GK_SCRATCH_OFF    0x3FE0000u
/* The game's two cutscene stream buffers (external-art-buffer): their base is
 * baked into the slice (tools/rung3/b84-title-tests.gc). They lie 247 KiB
 * apart, and str-load may read 255 KiB into either one. */
#define GK_STR_BUF_OFF    0x3F60000u
#define GK_STR_BUF_END    (GK_STR_BUF_OFF + 0x3DC00u + 0x3FC00u) /* 0x3FDD800 */
#define GK_DRAM_STACK_OFF 0x3FF0000u
#define GK_EE_SIZE (64u * 1024u * 1024u) /* Build 77: 64 MiB (B76 56, B75 32): global heap 40 MiB for the core globals + level heaps */

/* EE layout (offsets from gk_ee_base) */
#define GK_SYMTAB_OFF   0x1000u   /* r11 (st) points here */
#define GK_SYM_SLOT     8u        /* one value cell per symbol */
#define GK_SYM_RESERVED 2u        /* slots 0/1 are #f / #t (jak1 fix syms) */
/* Build 62: B61 shipped with 81 types against a 113-type region
 * butted against statics, and statics at 14.8 KiB of a 16 KiB region.
 * text-h (GAME gd 50) pushed statics past 16 KiB -> statics_build
 * refused the image -> every static (PROPER rec/fmt) read empty.
 * Types move above the statics; statics stay at 0xC000 (goalc bakes
 * that base) and grow to 256 KiB (fixup word index is u16*4). */
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
/* The levels' own code (gk-level-code.c) brings 449 types and about 2,100
 * symbols. The type objects move to the top of the DGO arena (nothing bakes
 * their address) with room for all of them, and symbols the first table has
 * no room for take a second one; every address the slice bakes in (r11, the
 * statics, symbol->string's delta) stays.
 * The second table's name pointers follow it at GK_SYMSTR_DELTA, and have to
 * end below the stream buffers: with the table at 0x3DE0000 they lay at
 * 0x3FCF000, inside the second buffer, and chunk 3 of SIHISB.STR (217,088
 * bytes) wrote over the first 15,360 bytes of them. The next entity searched
 * by name on Misty Island then read a tag's name through cutscene data (New
 * Game's fault in lookup-tag-idx, runs 14 and 15). */
#define GK_LEVEL_CODE_OFF 0x3D60000u
#define GK_SYM2_OFF     GK_LEVEL_CODE_OFF
#define GK_SYM2_END     (GK_SYM2_OFF + 0x10000u) /* 8,192 symbols */
#define GK_TYPE_OFF     0x3DF1000u
#define GK_TYPE_REGION  0xA5000u  /* 1,280 types */
#define GK_SYM2_STR_OFF 0x119000u /* their names: where the types were */
#define GK_SYM2_STR_END 0x189000u
#else
#define GK_TYPE_OFF     0x119000u /* Build 77: was 0xB0000 (statics grew). type objects (Build 73: was 0xA0000, B67; 0x80000, B62; 0x8000 before) */
#define GK_TYPE_REGION  0x70000u /* Authorial title/Village/Misty/Training needs >620 types; fixed start and stride. */
#endif
/* JAK_ARENA_HEAP: the part of the DGO arena (gklite_dgo.h) the C heap uses.
 * What the game loads into the arena is ART.CGO (3,132,112 bytes on the disc)
 * and COMMON.CGO (191,856), headers and link tables included; the arena keeps
 * 3,670,016. The end is where JAK_LEVEL_CODE's symbols start, with or without
 * that switch: the C heap gives up 512 KiB so that their names clear the
 * stream buffers. */
#if defined(JAK_ARENA_HEAP) && JAK_ARENA_HEAP
#define GK_ARENA_HOLE_OFF 0x3080000u
/* The levels' own code stays in the game's level heaps, as on the PS2: the
 * game tells what is a level's by whether it lies inside that level's heap
 * (unlink-part-group-by-heap, deactivate-entities, entity get-level), and
 * d7def0c's room outside them left village1's particle groups and their
 * processes alive after its heap went to intro (run 14). Misty's overrun in
 * run 13 came from the link bridge throwing away the game's own heap rewind
 * after a texture page's near segment went to VRAM (gklite_dgo.c). */
#define GK_ARENA_HOLE_END 0x3D60000u
/* What the switch moves from the app heap to the linear heap, for the level
 * files: the whole 13.4 MiB, also when the levels' code takes its room from
 * the hole. The C heap gives that room up (run 9 left 9.4 MB of it unused),
 * so the level files on the card (made with FREE_MB=71) still fit. */
#define GK_ARENA_LINEAR_BYTES (0x3DE0000u - GK_ARENA_HOLE_OFF)
extern unsigned char* gk_ee_reserved; /* main.c: the block, set aside before malloc starts */
#endif
/* Build 58: KERNEL method-set! uses ids up to 26; table grows 16→32.
 * objsz = header 16 + methods 32*4 = 144. Region takes the gap up to
 * STATIC_OFF (was 0x1000; 32 types × 144 still fit in 0x4000). */
#define GK_TYPE_NMETHODS 128u /* Build 62: was 32; GAME types go past id 31 */
#define GK_TYPE_OBJSZ   (16u + GK_TYPE_NMETHODS * 4u)
#define GK_STATIC_OFF   0xC000u   /* statics image, fixups applied (Build 35) */
/* Build 57: KERNEL objects pushed the slice statics image to ~7 KiB
 * (was 4 KiB). Region grows into the unused gap before GK_COMMON_OFF. */
#define GK_STATIC_REGION 0x10D000u /* Build 77: 0xC000..0x100000 (976 KiB; the base-object
                                   * init forms took the image to 683,540 B). Build 73: 0xC000..0xB0000 (656 KiB; B67 0x94000). Raised
                                   * 64 KiB for the un-deny admission: the B72 image is
                                   * 604,796 B (1,412 B headroom at B72's 0x94000); the
                                   * all-five experiment record measured the same
                                   * 604,796 B, so the raise is pure margin (66,948 B
                                   * over the B72 image) for record variance. */
#define GK_SYMTAB_END   GK_STATIC_OFF /* Build 62: symtab may grow up to statics */
#define GK_COMMON_OFF   0x189000u /* Same shared heap, moved past the restored opening types. */
#define GK_COMMON_SIZE  0x20000u /* Unchanged shared allocator capacity. */
/* Build 81: symbol->string. The game's (symbol->string sym) macro reads the
 * word at sym + SYM_TO_STRING_OFFSET. OpenGOAL's 0x20000 lands inside the
 * statics image here (B80: name= in file-info-correct-version? read a
 * statics word as a string pointer -> data abort on the first tpage).
 * hostgate.sh rewrites the constant to GK_SYMSTR_DELTA for the slice, and
 * gk-lite fills one string pointer per symbol cell at cell + DELTA. */
#define GK_SYMSTR_DELTA   0x1EF000u /* sym 0x1000..0xC000 -> table 0x1F0000..0x1FB000 */
#define GK_SYMSTR_STR_OFF 0x1A9000u /* Names moved; fixed symbol-to-string pointer table stays put. */
#define GK_SYMSTR_STR_END (GK_SYMTAB_OFF + GK_SYMSTR_DELTA) /* 0x1F0000 */
/* A symbol's address: a slot of either table. */
static inline int gk_is_symbol_cell(uint32_t v)
{
	if (v & (GK_SYM_SLOT - 1u)) return 0;
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
	if (v >= GK_SYM2_OFF && v < GK_SYM2_END) return 1;
#endif
	return v >= GK_SYMTAB_OFF && v < GK_SYMTAB_END;
}
void gk_symstr_set(uint32_t cell_off, const char* name); /* Build 81 */
extern uint32_t gk_stack_news; /* Build 83 */
uint32_t gk_global_used(void);  /* Build 83: global heap bytes in use */
#define GK_POOL_OFF     0x200000u /* per-process pools */
#define GK_POOL_SIZE    (256u * 1024u)
#define GK_MAX_PROCS    8
#define GK_STACK_OFF    0x400000u /* per-process stacks */
#define GK_STACK_SIZE   (64u * 1024u)
#define GK_GLOBAL_OFF   0x500000u /* Build 41 G5: the GOAL global heap (new 'global X) */
#define GK_GLOBAL_SIZE  (40u * 1024u * 1024u) /* Build 77: 0x500000..0x2D00000 (B76 32 MiB) */
#define GK_CATCH_OFF    0x480000u /* per-process catch-frame stacks (Build 35;
                                   * Build 74: was 0x600000, inside the 8 MiB
                                   * global heap 0x500000..0xD00000 -- the
                                   * free-list could grow over live catch
                                   * frames. Now directly above the process
                                   * stacks (0x400000 + 8*64 KiB = 0x480000),
                                   * clear of GK_GLOBAL_OFF. From Claude's
                                   * PR #2 (fix f), adopted in the B74
                                   * reconciliation. */
#define GK_CATCH_PER_PROC 0x1000u
#define GK_CATCH_FRAME_SIZE 144u

/* A free-list heap over an EE region (Build 35: replaces the
 * PROPER-0 bump allocators). Blocks tile the region; each block
 * is an 8-byte header (payload size | used bit, next-free link)
 * followed by its payload. The free list is address-ordered and
 * coalesced, so first-fit is deterministic. */
typedef struct {
	uint32_t base, size;
	uint32_t free_head;  /* EE offset of first free block header, 0 = none */
	uint32_t used_span;  /* sum of (8 + payload) over live blocks */
	uint32_t align16;    /* Build 79: payloads 16-byte aligned (block spans multiples of 16) */
} gk_heap;

void gk_heap_init(gk_heap* h, uint32_t base, uint32_t size);
uint32_t gk_heap_alloc(gk_heap* h, uint32_t bytes); /* payload EE offset, 0 = OOM */
void gk_heap_free(gk_heap* h, uint32_t payload_off);
void gk_heap_stats(const gk_heap* h, uint32_t* free_blocks,
                   uint32_t* largest_free, uint32_t* free_span);

/* A type object in the EE block (Build 35; methods added Build 41/G4).
 * Layout: +0 type_of (the "type" type object), +4 parent, +8 size,
 * +12 name_cell (EE offset of the name symbol's value cell, 0 if the
 * type has no manifest symbol), +16.. the GOAL method table — method
 * id i at 16+4*i, exactly get_offset_of_method's layout (Build 41 G5:
 * (new 'global X) dispatches through X's method 0). The type's name
 * lives in the manifest (gk_type_names); the object carries none.
 * GK_TYPE_OBJSZ matches (Build 58: 144 B). */
typedef struct {
	/* Build 75: GOAL's own `type` layout, pointer-relative (the type
	 * object pointer is this struct's address): +0 symbol, +4 parent,
	 * +8 size (u16) | psize (u16), +12 heap-base (u16) |
	 * allocated-length (u16), +16 methods. goalc reads `type` fields
	 * pointer-relative under the ARMv6 target (Build 75), so compiled
	 * (-> t parent) is +4 here -- until B74 it read +8 (the size word)
	 * and type-type? walked off into garbage. The type's own type tag
	 * sits at ptr-4 like every basic's (the previous slot's last method
	 * word, which types_build reserves: method id 127 is refused). */
	uint32_t name_cell;   /* GOAL: symbol */
	uint32_t parent;
	uint32_t size;        /* low 16: size; high 16: psize (0) */
	uint32_t heap_alloc;  /* low 16: heap-base; high 16: allocated-length */
	/* +16..: the GOAL method table (method id i at 16+4*i,
	 * get_offset_of_method). The kernel's name for the type lives in
	 * the manifest (gk_type_names) — the object carries no name. */
	uint32_t methods[GK_TYPE_NMETHODS]; /* Build 58: ids 0..31 */
} gk_type_obj;
/* Build 75: a type object's tag word (ptr-4). */
#define gk_type_tag(off) ((uint32_t*)(gk_ee_base + (off) - 4u))

/* A catch frame: a GOAL object living on the process' own
 * catch stack (Build 35). +0 type_of (the catch-frame type
 * object), +4 tag, +8 thrown code, +12 prev frame, +16 the
 * captured context (gk_ctx, 124 B) -- 144 B total. The ctx
 * field is spelled out in gklite.c, not here. */

/* statics fixup kinds (gkmanifest.h carries the table) */
#define GK_FIXUP_SYM  1 /* write the target symbol's value-cell EE offset */
#define GK_FIXUP_FN   2 /* write the target function's value */
#define GK_FIXUP_TYPE 3 /* write the target type object's EE offset */

/* context block for gk_switch (gk_asm.s); field order is ABI */
typedef struct {
	uint32_t r0, r1, r2, r3;
	uint32_t r4, r5, r6, r7, r8, r9, r10, r11;
	uint32_t sp, lr, pc;
	uint32_t d8_15[16]; /* d8..d15 as words */
} gk_ctx;

typedef enum {
	GK_PROC_EMPTY = 0,
	GK_PROC_READY,     /* fabricated, never run */
	GK_PROC_SUSPENDED, /* yielded via gk-suspend */
	GK_PROC_RETURNED,  /* function returned (see retval) */
	GK_PROC_EXITED,    /* left via gk-exit-process */
	GK_PROC_THREW      /* left via gk-throw (see throw_code) */
} gk_proc_state;

typedef struct {
	gk_ctx ctx;
	gk_proc_state state;
	uint32_t func;       /* EE offset of the entry function value */
	uint32_t retval;
	uint32_t throw_code;
	uint32_t pool_base;  /* EE offset of this process' pool */
	uint32_t pool_used;  /* live span (headers + payloads) in the pool */
	int slot;            /* process slot index (pool/catch region key) */
	gk_heap heap;        /* this process' pool allocator (Build 35) */
	uint32_t catch_top;  /* EE offset of the top catch frame, 0 = none */
	uint32_t catch_next; /* bump pointer into the catch region */
	char name[24];       /* Build 40: a copy -- B39 kept the caller's pointer, so every
	                      * soak worker logged the last name written to main's nm[] */
} gk_proc;

/* kernel log sink: the harness installs its logLine here */
extern void (*gk_log_sink)(const char* line);
void gk_logf(const char* fmt, ...);
extern int gk_quiet;             /* Build 40: suppress per-op GK lines (FAIL/BAD still print) */
extern uint32_t gk_quiet_count;   /* lines suppressed while quiet */

/* lifecycle */
void gk_init(void);
int  gk_sym_index(const char* name);              /* -1 if absent */
uint32_t gk_sym_value(const char* name);          /* 0 if absent */
uint32_t gk_game_function(const char* name);      /* also the helpers that have no symbol */
const char* gk_symbol_name(uint32_t value);
uint32_t gk_find_static_data_symbol(const char *name); /* 0 if not interned by static data */
uint32_t gk_static_data_symbol_count(void);     /* for logs; "?" if no symbol */
void gk_set_sym_value(const char* name, uint32_t v);
uint32_t gk_func_value(const char* name);
uint32_t gk_b84_fix_infos(void);                  /* Build 84 attempt 2: level-info continues repair */

/* heaps */
uint32_t gk_kmalloc_common(uint32_t bytes);       /* EE offset, 0 = OOM */
void gk_kfree_common(uint32_t payload_off);
void gk_common_stats(uint32_t* used, uint32_t* free_blocks,
                     uint32_t* largest_free);   /* PROPER-2 */
uint32_t gk_pool_alloc(gk_proc* p, uint32_t bytes);
void gk_pool_free(gk_proc* p, uint32_t payload_off);

/* types + statics (Build 35) */
uint32_t gk_type_offset(const char* name);       /* EE offset, 0 if absent */
const char* gk_type_name_any(uint32_t kind);   /* a type's name: the slice's, or with JAK_LEVEL_CODE a level's */

/* processes */
gk_proc* gk_spawn(const char* name, const char* func_name, uint32_t arg0);
void gk_run_all(void);                            /* schedule to completion */
const char* gk_state_name(gk_proc_state s);

/* census: prints the kernel heap picture through gk_logf */
void gk_census(const char* tag);

/* asm (gk_asm.s / gk_trampoline.s) */
void gk_switch(gk_ctx* save, gk_ctx* load);
/* Build 77: GOAL call with up to 8 args; pp register read */
uint32_t gk_callv(const void* fn, const void* ee, uint32_t proc, uint32_t symtab, const uint32_t* args);
uint32_t gk_read_pp(void);
/* Build 77: GOAL threads on ARM (gklite.c) */
void gk_threads_register(void);
void gk_threads_late(void);
uint32_t gk_spawn_display(void);
extern uint32_t gk_thread_starts, gk_thread_suspends, gk_thread_resumes;
uint32_t gk_catch_begin_wrap(uint32_t tag);       /* the GOAL-visible gk-catch-begin */
uint32_t gk_catch_new_wrap(void);                 /* Build 84 attempt 11: GOAL-visible
                                                   * catch-frame 'new -- captures pp (r9)
                                                   * in asm before C code can clobber it,
                                                   * then calls bridge_catch_new */
uint32_t bridge_catch_new(uint32_t pp, uint32_t alloc, uint32_t type_off, uint32_t name,
                          uint32_t func, uint32_t params); /* its C half (gk_catch_new_wrap calls it) */
uint32_t bridge_catch_alloc(uint32_t tag);        /* its C half (frame registration) */
uint32_t gk_call3(const void* fn, const void* ee, uint32_t proc, uint32_t symtab,
                  uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t gk_call4(const void* fn, const void* ee, uint32_t proc, uint32_t symtab,
                  uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t gk_call5(const void* fn, const void* ee, uint32_t proc, uint32_t symtab,
                  uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4); /* Build 40 */
uint32_t gk_call1(const void* fn, const void* ee, uint32_t proc, uint32_t symtab,
                  uint32_t a0);
uint32_t gk_call2(const void* fn, const void* ee, uint32_t proc, uint32_t symtab,
                  uint32_t a0, uint32_t a1);

/* bridge event counters (suspends / throws / exits), for checks */
void gk_stats(uint32_t* suspends, uint32_t* throws_, uint32_t* exits);
uint32_t gk_catch_hits(void);                     /* throws caught by a frame */

/* PROPER-2 (Build 37) additions */
uint32_t gk_switches(void);   /* scheduler activations, all run_all calls */
uint32_t gk_recycles(void);   /* dead process slots recycled by gk_spawn */
void gk_run_top_level(void);  /* run the generated top-level function once:
                               * executes the corpus' own define/set! forms
                               * (the compiler-emitted statics construction) */
uint32_t bridge_catch_arm_pre(uint32_t frame_off); /* link a GOAL-allocated
                               * catch frame into the current process */
uint32_t bridge_format_real(uint32_t dest, uint32_t fmt_off, uint32_t a0, uint32_t a1,
                            uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
uint32_t gk_format_real_wrap(void); /* GOAL-visible format: args in r0..r7 (GOAL convention) */
uint32_t bridge_blerc_one_fragment(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3,
                                   uint32_t t0, uint32_t t1); /* Build 84 attempt 3:
                                   * setup-blerc-chains-for-one-fragment (mips2c
                                   * merc_blend_shape.cpp) as a C bridge */
uint32_t gk_blerc_one_wrap(void); /* GOAL-visible form: args in r0..r5 (gk_asm.s) */
uint32_t bridge_rpc_call(uint32_t port, uint32_t fno, uint32_t async_,
                         uint32_t send_off, uint32_t send_size,
                         uint32_t recv_off, uint32_t recv_size); /* Build 84
                                   * attempt 8: the OVERLORD RPC bridge
                                   * (gklite_dgo.c); GOAL reaches it through
                                   * gk_rpc_call_wrap, which delivers args
                                   * 5..7 from GOAL r4..r6 */
uint32_t gk_rpc_call_wrap(void); /* GOAL-visible rpc-call: args in r0..r6 (gk_asm.s) */
uint32_t gk_catch_arm_wrap(uint32_t frame_off);    /* GOAL-visible gk-catch-arm
                               * (gk_asm.s): capture + arm, 0 = armed,
                               * thrown code on landing */

#endif
