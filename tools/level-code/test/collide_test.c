/* Host test (qemu-arm) of standing on a moving mesh and being pushed by one:
 * the game's own on-platform-test and should-push-away-test
 * (collide-shape-prim-mesh) over the game's own collide-mesh methods from
 * tools/mips2c-gk, on random turned and shifted boxes, against the same rule
 * in C; and collide-puss-work's sphere tests, which say whether Jak may stand
 * up. Built and run by check.sh. */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gklite.h"

#define W(a) (*(uint32_t*)(gk_ee_base + (a)))
#define F(a) (*(float*)(gk_ee_base + (a)))
#define A 0x2D30000u
#define TRIS 12
typedef struct { float x, y, z; } v3;
extern void (*gk_log_sink)(const char*);
static void sink(const char* l) { if (strstr(l, "MIPS2C methods") || strstr(l, "MISSING") || strstr(l, "alignment") || strstr(l, "UNSET")) fputs(l, stdout); }
static v3 sub(v3 a, v3 b) { return (v3){a.x - b.x, a.y - b.y, a.z - b.z}; }
static v3 mad(v3 a, v3 b, float s) { return (v3){a.x + b.x * s, a.y + b.y * s, a.z + b.z * s}; }
static float dot(v3 a, v3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static v3 cross(v3 a, v3 b) { return (v3){a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
static float rnd(float r) { return ((float)rand() / (float)RAND_MAX * 2.f - 1.f) * r; }
static v3 at3(uint32_t a) { return (v3){F(a), F(a + 4), F(a + 8)}; }
static void put(uint32_t a, v3 v, float w) { F(a) = v.x, F(a + 4) = v.y, F(a + 8) = v.z, F(a + 12) = w; }
/* the point of triangle t nearest p */
static v3 nearest(v3 p, const v3 t[3])
{
	const v3 ab = sub(t[1], t[0]), ac = sub(t[2], t[0]), ap = sub(p, t[0]), bp = sub(p, t[1]), cp = sub(p, t[2]);
	const float d1 = dot(ab, ap), d2 = dot(ac, ap), d3 = dot(ab, bp), d4 = dot(ac, bp), d5 = dot(ab, cp), d6 = dot(ac, cp);
	if (d1 <= 0 && d2 <= 0) return t[0];
	if (d3 >= 0 && d4 <= d3) return t[1];
	if (d6 >= 0 && d5 <= d6) return t[2];
	const float vc = d1 * d4 - d3 * d2, vb = d5 * d2 - d1 * d6, va = d3 * d6 - d5 * d4;
	if (vc <= 0 && d1 >= 0 && d3 <= 0) return mad(t[0], ab, d1 / (d1 - d3));
	if (vb <= 0 && d2 >= 0 && d6 <= 0) return mad(t[0], ac, d2 / (d2 - d6));
	if (va <= 0 && d4 >= d3 && d5 >= d6) return mad(t[1], sub(t[2], t[1]), (d4 - d3) / (d4 - d3 + d5 - d6));
	const float s = 1.f / (va + vb + vc);
	return mad(mad(t[0], ab, vb * s), ac, vc * s);
}
static uint32_t at = A;
static uint32_t make(const char* type, uint32_t bytes)
{
	const uint32_t p = at + 4;
	memset(gk_ee_base + at, 0, bytes);
	W(at) = gk_type_offset(type);
	if (!W(at)) { printf("no type %s\n", type); exit(8); }
	at += (bytes + 31u) & ~15u;
	return p;
}
int main(void)
{
	gk_log_sink = sink;
	gk_init();
	gk_run_top_level();
	/* the point of a triangle nearest to another, under all of it, and
	 * whether a line's point lies inside (both look at the sign of y in a
	 * quadword moved to a register) */
	int far_off = 0, inside = 0, outside_wrong = 0;
	for (int t = 0; t < 20000; t++)
	{
		const v3 o = {rnd(1e6f), rnd(1e5f), rnd(1e6f)}, p = {o.x + rnd(15000.f), o.y + rnd(15000.f), o.z + rnd(15000.f)};
		v3 q[3];
		for (int k = 0; k < 3; k++) q[k] = (v3){o.x + rnd(9000.f), o.y + rnd(9000.f), o.z + rnd(9000.f)}, put(A + 64 + 16 * k, q[k], 1);
		v3 n = cross(sub(q[1], q[0]), sub(q[2], q[0]));
		n = mad((v3){0}, n, 1.f / sqrtf(dot(n, n)));
		put(A + 128, n, 0), put(A + 16, p, 1);
		gk_callv(gk_ee_base + gk_func_value("closest-pt-in-triangle"), gk_ee_base, 0, GK_SYMTAB_OFF, (uint32_t[8]){A, A + 16, A + 64, A + 128});
		const v3 e = sub(at3(A), nearest(p, q));
		far_off += dot(e, e) > 9.f;
		/* a point of the plane: in the triangle or not */
		const float u = rnd(1.f) + .5f, w = rnd(1.f) + .5f;
		const v3 at_plane = mad(mad(q[0], sub(q[1], q[0]), u), sub(q[2], q[0]), w);
		if (fabsf(u) < .01f || fabsf(w) < .01f || fabsf(u + w - 1.f) < .01f || dot(cross(sub(q[1], q[0]), sub(q[2], q[0])), n) < 1e6f) continue;
		put(A + 16, at_plane, 1);
		const int in = u > 0 && w > 0 && u + w < 1.f;
		inside += in;
		outside_wrong += in != (gk_callv(gk_ee_base + gk_func_value("point-in-triangle-cross"), gk_ee_base, 0, GK_SYMTAB_OFF,
		                                 (uint32_t[8]){A + 16, A + 128, A + 64, A + 80, A + 96}) != GK_SYMTAB_OFF);
	}
	printf("nearest point of a triangle: %d of 20000 wrong; point in a triangle: %d inside, %d wrong\n", far_off, inside, outside_wrong);
	const uint32_t cache = gk_sym_value("*collide-mesh-cache*"), prims = gk_type_offset("collide-shape-prim-mesh");
	const uint32_t mesh = make("collide-mesh", 32 + 8 * TRIS), shape = make("collide-shape", 256);
	const uint32_t points = at;
	at += 16 * 8;
	const uint32_t actor = make("process-drawable", 256), nodes = make("cspace-array", 128), bone = at;
	at += 96;
	const uint32_t prim = make("collide-shape-prim-mesh", 96), ball = make("collide-shape-prim-sphere", 96), out = at;
	at += 112;
	W(mesh + 4) = TRIS, W(mesh + 8) = 8, W(mesh + 12) = points;
	W(shape + 136) = actor, W(actor + 108) = shape, W(actor + 112) = nodes;
	W(nodes) = W(nodes + 4) = 1, W(nodes + 28) = bone;
	W(prim) = shape, W(prim + 68) = mesh, gk_ee_base[prim + 41] = 1;
	W(ball) = shape, gk_ee_base[ball + 41] = 0xff;
	static const uint8_t box[TRIS][3] = {{0, 2, 1}, {1, 2, 3}, {4, 5, 6}, {5, 7, 6}, {0, 1, 4}, {1, 5, 4},
	                                      {2, 6, 3}, {3, 6, 7}, {0, 4, 2}, {2, 4, 6}, {1, 3, 5}, {3, 7, 5}};
	int bad[2] = {0}, hits[2] = {0}, skipped = 0;
	for (int t = 0; t < 4000; t++)
	{
		const v3 half = {4096.f * (1.f + fabsf(rnd(4.f))), 4096.f * (.5f + fabsf(rnd(1.f))), 4096.f * (1.f + fabsf(rnd(4.f)))};
		const float yaw = rnd(3.14f), tilt = rnd(.5f);
		const v3 X = {cosf(yaw), 0, -sinf(yaw)}, Y = {sinf(yaw) * sinf(tilt), cosf(tilt), cosf(yaw) * sinf(tilt)}, Z = cross(X, Y);
		const v3 place = {rnd(1.4e6f), rnd(2e5f), rnd(1.4e6f)};
		put(bone, X, 0), put(bone + 16, Y, 0), put(bone + 32, Z, 0), put(bone + 48, place, 1);
		for (int i = 0; i < 8; i++)
			put(points + 16 * i, (v3){i & 1 ? half.x : -half.x, i & 4 ? half.y : -half.y, i & 2 ? half.z : -half.z}, 1);
		for (int i = 0; i < TRIS; i++)
		{
			memcpy(gk_ee_base + mesh + 28 + 8 * i, box[i], 3);
			W(mesh + 28 + 8 * i + 4) = (i / 2 == 0 || i / 2 == 1 ? 0u : (uint32_t)(rand() % 3)) << 3 | (uint32_t)i << 6;
		}
		/* a ball over, beside or in the box */
		const v3 l = {rnd(half.x * 1.3f), half.y * (rand() % 2 ? 1.f : rnd(1.2f)) + rnd(1500.f), rnd(half.z * 1.3f)};
		const float r = 1000.f + fabsf(rnd(3000.f));
		const v3 c = mad(mad(mad(place, X, l.x), Y, l.y + r), Z, l.z);
		put(ball + 12, c, r);
		for (int push = 0; push < 2; push++)
		{
			W(cache) = 0, W(cache + 12) += 1; /* a new moment: the mesh is placed again */
			memset(gk_ee_base + out, 0, 112);
			F(out) = push ? 0.f : 122.88f; /* as reset! and detect-riders! leave it */
			const float start = F(out);
			gk_callv(gk_ee_base + W(prims + 16 + 4 * (push ? 23 : 22)), gk_ee_base, 0, GK_SYMTAB_OFF, (uint32_t[8]){prim, ball, out, 0});
			float best = start, second = 1e9f;
			int which = -1, close = 0;
			v3 where = {0}, normal = {0};
			for (int i = 0; i < TRIS; i++)
			{
				const uint32_t pat = W(mesh + 28 + 8 * i + 4);
				if (!push && (pat & 56) != 0 && (pat & 56) != 16) continue;
				v3 q[3];
				for (int k = 0; k < 3; k++)
				{
					const v3 o = at3(points + 16 * box[i][k]);
					q[k] = mad(mad(mad(place, X, o.x), Y, o.y), Z, o.z);
				}
				v3 n = cross(sub(q[1], q[0]), sub(q[2], q[0]));
				n = mad((v3){0}, n, 1.f / sqrtf(dot(n, n)));
				const v3 p = nearest(c, q), d = sub(c, p);
				const float len = sqrtf(dot(d, d)), away = dot(d, n) < 0 ? -len : len, gap = away - r, steep = dot(d, n) / len;
				if (fabsf(steep - .707f) < .002f || fabsf(gap - (push ? 0.f : 122.88f)) < 2.f || fabsf(gap + 1024.f) < 2.f || len < 2.f) close = 1;
				if (steep < .707f || gap >= (push ? 0.f : 122.88f) || (!push && gap <= -1024.f)) continue;
				if (gap <= best) second = best, best = gap, which = i, where = p, normal = n;
				else if (gap < second) second = gap;
			}
			if (close) { skipped++; continue; }
			const float got = F(out);
			int wrong = fabsf(got - best) > 2.f;
			if (which >= 0)
			{
				hits[push]++;
				const v3 e = sub(at3(out + 64), where), m = sub(at3(out + 80), normal);
				/* two triangles of one side may tie: then only the distance is compared */
				wrong |= dot(e, e) > (second - best > 2.f ? 9.f : 1e4f) || dot(m, m) > 1e-4f || W(out + 4) != prim || W(out + 8) != ball ||
				         (second - best > 2.f && W(out + 96) != W(mesh + 28 + 8 * which + 4));
			}
			else wrong |= W(out + 4) != 0;
			if (wrong && bad[push]++ < 5)
				printf("%s: game's code %g, triangle's word %lx, at %g %g %g, facing %g %g %g; the rule %g, %lx, %g %g %g, %g %g %g; ball %g, next %g\n",
				       push ? "push" : "stand", got, (unsigned long)W(out + 96), F(out + 64), F(out + 68), F(out + 72), F(out + 80),
				       F(out + 84), F(out + 88), best, which < 0 ? 0ul : (unsigned long)W(mesh + 28 + 8 * which + 4), where.x, where.y,
				       where.z, normal.x, normal.y, normal.z, r, second - best);
		}
	}
	printf("standing on a turned, moving mesh: %d of 4000 stand, %d wrong; pushed by one: %d, %d wrong (%d too near to call)\n",
	       hits[0], bad[0], hits[1], bad[1], skipped);
	/* may Jak stand up: spheres against a sphere (10) and a triangle (9) of the cache */
	const uint32_t cc = gk_sym_value("*collide-cache*"), params = at, balls = at + 32;
	at += 32 + 16 * 8;
	int puss = 0, touch = 0, near = 0;
	for (int t = 0; t < 4000; t++)
	{
		const int n = 1 + rand() % 6, tri = t & 1;
		const uint32_t prims_at = cc - 4 + 112, tris_at = prims_at + 100 * 48;
		const v3 o = {rnd(1e6f), rnd(1e5f), rnd(1e6f)};
		memset(gk_ee_base + prims_at, 0, 48);
		W(cc) = tri ? 1 : 0, W(cc + 4) = 1; /* num-tris, num-prims */
		v3 q[3];
		put(prims_at, o, 4000.f);
		W(prims_at + 16) = 1, W(prims_at + 24) = 1; /* collide-as, action: solid */
		gk_ee_base[prims_at + 29] = tri ? 1 : 0xff; /* prim-type */
		W(prims_at + 32) = cc;
		if (tri)
		{
			*(uint16_t*)(gk_ee_base + prims_at + 40) = 0;
			*(uint16_t*)(gk_ee_base + prims_at + 42) = 1;
			for (int k = 0; k < 3; k++) q[k] = (v3){o.x + rnd(4000.f), o.y + rnd(4000.f), o.z + rnd(4000.f)}, put(tris_at + 16 * k, q[k], 1);
			memset(gk_ee_base + tris_at + 48, 0, 16);
		}
		int want = 0, close = 0;
		for (int i = 0; i < n; i++)
		{
			const float r = 500.f + fabsf(rnd(2500.f));
			const v3 c = {o.x + rnd(9000.f), o.y + rnd(9000.f), o.z + rnd(9000.f)};
			put(balls + 16 * i, c, r);
			const v3 d = tri ? sub(c, nearest(c, q)) : sub(c, o);
			const float gap = sqrtf(dot(d, d)) - r - (tri ? 0.f : 4000.f);
			want |= gap < 0, close |= fabsf(gap) < 2.f;
		}
		if (close) { near++; continue; }
		W(params) = balls, W(params + 4) = (uint32_t)n, W(params + 8) = 1, W(params + 12) = 0, W(params + 16) = 0, W(params + 20) = 0, W(params + 24) = GK_SYMTAB_OFF;
		const uint32_t f = gk_func_value("(method probe-using-spheres collide-cache)");
		if (!f) { printf("no probe-using-spheres\n"); return 8; }
		const int got = gk_callv(gk_ee_base + f, gk_ee_base, 0, GK_SYMTAB_OFF, (uint32_t[8]){cc, params}) != GK_SYMTAB_OFF;
		touch += want;
		if (got != want && puss++ < 5) printf("spheres against a %s: game's code %d, the rule %d\n", tri ? "triangle" : "sphere", got, want);
	}
	printf("spheres against the cache: %d of 4000 touch, %d wrong (%d too near to call)\n", touch, puss, near);
	return far_off || outside_wrong || !inside || bad[0] || bad[1] || puss || !hits[0] || !hits[1] || !touch;
}
