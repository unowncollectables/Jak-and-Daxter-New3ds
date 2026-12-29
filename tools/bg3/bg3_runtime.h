/* BG3 runtime core: validation, culling, the game's distance detail rule and
 * time-of-day colours. Plain C99 with no 3DS calls, so the same file builds
 * for the ARM game and for host tests. Drawing lives in the game tree. */
#ifndef BG3_RUNTIME_H
#define BG3_RUNTIME_H
#include <stddef.h>
#include <stdint.h>
#include "bg3_format.h"

/* Checks every table and offset in a whole file held in memory. Returns 0 on
 * success, or a short reason. Nothing is trusted until this passes. Only the
 * first front_size bytes are read; size is the whole file's. */
const char *bg3_validate(const uint8_t *file, size_t size);

/* Bits a texel in a BG3_TEX_ format. */
uint32_t bg3_tex_bits(uint8_t fmt);

static inline const Bg3Header *bg3_header(const uint8_t *f) { return (const Bg3Header *)f; }

/* Where the file's byte at off is in memory: f is the whole file in one piece
 * (header blocks = 0), or the block with its header when the chunks lie in
 * separate blocks. One item (a table, a vertex or index list, a texture) is
 * always in one piece, so a pointer to its start serves for all of it. */
static inline const uint8_t *bg3_at(const uint8_t *f, uint32_t off)
{
    const uint32_t at = bg3_header(f)->blocks;
    if (!at) return f + off;
    const Bg3BlockTable *t = (const Bg3BlockTable *)(uintptr_t)at;
    uint32_t lo = 0, hi = t->num; /* b[lo].start <= off */
    while (hi - lo > 1u) {
        const uint32_t mid = (lo + hi) / 2u;
        if (t->b[mid].start <= off) lo = mid; else hi = mid;
    }
    return (const uint8_t *)(uintptr_t)t->b[lo].addr + (off - t->b[lo].start);
}
#define BG3_AT(f, type, off) ((const type *)(const void *)bg3_at((const uint8_t *)(f), (off)))

/* Whether these bytes of the file are in memory in one piece. */
int bg3_in_one_piece(const uint8_t *f, size_t size, uint32_t off, uint64_t bytes);
/* Checks the chunk table (num_chunks + 1 offsets) read from the file h heads. */
const char *bg3_check_chunks(const Bg3Header *h, const uint32_t *start);

static inline const Bg3Texture *bg3_textures(const uint8_t *f) {
    return BG3_AT(f, Bg3Texture, bg3_header(f)->texture_table);
}
static inline const Bg3Tree *bg3_trees(const uint8_t *f) {
    return BG3_AT(f, Bg3Tree, bg3_header(f)->tree_table);
}
static inline const Bg3MercModel *bg3_merc_models(const uint8_t *f) {
    return BG3_AT(f, Bg3MercModel, bg3_header(f)->merc_model_table);
}
/* Index of the merc model the game names (pc-merc-draw-request sends the
 * merc-ctrl name), or -1 when this level has no such model. */
int bg3_merc_find(const uint8_t *file, const char *name);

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

/* The game's choice of a tie instance's model (draw-inline-array-instance-tie,
 * read in OpenGOAL's translation, game/mips2c/jak1_functions/tie_methods.cpp,
 * which its PC version never calls). In the port's own words:
 *   d = the near edge of the instance's sphere along the camera's view axis
 *       (centre through camera-rot, z, less the radius);
 *   a prototype with flag 1 is not drawn (-1);
 *   a shiny prototype (flag 2) whose shine fade, (fade-far + radius - the
 *       centre's distance) * rfade, clamped to 0..128, is 1 or more is drawn
 *       by generic: model 3 when d > far-plane, 2 when d > mid-plane, else 1;
 *   otherwise model 0 (drawn by tie-near) when d < hmge-d z (32 times the
 *       camera's near distance) or the sphere is not wholly inside all four
 *       guard planes (the view's side planes widened four times);
 *   else model 3 when d > far-plane, 2 when d > mid-plane, else 1.
 * camera_rot is *math-camera* camera-rot; near_z and guard are
 * *instance-tie-work* hmge-d z and guard-plane (four planes in columns, as
 * *math-camera* plane), all as the game's own camera code leaves them. */
typedef struct {
    float camera_rot[4][4];
    float near_z;
    float guard[4][4];
} Bg3TieView;
int bg3_tie_geom(const Bg3TieView *v, const Bg3TieInstance *in, const Bg3TieProto *p);

/* Per instance of a tree with tie_lod, the model it is drawn with this frame,
 * or 0xff: not drawn (its parent node is hidden, node_choice 3; its bit in
 * the level's visibility string is clear, as the game tests each instance's;
 * its sphere is outside the planes; its prototype is not drawn). v NULL: the
 * game's camera could not be read, every instance takes model 0, as without
 * levels of detail. */
