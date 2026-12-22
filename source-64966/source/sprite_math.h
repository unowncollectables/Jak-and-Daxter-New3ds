/* Corner maths for the game's sprites (JAK_SPRITE), shared by the renderer
 * (native-sprite.inc) and the host test (tools/sprite).
 *
 * The PS2's sprite VU1 program turns each sprite in a chunk into a quad.
 * OpenGOAL's sprite3_3d.vert is the reference model for its maths, and this
 * follows it step for step:
 *  - every mode first works out Q = pfog0 / w from the chunk's matrix and
 *    fades alpha by min(sx * sy * Q * Q * inv_area, 1);
 *  - 3d sprites (program 211, and the fake shadows) build their corners in
 *    the world from the sprite's quaternion and xyz_array;
 *  - 2d sprites (program 3) offset the projected centre in screen pixels:
 *    basis_x/basis_y rotated by the sprite's angle, scaled by sx*Q, sy*Q
 *    clamped to min_scale..max_scale, times xy_array[corner + (flag & 15)];
 *  - HUD sprites (program 109) do the same with the HUD matrix and hvdf
 *    offset, with no max_scale.
 * The port draws world sprites with its own projection, so 2d corners go
 * back into the world: the pixel offset (dx, dy) at the centre's depth is
 * the world offset d with camera-temp's x, y and w rows giving
 * (dx / Q, dy / Q, 0). Those corners project to exactly the PS2's pixels.
 * HUD corners stay in PS2 window pixels.
 */
#pragma once
#include <stdint.h>
#include <string.h>
#include <math.h>

#define SPRITE_PROG_2D 3u
#define SPRITE_PROG_HUD 109u
#define SPRITE_PROG_3D 211u

/* One chunk's view of VU1 900..1023 (gs_sprite_ctx), decoded. */
typedef struct {
    float m[4][4];           /* camera-temp, or the HUD matrix: vector i = m[i] */
    float hvdf[4];           /* 904 */
    float vu[124][4];        /* all of 900..1023 as floats, for indexed reads */
    float pfog0, deg2rad, min_scale, inv_area, fog_min, fog_max, max_scale;
    float basis_x[4], basis_y[4];
    float inv[3][3];         /* inverse of camera-temp's x, y, w rows (world sprites) */
    int inv_ok;
} SpriteCtx;

typedef struct { float p[3]; float st[2]; } SpriteCorner;

enum { SPRITE_OK = 0, SPRITE_BEHIND, SPRITE_BAD_FLAG, SPRITE_BAD_MATRIX, SPRITE_NOT_FINITE,
       SPRITE_SINGULAR };

/* VU1 address a (900..1023) as an index into SpriteCtx.vu */
#define SPRITE_VU(a) ((a) - 900u)

static inline void sprite_ctx_from_vu(SpriteCtx *c, const uint32_t qw[124][4])
{
    memcpy(c->vu, qw, sizeof c->vu);
    memcpy(c->m, c->vu[SPRITE_VU(900)], sizeof c->m);
    memcpy(c->hvdf, c->vu[SPRITE_VU(904)], sizeof c->hvdf);
    const float *k = c->vu[SPRITE_VU(980 + 17)];    /* consts */
    c->pfog0 = k[0]; c->deg2rad = k[1]; c->min_scale = k[2]; c->inv_area = k[3];
    memcpy(c->basis_x, c->vu[SPRITE_VU(980 + 26)], 16);
    memcpy(c->basis_y, c->vu[SPRITE_VU(980 + 27)], 16);
    const float *f = c->vu[SPRITE_VU(980 + 40)];    /* fog-clamp */
    c->fog_min = f[0]; c->fog_max = f[1]; c->max_scale = f[2];
    /* rows x, y, w of camera-temp's linear part: A[r][j] = m[j][r] */
    const int rows[3] = {0, 1, 3};
    float a[3][3];
    for (int r = 0; r < 3; ++r)
        for (int j = 0; j < 3; ++j) a[r][j] = c->m[j][rows[r]];
    const float det = a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1]) -
                      a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0]) +
                      a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]);
    c->inv_ok = isfinite(det) && fabsf(det) > 1e-30f;
    if (!c->inv_ok) return;
    const float id = 1.f / det;
    c->inv[0][0] = (a[1][1] * a[2][2] - a[1][2] * a[2][1]) * id;
    c->inv[0][1] = (a[0][2] * a[2][1] - a[0][1] * a[2][2]) * id;
    c->inv[0][2] = (a[0][1] * a[1][2] - a[0][2] * a[1][1]) * id;
    c->inv[1][0] = (a[1][2] * a[2][0] - a[1][0] * a[2][2]) * id;
    c->inv[1][1] = (a[0][0] * a[2][2] - a[0][2] * a[2][0]) * id;
    c->inv[1][2] = (a[0][2] * a[1][0] - a[0][0] * a[1][2]) * id;
    c->inv[2][0] = (a[1][0] * a[2][1] - a[1][1] * a[2][0]) * id;
    c->inv[2][1] = (a[0][1] * a[2][0] - a[0][0] * a[2][1]) * id;
    c->inv[2][2] = (a[0][0] * a[1][1] - a[0][1] * a[1][0]) * id;
}

