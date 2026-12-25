/* Host test (qemu-arm) of the port's level code loader: the engine's compiled
 * game code boots, then the level objects named on the command line are linked
 * from LEVELS.GKM as a level load would link them, twice more over a dirtied
 * heap, and every type and initializer they bring is looked at. Built and run
 * by check.sh. Actors are given birth with the game's own birth! up to where
 * they ask for the level's art, which only the disc has. */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <ucontext.h>
#include <unistd.h>
#include "gklite.h"
#include "gk-level-code.h"
#include "gkmanifest.h"

#define W(a) (*(uint32_t*)(gk_ee_base + (a)))
#define HEAP 0x2D10000u            /* in the level data area */
#define ROOM (11000u * 1024u)      /* the game's level heap */

extern void (*gk_log_sink)(const char*);
extern char skeleton_init[] __asm__("gkfn__x28method_x20initialize_skeleton_x20process_drawable_x29");
static const char* where = "boot";

static int settled;
extern uint32_t gk_source_training_valid_actor(uint32_t kind, uint32_t proc, uint32_t entity);
extern void gk_source_watch_step(void);

static void sink(const char* l)
{
	if (strstr(l, "SOURCE level actor settled")) { settled++; fputs(l, stdout); }
	if (!strncmp(l, "LEVELCODE", 9) && !strstr(l, " ran")) fputs(l, stdout);
	if (strstr(l, "BADTYPE") || strstr(l, "space full")) printf("%s: %s", where, l);
	if (!strncmp(l, "ENGINE SYMBOL", 13) || strstr(l, "village-obs words")) printf("%s: %s", where, l);
}
static void died(int s, siginfo_t* i, void* c)
{
	const ucontext_t* u = c;
	const uintptr_t pc = u->uc_mcontext.arm_pc;
	/* no level data here: an actor that asks for its skeleton got as far as
	 * it can */
	if (pc >= (uintptr_t)skeleton_init && pc < (uintptr_t)skeleton_init + 0x400u) _exit(4);
	printf("SIGNAL %d in %s pc=%lx lr=%lx addr=%p\n", s, where, (unsigned long)pc,
	       (unsigned long)u->uc_mcontext.arm_lr, i->si_addr);
	fflush(stdout);
	_exit(3);
}
/* The engine's own symbols after its top level: a level file that links or
 * runs must leave every one that held a value with a value. Run 10's New Game
 * crashed in Sandover's evil plant, calling the game's
 * joint-control-channel-group-eval! through a cell that held 0. */
static uint32_t engine_cells[GK_SYM_COUNT];
static int engine_cells_lost(const char* by)
{
	int lost = 0;
	for (unsigned i = 0; i < GK_SYM_COUNT; i++)
	{
		const uint32_t v = W(GK_SYMTAB_OFF + (GK_SYM_RESERVED + i) * GK_SYM_SLOT);
		/* the port's own argument cells (*gk-rfip-a4* ...) are set and cleared per call */
		if (engine_cells[i] && !v && strncmp(gk_sym_names[i], "*gk-", 4))
		{
			if (lost++ < 8) printf("ENGINE SYMBOL %s emptied by %s (was 0x%lx)\n", gk_sym_names[i], by,
			                       (unsigned long)engine_cells[i]);
			engine_cells[i] = 0;
		}
	}
	fflush(stdout);
	return lost;
}
static int link_all(int n, char** names, uint32_t* used, int* linked)
{
	uint32_t cur = HEAP;
	int bad = 0;
	*linked = 0;
	/* each round is a new load of the level, as a DGO's start tells the loader */
	static unsigned round;
	char dgo[16];
	snprintf(dgo, sizeof dgo, "test%u.DGO", ++round);
	gk_level_code_dgo(dgo);
	for (int i = 0; i < n; i++)
	{
		where = names[i];
		const int r = gk_level_code_link(names[i], &cur, HEAP + ROOM);
		if (r == 1) ++*linked;
		if (r < 0) bad++;
		bad += engine_cells_lost(names[i]);
	}
	*used = cur - HEAP;
	return bad;
}
static int is_a(uint32_t t, uint32_t of)
{
	for (int i = 0; i < 64 && t; i++)
	{
		if (t == of) return 1;
		if (W(t + 4) == t) return 0;
		t = W(t + 4);
	}
	return 0;
}
static uint32_t yes(void) { return GK_SYMTAB_OFF + GK_SYM_SLOT; }