void bg3_tie_choose(const uint8_t *file, const Bg3Tree *t, const Bg3TieView *v, const float planes[4][4],
                    const uint8_t *occlusion, const uint8_t *node_choice, uint8_t *inst_choice);

/* Whether a group is drawn in this tree's pass: node_choice per node (the
 * detail level, 3 = hidden), inst_choice per tie instance (NULL for a tree
 * without tie_lod). */
static inline int bg3_group_on(const Bg3Tree *t, const Bg3Group *g, const uint8_t *node_choice,
                               const uint8_t *inst_choice)
{
    if (inst_choice && g->inst != 0xffffu) return inst_choice[g->inst] == t->geo;
    return g->vis_idx == 0xffffu ? t->geo == 0 : node_choice[g->vis_idx] == t->geo;
}

/* Blends a tree's eight time-of-day palettes with the level's mood itimes
 * (four quadwords of s32, exactly as level mood itimes) into out (one RGBA
 * per palette colour, PS2 scale: 128 = full). Same arithmetic as OpenGOAL's
 * interp_time_of_day_slow. */
void bg3_tod_blend(const uint8_t *tod, uint32_t colors, const int32_t itimes[4][4], uint8_t *out);

/* A lamp's flicker moves one palette's weight every frame, and most of a
 * level's colours have nothing in that palette. For blending again only what
 * a change of weights can change, to the same bytes: mask[i] has bit k set
 * when colour i has red, green or blue in palette k, and p holds every
 * different set of the eight alphas, so that alpha's own sums (nearly always
 * at their limit) can be compared for the whole tree at once. */
#define BG3_TOD_ALPHAS 32u
#define BG3_TOD_ALL 0x100u
typedef struct { uint8_t num_alpha, many_alpha, alpha[BG3_TOD_ALPHAS][8]; } Bg3TodParts;
void bg3_tod_parts(const uint8_t *tod, uint32_t colors, Bg3TodParts *p, uint8_t *mask);
/* The palettes (bits) that colours must be blended again for, or BG3_TOD_ALL. */
uint32_t bg3_tod_changed(const Bg3TodParts *p, const int32_t was[4][4], const int32_t now[4][4]);
/* bg3_tod_blend for the colours with something in those palettes alone. */
void bg3_tod_blend_parts(const uint8_t *tod, uint32_t colors, const int32_t itimes[4][4], const uint8_t *mask,
                         uint32_t parts, uint8_t *out);

/* Vertex colours of one segment from a blended palette (see bg3_tod_blend),
 * in the byte scale the 3DS combiner expects (rgb x2, alpha x4 on top):
 *  - tfrag and tie: the palette colour itself (PS2 scale);
 *  - shrub: base * tod * 2 / 255 per channel (clamped), alpha = tod alpha,
 *    so that with the combiner's doubling it equals OpenGOAL's
 *    base/255 * tod/255 * 4 (shrub.vert). */
void bg3_expand_colors(const uint8_t *file, const Bg3Segment *sg, const uint8_t *pal, uint8_t *out);
/* The same for vertices first to end - 1 alone. */
void bg3_expand_colors_part(const uint8_t *file, const Bg3Segment *sg, const uint8_t *pal, uint8_t *out,
                            uint32_t first, uint32_t end);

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

/* Finer pieces of a draw's triangle runs, so that triangles wholly outside
 * the view are not sent to the GPU (they give no pixel). A run is cut, in
 * its own order, into pieces of up to 128 steps (a triangle of a list, or
 * two of a strip), each with the box around its triangles in 1/8 m, rounded
 * outwards. always: a corner lies past the box's range (+-4096 m), the piece
 * is never left out. A piece of a strip that is not followed by the next one
 * takes the two indices after it as well, if its run has them. */
#define BG3_CLUSTER_MAX_STEPS 128u
#define BG3_CLUSTER_MIN_STEPS 12u
typedef struct {
    int16_t box[6];             /* low x y z, high x y z */
    uint16_t first_vert, last_vert; /* the lowest and highest it uses */
    uint8_t num_steps, always;
} Bg3Cluster;
/* Writes the pieces of a run of inds indices at ix, of strips or a list;
 * returns how many. out has room for inds / step / BG3_CLUSTER_MIN_STEPS + 1. */
uint32_t bg3_cluster_run(const Bg3Vertex *v, const uint16_t *ix, uint32_t inds, int strips, Bg3Cluster *out);
/* The view planes (bg3_planes_from_clip) for bg3_cluster_visible, moved
 * outwards by half a meter, which is more than the whole-number test can be
 * wrong by. */