static inline void sprite_xform(const float m[4][4], const float p[3], float out[4])
{
    for (int r = 0; r < 4; ++r) out[r] = m[3][r] + m[0][r] * p[0] + m[1][r] * p[1] + m[2][r] * p[2];
}

static inline float sprite_clampf(float v, float lo, float hi) { return v < lo ? lo : v > hi ? hi : v; }

/* The sprite's four corners, in xy_array/st_array order 0..3. World modes
 * give world points (game units); HUD gives PS2 window pixels in p[0..1].
 * fade multiplies the sprite's alpha. */
static inline int sprite_corners(const SpriteCtx *c, unsigned program, const uint32_t vec_raw[3][4],
                                 SpriteCorner out[4], float *fade)
{
    float v[3][4];
    memcpy(v, vec_raw, sizeof v);
    const float pos[3] = {v[0][0], v[0][1], v[0][2]};
    const float sx = v[0][3], sy = v[1][3];
    float t[4];
    sprite_xform(c->m, pos, t);
    if (t[3] == 0.f || !isfinite(t[3])) return SPRITE_NOT_FINITE;
    const float q = c->pfog0 / t[3];
    float area = sy * q * (sx * q) * c->inv_area;
    *fade = area < 1.f ? area : 1.f;
    if (!(*fade > 0.f)) *fade = 0.f;
    for (int k = 0; k < 4; ++k) {
        out[k].st[0] = c->vu[SPRITE_VU(980 + 8) + k][0];
        out[k].st[1] = c->vu[SPRITE_VU(980 + 8) + k][1];
    }
    if (program == SPRITE_PROG_3D) {
        /* sprite_quat_to_rot: columns col[0..2] */
        const float x = v[1][0], y = v[1][1], z = v[1][2];
        const float qr = sqrtf(fabsf(1.f - (x * x + y * y + z * z)));
        const float col[3][3] = {
            {1.f - 2.f * (y * y + z * z), 2.f * (x * y + z * qr), 2.f * (x * z - y * qr)},
            {2.f * (x * y - z * qr), 1.f - 2.f * (x * x + z * z), 2.f * (y * z + x * qr)},
            {2.f * (x * z + y * qr), 2.f * (y * z - x * qr), 1.f - 2.f * (x * x + y * y)}};
        for (int k = 0; k < 4; ++k) {
            const float *off = c->vu[SPRITE_VU(980 + 12) + k];
            const float a = off[0] * sx, b = off[1], d = off[2] * sy;
            for (int r = 0; r < 3; ++r) out[k].p[r] = pos[r] + col[0][r] * a + col[1][r] * b + col[2][r] * d;
        }
    } else {
        if (!(t[3] > 0.f)) return SPRITE_BEHIND;
        const float *hv = c->hvdf;
        float sxs = sx * q, sys = sy * q;
        if (program == SPRITE_PROG_HUD) {
            int32_t mtx;
            memcpy(&mtx, &v[1][1], 4);
            if (mtx < 0 || mtx > 75) return SPRITE_BAD_MATRIX;
            if (mtx) hv = c->vu[SPRITE_VU(905) + (uint32_t)(mtx - 1)];
            sxs = sxs > c->min_scale ? sxs : c->min_scale;
            sys = sys > c->min_scale ? sys : c->min_scale;
        } else {
            sxs = sprite_clampf(sxs, c->min_scale, c->max_scale);
            sys = sprite_clampf(sys, c->min_scale, c->max_scale);
        }
        int32_t flag;
        memcpy(&flag, &v[1][0], 4);
        const float ang = v[1][2] * c->deg2rad, cs = cosf(ang), sn = sinf(ang);
        const float r12[2] = {(c->basis_x[0] * cs - c->basis_y[0] * sn) * sxs,
                              (c->basis_x[1] * cs - c->basis_y[1] * sn) * sxs};
        const float r13[2] = {(c->basis_x[0] * sn + c->basis_y[0] * cs) * sys,
                              (c->basis_x[1] * sn + c->basis_y[1] * cs) * sys};
        const float sxy[2] = {t[0] * q + hv[0], t[1] * q + hv[1]};
        for (int k = 0; k < 4; ++k) {
            /* xy_array[corner + (flag & 15)]: the VU reads that quadword of
               its frame data, whatever it holds */
            const uint32_t idx = (uint32_t)k + ((uint32_t)flag & 15u);
            const float *xy = c->vu[SPRITE_VU(980) + idx];
            const float dx = r12[0] * xy[0] + r13[0] * xy[1];
            const float dy = r12[1] * xy[0] + r13[1] * xy[1];
            if (program == SPRITE_PROG_HUD) {
                out[k].p[0] = sxy[0] + dx;
                out[k].p[1] = sxy[1] + dy;
                out[k].p[2] = 0.f;
            } else {
                if (!c->inv_ok) return SPRITE_SINGULAR;
                const float b[3] = {dx / q, dy / q, 0.f};
                for (int r = 0; r < 3; ++r)
                    out[k].p[r] = pos[r] + c->inv[r][0] * b[0] + c->inv[r][1] * b[1] + c->inv[r][2] * b[2];
            }
        }
    }
    for (int k = 0; k < 4; ++k)
        if (!isfinite(out[k].p[0]) || !isfinite(out[k].p[1]) || !isfinite(out[k].p[2])) return SPRITE_NOT_FINITE;
    return SPRITE_OK;
}
