/* BG3: per-level background geometry for the New 3DS port.
 *
 * Built offline from OpenGOAL's own level extraction (the .fr3 file its
 * decompiler writes for every level, tfrag3 format version 43 at the pinned
 * jak-project commit). Nothing here is hand-authored: every vertex, strip,
 * texture, visibility node and time-of-day palette comes from the level's
 * own data through that extractor.
 *
 * All integers little-endian. All offsets are from the start of the file.
 * The layout is shared by the host converter and the ARM runtime, so keep
 * it plain C with fixed-size fields.
 */
#ifndef BG3_FORMAT_H
#define BG3_FORMAT_H
#include <stdint.h>

#define BG3_MAGIC 0x00334742u /* "BG3\0" */
#define BG3_VERSION 11u
#define BG3_VERSION_OLDEST 10u /* version 10 files load too: their ties have no tie_lod */
#define BG3_MERC_MAX_BONES 13u /* bone slots one merc batch may use (PICA uniform budget) */
#define BG3_TFRAG3_VERSION 43u
#define BG3_MAX_SEGMENT_VERTS 65535u /* PICA index buffers are 16-bit */
#define BG3_MAX_WIND_TREES 16u /* Bg3WindTree entries native-bg3.inc keeps */
#define BG3_MAX_TREES 160u /* trees native-bg3.inc keeps (version 11: four of each tie category) */

/* tfrag3::TFragmentTreeKind */
enum { BG3_KIND_NORMAL, BG3_KIND_TRANS, BG3_KIND_DIRT, BG3_KIND_ICE,
       BG3_KIND_LOWRES, BG3_KIND_LOWRES_TRANS, BG3_KIND_WATER };
/* tie (instanced scenery), static draws baked to world space by OpenGOAL's
 * TieTree::unpack. Envmap categories keep their base draw; the shiny
 * second draw has its own kinds. */
enum { BG3_KIND_TIE_NORMAL = 16, BG3_KIND_TIE_TRANS, BG3_KIND_TIE_WATER,
       BG3_KIND_TIE_ENVMAP_SECOND };
/* version 6: the shiny second draw of each envmap category, kept apart so
 * it draws right after its first draw as Tie3 does (ENVMAP_SECOND is the
 * normal one). Their segments carry Bg3EnvVertex data. */
enum { BG3_KIND_TIE_ENVMAP_SECOND_TRANS = 21, BG3_KIND_TIE_ENVMAP_SECOND_WATER = 22 };
/* shrub (grass, bushes), placed by OpenGOAL's ShrubTree::unpack. Its vertex
 * colour is the vertex's own base colour times the time-of-day colour. */
enum { BG3_KIND_SHRUB = 20 };

/* Texture formats, laid out exactly as the PICA reads them (8x8 Morton
 * tiles; level 0 then each smaller level, contiguous). The game's own
 * texels are kept (RGBA8, or RGB8 where every texel has the same alpha)
 * unless the level is given a texture size it has to fit (fr3_to_bg3
 * --texture-bytes, set per level by budget.py so that two neighbouring
 * levels fit in memory at once, as the game has them); then the textures
 * that change least are compressed first, and no more than needed.
 *   RGB8    24 bits a texel, the game's own colours, no alpha (version 8)
 *   ETC1    4 bits a texel, no alpha: the sampler returns 1
 *   ETC1A4  8 bits a texel, 4 of them alpha
 *   RGB565  16 bits a texel, no alpha
 * The game's alpha of a sampled texel is sample * alpha_max / 255: for ETC1,
 * RGB565 and RGB8 alpha_max is the one alpha every texel has; for ETC1A4 it is
 * the texture's highest alpha, which the 4 bits are scaled to; RGBA8 holds
 * the alpha itself and has 255. A texture that a merc model uses has 255
 * always (its alpha is stored as it is), so only the ground's drawing needs
 * to know. */
enum { BG3_TEX_RGBA8 = 0, BG3_TEX_ETC1 = 1, BG3_TEX_ETC1A4 = 2, BG3_TEX_RGB565 = 3, BG3_TEX_RGB8 = 4 };
#define BG3_TEX_FORMATS 5u

