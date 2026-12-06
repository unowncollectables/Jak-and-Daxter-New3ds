/* gklite.h -- PROPER-0 (Build 33): gk-lite, a minimal GOAL kernel
 * alive inside the harness process. See gklite.c for the design
 * notes. The generated GOAL code (source/gkslice.s, produced by
 * goalc's ARMv6 text target) runs against this kernel: symbol
 * values, heaps, and the synthetic process model all live in the
 * 32 MiB EE block below.
 */
#ifndef GKLITE_H
#define GKLITE_H

#include <stdint.h>
#include <stddef.h>

/* The EE block: generated code addresses it by offset; the asm
 * symbol name is load-bearing (the generated .s references
 * gk_ee_base for function values and the function table). */
extern unsigned char gk_ee_base[];
#define GK_EE_SIZE (32u * 1024u * 1024u)

/* EE layout (offsets from gk_ee_base) */
#define GK_SYMTAB_OFF   0x1000u   /* r11 (st) points here */
#define GK_SYM_SLOT     8u        /* one value cell per symbol */
#define GK_SYM_RESERVED 2u        /* slots 0/1 are #f / #t (jak1 fix syms) */
#define GK_COMMON_OFF   0x10000u  /* common kmalloc heap */
#define GK_COMMON_SIZE  (1u * 1024u * 1024u)
#define GK_POOL_OFF     0x200000u /* per-process pools */
#define GK_POOL_SIZE    (256u * 1024u)
#define GK_MAX_PROCS    8
#define GK_STACK_OFF    0x400000u /* per-process stacks */
#define GK_STACK_SIZE   (64u * 1024u)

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
	uint32_t pool_used;
	const char* name;
} gk_proc;

/* kernel log sink: the harness installs its logLine here */
extern void (*gk_log_sink)(const char* line);
void gk_logf(const char* fmt, ...);

/* lifecycle */
void gk_init(void);
int  gk_sym_index(const char* name);              /* -1 if absent */
uint32_t gk_sym_value(const char* name);          /* 0 if absent */
void gk_set_sym_value(const char* name, uint32_t v);
uint32_t gk_func_value(const char* name);         /* via gk_func_table */

/* heaps */
uint32_t gk_kmalloc_common(uint32_t bytes);       /* EE offset, 0 = OOM */
uint32_t gk_pool_alloc(gk_proc* p, uint32_t bytes);

/* processes */
gk_proc* gk_spawn(const char* name, const char* func_name, uint32_t arg0);
void gk_run_all(void);                            /* schedule to completion */
const char* gk_state_name(gk_proc_state s);

/* census: prints the kernel heap picture through gk_logf */
void gk_census(const char* tag);

/* asm (gk_asm.s / gk_trampoline.s) */
void gk_switch(gk_ctx* save, gk_ctx* load);
uint32_t gk_call3(const void* fn, const void* ee, uint32_t proc, uint32_t symtab,
                  uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t gk_call4(const void* fn, const void* ee, uint32_t proc, uint32_t symtab,
                  uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t gk_call1(const void* fn, const void* ee, uint32_t proc, uint32_t symtab,
                  uint32_t a0);
uint32_t gk_call2(const void* fn, const void* ee, uint32_t proc, uint32_t symtab,
                  uint32_t a0, uint32_t a1);

/* bridge event counters (suspends / throws / exits), for checks */
void gk_stats(uint32_t* suspends, uint32_t* throws_, uint32_t* exits);

#endif
