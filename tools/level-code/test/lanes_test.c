/* Host test (qemu-arm) of the engine functions tools/opengoal/repair_lanes.py
 * repairs: the game's compiled code against the same rule written in C, on
 * random planes, spheres and points. Built and run by check.sh. */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gklite.h"

#define F(a) (*(float*)(gk_ee_base + (a)))
#define W(a) (*(uint32_t*)(gk_ee_base + (a)))
#define PLANE 864u        /* math-camera's plane and guard-plane */
#define GUARD 928u
#define A 0x2D30000u      /* free memory for the arguments */
#define B 0x2D30040u
#define NEAR_ENOUGH 0.01f /* leave out what rounding may decide */

static float rnd(float r) { return ((float)rand() / (float)RAND_MAX * 2.f - 1.f) * r; }
static uint32_t call(const char* name, uint32_t a, uint32_t b, uint32_t c)
{
	const uint32_t f = gk_sym_value(name);
	if (!f) { printf("no function %s\n", name); exit(8); }
	return gk_callv(gk_ee_base + f, gk_ee_base, 0, GK_SYMTAB_OFF, (uint32_t[8]){a, b, c});
}
static float side(uint32_t planes, uint32_t v, int plane)
{
	const uint32_t i = 4u * (uint32_t)plane;
	return F(planes + i) * F(v) + F(planes + 16 + i) * F(v + 4) + F(planes + 32 + i) * F(v + 8) - F(planes + 48 + i);
}
static int check(const char* name, int got, int want, int* bad, int* yes)
{
	*yes += want;
	if (got != want && (*bad)++ < 3) printf("%s: game's code says %d, the rule %d\n", name, got, want);
	return got != want;
}
int main(void)
{
	gk_init();
	gk_run_top_level();
	const uint32_t cam = gk_sym_value("*math-camera*"), yes = GK_SYMTAB_OFF + 8;
	int bad[5] = {0}, n[5] = {0}, all[5] = {0};
	if (!cam || W(cam - 4) != gk_type_offset("math-camera")) { printf("no *math-camera*\n"); return 8; }
	for (int t = 0; t < 20000; t++)
	{
		for (uint32_t i = 0; i < 128; i += 4) F(cam - 4 + PLANE + i) = rnd(i % 64 >= 48 ? 20.f : 1.f);
		for (uint32_t i = 0; i < 16; i += 4) F(A + i) = rnd(40.f), F(B + i) = rnd(40.f);
		F(A + 12) = fabsf(F(A + 12)), F(B + 12) = fabsf(F(B + 12));
		const uint32_t p = cam - 4 + PLANE, g = cam - 4 + GUARD;
		int in = 1, guard = 0, line = 1, close = 0;
		for (int i = 0; i < 4; i++)
		{
			const float a = side(p, A, i), b = side(p, B, i), c = side(g, A, i) - F(A + 12);
			if (a + F(A + 12) < 0) in = 0;
			if (c < 0) guard = 1;
			if (a < 0 && b < 0) line = 0; /* two points: w is not looked at */
			close |= fabsf(a + F(A + 12)) < NEAR_ENOUGH || fabsf(c) < NEAR_ENOUGH || fabsf(a) < NEAR_ENOUGH || fabsf(b) < NEAR_ENOUGH;
		}
		if (!close)
		{
			all[0]++, all[1]++, all[2]++;
			check("sphere-in-view-frustum?", call("sphere-in-view-frustum?", A, 0, 0) == yes, in, &bad[0], &n[0]);
			check("guard-band-cull", call("guard-band-cull", A, 0, 0) == yes, guard, &bad[1], &n[1]);
			check("line-in-view-frustum?", call("line-in-view-frustum?", A, B, 0) == yes, line, &bad[2], &n[2]);
		}
		memcpy(gk_ee_base + B, gk_ee_base + A, 16);
		const int k = t % 5; /* 0..2 one part differs, 3 only w differs, 4 the same */
		if (k < 4) F(B + 4 * k) += 1.f;
		all[3]++;
		check("vector=", call("vector=", A, B, 0) == yes, k > 2, &bad[3], &n[3]);
	}
	for (int t = 0; t < 20000; t++) /* a drawable's sphere and a box in whole numbers, w of no account */
	{
		int apart = 0;
		for (int i = 0; i < 4; i++)
		{
			const int low = rand() % 2000 - 1000, high = low + rand() % 1500, at = rand() % 4000 - 2000;
			W(B + 4 * i) = (uint32_t)low, W(B + 16 + 4 * i) = (uint32_t)high;
			F(A + 16 + 4 * i) = i < 3 ? (float)at : 600.f;
			if (i < 3 && (at - 600 > high || at + 600 < low)) apart = 1;
		}
		all[4]++;
		check("drawable-sphere-box-intersect?", call("drawable-sphere-box-intersect?", A + 4, B, 0) == yes, !apart, &bad[4], &n[4]);
	}
	const char* const names[] = {"sphere-in-view-frustum?", "guard-band-cull", "line-in-view-frustum?", "vector=", "drawable-sphere-box-intersect?"};
	int sum = 0;
	for (int i = 0; i < 5; i++) sum += bad[i], printf("%s: %d checked, %d true, %d wrong\n", names[i], all[i], n[i], bad[i]);
	return sum != 0;
}