typedef struct { int32_t n[3], d; uint8_t at[3]; } Bg3ClusterPlane;
void bg3_cluster_planes(const float planes[4][4], Bg3ClusterPlane out[4]);
/* 0: every triangle of the piece is outside one plane. */
static inline int bg3_cluster_visible(const Bg3Cluster *c, const Bg3ClusterPlane p[4])
{
    if (c->always) return 1;
    for (int i = 0; i < 4; ++i)
        if (p[i].n[0] * c->box[p[i].at[0]] + p[i].n[1] * c->box[p[i].at[1]] +
            p[i].n[2] * c->box[p[i].at[2]] + p[i].d < 0) return 0;
    return 1;
}

/* ---- the game's merc draw request -----------------------------------------
 * With PC_PORT, the game's draw-bones calls pc-merc-draw-request (bones.gc),
 * which puts one DMA cnt packet whose VIF1 tag has cmd pc-port (8) into the
 * merc bucket. Its payload, in quadwords:
 *   8  model name (merc-ctrl name, NUL-terminated)
 *   7  lights (*merc-bucket-info* light: 3 directions, 3 colours, ambient)
 *   1  uses-water (u64)
 *   8  matrix slot string: game matrix slot of each matrix, 0xff ends it
 *   N  one per matrix: u32 EE address of its pris-mtx (filled in later by
 *      bones-mtx-calc-execute, so read it when the frame is drawn)
 *   2  flags: enable-mask u64, ignore-alpha-mask u64, effect-count u8,
 *      bit-flags u8, pc-merc-bits (1 = update-verts, 2 = disable-fog,
 *      4 = pc-blerc)
 *  10  blerc weights (only with pc-blerc)
 *   F  fades, u32 per effect, F = (effect-count + 3) / 4
 *   F  merc-effect pointers, u32 per effect
 * The EE addresses are offsets into the game's memory as the port holds it. */
/* ---- tie wind ---------------------------------------------------------------
 * The game's *wind-work* (tie-h.gc), as the port reads it from game memory:
 * the structure starts 4 bytes before the basic pointer. */
typedef struct {
    uint32_t paused, pad[3];
    float wind_array[64][4];
    float wind_normal[4];
    float wind_temp[4];
    float wind_force[64];
    uint32_t wind_time, pad2[3];
} Bg3WindWork;
/* Bends one instance matrix (columns, as Bg3WindInstance) with the game's
 * wind, the way OpenGOAL's Tie3 do_wind_math does. state holds 4 floats per
 * wind index, kept between frames (zero at load). */
void bg3_wind_math(uint16_t wind_idx, float *state, const Bg3WindWork *w, float stiffness,
                   float m[4][4]);

#define BG3_PC_PORT_VIFCMD 8u
typedef struct {
    char name[128];
    float lights[7][4];
    uint32_t uses_water;
    uint32_t num_mats;
    uint8_t slot[128];
    uint32_t mat_addr[128];      /* EE address of each matrix (7 quadwords) */
    uint64_t enable_mask, ignore_alpha_mask;
    uint8_t effect_count, bit_flags;
    float blerc[40];
    uint32_t fade[64];
    uint32_t effect_addr[64];    /* EE address of each merc-effect */
} Bg3MercRequest;
/* Reads one request from its payload (data = address of the first payload
 * quadword, qwc = the packet's quadword count). Returns 0, or a reason. */
const char *bg3_merc_parse(const uint8_t *ee, uint32_t ee_size, uint32_t data, uint32_t qwc,
                           Bg3MercRequest *out);

/* OpenGOAL's C++ blerc (Merc2 blerc_avx) for one effect with mod draws.
 * region holds a copy of the effect's mod region (mod_num_verts vertices
 * from mod_first_vert); every copy of each blerc vertex gets
 * base + sum(target * weights[target index]) as its position, and the
 * direction of the same sum of normals (the shader normalizes it).
 * Vertices without blerc keep their base. weights are the request's. */
void bg3_merc_blerc(const uint8_t *file, const Bg3MercEffect *e, const float weights[40],
                    Bg3MercVertex *region);

/* Merc2 model_mod_draws for one effect: unpacks the vertices the game keeps
 * in its own merc fragments (where texture scroll and ripple change them)
 * from the merc-effect at effect_addr, and writes position, normal and
 * texture coordinates into every copy of each mod vertex the unpack
 * reaches. region is a copy of the effect's mod region. Every read of game
 * memory is checked; returns 0, or a reason and leaves region as it was
 * for the vertices not yet written. */
const char *bg3_merc_update_verts(const uint8_t *file, const Bg3MercModel *m,
                                  const Bg3MercEffect *e, const uint8_t *ee, uint32_t ee_size,
                                  uint32_t effect_addr, Bg3MercVertex *region);

#endif