typedef struct {
    uint32_t magic, version, tfrag3_version, flags;
    char level[32];
    uint32_t num_textures, texture_table;
    uint32_t num_trees, tree_table;
    uint32_t file_size;
    uint32_t num_merc_models, merc_model_table;  /* version 4: characters and objects */
    uint32_t wind_table;    /* version 5: Bg3WindSet, 0 = none */
    uint32_t front_size;    /* version 9: everything but the textures' data ends
                             * here; that data follows, in the table's order */
    uint32_t num_chunks, chunk_table; /* version 10: the file's last table, see below */
    uint32_t blocks;        /* 0 in the file. A loader that put the chunks in
                             * separate blocks of memory sets it to the address
                             * of a Bg3BlockTable, and BG3_AT looks there */
} Bg3Header;

/* Version 10: the file is cut into chunks of about BG3_CHUNK_BYTES, each at a
 * multiple of 128, and no table, vertex list, index list or texture crosses a
 * cut (one that is larger than that has a chunk to itself). So the chunks can
 * go wherever there is room: after a few levels have come and gone the free
 * memory is in pieces, and a 33 MB level finds no single block that large.
 * chunk_table holds num_chunks + 1 offsets, where each chunk starts and then
 * where the last ends, which is chunk_table itself; it is the end of the file
 * and only the loader needs it. */
#define BG3_CHUNK_BYTES (512u << 10)
#define BG3_MAX_CHUNKS 1024u
typedef struct { uint32_t start, size, addr; } Bg3Block; /* memory, never in the file */
typedef struct { uint32_t num; Bg3Block b[]; } Bg3BlockTable; /* by start, the first with the header */

typedef struct {
    uint16_t w, h;          /* level 0 size, powers of two, 8..1024 */
    uint8_t fmt, levels;    /* levels = mip levels after level 0 */
    uint8_t has_alpha;
    uint8_t alpha_max;      /* version 7: see the formats above */
    uint32_t data, size;    /* whole chain */
    uint32_t combo_id;      /* OpenGOAL's texture id, for logs */
} Bg3Texture;

/* Static vertex, 16 bytes. Position in meters (game units / 4096).
 * Texture coordinates are s16; multiply by 2^-st_shift of the tree (tfrag:
 * its exact packed values, shift 10). */
typedef struct {
    float x, y, z;
    int16_t s, t;
} Bg3Vertex;

/* Up to 65535 vertices drawn with 16-bit indices. color_index has one entry
 * per vertex: the time-of-day palette entry the vertex takes its colour from. */
typedef struct {
    uint32_t num_verts, verts;        /* Bg3Vertex[num_verts] */
    uint32_t color_index;             /* uint16_t[num_verts] */
    uint32_t num_indices, indices;    /* uint16_t, a triangle list or strips (Bg3Tree.strips) */
    uint32_t base_rgb;                /* shrub only: uint8_t[4][num_verts]; else 0 */
    uint32_t envmap;                  /* tie envmap second draws: Bg3EnvVertex[num_verts]; else 0 */
} Bg3Segment;

/* Per vertex of a tie envmap second draw (version 6), from tfrag3's
 * PreloadedVertex: the normal's three signed 10-bit fields as OpenGOAL
 * packs them (Tie3 reads them as GL_INT_2_10_10_10_REV, normalized: n/511;
 * -512 is stored as -511, the same value after the clamp), and the
 * prototype's envmap tint (normalized bytes). Normals are in world space. */
typedef struct {
    int16_t n[4];           /* n[3] = 0 */
    uint8_t tint[4];
} Bg3EnvVertex;             /* 12 bytes */

/* One draw: one texture and one draw mode, in one segment. Its triangles
 * are split into visibility groups, each a contiguous run of indices. */
typedef struct {
    uint32_t mode;          /* OpenGOAL DrawMode bits, unchanged */
    int32_t tex;            /* level texture index; <0 = animated slot */
    uint32_t segment;
    uint32_t first_index, num_indices;   /* within the segment */
    uint32_t first_group, num_groups;    /* into the tree's group table */
} Bg3Draw;

typedef struct {
    uint32_t num_inds;      /* indices: of a list a multiple of 3, of strips even */
    uint16_t vis_idx;       /* index into nodes; 0xffff = always visible */
    uint16_t inst;          /* version 11, in a tree with tie_lod: the tie instance (into its
                             * instances) these triangles belong to; 0xffff = none. Else 0 */
} Bg3Group;

/* tfrag3::VisNode. Sphere in game units, as the game's planes use. */
typedef struct {
    float sphere[4];
    uint16_t child_id, my_id;
    uint8_t num_kids, flags;
    uint16_t pad;
} Bg3Node;

