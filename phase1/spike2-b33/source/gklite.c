/* gklite.c -- PROPER-0 (Build 33): gk-lite, a minimal GOAL kernel
 * alive inside the harness process (PROPER rung 1, priced by
 * phase1/proper-programme-scope.md).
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
 *    generated gk_func_table; the four kernel primitives are bound
 *    to the bridges below.
 *  - kmalloc heaps: one common bump heap + one bump pool per
 *    process, both inside the EE block, with a printed census.
 *  - the process model, synthetic scale: cooperative processes on
 *    fabricated contexts (gk_asm.s), spawn / suspend / resume /
 *    throw-across-the-boundary / pool-alloc / exit, scheduled by
 *    gk_run_all. The catch frame for a throw is the scheduler
 *    itself -- the harness check driver reads the code off the
 *    process block. (GOAL's real catch frames are per-process
 *    objects; that is rung-2 fidelity, named in the worklog.)
 *  - format -> log: gk_logf is the kernel's format service; every
 *    kernel event (bind, spawn, suspend, throw, census) goes
 *    through it to the harness log.
 *
 * Bridges are plain C: the generated code's environment registers
 * (r9 process, r10 EE base, r11 symbol table) are all AAPCS
 * callee-saved, so a C callee preserves them by construction --
 * the same property the Build 7 trampolines rely on.
 */

#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <stddef.h>

#include "gklite.h"
#include "gkmanifest.h"

extern const uint32_t gk_func_table[]; /* in gkslice.s */

unsigned char gk_ee_base[GK_EE_SIZE] __attribute__((aligned(4096)));

void (*gk_log_sink)(const char* line) = NULL;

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
	if (gk_log_sink)
		gk_log_sink(buf);
}

/* ---------------- symbol table ---------------- */

static uint32_t* sym_cell(int idx)
{
	return (uint32_t*)(gk_ee_base + GK_SYMTAB_OFF +
	                   (GK_SYM_RESERVED + (uint32_t)idx) * GK_SYM_SLOT);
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
	/* the table holds host addresses; a function VALUE is the
	 * EE offset (host - EE base) */
	for (int i = 0; i < GK_FUNC_COUNT; i++)
		if (strcmp(gk_func_names[i], name) == 0)
			return gk_func_table[i] - (uint32_t)(uintptr_t)gk_ee_base;
	return 0;
}

/* ---------------- heaps ---------------- */

static uint32_t common_used;

uint32_t gk_kmalloc_common(uint32_t bytes)
{
	uint32_t need = (bytes + 15u) & ~15u;
	if (common_used + need > GK_COMMON_SIZE)
		return 0;
	uint32_t off = GK_COMMON_OFF + common_used;
	common_used += need;
	return off;
}

uint32_t gk_pool_alloc(gk_proc* p, uint32_t bytes)
{
	uint32_t need = (bytes + 15u) & ~15u;
	if (!p || p->pool_used + need > GK_POOL_SIZE)
		return 0;
	uint32_t off = p->pool_base + p->pool_used;
	p->pool_used += need;
	return off;
}

/* ---------------- processes ---------------- */

static gk_proc procs[GK_MAX_PROCS];
static gk_ctx sched_ctx;
static gk_proc* cur_proc;
static uint32_t stat_suspends, stat_throws, stat_exits;

