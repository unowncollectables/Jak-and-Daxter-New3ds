/* Host test (qemu-arm) of the engine's vector functions against the game's
 * rules (tools/wide-args/game_math.py), and of what a wrong one did: the
 * Jungle's snake (junglesnake.gc) turns its bones with its own code, and a
 * bone whose axes have a fourth number is stretched by its place in the
 * world. The game's own snake code runs here on 40 made-up bones; the turned
 * axes must stay one long and have no fourth number.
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
	return bad;
}
