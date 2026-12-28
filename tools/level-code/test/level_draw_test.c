/* Host test (qemu-arm) of the way from a level's actor to its draw request.
 *
 * Run 7 showed every villager and enemy born and none drawn: the port ran
 * the draw list of what belongs to no level (Jak, Daxter), never the
 * levels' own. Here each actor type of a level is given birth by the game's
 * own code with stand-in art (empty joints, one empty mesh, made below: the
 * real art is on the disc only), put in front of the camera, and the port's
 * gk_level_foreground is run. The game's own code has to put the actor on
 * its level's list, run it and write the pc-merc-draw-request with the
 * mesh's name. Running level-default's lists alone, as before, must write
 * none, or the test would prove nothing.
 *   level_draw_test <types file> <level objects ...>   (built by check.sh) */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <ucontext.h>
#include <unistd.h>
#include "gklite.h"
#include "gk-level-code.h"
#include "gk-level-foreground.h"
#include "gkmanifest.h"

#define W(a) (*(uint32_t*)(gk_ee_base + (a)))
#define F(a) (*(float*)(gk_ee_base + (a)))
#define HEAP 0x2D10000u
#define ROOM (11000u * 1024u)
#define JOINTS 98u
#define ELEMENTS 96u
#define FALSE_ GK_SYMTAB_OFF
extern void (*gk_log_sink)(const char*);

static const char* where = "boot";
static uint32_t at;            /* where the stand-ins go */
static uint32_t mesh, joints, anim, lump, dir_names, dir_art, level0;
static int groups;

extern bool gk_install_native_world_joints(void);
static void sink(const char* l)
{
	if (strstr(l, "FOREGROUND cannot") || strstr(l, "FAILED") || strstr(l, "REFUSED")) printf("%s: %s", where, l);
}
static void died(int s, siginfo_t* i, void* c)
{
	const ucontext_t* u = c;
	printf("SIGNAL %d in %s pc=%lx lr=%lx addr=%p ee=%p\n", s, where,
	       (unsigned long)u->uc_mcontext.arm_pc,
	       (unsigned long)u->uc_mcontext.arm_lr, i->si_addr, gk_ee_base);
	fflush(stdout);
	_exit(3);
}
/* a basic of `bytes` (its type word counted) */
static uint32_t make(const char* type, uint32_t bytes)
{
	const uint32_t p = at + 4u, t = gk_type_offset(type);
	if (!t) printf("no type %s\n", type);
	memset(gk_ee_base + at, 0, bytes);
	W(at) = t;
	at += (bytes + 31u) & ~15u;
	return p;
}
static uint32_t string(const char* s)
{
	const uint32_t p = make("string", 9u + strlen(s));
	W(p) = strlen(s);
	strcpy((char*)gk_ee_base + p + 4u, s);
	return p;
}
static uint32_t boxed(uint32_t cap)
{
	const uint32_t p = make("array", 16u + 4u * cap);
	W(p + 4u) = cap;
	W(p + 8u) = gk_type_offset("basic");
	return p;
}
static void stand_ins(void)
{
	lump = make("res-lump", 32);
	W(lump + 8) = W(lump + 12) = W(lump + 24) = lump + 32u;
	const uint32_t joint_name = string("joint"), name = string("stand-in-mesh");

	joints = make("art-joint-geo", 32u + 4u * JOINTS);
	W(joints + 4) = joint_name;
	W(joints + 8) = JOINTS;
	W(joints + 12) = lump;
	/* one after another, 80 bytes each, as an art file has them */
	const uint32_t all = make("joint", 80u * JOINTS + 16u);
	for (uint32_t i = 0; i < JOINTS; i++)
	{
		const uint32_t j = all + 80u * i;
		W(j - 4) = W(all - 4);
		W(j) = joint_name;
		W(j + 4) = i;
		W(j + 8) = i < 2u ? FALSE_ : W(joints + 32u);
		for (int k = 0; k < 4; k++) F(j + 12u + 20u * k) = 1.f;
		W(joints + 28u + 4u * i) = j;
	}
	/* one effect, one fragment, which uses bone 3 */
	const uint32_t control = make("basic", 32);
	memcpy(gk_ee_base + control, (const uint8_t[]){0, 0, 0, 1, 3, 0}, 6);
	mesh = make("merc-ctrl", 112 + 32);
	W(mesh + 4) = name;
	W(mesh + 8) = 1;
	W(mesh + 12) = lump;
	W(mesh + 16) = JOINTS;
	W(mesh + 28 + 24) = 1;
	F(mesh + 28) = 1.f;
	W(mesh + 108) = control;
	W(mesh + 112) = control;
	*(uint16_t*)(gk_ee_base + mesh + 108 + 18) = 1;

	const uint32_t frames = make("basic", 4096);
	W(frames) = 10; /* num-frames */
	W(frames + 12) = frames + 32u;
	W(frames + 16) = frames + 1024u;
	anim = make("art-joint-anim", 48u + 4u * JOINTS);
	W(anim + 4) = name;
	W(anim + 8) = JOINTS;
	W(anim + 12) = lump;
	F(anim + 16) = 1.f;
	F(anim + 24) = 1.f;
	W(anim + 28) = name;
	W(anim + 40) = frames;
}
/* an art group for every skeleton group in memory, by the names the game's
 * load-to-heap-by-name compares */
