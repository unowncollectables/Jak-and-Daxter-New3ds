/* Host test (qemu-arm) of the engine's vector functions against the game's
 * rules (tools/wide-args/game_math.py), and of what a wrong one did: the
 * Jungle's snake (junglesnake.gc) turns its bones with its own code, and a
 * bone whose axes have a fourth number is stretched by its place in the
 * world. The game's own snake code runs here on 40 made-up bones; the turned
 * axes must stay one long and have no fourth number. Then the game's own
 * code that turns Jak: he ducks on a slope and leans with it, then walks on
 * and must stand up again (run 17 left him on his side).
 *   math_test <LEVELS objects, junglesnake among them>   (built by check.sh) */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gklite.h"
#include "gk-level-code.h"

#define W(a) (*(uint32_t*)(gk_ee_base + (a)))
#define F(a) (*(float*)(gk_ee_base + (a)))
#define HEAP 0x2D10000u
#define ROOM (11000u * 1024u)
#define BONES 40u
#define FALSE_ GK_SYMTAB_OFF
extern void (*gk_log_sink)(const char*);
static void sink(const char* l) { if (strstr(l, "GAMEMATH")) fputs(l, stdout); }
static void method(uint32_t type, uint32_t m, uint32_t self, uint32_t arg)
{
	gk_callv(gk_ee_base + W(type + 16 + 4 * m), gk_ee_base, self, GK_SYMTAB_OFF, (uint32_t[8]){self, arg});
}
static void put4(uint32_t a, float x, float y, float z, float w)
{
	F(a) = x, F(a + 4) = y, F(a + 8) = z, F(a + 12) = w;
}
static float chance(void) { return (float)rand() / (float)RAND_MAX * 2.f - 1.f; }
static float up(uint32_t q) { return 1.f - 2.f * (F(q) * F(q) + F(q + 8) * F(q + 8)); }
/* Jak's turning, as target-real-post has it, with a made-up Jak (the offsets
 * are the ones the compiled code reads). 1: he stood up after every slope. */
