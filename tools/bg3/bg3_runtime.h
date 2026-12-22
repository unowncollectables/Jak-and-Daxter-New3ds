/* BG3 runtime core: validation, culling, the game's distance detail rule and
 * time-of-day colours. Plain C99 with no 3DS calls, so the same file builds
 * for the ARM game and for host tests. Drawing lives in the game tree. */
#ifndef BG3_RUNTIME_H
#define BG3_RUNTIME_H
#include <stddef.h>
#include <stdint.h>
#include "bg3_format.h"

/* Checks every table and offset in a whole file held in memory. Returns 0 on
 * success, or a short reason. Nothing is trusted until this passes. */
const char *bg3_validate(const uint8_t *file, size_t size);

static inline const Bg3Header *bg3_header(const uint8_t *f) { return (const Bg3Header *)f; }
static inline const Bg3Texture *bg3_textures(const uint8_t *f) {
    return (const Bg3Texture *)(f + bg3_header(f)->texture_table);
}
static inline const Bg3Tree *bg3_trees(const uint8_t *f) {
    return (const Bg3Tree *)(f + bg3_header(f)->tree_table);
}
static inline const Bg3MercModel *bg3_merc_models(const uint8_t *f) {
    return (const Bg3MercModel *)(f + bg3_header(f)->merc_model_table);
}
/* Index of the merc model the game names (pc-merc-draw-request sends the
 * merc-ctrl name), or -1 when this level has no such model. */
int bg3_merc_find(const uint8_t *file, const char *name);
#define BG3_AT(f, type, off) ((const type *)((const uint8_t *)(f) + (off)))

/* The game's camera planes as *math-camera* stores them: four quadwords,
 * each holding one component (x, y, z, w) of the four side planes. A sphere
 * is in view when it is not wholly outside any plane (OpenGOAL's
 * sphere_in_view_ref). Sphere and planes are in game units. */
int bg3_sphere_in_view(const float sphere[4], const float planes[4][4]);

/* Writes 1 or 0 per node into vis (one byte per node). When occlusion is
 * not NULL it is the level's visibility string: a node whose my_id bit is
 * clear is hidden, as in OpenGOAL's cull_check_all_slow. */
void bg3_cull_nodes(const uint8_t *file, const Bg3Tree *t, const float planes[4][4],
                    const uint8_t *occlusion, uint8_t *vis);

/* The game's tfrag detail rule (draw-inline-array-tfrag): with the near and
 * far edge of a fragment's sphere measured along the camera's view axis,
 *   near edge >= frag-dists far (70 m by default)  -> base   (geo 2)
 *   near edge >= the second distance (50 m)        -> level0 (geo 1)
 *   otherwise                                      -> level1 (geo 0)
 * dists are *tfrag-work* frag-dists as the game stores them (negated, game
 * units): x = -far, y = -second, z = -third, w = -close. view_z is the
 * sphere centre's distance along the view axis. The PS2 blends between
 * levels across each band; this picks the level the band starts with. */
int bg3_pick_geo(float view_z, float radius, const float dists[4]);

/* Distance of a sphere centre along the game camera's view axis, with
 * camera_rot as *math-camera* camera-rot (four quadword rows, the PS2's
 * vf24..vf27): z of rot0*x + rot1*y + rot2*z + rot3. */
float bg3_view_z(const float camera_rot[4][4], const float sphere[4]);

/* Blends a tree's eight time-of-day palettes with the level's mood itimes
 * (four quadwords of s32, exactly as level mood itimes) into out (one RGBA
 * per palette colour, PS2 scale: 128 = full). Same arithmetic as OpenGOAL's
 * interp_time_of_day_slow. */
void bg3_tod_blend(const uint8_t *tod, uint32_t colors, const int32_t itimes[4][4], uint8_t *out);

/* Vertex colours of one segment from a blended palette (see bg3_tod_blend),
 * in the byte scale the 3DS combiner expects (rgb x2, alpha x4 on top):
 *  - tfrag and tie: the palette colour itself (PS2 scale);
 *  - shrub: base * tod * 2 / 255 per channel (clamped), alpha = tod alpha,
 *    so that with the combiner's doubling it equals OpenGOAL's
 *    base/255 * tod/255 * 4 (shrub.vert). */
void bg3_expand_colors(const uint8_t *file, const Bg3Segment *sg, const uint8_t *pal, uint8_t *out);

/* Same culling for the port's own view: planes[i] = (a, b, c, d) with
 * a unit normal, in meters, a point p being inside when a*x+b*y+c*z+d >= 0.
 * Spheres are converted from game units to meters. */
void bg3_planes_from_clip(const float clip[4][4], float planes[4][4]);
int bg3_sphere_in_planes(const float sphere_game[4], const float planes[4][4]);
void bg3_cull_nodes_planes(const uint8_t *file, const Bg3Tree *t, const float planes[4][4],
                           const uint8_t *occlusion, uint8_t *vis);
/* Distance along the view axis of a sphere centre (game units in, meters
 * out) for a right-handed view matrix looking down -z, given its third row
 * (x, y, z, w) in meters. */
float bg3_view_dist(const float mv_row2[4], const float sphere_game[4]);

#endif
