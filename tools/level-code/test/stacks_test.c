/* Host test (qemu-arm) of the stacks the game's processes run on
 * (gklite.c, JAK_SHARED_STACKS): the game's own kernel-dispatcher runs 200
 * processes for 400 frames. Each keeps numbers on its stack across every
 * suspend and checks them; between their turns, trans hooks and processes
 * started from inside others write all over the same stacks; some end by
 * themselves, some are killed while they sleep, and new ones take their
 * place. Built and run by check.sh. */
#include <malloc.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ucontext.h>
#include <unistd.h>
#include "gklite.h"
#include "gkmanifest.h"

#define W(a) (*(uint32_t*)(gk_ee_base + (a)))
#define N 200
#define FRAMES 400
extern void (*gk_log_sink)(const char*);
extern uint32_t gk_thread_suspend_c(void);
static uint32_t proc[N], pid[N], turns[N], born[N], frame;
static int bad, nested, ended, killed;

static void sink(const char* l)
{
	static int n;
	if (strstr(l, "OOM") || strstr(l, "OVERRUN") || strstr(l, "BLOCKED") || strstr(l, "FULL") || strstr(l, "NOTHING"))
	{
		bad++;
		if (n++ < 20) fputs(l, stdout);
	}
	if (strstr(l, "largest saved") || strstr(l, "suspended below")) fputs(l, stdout);
}
static void died(int s, siginfo_t* i, void* c)
{
	const ucontext_t* u = c;
	printf("SIGNAL %d at frame %lu pc=%lx lr=%lx addr=%p ee=%p\n", s, (unsigned long)frame, (unsigned long)u->uc_mcontext.arm_pc,
	       (unsigned long)u->uc_mcontext.arm_lr, i->si_addr, gk_ee_base);
	fflush(stdout);
	_exit(3);
}
static uint32_t ref(const void* f) { return (uint32_t)(uintptr_t)f - (uint32_t)(uintptr_t)gk_ee_base; }
static uint32_t call(uint32_t fn, uint32_t pp, const uint32_t a[8])
{
	if (!fn) { printf("a method is missing\n"); return 0; }
	return gk_callv((const void*)(uintptr_t)((uint32_t)(uintptr_t)gk_ee_base + fn), gk_ee_base, pp, GK_SYMTAB_OFF, a);
}
static uint32_t named(const char* fn, const uint32_t a[8])
{
	const uint32_t f = gk_sym_value(fn);
	if (!f) { printf("no function %s\n", fn); _exit(8); }
	return call(f, 0, a);
}
static __attribute__((noinline)) uint32_t scribble(uint32_t seed, int bytes)
{
	volatile uint8_t mess[bytes];
	for (int i = 0; i < bytes; i++) mess[i] = (uint8_t)(seed * 31u + i);
	return mess[seed % (uint32_t)bytes];
}
static uint32_t trans(void) { return scribble(frame, 6000); }
static uint32_t short_life(uint32_t a) { nested++; return scribble(a, 9000); }
static uint32_t make(uint32_t code, uint32_t arg);

