/* Host test (qemu-arm) of the game code that GOALC_WIDE_ARGS compiled: the
 * engine boots, then the game's own functions get what a call used to lose.
 * Built and run by check.sh; each line says what the game did. */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ucontext.h>
#include <unistd.h>
#include "gklite.h"
#include "gkmanifest.h"

#define W(a) (*(uint32_t*)(gk_ee_base + (a)))
#define F(a) (*(float*)(gk_ee_base + (a)))
#define FALSE_ GK_SYMTAB_OFF
#define TRUE_ (GK_SYMTAB_OFF + GK_SYM_SLOT)
#define ROOM 0x2D10000u /* the level data area */

uint32_t gk_dgo_symbol(const char*);
extern void (*gk_log_sink)(const char*);
static const char* where = "boot";
static int bad;

static void sink(const char* l) { if (getenv("LOG")) fputs(l, stderr); }
static void died(int s, siginfo_t* i, void* c)
{
	const ucontext_t* u = c;
	printf("FAIL signal %d in %s pc=%lx lr=%lx addr=%p\n", s, where, (unsigned long)u->uc_mcontext.arm_pc,
	       (unsigned long)u->uc_mcontext.arm_lr, i->si_addr);
	fflush(stdout);
	_exit(3);
}
static void check(const char* what, int ok)
{
	printf("%s %s\n", ok ? "ok  " : "FAIL", what);
	if (!ok) bad++;
}
static uint32_t bits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static uint32_t call(const char* fn, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g)
{
	const uint32_t args[8] = { a, b, c, d, e, f, g, 0 }, at = gk_func_value(fn);
	where = fn;
	if (!at) { printf("FAIL no function %s\n", fn); exit(2); }
	return gk_callv(gk_ee_base + at, gk_ee_base, FALSE_, GK_SYMTAB_OFF, args);
}

/* ------- a properties lump with its tags in the game's order ------- */
struct tag { const char* name; const char* type; float key; float v[4]; };
static uint32_t lump(uint32_t at, const struct tag* t, int n)
{
	const uint32_t self = at + 4, tags = at + 0x40, data = at + 0x400;
	memset(gk_ee_base + at, 0, 0x800);
	W(at) = gk_type_offset("res-lump");
	W(self) = W(self + 4) = n;
	W(self + 8) = data;
	W(self + 12) = data + 0x100;
	W(self + 16) = 0x400;
	W(self + 24) = tags;
	for (int i = 0; i < n; i++)
	{
		W(tags + 16 * i) = gk_dgo_symbol(t[i].name);
		F(tags + 16 * i + 4) = t[i].key;
		W(tags + 16 * i + 8) = gk_type_offset(t[i].type);
		W(tags + 16 * i + 12) = (uint32_t)(16 * i) | 1u << 16 | 0x80000000u; /* place, one value, inline */
		memcpy(gk_ee_base + data + 16 * i, t[i].v, strcmp(t[i].type, "vector") ? 4 : 16);
	}
	return self;
}
static float prop(uint32_t l, const char* name, float time)
{
	const uint32_t r = call("(method get-property-value-float res-lump)", l, gk_dgo_symbol(name),
	                        gk_dgo_symbol("interp"), bits(time), bits(-7.f), FALSE_, gk_sym_value("*res-static-buf*"));
	float f;
	memcpy(&f, &r, 4);
	printf("     %s at %g: %g\n", name, (double)time, (double)f);
	return f;
}
static void properties(void)
{
	const float any = -1000000000.f;
	/* in ascending order of the names' first eight characters read as a
	 * number, as the level files hold them */
	const struct tag t[] = {
		{ "aaaaaaaa", "float", any, { 1.f } },
		{ "aaaaaaab", "float", any, { 42.f } },
		{ "aaaaaaac", "float", 0.f, { 10.f } },
		{ "aaaaaaac", "float", 10.f, { 20.f } },
		{ "aaaaaaad", "vector", 0.f, { 1.f, 2.f, 3.f, 4.f } },
		{ "aaaaaaad", "vector", 4.f, { 5.f, 6.f, 7.f, 8.f } },
	};
	const uint32_t l = lump(ROOM, t, 6);
	check("the first property reads as it is", prop(l, "aaaaaaaa", any) == 1.f);
	check("a later property reads as it is", prop(l, "aaaaaaab", any) == 42.f);
	check("no such property gives the default", prop(l, "aaaaaaae", any) == -7.f);
	check("a property between two times is mixed", prop(l, "aaaaaaac", 2.5f) == 12.5f);
	check("a property at its first time", prop(l, "aaaaaaac", 0.f) == 10.f);
	check("a property after its last time", prop(l, "aaaaaaac", 99.f) == 20.f);
	const uint32_t v = call("(method get-property-data res-lump)", l, gk_dgo_symbol("aaaaaaad"),
	                        gk_dgo_symbol("interp"), bits(1.f), 0, FALSE_, gk_sym_value("*res-static-buf*"));
	printf("     a vector: %g %g %g %g\n", (double)F(v), (double)F(v + 4), (double)F(v + 8), (double)F(v + 12));
	check("a vector between two times is mixed", F(v) == 2.f && F(v + 4) == 3.f && F(v + 8) == 4.f && F(v + 12) == 5.f);
}