void gk_stats(uint32_t* suspends, uint32_t* throws_, uint32_t* exits)
{
	if (suspends) *suspends = stat_suspends;
	if (throws_) *throws_ = stat_throws;
	if (exits) *exits = stat_exits;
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

static void bridge_suspend(void)
{
	stat_suspends++;
	gk_logf("GK suspend proc=%s", cur_proc ? cur_proc->name : "?");
	cur_proc->state = GK_PROC_SUSPENDED;
	gk_switch(&cur_proc->ctx, &sched_ctx);
	/* resumed here when the scheduler picks the process again */
}

static uint32_t bridge_throw(uint32_t code)
{
	stat_throws++;
	gk_logf("GK throw proc=%s code=%lu", cur_proc ? cur_proc->name : "?",
	        (unsigned long)code);
	cur_proc->state = GK_PROC_THREW;
	cur_proc->throw_code = code;
	gk_switch(&cur_proc->ctx, &sched_ctx);
	__builtin_unreachable();
}

static void bridge_exit(void)
{
	stat_exits++;
	gk_logf("GK exit-process proc=%s", cur_proc ? cur_proc->name : "?");
	cur_proc->state = GK_PROC_EXITED;
	gk_switch(&cur_proc->ctx, &sched_ctx);
	__builtin_unreachable();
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
	for (int i = 0; i < GK_MAX_PROCS; i++)
	{
		gk_proc* p = &procs[i];
		if (p->state != GK_PROC_EMPTY)
			continue;
		uint32_t fv = gk_func_value(func_name);
		if (!fv)
		{
			gk_logf("GK spawn FAIL: no function %s", func_name);
			return NULL;
		}
		memset(p, 0, sizeof(*p));
		p->name = name;
		p->func = fv;
		p->pool_base = GK_POOL_OFF + (uint32_t)i * GK_POOL_SIZE;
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
	memset(gk_ee_base, 0, GK_EE_SIZE);
	common_used = 0;
	memset(procs, 0, sizeof(procs));
	cur_proc = NULL;
	stat_suspends = stat_throws = stat_exits = 0;

	/* fixed symbols: #f's value cell is slot 0, #t's is slot 1;
	 * each holds its own pointer, as in GOAL. */
	*(uint32_t*)(gk_ee_base + GK_SYMTAB_OFF) = GK_SYMTAB_OFF;
	*(uint32_t*)(gk_ee_base + GK_SYMTAB_OFF + GK_SYM_SLOT) = GK_SYMTAB_OFF + GK_SYM_SLOT;

	/* function symbols from the generated table */
	for (int i = 0; i < GK_FUNC_COUNT; i++)
		gk_set_sym_value(gk_func_names[i], gk_func_value(gk_func_names[i]));

	/* kernel primitives */
	uint32_t base = (uint32_t)(uintptr_t)gk_ee_base;
	gk_set_sym_value("gk-suspend", (uint32_t)(uintptr_t)bridge_suspend - base);
	gk_set_sym_value("gk-throw", (uint32_t)(uintptr_t)bridge_throw - base);
	gk_set_sym_value("gk-pool-alloc", (uint32_t)(uintptr_t)bridge_pool_alloc - base);
	gk_set_sym_value("gk-exit-process", (uint32_t)(uintptr_t)bridge_exit - base);

	gk_logf("GK init ee=0x%lx size=%lu symtab_off=0x%lx syms=%d funcs=%d",
	        (unsigned long)(uintptr_t)gk_ee_base, (unsigned long)GK_EE_SIZE,
	        (unsigned long)GK_SYMTAB_OFF, GK_SYM_COUNT, GK_FUNC_COUNT);
}

void gk_census(const char* tag)
{
	gk_logf("GK CENSUS %s ee_size=%lu symtab_slots=%d symtab_bytes=%lu",
	        tag, (unsigned long)GK_EE_SIZE, GK_SYM_COUNT + GK_SYM_RESERVED,
	        (unsigned long)((GK_SYM_COUNT + GK_SYM_RESERVED) * GK_SYM_SLOT));
	gk_logf("GK CENSUS %s common_heap off=0x%lx size=%lu used=%lu free=%lu",
	        tag, (unsigned long)GK_COMMON_OFF, (unsigned long)GK_COMMON_SIZE,
	        (unsigned long)common_used,
	        (unsigned long)(GK_COMMON_SIZE - common_used));
	for (int i = 0; i < GK_MAX_PROCS; i++)
	{
		if (procs[i].state == GK_PROC_EMPTY)
			continue;
		gk_logf("GK CENSUS %s pool proc=%s base=0x%lx size=%lu used=%lu free=%lu",
		        tag, procs[i].name, (unsigned long)procs[i].pool_base,
		        (unsigned long)GK_POOL_SIZE, (unsigned long)procs[i].pool_used,
		        (unsigned long)(GK_POOL_SIZE - procs[i].pool_used));
	}
	gk_logf("GK CENSUS %s stacks region=0x%lx bytes=%lu ee_headroom=%lu",
	        tag, (unsigned long)GK_STACK_OFF,
	        (unsigned long)(GK_MAX_PROCS * GK_STACK_SIZE),
	        (unsigned long)(GK_EE_SIZE - (GK_STACK_OFF + GK_MAX_PROCS * GK_STACK_SIZE)));
}