static int jak_stands_up(uint32_t at)
{
	at = (at + 0xfffu) & ~0xfffu;
	memset(gk_ee_base + at, 0, 0xa000);
	const uint32_t jak = at + 4, control = at + 0x1004, now = at + 0x7004, usual = at + 0x7104, surface = at + 0x7204, state = at + 0x7304;
	const uint32_t display = gk_sym_value("*display*");
	const float second = F(display + 904);
	W(jak - 4) = gk_type_offset("target"), W(control - 4) = gk_type_offset("control-info");
	W(jak + 108) = control, W(jak + 72) = W(jak + 52) = state, W(state) = gk_dgo_symbol("target-walk");
	W(control + 432) = now, W(control + 652) = usual, W(control + 660) = surface;
	put4(now + 28, 0.f, 1.f, 0.f, 1.f), put4(usual + 28, 0.f, 1.f, 0.f, 1.f);
	F(surface + 4) = 131072.f, F(surface + 8) = 524288.f, F(surface + 12) = 65536.f; /* *walk-mods* on stone */
	const uint32_t quat = control + 28, wanted = control + 108;
	put4(quat, 0.f, 0.f, 0.f, 1.f), put4(wanted, 0.f, 0.f, 0.f, 1.f);
	put4(control + 492, 0.f, 0.f, 0.f, 1.f), put4(control + 508, 0.f, 0.f, 0.f, 1.f);
	put4(control + 476, 0.f, 1.f, 0.f, 1.f);
	W(control + 268) = 7u; /* on the ground */
	F(display + 904) = 1.f / 60.f;
	srand(1);
	const uint32_t steps[] = {W(gk_dgo_symbol("do-rotations1")), W(gk_dgo_symbol("do-rotations2")), W(gk_dgo_symbol("bend-gravity"))};
	int lying = 0;
	float heading = 0.f, least = 1.f, leaned = 1.f;
	for (int slope = 0; slope < 500; slope++)
	{
		const float steep = 0.3f + 0.35f * (chance() + 1.f), way = 3.14f * chance();
		put4(control + 364, sinf(steep) * cosf(way), cosf(steep), sinf(steep) * sinf(way), 1.f);
		for (int frame = 0; frame < 120; frame++)
		{
			heading += 0.3f * chance();
			F(control + 1724) = frame < 60 ? 1.f : 0.f; /* ducks, then walks */
			F(control + 676) = 1.f;
			put4(control + 684, sinf(heading), 0.f, cosf(heading), 1.f);
			put4(control + 60, 40960.f * sinf(heading), 0.f, 40960.f * cosf(heading), 1.f);
			for (int i = 0; i < 3; i++) gk_callv(gk_ee_base + steps[i], gk_ee_base, jak, GK_SYMTAB_OFF, (uint32_t[8]){0});
			if (frame == 59) leaned = fminf(leaned, up(quat));
		}
		least = fminf(least, up(quat));
		lying += !(up(quat) > 0.98f);
	}
	F(display + 904) = second;
	const int ok = !lying && leaned < 0.6f;
	printf("Jak: leans with a slope while he ducks (up at least %g), a second after it up is %g or more, %d of 500 times not upright: %s\n",
	       leaned, least, lying, ok ? "ok" : "WRONG");
	return ok;
}
int main(int argc, char** argv)
{
	gk_log_sink = sink;
	gk_init();
	gk_run_top_level();
	uint32_t at = HEAP;
	for (int i = 1; i < argc; i++)
		if (gk_level_code_link(argv[i], &at, HEAP + ROOM) < 0) return 1;
	int bad = !gk_game_math();
	const uint32_t type = gk_dgo_type("junglesnake"), turn = W(gk_dgo_symbol("junglesnake-joint-callback"));
	if (!type || !turn) { printf("no junglesnake\n"); return 1; }
	at = (at + 0xfffu) & ~0xfffu;
	memset(gk_ee_base + at, 0, 32768);
	const uint32_t snake = at + 4, root = at + 2048 + 4, nodes = at + 4096 + 4, bone = at + 8192;
	W(snake - 4) = type;
	W(snake + 108) = root;
	W(snake + 112) = nodes;
	F(root + 12) = 286.7f * 4096.f, F(root + 16) = 20.6f * 4096.f, F(root + 20) = -146.3f * 4096.f, F(root + 24) = 1.f;
	W(nodes) = W(nodes + 4) = BONES;
	for (uint32_t i = 0; i < BONES; i++) W(nodes + 12 + 32 * i + 16) = bone + 96 * i;
	const float angle = 12000.f;
	uint32_t bits;
	memcpy(&bits, &angle, 4);
	method(type, 22, snake, bits); /* its twist joints */
	method(type, 21, snake, 0);    /* its tilt joints */
	F(snake + 192) = F(snake + 196) = angle; /* where it looks, where it wants to */
	F(snake + 200) = 500.f;                    /* tilted, on the way back to 0 */
	W(snake + 208) = W(snake + 212) = FALSE_; /* nobody to follow */
	float most = 0.f, fourth = 0.f;
	for (int frame = 0; frame < 30; frame++)
	{
		method(type, 20, snake, 0);
		for (uint32_t i = 0; i < BONES; i++)
		{
			const uint32_t b = bone + 96 * i;
			const float a = (float)i * 0.2f + (float)frame * 0.05f;
			memset(gk_ee_base + b, 0, 64);
			F(b) = F(b + 40) = cosf(a), F(b + 8) = -sinf(a), F(b + 32) = sinf(a), F(b + 20) = F(b + 60) = 1.f;
			F(b + 48) = F(root + 12) + (float)i * 300.f, F(b + 52) = F(root + 16) + (float)i * 2000.f, F(b + 56) = F(root + 20) + (float)i * 150.f;
		}
		gk_callv(gk_ee_base + turn, gk_ee_base, snake, GK_SYMTAB_OFF, (uint32_t[8]){snake});
		for (uint32_t i = 0; i < BONES; i++)
			for (uint32_t r = 0; r < 3; r++)
			{
				const uint32_t v = bone + 96 * i + 16 * r;
				most = fmaxf(most, fabsf(sqrtf(F(v) * F(v) + F(v + 4) * F(v + 4) + F(v + 8) * F(v + 8)) - 1.f));
				fourth = fmaxf(fourth, fabsf(F(v + 12)));
			}
	}
	bad |= !(most < 0.001f) || !(fourth < 0.000001f);
	printf("snake: axes at most %g from one long, fourth number at most %g: %s\n", most, fourth, bad ? "WRONG" : "ok");
	bad |= !jak_stands_up(bone + 96 * BONES);
	return bad;
}