static uint32_t body(uint32_t me)
{
	const int words = 4 + (int)(me % 23u) * 9;
	uint32_t keep[words];
	const uint32_t salt = (me + 1u) * 2654435761u ^ born[me];
	for (int i = 0; i < words; i++) keep[i] = salt + (uint32_t)i;
	__asm__ volatile("" : : "r"(keep) : "memory");
	for (uint32_t turn = 0;; turn++)
	{
		for (int i = 0; i < words; i++)
			if (keep[i] != salt + (uint32_t)i)
			{
				if (bad++ < 10) printf("process %lu lost word %d at frame %lu\n", (unsigned long)me, i, (unsigned long)frame);
				keep[i] = salt + (uint32_t)i;
			}
		turns[me]++;
		if (me % 11u == 3u && turn % 7u == 2u) /* one started inside another, run on a stack above it */
		{
			const uint32_t p = make(0, 0);
			const uint32_t f = gk_sym_value("reset-and-call");
			if (p) call(f, p, (uint32_t[8]){W(p + 40), ref(short_life), me});
			if (p) call(W(W(p - 4) + 16 + 40), p, (uint32_t[8]){p}); /* deactivate, method 10 */
		}
		if (me % 17u == 5u && turn == 40u) { ended++; proc[me] = 0; return 0; }
		(void)gk_thread_suspend_c();
	}
}
static uint32_t make(uint32_t code, uint32_t arg)
{
	const uint32_t pool = gk_sym_value("*nk-dead-pool*"), t = gk_type_offset("process");
	const uint32_t p = call(W(W(pool - 4) + 16 + 4 * 14), 0, (uint32_t[8]){pool, t, 1024}); /* get-process */
	if (!p || p == GK_SYMTAB_OFF) return 0;
	call(W(W(p - 4) + 16 + 4 * 9), 0, (uint32_t[8]){p, gk_sym_value("*default-pool*"), gk_dgo_symbol("test"), 0x2D30000u}); /* a free place for its PS2 stack */
	if (code)
	{
		named("set-to-run", (uint32_t[8]){W(p + 40), code, arg});
		if (arg % 3u == 1u) W(p + 56) = ref(trans); /* trans-hook */
	}
	return p;
}
int main(void)
{
	static char alt[65536];
	const stack_t st = { .ss_sp = alt, .ss_size = sizeof alt };
	struct sigaction a = { .sa_sigaction = died, .sa_flags = SA_SIGINFO | SA_ONSTACK };
	sigaltstack(&st, 0);
	sigaction(SIGSEGV, &a, 0);
	sigaction(SIGILL, &a, 0);
	sigaction(SIGBUS, &a, 0);
	setvbuf(stdout, 0, _IOLBF, 0);
	gk_log_sink = sink;
	gk_init();
	gk_run_top_level();
	gk_set_sym_value("*listener-function*", GK_SYMTAB_OFF);
	const struct mallinfo2 before = mallinfo2();
	uint32_t expect = 0, seed = 1;
	int live = 0;
	for (frame = 0; frame < FRAMES; frame++)
	{
		for (int i = 0; i < N; i++)
			if (!proc[i])
			{
				born[i]++;
				if (!(proc[i] = make(ref(body), (uint32_t)i))) { if (frame == 0 && bad++ < 3) printf("no process %d\n", i); continue; }
				pid[i] = W(proc[i] + 36);
			}
		seed = seed * 1103515245u + 12345u;
		if (frame > 5 && frame % 3u == 0)
		{
			const int k = (int)(seed >> 16) % N;
			if (proc[k] && W(proc[k] + 36) == pid[k])
			{
				call(W(W(proc[k] - 4) + 16 + 40), 0, (uint32_t[8]){proc[k]});
				proc[k] = 0;
				killed++;
			}
		}
		live = 0;
		for (int i = 0; i < N; i++) live += proc[i] != 0;
		expect += (uint32_t)live;
		named("kernel-dispatcher", (uint32_t[8]){0});
	}
	uint32_t got = 0;
	for (int i = 0; i < N; i++) got += turns[i];
	const struct mallinfo2 after = mallinfo2();
	if (got != expect) { bad++; printf("turns %lu, expected %lu\n", (unsigned long)got, (unsigned long)expect); }
	if (!nested || !ended || !killed) bad++;
	printf("stacks (%s): %d processes, %lu turns, %d started inside others, %d ended, %d killed asleep, %lu KB of the app heap, bad %d\n",
	       JAK_SHARED_STACKS ? "shared" : "one each", live, (unsigned long)got, nested, ended, killed,
	       (unsigned long)((after.uordblks + after.hblkhd - before.uordblks - before.hblkhd) >> 10), bad);
	return bad != 0;
}