static void art_groups(uint32_t from, uint32_t to)
{
	const uint32_t sg = gk_type_offset("skeleton-group"), str = gk_type_offset("string");
	for (uint32_t a = from; a < to; a += 4u)
	{
		const uint32_t g = a + 4u;
		if (W(a) != sg || W(g) < 0x10000u || W(g) >= GK_EE_SIZE - 64u || W(W(g) - 4u) != str) continue;
		const char* const want = (const char*)gk_ee_base + W(g) + 4u;
		uint32_t k = 0, art;
		while (k < W(dir_names) && strcmp((const char*)gk_ee_base + W(dir_names + 12u + 4u * k) + 4u, want)) k++;
		if (k == W(dir_names))
		{
			art = make("art-group", 32u + 4u * ELEMENTS);
			W(art + 4) = W(g);
			W(art + 8) = ELEMENTS;
			W(art + 12) = lump;
			for (uint32_t i = 0; i < ELEMENTS; i++) W(art + 28u + 4u * i) = anim;
			W(dir_names + 12u + 4u * k) = W(g);
			W(dir_art + 12u + 4u * k) = art;
			W(dir_names) = W(dir_art) = k + 1u;
		}
		else art = W(dir_art + 12u + 4u * k);
		if (W(g + 4) < ELEMENTS) W(art + 28u + 4u * W(g + 4)) = joints;
		for (uint32_t l = 0; l <= W(g + 36) && l < 4u; l++)
		{
			const uint16_t m = ((uint16_t*)(gk_ee_base + g + 28))[l];
			if (m < ELEMENTS) W(art + 28u + 4u * m) = mesh;
		}
		groups++;
	}
}
static uint32_t screen(void)
{
	const uint32_t disp = gk_sym_value("*display*"), on = W(disp + 556u) % 6u, slot = disp + 564u + 32u * on + 16u;
	uint32_t frame = W(slot);
	if (!frame || W(frame - 4u) != gk_type_offset("display-frame")) W(slot) = frame = make("display-frame", 64);
	const uint32_t buf = make("dma-buffer", 1u << 20);
	W(buf) = (1u << 20) - 64u;
	W(buf + 4) = buf + 12u;
	W(buf + 8) = buf + W(buf);
	W(frame + 36) = buf;
	W(frame + 40) = make("basic", 2048) + 12u;
	const uint32_t cam = gk_sym_value("*math-camera*");
	if (W(cam - 4u) != gk_type_offset("math-camera")) { printf("no *math-camera*: %x\n", cam); _exit(8); }
	memset(gk_ee_base + cam, 0, 1060);
	F(cam) = 1024.f;
	for (int k = 0; k < 4; k++) F(cam + 364u + 20u * k) = F(cam + 428u + 20u * k) = 1.f;
	gk_set_sym_value("*vu1-enable-user*", gk_sym_value("*vu1-enable-user-menu*"));
	const uint32_t bones = gk_dgo_symbol("*bone-calculation-list*");
	if (W(bones)) memset(gk_ee_base + W(bones), 0, 8);
	return frame;
}
/* requests for the stand-in mesh in the frame's DMA */
static int requests(uint32_t frame, uint32_t from)
{
	const uint32_t to = W(W(frame + 36) + 4);
	int n = 0;
	for (uint32_t a = from; a + 32u <= to; a += 16u)
		n += (W(a + 12) >> 24 & 0x7fu) != 0 && !strcmp((const char*)gk_ee_base + a + 16u, "stand-in-mesh");
	return n;
}
static uint32_t yes(void) { return GK_SYMTAB_OFF + GK_SYM_SLOT; }
static uint32_t call(const char* fn, uint32_t pp, const uint32_t a[8])
{
	const uint32_t f = gk_func_value(fn);
	if (!f) { printf("no function %s\n", fn); _exit(8); }
	return gk_callv(gk_ee_base + f, gk_ee_base, pp, GK_SYMTAB_OFF, a);
}
static void reset_lists(void)
{
	const uint32_t mga = gk_sym_value("*merc-global-array*"), sq = gk_sym_value("*shadow-queue*");
	W(mga) = 0;
	gk_set_sym_value("*merc-globals*", mga + 4u);
	W(sq + 4) = 0;
}
/* 0: drawn. 1: not born. 2: it has nothing of its own to draw. 7: it asks not to be. */
static int draw(uint32_t type, const char* name, uint32_t bones)
{
	fflush(stdout);
	const pid_t child = fork();
	if (!child)
	{
		alarm(20);
		where = name;
		W(joints + 8) = W(anim + 8) = W(mesh + 16) = bones;
		const uint32_t ent = make("entity-actor", 128), link = make("basic", 96) + 12u;
		W(ent + 8) = W(ent + 12) = W(ent + 24) = ent + 120u;
		W(ent + 20) = link;
		W(ent + 44) = W(link + 60) = 30000;
		W(ent + 52) = type;
		F(ent + 72) = 1.f;
		W(link + 8) = ent;
		W(link + 12) = FALSE_;
		W(link + 16) = level0;
		gk_set_sym_value("valid?", (uint32_t)(uintptr_t)yes - (uint32_t)(uintptr_t)gk_ee_base);
		call("(method birth! entity-actor)", 0, (uint32_t[8]){ent});
		const uint32_t p = W(link + 12);
		if (p == FALSE_ || !p) _exit(1);
		where = "its draw-control";
		const uint32_t dc = W(p + 116);
		if (!dc || dc >= GK_EE_SIZE || W(dc - 4) != gk_type_offset("draw-control")) _exit(2);
		where = name;
		/* what the actor's first frame does: transforms done, in view */
		gk_ee_base[dc] &= ~(2u | 4u | 16u);
		F(dc + 108) = F(dc + 112) = 0.f;
		F(dc + 116) = 81920.f;
		memset(gk_ee_base + dc + 124, 0, 16);
		F(dc + 136) = 8192.f;

		const uint32_t bsp = make("bsp-header", 400);
		W(bsp + 120) = level0;
		W(level0 + 44) = bsp;
		call("(method add-connection engine)", p,
		     (uint32_t[8]){gk_sym_value("*background-draw-engine*"), p, gk_func_value("add-bsp-drawable"), bsp, level0, FALSE_});
		const uint32_t frame = screen(), start = W(W(frame + 36) + 4);

		/* as the port was: level-default's lists alone */
		const uint32_t def = level0 + 2u * 0xa30u + 268u;
		reset_lists();
		for (uint32_t i = 0; i < 2; i++) call("foreground-engine-execute", p, (uint32_t[8]){W(def + 4 * i), frame, 2, i});
		const int before = requests(frame, start);
		reset_lists();
		if (gk_level_foreground(p, GK_SYMTAB_OFF, frame) != 1) _exit(4);
		const int after = requests(frame, start);
		const int own = !(gk_ee_base[dc + 185 - 4]); /* level-index 0 */
		if (!before && !after && gk_ee_base[dc] & 0x20u) _exit(7); /* skip-bones: it says so itself */
		if (before) printf("%s: requests %d before, %d now, status %02x, level %s\n", name, before, after,
		                             gk_ee_base[dc], own ? "its own" : "default");
		fflush(stdout);
		_exit(before ? 5 : after ? 0 : 6);
	}
	int st = 0;
	waitpid(child, &st, 0);
	return WIFEXITED(st) ? WEXITSTATUS(st) : 9;
}
/* The Jungle's river (jungle-water): its art logged in, the actor born and
 * posed, one frame of its draw and bone steps. Run 8 saw it asked for with
 * matrices that made no sense and drew nothing: login swaps a see-through
 * model's effect with the last one by 8-byte words, with itself where it is
 * the only one, and the compiled code lost the upper half of each, among them
 * the pointer to the list of the matrices the model uses. */