/* one actor of the type through the game's birth!, in a process of its own */
static int birth(uint32_t type, const char* name, uint32_t at)
{
	fflush(stdout);
	const pid_t child = fork();
	if (!child)
	{
		const uint32_t lev = at + 0x1004u, ent = at + 0x2004u, link = at + 0x2100u;
		alarm(5);
		where = name;
		memset(gk_ee_base + at, 0, 0x4000);
		W(lev - 4) = gk_type_offset("level");
		W(lev) = gk_dgo_symbol("village1");
		W(lev + 16) = gk_dgo_symbol("active");
		W(ent - 4) = gk_type_offset("entity-actor");
		W(ent + 8) = W(ent + 12) = W(ent + 24) = at + 0x3000u; /* no properties */
		W(ent + 20) = link;
		W(ent + 44) = W(link + 60) = 30000;
		W(ent + 52) = type;
		W(link + 8) = ent;
		W(link + 12) = GK_SYMTAB_OFF;
		W(link + 16) = lev;
		/* the compiled birth! here lacks the hand-made call that asks the
		 * port instead of valid? */
		gk_set_sym_value("valid?", (uint32_t)(uintptr_t)yes - (uint32_t)(uintptr_t)gk_ee_base);
		gk_call1(gk_ee_base + gk_func_value("(method birth! entity-actor)"), gk_ee_base, 0, GK_SYMTAB_OFF, ent);
		const uint32_t p = W(link + 12);
		if (p == GK_SYMTAB_OFF || !p) _exit(1);
		/* the port's own birth check takes it, and looks at it again later */
		if (gk_source_training_valid_actor(type, p, ent) != 1) _exit(5);
		for (int i = 0; i < 100; i++) gk_source_watch_step();
		/* a level function (babak-with-cannon) that is handed a handle: with
		 * the wide-argument repair it finds the process, without it is lost */
		const uint32_t find = W(gk_dgo_symbol("handle->process-safe"));
		if (find)
		{
			const uint32_t got = gk_call1(gk_ee_base + find, gk_ee_base, p, GK_SYMTAB_OFF, W(p + 20));
			printf("handle->process-safe %s\n", got == p ? "finds the process" : "finds nothing");
			if ((got == p) != (JAK_WIDE_ARGS != 0)) _exit(7);
		}
		if (engine_cells_lost(name)) _exit(8);
		fflush(stdout);
		_exit(settled == 1 ? 0 : 6);
	}
	int st = 0;
	waitpid(child, &st, 0);
	return WIFEXITED(st) ? WEXITSTATUS(st) : 9;
}

int main(int argc, char** argv)
{
	static char alt[65536];
	const stack_t st = { .ss_sp = alt, .ss_size = sizeof alt };
	struct sigaction a = { .sa_sigaction = died, .sa_flags = SA_SIGINFO | SA_ONSTACK };
	sigaltstack(&st, 0);
	sigaction(SIGSEGV, &a, 0);
	sigaction(SIGILL, &a, 0);
	sigaction(SIGBUS, &a, 0);
	if (argc < 3) return 2;
	gk_log_sink = sink;
	gk_init();
	where = "engine";
	gk_run_top_level();
	for (unsigned i = 0; i < GK_SYM_COUNT; i++) engine_cells[i] = W(GK_SYMTAB_OFF + (GK_SYM_RESERVED + i) * GK_SYM_SLOT);

	int linked, bad = 0;
	uint32_t used, first;
	bad += link_all(argc - 2, argv + 2, &first, &linked);
	for (int again = 0; again < 2; again++)
	{
		memset(gk_ee_base + HEAP, 0xee, ROOM);
		bad += link_all(argc - 2, argv + 2, &used, &linked);
		if (used != first) bad++;
	}
	/* what the files of the test define: "<type>" lines */
	int types = 0, actors = 0, art = 0, done = 0;
	const uint32_t function = gk_type_offset("function"), draws = gk_type_offset("process");
	char name[80];
	FILE* f = fopen(argv[1], "r");
	while (f && fscanf(f, "%79s", name) == 1)
	{
		const uint32_t t = gk_dgo_type(name);
		types++;
		if (!t || !gk_type_is_defined(t) || W(gk_dgo_symbol(name)) != t)
		{
			printf("type %s is not whole\n", name);
			bad++;
			continue;
		}
		const uint32_t init = W(t + 16 + 4 * 11);
		/* the levels' code: in the level heap, or in its own room (JAK_ARENA_HEAP) */
#ifdef GK_LEVEL_CODE_REGION_OFF
		const int placed = init >= GK_LEVEL_CODE_REGION_OFF && init < GK_LEVEL_CODE_OFF;
#else
		const int placed = init >= HEAP && init < HEAP + ROOM;
#endif
		if (!is_a(t, draws) || !placed) continue;
		actors++;
		if (W(init - 4) != function)
		{
			printf("%s: its initializer has no function tag\n", name);
			bad++;
		}
		const int r = birth(t, name, HEAP + ((used + 0xfffu) & ~0xfffu));
		if (r == 0) done++;
		else if (r == 4) art++;
		else { printf("%s: birth ended with %d\n", name, r); bad++; }
	}
	printf("linked %d three times, %lu bytes, types %d, actors %d (%d born, %d as far as their art), bad %d\n",
	       linked, (unsigned long)first, types, actors, done, art, bad);
	return bad ? 1 : 0;
}
