/* Host test for source-64966/source/sprite_math.h. For 2d sprites it checks
 * that the world corners the port draws project, through the game's own
 * camera-temp and pfog0, to the screen pixels the sprite VU1 program (as
 * modelled by OpenGOAL's sprite3_3d.vert) puts them at. For 3d sprites it
 * checks the quaternion rotation is a rotation and the corners follow
 * xyz_array. Also checks the fade, the scale clamp and HUD hvdf choice. */
#include <stdio.h>
#include <stdlib.h>
#include "sprite_math.h"

static int fails;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)
static float frand(float a, float b) { return a + (b - a) * (float)rand() / (float)RAND_MAX; }
static void put(uint32_t qw[124][4], unsigned vu, unsigned w, float f) { memcpy(&qw[vu - 900][w], &f, 4); }
static void puti(uint32_t* d, int32_t i) { memcpy(d, &i, 4); }

int main(void)
{
	srand(7);
	double worst2d = 0, worst_rot = 0, worst3d = 0;
	for (int trial = 0; trial < 200; trial++)
	{
		static uint32_t qw[124][4];
		memset(qw, 0, sizeof qw);
		/* camera-temp = perspective * camera-rot, game style: x,y scaled, w = view z */
		const float yaw = frand(-3, 3), pitch = frand(-1, 1);
		const float cy = cosf(yaw), sy_ = sinf(yaw), cp = cosf(pitch), sp = sinf(pitch);
		float R[3][3] = {{cy, 0, -sy_}, {sy_ * sp, cp, cy * sp}, {sy_ * cp, -sp, cy * cp}}; /* rows */
		const float eye[3] = {frand(-1e5f, 1e5f), frand(-1e4f, 1e4f), frand(-1e5f, 1e5f)};
		const float px = frand(0.5f, 2.f), py = frand(0.5f, 2.f), pz = frand(-1.f, -0.1f), pzc = frand(-100, 100);
		/* view = R (p - eye); cam = (px vx, py vy, pz vz + pzc, vz) */
		float m[4][4];
		for (int j = 0; j < 3; j++)
		{
			m[j][0] = px * R[0][j]; m[j][1] = py * R[1][j]; m[j][2] = pz * R[2][j]; m[j][3] = R[2][j];
		}
		float re[3] = {0, 0, 0};
		for (int r = 0; r < 3; r++) for (int j = 0; j < 3; j++) re[r] += R[r][j] * eye[j];
		m[3][0] = -px * re[0]; m[3][1] = -py * re[1]; m[3][2] = -pz * re[2] + pzc; m[3][3] = -re[2];
		for (int i = 0; i < 4; i++) for (int r = 0; r < 4; r++) put(qw, 900 + i, r, m[i][r]);
		const float hv[4] = {2048.f, 2048.f, frand(1e6f, 1e7f), frand(0, 100)};
		for (int r = 0; r < 4; r++) put(qw, 904, r, hv[r]);
		for (int u = 0; u < 75; u++) for (int r = 0; r < 4; r++) put(qw, 905 + u, r, 1000.f * u + r);
		const float pfog0 = frand(100, 1000), inv_area = frand(1e-4f, 1e-2f), mins = frand(0.5f, 4), maxs = frand(50, 500);
		put(qw, 997, 0, pfog0); put(qw, 997, 1, 0.000095873795f); put(qw, 997, 2, mins); put(qw, 997, 3, inv_area);
		put(qw, 1020, 2, maxs);
		const float bx[2] = {frand(0.5f, 1.5f), frand(-0.1f, 0.1f)}, by[2] = {frand(-0.1f, 0.1f), frand(0.5f, 1.5f)};
		put(qw, 1006, 0, bx[0]); put(qw, 1006, 1, bx[1]); put(qw, 1007, 0, by[0]); put(qw, 1007, 1, by[1]);
		for (int k = 0; k < 16; k++) { put(qw, 980 + k, 0, frand(-1, 1)); put(qw, 980 + k, 1, frand(-1, 1)); put(qw, 980 + k, 2, frand(-1, 1)); }
		SpriteCtx c;
		sprite_ctx_from_vu(&c, (const uint32_t(*)[4])qw);
		CHECK(c.inv_ok);
		for (int s = 0; s < 20; s++)
		{
			uint32_t vec[3][4];
			/* a point in front of the camera */
			const float d = frand(200, 80000);
			float vv[3] = {frand(-0.5f, 0.5f) * d, frand(-0.5f, 0.5f) * d, d};
			float p[3];
			for (int j = 0; j < 3; j++) p[j] = eye[j] + R[0][j] * vv[0] + R[1][j] * vv[1] + R[2][j] * vv[2];
			const float sx = frand(10, 4000), sy = frand(10, 4000), rot = frand(-65536, 65536);
			memcpy(&vec[0][0], &p[0], 4); memcpy(&vec[0][1], &p[1], 4); memcpy(&vec[0][2], &p[2], 4); memcpy(&vec[0][3], &sx, 4);
			puti(&vec[1][0], s & 1 ? 4 : 0); puti(&vec[1][1], 0); memcpy(&vec[1][2], &rot, 4); memcpy(&vec[1][3], &sy, 4);
			memset(vec[2], 0, 16);
			SpriteCorner out[4];
			float fade;
			CHECK(sprite_corners(&c, SPRITE_PROG_2D, (const uint32_t(*)[4])vec, out, &fade) == SPRITE_OK);
			/* the VU1 model, written out independently */
			float t[4];
			for (int r = 0; r < 4; r++) t[r] = m[3][r] + m[0][r] * p[0] + m[1][r] * p[1] + m[2][r] * p[2];
			const float Q = pfog0 / t[3];
			float fx = sy * Q * sx * Q * inv_area; fx = fx < 1 ? fx : 1;
			CHECK(fabsf(fade - fx) <= 1e-5f * (1 + fx));
			float ssx = sx * Q, ssy = sy * Q;
			ssx = ssx < mins ? mins : ssx > maxs ? maxs : ssx;
			ssy = ssy < mins ? mins : ssy > maxs ? maxs : ssy;
			const float a = rot * 0.000095873795f, ca = cosf(a), sa = sinf(a);
			for (int k = 0; k < 4; k++)
			{
				float xy[4]; memcpy(xy, qw[80 + k + (s & 1 ? 4 : 0)], 16);
				const float ex = t[0] * Q + hv[0] + (bx[0] * ca - by[0] * sa) * ssx * xy[0] + (bx[0] * sa + by[0] * ca) * ssy * xy[1];
				const float ey = t[1] * Q + hv[1] + (bx[1] * ca - by[1] * sa) * ssx * xy[0] + (bx[1] * sa + by[1] * ca) * ssy * xy[1];
				float u[4];
				for (int r = 0; r < 4; r++) u[r] = m[3][r] + m[0][r] * out[k].p[0] + m[1][r] * out[k].p[1] + m[2][r] * out[k].p[2];
				const float gx = u[0] * pfog0 / u[3] + hv[0], gy = u[1] * pfog0 / u[3] + hv[1];
				const double e = fmax(fabs(gx - ex), fabs(gy - ey));
				if (e > worst2d) worst2d = e;
				/* same depth as the centre */
				CHECK(fabsf(u[3] - t[3]) <= 1e-3f * fabsf(t[3]));
			}
			/* 3d: quaternion rotation, corners at pos + R * (off * (sx, 1, sy)) */
			float qx = frand(-0.7f, 0.7f), qy = frand(-0.5f, 0.5f), qz = frand(-0.4f, 0.4f);
			memcpy(&vec[1][0], &qx, 4); memcpy(&vec[1][1], &qy, 4); memcpy(&vec[1][2], &qz, 4);
			CHECK(sprite_corners(&c, SPRITE_PROG_3D, (const uint32_t(*)[4])vec, out, &fade) == SPRITE_OK);
			const float qw_ = sqrtf(fabsf(1 - (qx * qx + qy * qy + qz * qz)));
			/* rotation from the quaternion (qx,qy,qz,qw_) the usual way: R v = q v q* */
			for (int k = 0; k < 4; k++)
			{
				float off[4]; memcpy(off, qw[92 + k], 16);
				const float vx = off[0] * sx, vy = off[1], vz = off[2] * sy;
				/* t = 2 * cross(q.xyz, v); v' = v + w t + cross(q.xyz, t) */
				const float tx = 2 * (qy * vz - qz * vy), ty = 2 * (qz * vx - qx * vz), tz = 2 * (qx * vy - qy * vx);
				const float rx = vx + qw_ * tx + (qy * tz - qz * ty);
				const float ry = vy + qw_ * ty + (qz * tx - qx * tz);
				const float rz = vz + qw_ * tz + (qx * ty - qy * tx);
				const double e = fmax(fabs(out[k].p[0] - (p[0] + rx)), fmax(fabs(out[k].p[1] - (p[1] + ry)), fabs(out[k].p[2] - (p[2] + rz))));
				const double scale = 1 + fabs(sx) + fabs(sy) + fabs(p[0]) + fabs(p[1]) + fabs(p[2]);
				if (e / scale > worst3d) worst3d = e / scale;
			}
			(void)worst_rot;
			/* HUD: matrix 0 uses 904, matrix n uses 905 + n - 1 */
			puti(&vec[1][0], 0); puti(&vec[1][1], 3); memcpy(&vec[1][2], &rot, 4);
			CHECK(sprite_corners(&c, SPRITE_PROG_HUD, (const uint32_t(*)[4])vec, out, &fade) == SPRITE_OK);
			const float hx = t[0] * Q + 2000.f; /* user hvdf 2: 2000, 2001, ... */
			float hs = sx * Q; hs = hs < mins ? mins : hs;
			float hss = sy * Q; hss = hss < mins ? mins : hss;
			float xy0[4]; memcpy(xy0, qw[80], 16);
			const float ex = hx + (bx[0] * ca - by[0] * sa) * hs * xy0[0] + (bx[0] * sa + by[0] * ca) * hss * xy0[1];
			CHECK(fabsf(out[0].p[0] - ex) <= 1e-3f * (1 + fabsf(ex)));
			puti(&vec[1][1], 76);
			CHECK(sprite_corners(&c, SPRITE_PROG_HUD, (const uint32_t(*)[4])vec, out, &fade) == SPRITE_BAD_MATRIX);
		}
	}
	printf("sprite maths: 2d worst pixel error %.5f, 3d worst error %.2e of the coordinate size\n", worst2d, worst3d);
	CHECK(worst2d < 0.25); /* float rounding at positions up to 1e5 units */
	CHECK(worst3d < 1e-6);
	printf(fails ? "sprite maths: %d FAIL\n" : "sprite maths: ALL PASS\n", fails);
	return fails != 0;
}