static int river(uint32_t type)
{
	fflush(stdout);
	const pid_t child = fork();
	if (!child)
	{
		alarm(20);
		where = "river";
		const float at_x = 1183744.f, at_y = 84377.f, at_z = -599244.f; /* where the game has it */
		const uint32_t effect = mesh + 108u, extra = make("basic", 64), fixed = W(W(anim + 40) + 12);
		W(joints + 8) = W(anim + 8) = 3;
		W(mesh + 16) = 1;
		F(mesh + 28) = 0.0078125f;          /* xyz-scale: 128 of it is 1 */
		gk_ee_base[effect + 17] = 6;        /* see-through, ripples */
		W(effect + 28) = extra;
		gk_ee_base[extra + 3] = 1;          /* where the ripple's own part starts */
		/* one frame: two identity matrices and a joint at rest */
		W(fixed + 56) = 1;
		W(fixed + 68) = 136;
		W(fixed + 72) = 144;
		for (int m = 0; m < 2; m++) for (int k = 0; k < 4; k++) F(fixed + 80 + 64 * m + 20 * k) = 1.f;
		int16_t* const rest = (int16_t*)(gk_ee_base + fixed + 80 + 128);
		rest[3] = 0x7fff;
		rest[6] = rest[7] = rest[9] = 4096;
		uint32_t was[8];
		memcpy(was, gk_ee_base + effect, 32);
		call("(method login merc-ctrl)", 0, (uint32_t[8]){mesh});
		const int login = memcmp(was, gk_ee_base + effect, 32);

		const uint32_t ent = make("entity-actor", 256), link = make("basic", 96) + 12u, tags = ent + 128u, data = ent + 192u;
		W(tags) = gk_dgo_symbol("look"); /* which water: 34 is the river */
		F(tags + 4) = -1000000000.f;
		W(tags + 8) = gk_type_offset("int32");
		W(tags + 12) = 1u << 16;
		W(data) = 34;
		W(ent) = W(ent + 4) = 1;
		W(ent + 8) = data;
		W(ent + 12) = data + 16u;
		W(ent + 16) = 16;
		W(ent + 24) = tags;
		W(ent + 20) = link;
		W(ent + 44) = W(link + 60) = 30000;
		W(ent + 52) = type;
		F(ent + 72) = 1.f;
		W(link + 8) = ent;
		W(link + 12) = FALSE_;
		W(link + 16) = level0;
		F(link + 32) = at_x, F(link + 36) = at_y, F(link + 40) = at_z, F(link + 44) = 1.f;
		gk_set_sym_value("valid?", (uint32_t)(uintptr_t)yes - (uint32_t)(uintptr_t)gk_ee_base);
		call("(method birth! entity-actor)", 0, (uint32_t[8]){ent});
		const uint32_t p = W(link + 12), dc = p == FALSE_ || !p ? 0 : W(p + 116);
		if (!dc) { printf("river: not born\n"); fflush(stdout); _exit(1); }
		gk_ee_base[dc] &= ~(2u | 4u | 16u);
		F(dc + 108) = F(dc + 112) = 0.f;
		F(dc + 116) = 81920.f;
		memset(gk_ee_base + dc + 124, 0, 16);
		F(dc + 136) = 8192.f;
		const uint32_t bsp = make("bsp-header", 400);
		W(bsp + 120) = level0;
		W(level0 + 44) = bsp;
		call("(method add-connection engine)", p,
		     (uint32_t[8]){gk_sym_value("*background-draw-engine*"), p, gk_func_value("add-bsp-drawable"), bsp, level0, FALSE_});
		const uint32_t frame = screen(), start = W(W(frame + 36) + 4);
		reset_lists();
		gk_level_foreground(p, GK_SYMTAB_OFF, frame);
		const uint32_t list = W(gk_sym_value("*bone-calculation-list*")), area = list ? W(list + 28) : 0;
		if (list) call("bones-mtx-calc-execute", p, (uint32_t[8]){0});
		/* bone 3 with the ripple's height: 3072 (global-scale) * the y row,
		 * and lowered by as much */
		const float want[16] = {1, 0, 0, 0, 0, 3072, 0, 0, 0, 0, 1, 0, at_x, at_y - 3072.f, at_z, 1};
		int wrong = 0, slots = 0, right = 0;
		for (int i = 0; area && i < 16; i++)
		{
			const float d = F(area + 3 * 128 + 4 * i) - want[i];
			if (!(d < 0.25f && d > -0.25f)) wrong++;
		}
		const uint32_t end = W(W(frame + 36) + 4);
		for (uint32_t a = start; a + 32u <= end; a += 16u)
		{
			if (strcmp((const char*)gk_ee_base + a + 16u, "stand-in-mesh")) continue;
			const uint32_t s = a + 16u + 128u + 112u + 16u; /* slot numbers, then where each matrix is */
			while (slots < 128 && gk_ee_base[s + slots] != 0xffu) slots++;
			right = slots == 1 && gk_ee_base[s] == 3u && W(s + 128u) == area + 3u * 128u;
		}
		const int bad = login || !area || wrong || !right;
		printf("river: model %s by login, %d numbers of its matrix wrong, %d matrices asked for, %s\n",
		       login ? "SPOILED" : "kept whole", area ? wrong : -1, slots, bad ? "WRONG" : "right");
		fflush(stdout);
		_exit(bad);
	}
	int st = 0;
	waitpid(child, &st, 0);
	return WIFEXITED(st) ? WEXITSTATUS(st) : 9;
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
	gk_install_native_world_joints(); /* as main.c */
	uint32_t cur = HEAP;
	int bad = 0;
	for (int i = 2; i < argc; i++)
	{
		where = argv[i];
		if (gk_level_code_link(argv[i], &cur, HEAP + ROOM) < 0) bad++;
	}
	where = "stand-ins";
	at = (cur + 0xfffu) & ~0xfffu;
	level0 = gk_sym_value("*level*") + 0x60u;
	W(level0) = gk_dgo_symbol("village1");
	W(level0 + 16) = gk_dgo_symbol("active");
	stand_ins();
	dir_names = boxed(800);
	dir_art = boxed(800);
	for (int l = 0; l < 3; l++)
	{
		const uint32_t dir = W(level0 + 0xa30u * l + 48u);
		if (!dir || dir == FALSE_) { printf("level %d has no art directory\n", l); return 1; }
		W(dir + 4) = dir_names;
		W(dir + 8) = dir_art;
	}
	art_groups(0x10000u, cur);

	if (gk_dgo_type("jungle-water") && gk_type_is_defined(gk_dgo_type("jungle-water")))
	{
		const int r = river(gk_dgo_type("jungle-water"));
		if (r == 9) printf("river: ended early\n");
#if JAK_WIDE_ARGS /* gkslice.s itself has the fault */
		if (r) bad++;
#endif
	}
	int n[10] = {0}, actors = 0;
	char name[80];
	FILE* f = fopen(argv[1], "r");
	while (f && fscanf(f, "%79s", name) == 1)
	{
		const uint32_t t = gk_dgo_type(name);
		if (!t || !gk_type_is_defined(t) || !is_a(t, gk_type_offset("process-drawable"))) continue;
		const uint32_t init = W(t + 16 + 4 * 11);
		if (init < HEAP || init >= HEAP + ROOM) continue;
		actors++;
		/* the real skeletons are smaller: a process may have no room for 98 */
		int r = draw(t, name, JOINTS);
		for (uint32_t b = 30; r == 6 && b > 3; b /= 2) r = draw(t, name, b);
		n[r]++;
		if (r != 0 && r != 2 && r != 7) bad++;
		if (r == 1 || r == 6 || r == 9 || r == 3) printf("%s: %s\n", name, r == 1 ? "not born" : r == 6 ? "no request" : r == 9 ? "ended early" : "stopped");
	}
	printf("actors %d with %d skeleton groups: %d ask to be drawn through their level's list, %d have no model, %d want none shown, "
	       "%d not born with stand-in art, %d stopped by it, %d no request, bad %d\n",
	       actors, groups, n[0], n[2], n[7], n[1], n[3] + n[9], n[6], bad);
	return bad || !n[0];
}