typedef struct {
    uint8_t kind, geo;      /* tfrag geo: 0 = level1, 1 = level0, 2 = base; tie geo 0..3 */
    uint8_t strips;         /* version 10: 0 = the indices are triangle lists, 1 = strips,
                             * where any groups that follow one another in a draw go in
                             * one strip (what lies between them has no area) */
    uint8_t pad;
    uint32_t num_segments, segments;
    uint32_t num_draws, draws;
    uint32_t num_groups, groups;
    uint32_t num_nodes, nodes;
    uint16_t first_leaf, last_leaf, first_root, num_roots;
    uint32_t only_children;
    uint32_t tod_colors, tod;          /* tfrag3::PackedTimeOfDay bytes */
    uint32_t tod_size;
    uint32_t num_tris;
    uint32_t st_shift;      /* texture coordinate scale 2^-st_shift */
    uint32_t tie_lod;       /* version 11: Bg3TieLod of a tie tree made with all four of its
                             * prototypes' models; 0 = none (then only geo 0, drawn everywhere) */
} Bg3Tree;

/* ---- tie levels of detail, version 11 ------------------------------------
 * On the PS2 every tie instance is drawn with one of its prototype's four
 * models, picked each frame by the game's draw-inline-array-instance-tie;
 * OpenGOAL's PC version draws model 0 everywhere. A level made from a .fr3
 * with its .tlod (tools/bg3/tie-lod.patch) keeps all four, one tree each
 * (Bg3Tree.geo 0..3, the same nodes), with each group naming its instance;
 * bg3_tie_geom is the game's choice. The trees of one tie tree, all four
 * models and every category, share one Bg3TieLod. */
typedef struct {
    float sphere[4];        /* the instance's bounding sphere, game units, world */
    uint16_t vis_id;        /* the instance's own id */
    uint16_t proto;         /* into protos */
    uint16_t parent;        /* the node in the tree's nodes it hangs from; 0xffff = none */
    uint16_t pad;
} Bg3TieInstance;           /* 24 bytes */

typedef struct {
    uint32_t flags;         /* the prototype's flags: 1 = not drawn, 2 = shiny (drawn with generic) */
    float dists[4];         /* near-plane, near-stiff, mid-plane, far-plane, game units */
    float envmap_rfade, envmap_fade_far;
} Bg3TieProto;              /* 28 bytes */

typedef struct {
    uint32_t num_instances, instances;   /* Bg3TieInstance */
    uint32_t num_protos, protos;         /* Bg3TieProto */
} Bg3TieLod;

/* ---- merc (characters and objects), version 4; mod draws version 6 ------
 * From the level's tfrag3::MercModelGroup, which OpenGOAL's extractor builds
 * from the level's own art groups. The game picks the model by name and
 * sends its bone matrices each frame (pc-merc-draw-request in bones.gc);
 * the port skins on the GPU with those matrices.
 *
 * A model's triangles are split into batches that use at most
 * BG3_MERC_MAX_BONES distinct bone slots, so one batch's matrices fit in
 * the vertex shader's uniforms. Vertices are copied per batch, and a
 * vertex's bone numbers are positions in its batch's slot list. */
typedef struct {
    float x, y, z;          /* bind pose, game units */
    int16_t s, t;           /* texture coordinates * 2^st_shift of the model */
    uint8_t rgba[4];        /* vertex colour */
    int8_t n[4];            /* normal * 127, n[3] = 0 */
    uint8_t w[4];           /* weights * 255, summing to 255; w[3] = 0 */
    uint8_t bone[4];        /* batch slot numbers; a zero weight takes slot 0 */
} Bg3MercVertex;            /* 32 bytes */

typedef struct {
    uint32_t first_index, num_indices;    /* u16 triangle list in the model */
    uint8_t num_bones, pad[3];
    uint8_t bone[BG3_MERC_MAX_BONES];     /* game matrix slot of each batch slot */
    uint8_t pad2[3];
} Bg3MercBatch;             /* 28 bytes */

typedef struct {
    uint32_t mode;          /* OpenGOAL DrawMode bits */
    int32_t tex;            /* level texture index; <0 = animated slot */
    uint8_t eye_id, pad[3]; /* 0xff = not eyes */
    uint32_t first_batch, num_batches;
} Bg3MercDraw;              /* 20 bytes */