/* ------- actors, born and run by the game ------- */
static uint32_t yes(void) { return TRUE_; }
static uint32_t born(const char* type, uint32_t at, uint32_t aid)
{
	const uint32_t lev = at + 0x1004u, ent = at + 0x2004u, link = at + 0x2100u;
	memset(gk_ee_base + at, 0, 0x4000);
	W(lev - 4) = gk_type_offset("level");
	W(lev) = gk_dgo_symbol("training");
	W(lev + 16) = gk_dgo_symbol("active");
	W(ent - 4) = gk_type_offset("entity-actor");
	W(ent + 8) = W(ent + 12) = W(ent + 24) = at + 0x3000u; /* no properties */
	W(ent + 20) = link;
	W(ent + 44) = W(link + 60) = aid;
	W(ent + 52) = gk_type_offset(type);
	W(link + 8) = ent;
	W(link + 12) = FALSE_;
	W(link + 16) = lev;
	call("(method birth! entity-actor)", ent, 0, 0, 0, 0, 0, 0);
	return W(link + 12) == FALSE_ ? 0 : W(link + 12);
}
static uint32_t pid(uint32_t p) { return W(p + 36); }
static uint32_t slot(uint32_t p) { return W(p + 20); }
static int state_is(uint32_t p, const char* s)
{
	const uint32_t st = W(p + 52);
	return st && st != FALSE_ && W(st) == gk_dgo_symbol(s);
}
static int children(uint32_t p, const char* type)
{
	int n = 0;
	for (uint32_t c = W(p + 16); c && c != FALSE_ && n < 99; c = W(W(c) + 12))
		n += W(W(c) - 4) == gk_type_offset(type);
	return n;
}
static void frame(void) { call("kernel-dispatcher", 0, 0, 0, 0, 0, 0, 0); }

static void actors(void)
{
	gk_set_sym_value("*listener-function*", FALSE_); /* the kernel's C side does this at boot */
	/* asm of the game that the port answers elsewhere */
	gk_set_sym_value("valid?", (uint32_t)(uintptr_t)yes - (uint32_t)(uintptr_t)gk_ee_base);
	gk_set_sym_value("sphere-in-view-frustum?", (uint32_t)(uintptr_t)yes - (uint32_t)(uintptr_t)gk_ee_base);
	const uint32_t a = born("ecovent", ROOM + 0x10000u, 30001), b = born("ecovent", ROOM + 0x20000u, 30002);
	check("two eco vents are born", a && b);
	if (!a || !b) return;
	/* a handle that the game stores */
	const uint32_t rider = ROOM + 0x30000u;
	call("(method set-rider! collide-sticky-rider)", rider, slot(b), 0, 0, 0, 0, 0);
	printf("     rider's process id %lu, stored %lu\n", (unsigned long)pid(b), (unsigned long)W(rider + 4));
	check("a platform knows who stands on it", W(rider) == slot(b) && W(rider + 4) == pid(b));
	call("(method set-rider! collide-sticky-rider)", rider, FALSE_, 0, 0, 0, 0, 0);
	check("no rider stays no rider", W(rider) == FALSE_ && !W(rider + 4));
	frame();
	check("the vent waits", state_is(a, "vent-wait-for-touch"));
	/* b touches it: a pickup it takes, like Jak */
	W(b + 64) = (uint32_t)(uintptr_t)yes - (uint32_t)(uintptr_t)gk_ee_base;
	const uint32_t msg = ROOM + 0x31000u;
	W(msg) = a;
	W(msg + 4) = b;
	W(msg + 12) = gk_dgo_symbol("touch");
	call("send-event-function", a, msg, 0, 0, 0, 0, 0);
	const int before = children(a, "part-tracker") + children(b, "part-tracker");
	for (int i = 0; i < 2 && !children(b, "part-tracker"); i++) frame();
	printf("     sparks: %d before, %d on the vent, %d on who touched it\n", before, children(a, "part-tracker"),
	       children(b, "part-tracker"));
	check("a vent's sparks follow who touched it", children(b, "part-tracker") == 1 && children(a, "part-tracker") == 1);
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
	sigaction(SIGALRM, &a, 0);
	alarm(10);
	setvbuf(stdout, 0, _IOLBF, 0);
	gk_log_sink = sink;
	gk_init();
	gk_run_top_level();
	properties();
	actors();
	printf("wide arguments: %s\n", bad ? "FAIL" : "PASS");
	return bad ? 1 : 0;
}