/* An effect's draws are its all_draws, then (version 6, with has_mod_draw)
 * OpenGOAL's fixed draws and mod draws, consecutive in the model's draws.
 * Merc2 draws all_draws unless the game asks for vertex updates; with
 * blerc it draws the fixed draws from the model's vertices and the mod
 * draws from the effect's modifiable vertices with blerc applied.
 *
 * Mod draws' batches index the model's vertices from mod_first_vert: the
 * region [mod_first_vert, mod_first_vert + mod_num_verts) holds the copies
 * of OpenGOAL's num_mod_vertices modifiable vertices (one per batch that
 * uses it). Copies of mod vertex i are region entries
 * mod_copy_list[mod_copy_first[i] .. mod_copy_first[i + 1]).
 * blerc_int / blerc_float are OpenGOAL's Blerc streams unchanged: per
 * blerc vertex, ints [target index..., 0xffffffff, mod vertex] and floats
 * [base, target...], each float entry 8 floats {x, y, z, 0, nx, ny, nz, 0}.
 * The vertex is base + sum(target * weight[target index]). */
typedef struct {
    uint32_t first_draw, num_draws;
    uint32_t envmap_mode;   /* DrawMode of the shiny second pass */
    int32_t envmap_tex;
    uint8_t has_envmap, has_mod_draw, pad[2];
    uint32_t num_fix_draws, num_mod_draws;
    uint32_t mod_first_vert, mod_num_verts;
    uint32_t num_mod_vertices;
    uint32_t mod_copy_first;    /* uint32_t[num_mod_vertices + 1] */
    uint32_t mod_copy_list;     /* uint16_t[mod_num_verts] */
    uint32_t blerc_int, num_blerc_int;      /* uint32_t */
    uint32_t blerc_float, num_blerc_float;  /* float[8] each, 16-aligned */
    /* update-verts (texture scroll, ripple): OpenGOAL's map from the game's
     * own merc fragments to the mod vertices (Merc2 model_mod_draws). Only
     * fragments with frag_mask set are unpacked; lump4 gives each mod
     * vertex's position among the unpacked vertices. */
    uint32_t num_frag_mask, frag_mask;      /* uint8_t */
    uint32_t expect_vidx_end;
    uint32_t lump4;                         /* uint16_t[num_mod_vertices] */
} Bg3MercEffect;            /* 80 bytes */

typedef struct {
    char name[64];          /* the art group's merc-ctrl name, as the game sends it */
    uint32_t num_effects, effects;
    uint32_t num_draws, draws;
    uint32_t num_batches, batches;
    uint32_t num_verts, verts;            /* Bg3MercVertex */
    uint32_t num_indices, indices;        /* uint16_t */
    uint32_t max_bones;                   /* highest game matrix slot + 1 */
    uint32_t num_tris;
    uint32_t st_shift;                    /* texture coordinates scale 2^-st_shift */
    /* version 6: the merc-ctrl header values Merc2 unpacks the game's own
     * vertices with (update-verts) */
    float xyz_scale;
    uint32_t st_vif_add;
    float st_magic;
} Bg3MercModel;             /* 128 bytes */

/* ---- tie wind (swaying scenery), version 5 ------------------------------
 * The tie instances that sway in the wind (tfrag3 TieTree's instanced wind
 * draws). Vertices are in the prototype's own space (meters); each instance
 * places them with its own matrix, which the game's wind (*wind-work*)
 * bends every frame the way OpenGOAL's Tie3 do_wind_math does. Colours
 * come from the tree's time-of-day palette, as for static tie. */
typedef struct {
    float m[4][4];          /* columns: x, y, z axes and translation (meters) */
    uint16_t wind_idx, pad;
    float stiffness;
} Bg3WindInstance;          /* 72 bytes */

typedef struct {
    uint32_t instance;      /* index into the tree's instances */
    uint16_t vis_idx, pad;  /* node in the tree's nodes; 0xffff = always */
    uint32_t first_index, num_indices;   /* u16 triangle list in the tree */
} Bg3WindGroup;             /* 16 bytes */

typedef struct {
    uint32_t mode;
    int32_t tex;
    uint32_t first_group, num_groups;
} Bg3WindDraw;              /* 16 bytes */

typedef struct {
    uint32_t num_verts, verts;           /* Bg3Vertex, meters, prototype space */
    uint32_t color_index;                /* uint16_t[num_verts] */
    uint32_t num_indices, indices;       /* uint16_t */
    uint32_t num_draws, draws;
    uint32_t num_groups, groups;
    uint32_t num_instances, instances;
    uint32_t num_nodes, nodes;           /* Bg3Node, for vis_idx */
    uint32_t tod_colors, tod, tod_size;  /* tfrag3::PackedTimeOfDay bytes */
    uint32_t st_shift, num_tris;
} Bg3WindTree;              /* 72 bytes */

typedef struct {
    uint32_t num_trees, trees;           /* Bg3WindTree */
} Bg3WindSet;

#endif
