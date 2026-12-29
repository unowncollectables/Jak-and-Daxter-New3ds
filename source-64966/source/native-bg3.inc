/* 64966 general ground renderer (JAK_BG3).
 *
 * Draws a level's tfrag ground from sdmc:/jak3ds/bg3/<level>.bg3, built
 * from OpenGOAL's own extraction of that level (tools/bg3). One code path
 * for every level. Per frame it follows the game:
 *  - the game's tfrag detail rule (*tfrag-work* frag-dists) picks base,
 *    level0 or level1 geometry per visibility node;
 *  - the level's mood itimes blend the tfrag time-of-day palettes;
 *  - the view the port draws with culls the visibility nodes.
 * Lowres tfrag trees draw with the normal and trans trees, as OpenGOAL's
 * jak 1 buckets draw them. Placed scenery (tie) and grass and bushes
 * (shrub) are drawn from their world-space static draws at full detail, as
 * OpenGOAL's Tie3 draws tie with the PC game's default lod-force-tie of 0.
 * Swaying tie instances bend with the game's own wind each frame
 * (bg3_draw_wind). The shiny second draw of envmapped tie comes with
 * JAK_BG3_ENVMAP. Counted in the log: animated-slot textures, which jak 1
 * has none of. Included from main.c before sceneRenderNative.
 */
#if JAK_BG3
#include "bg3_runtime.h"
#include "bg3_ground_shbin.h"
#if JAK_BG3_ENVMAP
#include "bg3_etie_shbin.h"
#endif

#ifndef JAK_BG3_LOWRES
#define JAK_BG3_LOWRES 0
#endif
/* The ground's triangle runs cut into pieces, and pieces wholly outside the
 * view not sent (JAK_BG3_FAST). The game's own node test stays in front of
 * it. Grass and bushes have no nodes in the game's data, so without this all
 * of a level's are sent every frame. Also here: trees with the same nodes
 * share one test of them, only nodes that some triangle names are tested,
 * and when the light changes, vertices get their new colours when a piece
 * that uses them is drawn. The picture is the same: tools/speed/ground_check.sh. */
#ifndef JAK_BG3_FAST
#define JAK_BG3_FAST 0
#endif
#if defined(JAK_BG3_LAMPS) && JAK_BG3_LAMPS
enum { BG3_COLOR_BLOCK = 64 };
#else
enum { BG3_COLOR_BLOCK = 256 };
#endif
enum { BG3_TEX_VIEWS = 4 }; /* BG3_MAX_TREES: bg3_format.h */

typedef struct {
    const Bg3Tree *t;
    u8 **seg_colors;        /* per segment: num_verts RGBA, PS2 scale */
    u8 *pal;                /* tod_colors RGBA, blended this frame */
    u8 *pal_drawn;          /* what seg_colors currently hold */
    bool colors_valid;
    int32_t itimes[4][4];   /* the time weights pal was blended with */
    float tris_per_index;   /* for the count in the log: strips take no fixed number */
    int lod_owner;          /* tree whose nodes and choices this one uses */
    bool drawable;
    u8 *inst_choice;        /* an owner with tie_lod: each instance's model this frame */
#if JAK_BG3_FAST
    u32 node_first, node_end;   /* the nodes that triangles name */
    Bg3Cluster *cluster;        /* the pieces, in the groups' order */
    u16 *cluster_count;         /* per group */
    u32 clusters, cluster_room;
    u32 cut_draws;              /* pieces are made up to this draw */
    u8 **old_colors;            /* per segment, each BG3_COLOR_BLOCK vertices: 1 = not pal's colours yet */
#endif
#if defined(JAK_BG3_LAMPS) && JAK_BG3_LAMPS
    Bg3TodParts parts;          /* which palettes each colour has something in */
    u8 *parts_mask;
    u8 **block_parts;           /* and each BG3_COLOR_BLOCK vertices of a segment */
#endif
} Bg3TreeRt;

typedef struct {
    u8 *file;               /* the block with the header; BG3_AT finds the rest through blocks */
    Bg3BlockTable *blocks;  /* the file's first size bytes; what follows is in VRAM */
    size_t size;
    u8 **vram;              /* textures vram_first.. of the table, one block each */
    u32 vram_first, num_vram;
    char name[32];
    C3D_Tex *tex;           /* num_textures * BG3_TEX_VIEWS */
    Bg3TreeRt tree[BG3_MAX_TREES];
    u32 num_trees;
    u8 *vis, *choice;       /* per node, sized for the largest tree */
    u32 max_nodes;
    bool loaded;
    /* tie wind trees (swaying scenery) */
    struct {
        const Bg3WindTree *t;
        u8 *colors, *pal, *pal_drawn;
        bool colors_valid;
        int32_t itimes[4][4];
#if defined(JAK_BG3_LAMPS) && JAK_BG3_LAMPS
        Bg3TodParts parts;
        u8 *parts_mask, *block_parts;
#endif
        float *state;        /* 4 floats per wind index */
        u32 num_state;
    } wind[16];
    u32 num_wind;
    u32 wind_instances_drawn;
    /* stats since the last report */
    u32 frames, tris, calls, skipped_anim;
#if JAK_BG3_FAST
    u32 cut_tree;           /* the tree whose pieces are being made, three times round */
    bool cut_failed;        /* no memory for more: the rest is sent whole */
    bool cut_logged;
    u32 pieces, pieces_out, tris_out;
#endif
#if !JAK_BG3_LOWRES
    u32 skipped_lowres;
#endif
    u32 skipped_envmap;
    u32 tie_models[5];      /* tie instances per model, and hidden (tie_lod) */
    bool tie_view_logged;
#if JAK_BG3_ENVMAP
    u32 envmap_trees;
#endif
} Bg3Level;

static Bg3Level bg3_level;
/* Geyser Rock's own textures stay where the hand-built scene put them, unless
 * it is drawn the general way (JAK_BG3_TRAINING). */
#if defined(JAK_BG3_TRAINING) && JAK_BG3_TRAINING
#define BG3_HAND_BUILT(name) 0
#else
#define BG3_HAND_BUILT(name) (!strcmp((name), "training"))
#endif
#ifndef JAK_BG3_BOTH
#define JAK_BG3_BOTH 0
#endif
#if JAK_BG3_BOTH
#if !JAK_BG3_LEVELS
#error JAK_BG3_BOTH needs JAK_BG3_LEVELS
#endif
/* The game holds two levels and draws both; this is the one Jak is not
 * in. It is loaded after his, and only while it leaves the room below. */
static Bg3Level bg3_second;
enum { BG3_SECOND_RESERVE = 6 << 20 };
#define BG3_GROUND_LEVELS &bg3_level, &bg3_second
#define BG3_IS_GROUND(L) ((L) == &bg3_level || (L) == &bg3_second)
#else
#define BG3_GROUND_LEVELS &bg3_level
#define BG3_IS_GROUND(L) ((L) == &bg3_level)
#endif
static shaderProgram_s bg3_program;
static DVLB_s *bg3_dvlb;
static int bg3_u_proj = -1, bg3_u_view, bg3_u_tex, bg3_u_clr;
#if JAK_FOG
static int bg3_u_fog_row = -1, bg3_u_fog_clamp = -1;
#endif
static bool bg3_ready;
#if JAK_BG3_ENVMAP
/* Tie3's envmap second draw (bg3_etie.v.pica). */
static shaderProgram_s bg3_etie_program;
static DVLB_s *bg3_etie_dvlb;
static int bg3_etie_u_proj = -1, bg3_etie_u_view, bg3_etie_u_cam, bg3_etie_u_camn, bg3_etie_u_env;
static bool bg3_etie_ready;
#endif

static void bg3_gfx_init(void)
{
    bg3_dvlb = DVLB_ParseFile((u32 *)bg3_ground_shbin, bg3_ground_shbin_size);
    if (!bg3_dvlb) return;
    shaderProgramInit(&bg3_program);
    shaderProgramSetVsh(&bg3_program, &bg3_dvlb->DVLE[0]);
    shaderInstance_s *vs = bg3_program.vertexShader;
    if (!vs) return;
    bg3_u_proj = shaderInstanceGetUniformLocation(vs, "projection");
    bg3_u_view = shaderInstanceGetUniformLocation(vs, "modelView");
    bg3_u_tex = shaderInstanceGetUniformLocation(vs, "texScale");
    bg3_u_clr = shaderInstanceGetUniformLocation(vs, "clrScale");
#if JAK_FOG
    bg3_u_fog_row = shaderInstanceGetUniformLocation(vs, "fogRow");
    bg3_u_fog_clamp = shaderInstanceGetUniformLocation(vs, "fogClamp");
#endif
    bg3_ready = bg3_u_proj >= 0 && bg3_u_view >= 0 && bg3_u_tex >= 0 && bg3_u_clr >= 0;
#if JAK_BG3_ENVMAP
    bg3_etie_dvlb = DVLB_ParseFile((u32 *)bg3_etie_shbin, bg3_etie_shbin_size);
    if (bg3_etie_dvlb) {
        shaderProgramInit(&bg3_etie_program);
        shaderProgramSetVsh(&bg3_etie_program, &bg3_etie_dvlb->DVLE[0]);
        shaderInstance_s *es = bg3_etie_program.vertexShader;
        if (es) {
            bg3_etie_u_proj = shaderInstanceGetUniformLocation(es, "projection");
            bg3_etie_u_view = shaderInstanceGetUniformLocation(es, "modelView");
            bg3_etie_u_cam = shaderInstanceGetUniformLocation(es, "cam");
            bg3_etie_u_camn = shaderInstanceGetUniformLocation(es, "camn");
            bg3_etie_u_env = shaderInstanceGetUniformLocation(es, "envColor");
            bg3_etie_ready = bg3_etie_u_proj >= 0 && bg3_etie_u_view >= 0 && bg3_etie_u_cam >= 0 &&
                             bg3_etie_u_camn >= 0 && bg3_etie_u_env >= 0;
        }
    }
    gk_logf("BG3 shader ready=%u envmap=%u", (unsigned)bg3_ready, (unsigned)bg3_etie_ready);
#else
    gk_logf("BG3 shader ready=%u", (unsigned)bg3_ready);
#endif
}

/* Part of a level's textures in VRAM (with JAK_BG3_BOTH), so that two levels'
 * files need less linear memory together. The file has the textures' data
 * last, so whole textures from its end go there while VRAM has more than
 * BG3_VRAM_KEEP free, which stays for the sea's texture and the heat haze's
 * copy of the picture. The texels are the same; only where they lie differs.
 * Geyser Rock has its own use of VRAM (astra64953.inc), which it gives back
 * when it unloads. */
#ifndef JAK_BG3_VRAM
#define JAK_BG3_VRAM JAK_BG3_BOTH
#endif
enum { BG3_VRAM_KEEP = 1280 << 10 };
static void bg3_vram_free(u8 **block, u32 n)
{
    for (u32 i = 0; block && i < n; ++i) if (block[i]) vramFree(block[i]);
    free(block);
}
typedef struct {
    size_t size, keep;      /* the file; how much of it stays in linear memory */
    u8 **vram;
    u32 vram_first, num_vram;
    /* The file's chunks, each to a block of linear memory of its own, so that
     * a level needs as much free memory as it is large and not one free block
     * that large (BG3_CHUNK_BYTES). A chunk that keep falls in is two blocks. */
    Bg3BlockTable *kept, *tail; /* tail: on its way to VRAM */
} Bg3Plan;
static void bg3_blocks_free(Bg3BlockTable *t)
{
    for (u32 i = 0; t && i < t->num; ++i) if (t->b[i].addr) linearFree((void *)t->b[i].addr);
    free(t);
}
static void bg3_plan_drop(Bg3Plan *p)
{
    bg3_vram_free(p->vram, p->num_vram);
    bg3_blocks_free(p->kept);
    bg3_blocks_free(p->tail);
    memset(p, 0, sizeof *p);
}
static bool bg3_block_alloc(Bg3Block *b)
{
    b->addr = (u32)linearMemAlign(b->size, 128);
    return b->addr != 0;
}
static bool bg3_block_read(const Bg3Block *b, FILE *f)
{
    return !fseek(f, (long)b->start, SEEK_SET) && fread((void *)b->addr, 1, b->size, f) == b->size;
}
static bool bg3_blocks_alloc(Bg3BlockTable *t)
{
    for (u32 i = 0; i < t->num; ++i) if (!t->b[i].addr && !bg3_block_alloc(t->b + i)) return false;
    return true;
}
/* the blocks from the first on that have memory */
static bool bg3_blocks_read(const Bg3BlockTable *t, u32 first, FILE *f)
{
    for (u32 i = first; i < t->num && t->b[i].addr; ++i) if (!bg3_block_read(t->b + i, f)) return false;
    return true;
}
/* What goes where; nothing is allocated yet but the VRAM. Returns why not. */
static const char *bg3_plan(FILE *f, size_t n, bool use, Bg3Plan *p)
{
    memset(p, 0, sizeof *p);
    p->size = n;
    Bg3Header h;
    if (fseek(f, 0, SEEK_SET) || fread(&h, 1, sizeof h, f) != sizeof h || h.magic != BG3_MAGIC) return "bad magic";
    if (h.version < BG3_VERSION_OLDEST || h.version > BG3_VERSION) return "unsupported version";
    if (h.file_size != n || !h.num_chunks || h.num_chunks > BG3_MAX_CHUNKS) return "size mismatch";
    u32 *start = malloc((h.num_chunks + 1u) * sizeof *start);
    p->kept = calloc(1, sizeof *p->kept + (h.num_chunks + 1u) * sizeof *p->kept->b);
    p->tail = calloc(1, sizeof *p->tail + (h.num_chunks + 1u) * sizeof *p->tail->b);
    const char *why = !start || !p->kept || !p->tail ? "no heap" :
                      fseek(f, (long)h.chunk_table, SEEK_SET) ||
                              fread(start, sizeof *start, h.num_chunks + 1u, f) != h.num_chunks + 1u
                          ? "chunk table" : bg3_check_chunks(&h, start);
    if (why) { free(start); bg3_plan_drop(p); return why; }
    p->keep = h.chunk_table;
#if JAK_BG3_VRAM
    if (use && h.front_size <= n && h.num_textures && h.num_textures <= 4096u &&
        (u64)h.texture_table + (u64)h.num_textures * sizeof(Bg3Texture) <= h.front_size) {
        Bg3Texture *t = malloc(h.num_textures * sizeof *t);
        u8 **block = calloc(h.num_textures, sizeof *block);
        u32 first = h.num_textures;
        if (t && block && !fseek(f, (long)h.texture_table, SEEK_SET) &&
            fread(t, sizeof *t, h.num_textures, f) == h.num_textures) {
            size_t end = h.chunk_table;
            const char *stop = NULL;
            while (first) {
                const Bg3Texture *q = t + first - 1u;
                if (q->data < h.front_size || q->data % 128u || !q->size || (u64)q->data + q->size > end) {
                    stop = "layout";
                    break;
                }
                if (vramSpaceFree() < q->size + BG3_VRAM_KEEP) { stop = "vram_free"; break; }
                u8 *v = vramAlloc(q->size);
                if (!v) { stop = "vram_alloc"; break; }
                block[--first] = v;
                end = q->data;
            }
            /* the rest stays in linear memory and is drawn from there */
            if (stop)
                gk_logf("BG3 %.*s: %lu of %lu textures stay in linear memory (%s, vram_free=%lu)",
                        (int)sizeof h.level, h.level, (unsigned long)first, (unsigned long)h.num_textures, stop,
                        (unsigned long)vramSpaceFree());
            if (first < h.num_textures) {
                p->keep = end;
                p->vram_first = first;
                p->num_vram = h.num_textures - first;
                memmove(block, block + first, p->num_vram * sizeof *block);
                p->vram = block;
                block = NULL;
            }
        }
        free(t);
        free(block);
    }
#else
    (void)use;
#endif
    for (u32 i = 0; i < h.num_chunks; ++i) {
        const u32 cut = p->keep <= start[i] ? start[i] : p->keep >= start[i + 1] ? start[i + 1] : (u32)p->keep;
        if (cut > start[i]) p->kept->b[p->kept->num++] = (Bg3Block){start[i], cut - start[i], 0};
        if (cut < start[i + 1]) p->tail->b[p->tail->num++] = (Bg3Block){cut, start[i + 1] - cut, 0};
    }
    p->size = h.chunk_table; /* the chunk table itself has served */
    free(start);
    return NULL;
}
/* The textures in one block of the part that is not kept, each to its place in
 * VRAM. Returns how many. Not during a frame. */
static u32 bg3_vram_fill(const Bg3Level *L, const Bg3Plan *p, const Bg3Block *b)
{
    const Bg3Texture *t = bg3_textures(L->file) + p->vram_first;
    u32 done = 0;
    GSPGPU_FlushDataCache((void *)b->addr, b->size);
    for (u32 i = 0; i < p->num_vram; ++i)
        if (t[i].data >= b->start && t[i].data - b->start < b->size && t[i].size <= b->size - (t[i].data - b->start)) {
            C3D_SyncTextureCopy((u32 *)(b->addr + (t[i].data - b->start)), 0, (u32 *)(void *)p->vram[i], 0, t[i].size, 8);
            ++done;
        }
    return done;
}

#if defined(JAK_BG3_LAMPS) && JAK_BG3_LAMPS
/* The palettes that each block of vertices has something in. */
static u8 *bg3_block_parts(const u8 *mask, const u16 *color, u32 verts)
{
    u8 *b = calloc(verts / BG3_COLOR_BLOCK + 1u, 1);
    for (u32 v = 0; b && v < verts; ++v) b[v / BG3_COLOR_BLOCK] |= mask[color[v]];
    return b;
}
#endif
static void bg3_unload_level(Bg3Level *L)
{
    for (u32 i = 0; i < L->num_trees; ++i) {
        Bg3TreeRt *r = &L->tree[i];
        if (r->seg_colors) {
            for (u32 s = 0; s < r->t->num_segments; ++s) linearFree(r->seg_colors[s]);
            free(r->seg_colors);
        }
        free(r->pal);
        free(r->pal_drawn);
        free(r->inst_choice);
#if JAK_BG3_FAST
        free(r->cluster);
        free(r->cluster_count);
        for (u32 s = 0; r->old_colors && s < r->t->num_segments; ++s) free(r->old_colors[s]);
        free(r->old_colors);
#endif
#if defined(JAK_BG3_LAMPS) && JAK_BG3_LAMPS
        free(r->parts_mask);
        for (u32 s = 0; r->block_parts && s < r->t->num_segments; ++s) free(r->block_parts[s]);
        free(r->block_parts);
#endif
    }
    for (u32 i = 0; i < L->num_wind; ++i) {
        if (L->wind[i].colors) linearFree(L->wind[i].colors);
        free(L->wind[i].pal);
        free(L->wind[i].pal_drawn);
        free(L->wind[i].state);
#if defined(JAK_BG3_LAMPS) && JAK_BG3_LAMPS
        free(L->wind[i].parts_mask);
        free(L->wind[i].block_parts);
#endif
    }
    free(L->tex);
    free(L->vis);
    free(L->choice);
    bg3_blocks_free(L->blocks);
    bg3_vram_free(L->vram, L->num_vram);
    memset(L, 0, sizeof *L);
}

/* A C3D_Tex over texture data that lives inside the loaded file. The file
 * owns the memory, so these are never passed to C3D_TexDelete. */
static void bg3_tex_view(C3D_Tex *t, const Bg3Texture *bt, u8 *data, u32 view)
{
    memset(t, 0, sizeof *t);
    t->data = data;
    static const u8 fmt[BG3_TEX_FORMATS] = {GPU_RGBA8, GPU_ETC1, GPU_ETC1A4, GPU_RGB565, GPU_RGB8};
    t->fmt = fmt[bt->fmt];
    t->size = (size_t)bt->w * bt->h * bg3_tex_bits(bt->fmt) / 8u;
    t->width = bt->w;
    t->height = bt->h;
    t->param = GPU_TEXTURE_MODE(GPU_TEX_2D);
    t->maxLevel = bt->levels;
    t->minLevel = 0;
    C3D_TexSetFilter(t, GPU_LINEAR, GPU_NEAREST);
    if (bt->levels) C3D_TexSetFilterMipmap(t, GPU_LINEAR);
    C3D_TexSetWrap(t, (view & 1u) ? GPU_CLAMP_TO_EDGE : GPU_REPEAT,
                      (view & 2u) ? GPU_CLAMP_TO_EDGE : GPU_REPEAT);
}

static bool bg3_same_nodes(const u8 *f, const Bg3Tree *a, const Bg3Tree *b)
{
    if (a->num_nodes != b->num_nodes) return false;
    return !memcmp(BG3_AT(f, u8, a->nodes), BG3_AT(f, u8, b->nodes), (size_t)a->num_nodes * sizeof(Bg3Node));
}

#if JAK_BG3_BOTH
static bool bg3_keep; /* a change between levels that draw from BG3 files:
                         bg3_load and bg3_second_update sort them out */
static void bg3_unload(void)
{
    if (bg3_keep) return;
    bg3_unload_level(&bg3_level);
    bg3_unload_level(&bg3_second);
}
#else
static void bg3_unload(void) { bg3_unload_level(&bg3_level); }
#endif

/* The app heap beside the linear figure: the split between the two is
 * fixed at boot (main.c's __wrap___system_allocateHeaps), so a run that
 * shows linear memory short and the heap with room tells how far the
 * split could move. */
static void bg3_log_heaps(const char *what)
{
    extern u32 __ctru_heap_size;
    const struct mallinfo mi = mallinfo();
#if defined(JAK_ARENA_HEAP) && JAK_ARENA_HEAP
    /* malloc's own figures count the game's memory between its two spans
     * once it is in the second, so the spans' are used; the game's block is
     * counted in, as the lines of the other builds have it. */
    const unsigned long block = GK_EE_SIZE - (GK_ARENA_HOLE_END - GK_ARENA_HOLE_OFF);
    gk_logf("BG3 memory %s: linear_free=%lu heap=%lu arena=%lu in_use=%lu free_in_arena=%lu never_used=%lu span=%d",
            what, (unsigned long)linearSpaceFree(), (unsigned long)__ctru_heap_size,
            block + (unsigned long)gk_spans_used(&c_heap_spans), block + (unsigned long)(mi.uordblks - c_heap_spans.gap),
            (unsigned long)mi.fordblks, (unsigned long)gk_spans_untouched(&c_heap_spans), c_heap_spans.span);
#else
    gk_logf("BG3 memory %s: linear_free=%lu heap=%lu arena=%lu in_use=%lu free_in_arena=%lu never_used=%lu",
            what, (unsigned long)linearSpaceFree(), (unsigned long)__ctru_heap_size,
            (unsigned long)mi.arena, (unsigned long)mi.uordblks, (unsigned long)mi.fordblks,
            (unsigned long)(__ctru_heap_size > mi.arena ? __ctru_heap_size - mi.arena : 0u));
#endif
}

#ifndef JAK_BG3_PREFETCH
#define JAK_BG3_PREFETCH 0
#endif
#if JAK_BG3_PREFETCH
/* Stand-in #3, the freeze at level entry: the next level's BG3 file is
 * read on the second core (the loader probe's grant) while the game is
 * still loading that level's DGO, so the frame the level turns active
 * only wraps what is already in memory. One file at a time; it starts
 * only when the file plus the usual 12 MiB reserve fits beside the level
 * still on screen, so it never takes memory the game would need; without
 * room, or with no second core, the level loads as before.
 * With JAK_BG3_BOTH a file that does not fit beside the level on screen is
 * read as far as it does (part = how many of its blocks): when the levels
 * change, only the rest is left to read while the picture waits. */
static struct {
    char name[32];
    Bg3Plan plan;       /* with its blocks, the kept ones and those on their way to VRAM */
    u32 part;           /* 0: all of it */
    volatile int state; /* 0 idle, 1 reading, 2 read, 3 failed */
    Thread thread;
    u32 started, adopted, no_room, failed;
} bg3_pf;

static void bg3_pf_worker(void *arg)
{
    (void)arg;
    char path[96];
    snprintf(path, sizeof path, "sdmc:/jak3ds/bg3/%s.bg3", bg3_pf.name);
    FILE *f = fopen(path, "rb");
    bool ok = f && bg3_blocks_read(bg3_pf.plan.kept, 0, f) && bg3_blocks_read(bg3_pf.plan.tail, 0, f);
    if (f) fclose(f);
    __atomic_store_n(&bg3_pf.state, ok ? 2 : 3, __ATOMIC_RELEASE);
}

static void bg3_pf_drop(void)
{
    if (bg3_pf.thread) {
        threadJoin(bg3_pf.thread, U64_MAX);
        threadFree(bg3_pf.thread);
        bg3_pf.thread = NULL;
    }
    bg3_plan_drop(&bg3_pf.plan);
    bg3_pf.part = 0;
    bg3_pf.state = 0;
    bg3_pf.name[0] = 0;
}

/* Start reading level's file, if it is not the one on screen or already
 * being read, and there is room and a second core. */
static void bg3_prefetch(const char *level, int core)
{
    if (!bg3_ready || core < 0) return;
    if (bg3_level.loaded && !strcmp(bg3_level.name, level)) return;
#if JAK_BG3_BOTH
    if (bg3_second.loaded && !strcmp(bg3_second.name, level)) return;
    const u32 reserve = BG3_SECOND_RESERVE;
#else
    const u32 reserve = 12u << 20;
#endif
    if (bg3_pf.state && !strcmp(bg3_pf.name, level)) return;
    if (bg3_pf.state == 1) return; /* finish the read in flight first */
    bg3_pf_drop();
    char path[96];
    snprintf(path, sizeof path, "sdmc:/jak3ds/bg3/%s.bg3", level);
    FILE *f = fopen(path, "rb");
    if (!f) return;
    long n = -1;
    if (!fseek(f, 0, SEEK_END)) n = ftell(f);
    if (n <= 0 || fseek(f, 0, SEEK_SET)) { fclose(f); return; }
    const u32 have = linearSpaceFree();
    const bool part = have < (u32)n + reserve;
#if JAK_BG3_BOTH
    if (part && have < reserve + (4u << 20)) { fclose(f); bg3_pf.no_room++; return; }
#else
    if (part) { fclose(f); bg3_pf.no_room++; return; }
#endif
    const char *why = bg3_plan(f, (size_t)n, !BG3_HAND_BUILT(level), &bg3_pf.plan);
    fclose(f);
    if (why) return; /* bg3_load_into says so */
    bool room = true;
    if (part) {
        Bg3BlockTable *k = bg3_pf.plan.kept;
        u32 left = have - reserve;
        while (bg3_pf.part < k->num && k->b[bg3_pf.part].size <= left && bg3_block_alloc(k->b + bg3_pf.part))
            left -= k->b[bg3_pf.part++].size;
        room = bg3_pf.part != 0;
        if (bg3_pf.part == k->num) bg3_pf.part = 0; /* (all but what goes to VRAM, read when it is taken up) */
    } else room = bg3_blocks_alloc(bg3_pf.plan.kept) && bg3_blocks_alloc(bg3_pf.plan.tail);
    if (!room) {
        bg3_pf.no_room++;
        bg3_pf_drop();
        return;
    }
    snprintf(bg3_pf.name, sizeof bg3_pf.name, "%s", level);
    bg3_pf.state = 1;
    s32 prio = 0x30;
    svcGetThreadPriority(&prio, CUR_THREAD_HANDLE);
    bg3_pf.thread = threadCreate(bg3_pf_worker, NULL, 16 * 1024, prio + 1 <= 0x3F ? prio + 1 : 0x3F, core, false);
    if (!bg3_pf.thread) { bg3_pf.failed++; bg3_pf_drop(); return; }
    bg3_pf.started++;
    gk_logf("BG3 %s prefetch started bytes=%ld blocks=%lu of %lu core=%d linear_free=%lu", level, n,
            (unsigned long)(bg3_pf.part ? bg3_pf.part : bg3_pf.plan.kept->num), (unsigned long)bg3_pf.plan.kept->num,
            core, (unsigned long)linearSpaceFree());
}

/* The linear memory the file read ahead still needs. */
static u32 bg3_pf_missing(void)
{
    u32 n = 0;
    for (u32 i = 0; bg3_pf.plan.kept && i < bg3_pf.plan.kept->num; ++i)
        if (!bg3_pf.plan.kept->b[i].addr) n += bg3_pf.plan.kept->b[i].size;
    return n;
}
#endif

/* Loads sdmc:/jak3ds/bg3/<level>.bg3 into L, keeping reserve bytes of
 * linear memory free for everything that loads after it. */
static bool bg3_load_into(Bg3Level *L, const char *level, u32 reserve)
{
    if (L->loaded && !strcmp(L->name, level)) return true;
    bg3_unload_level(L);
    if (!bg3_ready) return false;
    long n = -1;
    bool read_ok = false;
    Bg3Plan plan = {0};
    FILE *f = NULL;
    const char *why = NULL;
#if JAK_BG3_PREFETCH
    if (BG3_IS_GROUND(L) && bg3_pf.state && !strcmp(bg3_pf.name, level)) {
        /* the read in flight (or done): wait for it, then take its buffer */
        if (bg3_pf.thread) { threadJoin(bg3_pf.thread, U64_MAX); threadFree(bg3_pf.thread); bg3_pf.thread = NULL; }
        const u32 missing = bg3_pf_missing(), first = bg3_pf.part;
        const bool fits = !missing || linearSpaceFree() >= missing + reserve;
        if (fits && __atomic_load_n(&bg3_pf.state, __ATOMIC_ACQUIRE) == 2) {
            plan = bg3_pf.plan;
            read_ok = true;
            if (missing || (plan.tail->num && !plan.tail->b[0].addr)) { /* the rest now */
                char path[96];
                snprintf(path, sizeof path, "sdmc:/jak3ds/bg3/%s.bg3", level);
                f = fopen(path, "rb");
                read_ok = f && bg3_blocks_alloc(plan.kept) && (!missing || bg3_blocks_read(plan.kept, first, f));
                gk_logf("BG3 %s: %lu of %lu bytes were read ahead, the rest now%s", level,
                        (unsigned long)(plan.keep - missing), (unsigned long)plan.size, read_ok ? "" : ": failed");
            }
            memset(&bg3_pf.plan, 0, sizeof bg3_pf.plan);
            bg3_pf.adopted++;
        } else if (fits) bg3_pf.failed++;
        bg3_pf_drop();
    } else if (bg3_pf.state && BG3_IS_GROUND(L)) {
        bg3_pf_drop(); /* a different level after all: give the memory back */
    }
    if (!read_ok) {
#endif
    char path[96];
    snprintf(path, sizeof path, "sdmc:/jak3ds/bg3/%s.bg3", level);
    f = fopen(path, "rb");
    if (!f) return false;
    if (!fseek(f, 0, SEEK_END)) n = ftell(f);
    why = n > 0 ? bg3_plan(f, (size_t)n, BG3_IS_GROUND(L) && !BG3_HAND_BUILT(level), &plan) : "empty";
    if (why) {
        fclose(f);
        gk_logf("BG3 %s rejected: %s", level, why);
        return false;
    }
    /* Keep a reserve for everything that loads after the ground. */
#if JAK_SPRITE
    if (linearSpaceFree() < (u32)plan.keep + reserve) {
        /* textures the sprite and HUD renderers cached and have not used
           for two frames (the title's and menus' text, say) go first */
        const size_t freed = sprite_tex_release_idle();
        if (freed)
            gk_logf("BG3 %s released %lu KiB of idle sprite textures, linear_free=%lu", level,
                    (unsigned long)(freed >> 10), (unsigned long)linearSpaceFree());
    }
#endif
    const size_t rest = plan.size - plan.keep;
    if (linearSpaceFree() < (u32)plan.keep + reserve) {
        fclose(f);
        bg3_log_heaps(level);
        gk_logf("BG3 %s skipped: %lu bytes (%lu more in VRAM) would leave less than %lu KiB linear", level,
                (unsigned long)plan.keep, (unsigned long)rest,
                (unsigned long)(reserve >> 10));
        bg3_plan_drop(&plan);
        return false;
    }
    if (!bg3_blocks_alloc(plan.kept)) {
        fclose(f);
        gk_logf("BG3 %s: no blocks for %lu bytes, linear_free=%lu", level, (unsigned long)plan.keep,
                (unsigned long)linearSpaceFree());
        bg3_plan_drop(&plan);
        return false;
    }
    read_ok = bg3_blocks_read(plan.kept, 0, f);
#if JAK_BG3_PREFETCH
    }
#endif
    L->blocks = plan.kept;
    L->file = (u8 *)plan.kept->b[0].addr;
    L->size = plan.keep;
    L->vram = plan.vram;
    L->vram_first = plan.vram_first;
    L->num_vram = plan.num_vram;
    if (read_ok) {
        Bg3Header *w = (Bg3Header *)(void *)L->file;
        n = (long)w->file_size; /* as bg3_plan found it to be */
        w->blocks = (u32)L->blocks;
        why = bg3_validate(L->file, (size_t)n);
        if (!why && strcmp(w->level, level)) why = "level name differs";
        const Bg3Texture *t = why ? NULL : bg3_textures(L->file);
        for (u32 i = 0; !why && i < (L->num_vram ? L->vram_first : w->num_textures); ++i)
            if (!bg3_in_one_piece(L->file, (size_t)n, t[i].data, t[i].size)) why = "texture in two pieces";
    } else why = "read failed";
    if (!why && plan.tail->num) {
        /* one block at a time, out of the reserve, unless they were read ahead */
        u32 done = 0;
        for (u32 i = 0; i < plan.tail->num; ++i) {
            Bg3Block *b = plan.tail->b + i;
            if (b->addr || (f && bg3_block_alloc(b) && bg3_block_read(b, f))) done += bg3_vram_fill(L, &plan, b);
            if (b->addr) linearFree((void *)b->addr);
            b->addr = 0;
        }
        if (done != L->num_vram) why = "textures not read";
        gk_logf("BG3 %s: %lu textures, %lu bytes in VRAM, vram_free=%lu", level, (unsigned long)done,
                (unsigned long)(plan.size - plan.keep), (unsigned long)vramSpaceFree());
    }
    if (f) fclose(f);
    bg3_blocks_free(plan.tail);
    if (why) {
        gk_logf("BG3 %s rejected: %s", level, why);
        bg3_unload_level(L);
        return false;
    }
    const Bg3Header *h = bg3_header(L->file);
    if (h->num_trees > BG3_MAX_TREES) { bg3_unload_level(L); return false; }
    L->tex = calloc((size_t)h->num_textures * BG3_TEX_VIEWS, sizeof(C3D_Tex));
    if (h->num_textures && !L->tex) { bg3_unload_level(L); return false; }
    const Bg3Texture *bt = bg3_textures(L->file);
    for (u32 i = 0; i < h->num_textures; ++i)
        for (u32 v = 0; v < BG3_TEX_VIEWS; ++v)
            bg3_tex_view(&L->tex[i * BG3_TEX_VIEWS + v], bt + i,
                         i >= L->vram_first && i - L->vram_first < L->num_vram ? L->vram[i - L->vram_first]
                                                                               : (u8 *)BG3_AT(L->file, u8, bt[i].data), v);
    const Bg3Tree *tr = bg3_trees(L->file);
    L->num_trees = h->num_trees;
    u32 color_bytes = 0;
    for (u32 i = 0; i < h->num_trees; ++i) {
        Bg3TreeRt *r = &L->tree[i];
        r->t = tr + i;
        if (tr[i].num_nodes > L->max_nodes) L->max_nodes = tr[i].num_nodes;
        r->seg_colors = calloc(tr[i].num_segments ? tr[i].num_segments : 1, sizeof(u8 *));
        r->pal = malloc(tr[i].tod_colors * 4u + 4u);
        r->pal_drawn = malloc(tr[i].tod_colors * 4u + 4u);
        if (!r->seg_colors || !r->pal || !r->pal_drawn) { bg3_unload_level(L); return false; }
        const Bg3Segment *sg = BG3_AT(L->file, Bg3Segment, tr[i].segments);
        u32 num_indices = 0;
        for (u32 s = 0; s < tr[i].num_segments; ++s) {
            num_indices += sg[s].num_indices;
            r->seg_colors[s] = linearAlloc(sg[s].num_verts * 4u);
            if (!r->seg_colors[s]) { bg3_unload_level(L); return false; }
            color_bytes += sg[s].num_verts * 4u;
        }
        r->tris_per_index = num_indices ? (float)tr[i].num_tris / (float)num_indices : 0.f;
#if JAK_BG3_FAST
        r->old_colors = calloc(tr[i].num_segments ? tr[i].num_segments : 1, sizeof(u8 *));
        for (u32 s = 0; r->old_colors && s < tr[i].num_segments; ++s)
            if (!(r->old_colors[s] = malloc(sg[s].num_verts / BG3_COLOR_BLOCK + 1u))) {
                bg3_unload_level(L);
                return false;
            }
        if (!r->old_colors) { bg3_unload_level(L); return false; }
#endif
#if defined(JAK_BG3_LAMPS) && JAK_BG3_LAMPS
        r->parts_mask = malloc(tr[i].tod_colors + 1u);
        r->block_parts = calloc(tr[i].num_segments ? tr[i].num_segments : 1, sizeof(u8 *));
        if (!r->parts_mask || !r->block_parts) { bg3_unload_level(L); return false; }
        bg3_tod_parts(BG3_AT(L->file, u8, tr[i].tod), tr[i].tod_colors, &r->parts, r->parts_mask);
        for (u32 s = 0; tr[i].tod_colors && s < tr[i].num_segments; ++s)
            if (!(r->block_parts[s] = bg3_block_parts(r->parts_mask, BG3_AT(L->file, u16, sg[s].color_index),
                                                      sg[s].num_verts))) {
                bg3_unload_level(L);
                return false;
            }
#endif
        /* Detail levels share the most detailed tree's nodes. If the node
           tables differ, that level is not used and level1 draws instead. */
        r->lod_owner = (int)i;
        r->drawable = true;
        if (tr[i].geo > 0) {
            r->drawable = false;
            for (u32 j = 0; j < i; ++j)
                if (tr[j].geo == 0 && tr[j].kind == tr[i].kind && tr[j].tie_lod == tr[i].tie_lod &&
                    bg3_same_nodes(L->file, tr + j, tr + i)) {
#if JAK_BG3_FAST
                    r->lod_owner = L->tree[j].lod_owner;
#else
                    r->lod_owner = (int)j;
#endif
                    r->drawable = true;
                    break;
                }
        }
#if JAK_BG3_FAST
        else {
            /* the scenery's categories each carry the whole tree's nodes */
            for (u32 j = 0; j < i; ++j)
                if (tr[j].geo == 0 && L->tree[j].lod_owner == (int)j &&
                    (tr[j].kind >= BG3_KIND_TIE_NORMAL) == (tr[i].kind >= BG3_KIND_TIE_NORMAL) &&
                    tr[j].tie_lod == tr[i].tie_lod && bg3_same_nodes(L->file, tr + j, tr + i)) {
                    r->lod_owner = (int)j;
                    break;
                }
        }
        if (r->drawable) {
            Bg3TreeRt *own = &L->tree[r->lod_owner];
            const Bg3Group *g = BG3_AT(L->file, Bg3Group, tr[i].groups);
            if (own == r) r->node_first = 0xffffffffu, r->node_end = 0;
            for (u32 k = 0; k < tr[i].num_groups; ++k) {
                if (g[k].vis_idx == 0xffffu) continue;
                if (g[k].vis_idx < own->node_first) own->node_first = g[k].vis_idx;
                if (g[k].vis_idx >= own->node_end) own->node_end = g[k].vis_idx + 1u;
            }
        }
#endif
    }
    /* each model of a tie tree with tie_lod takes its instances' models
       from the owner of its nodes, which works them out each frame */
    for (u32 i = 0; i < h->num_trees; ++i) {
        Bg3TreeRt *r = &L->tree[i];
        if (!tr[i].tie_lod || r->lod_owner != (int)i) continue;
        const Bg3TieLod *lod = BG3_AT(L->file, Bg3TieLod, tr[i].tie_lod);
        if (!(r->inst_choice = malloc(lod->num_instances ? lod->num_instances : 1u))) {
            bg3_unload_level(L);
            return false;
        }
        memset(r->inst_choice, 0, lod->num_instances);
    }
    if (h->wind_table) {
        const Bg3WindSet *ws = BG3_AT(L->file, Bg3WindSet, h->wind_table);
        const Bg3WindTree *wt = BG3_AT(L->file, Bg3WindTree, ws->trees);
        for (u32 i = 0; i < ws->num_trees && i < 16u; ++i) {
            const Bg3WindTree *t = wt + i;
            const Bg3WindInstance *wi = BG3_AT(L->file, Bg3WindInstance, t->instances);
            u32 maxw = 0;
            for (u32 k = 0; k < t->num_instances; ++k) if (wi[k].wind_idx >= maxw) maxw = wi[k].wind_idx + 1u;
            L->wind[i].t = t;
            L->wind[i].colors = linearAlloc(t->num_verts * 4u);
            L->wind[i].pal = malloc(t->tod_colors * 4u + 4u);
            L->wind[i].pal_drawn = malloc(t->tod_colors * 4u + 4u);
            L->wind[i].num_state = maxw;
            L->wind[i].state = calloc(maxw ? 4u * maxw : 4u, sizeof(float));
            L->num_wind = i + 1u;
            if (!L->wind[i].colors || !L->wind[i].pal || !L->wind[i].pal_drawn || !L->wind[i].state) {
                bg3_unload_level(L);
                return false;
            }
#if defined(JAK_BG3_LAMPS) && JAK_BG3_LAMPS
            if (!(L->wind[i].parts_mask = malloc(t->tod_colors + 1u))) { bg3_unload_level(L); return false; }
            bg3_tod_parts(BG3_AT(L->file, u8, t->tod), t->tod_colors, &L->wind[i].parts, L->wind[i].parts_mask);
            L->wind[i].block_parts = bg3_block_parts(L->wind[i].parts_mask, BG3_AT(L->file, u16, t->color_index),
                                                     t->num_verts);
            if (!L->wind[i].block_parts) { bg3_unload_level(L); return false; }
#endif
        }
    }
    L->vis = malloc(L->max_nodes ? L->max_nodes : 1);
    L->choice = malloc((size_t)(L->max_nodes ? L->max_nodes : 1) * h->num_trees);
    if (L->choice) memset(L->choice, 3, (size_t)(L->max_nodes ? L->max_nodes : 1) * h->num_trees); /* hidden */
    if (!L->vis || !L->choice) { bg3_unload_level(L); return false; }
    snprintf(L->name, sizeof L->name, "%s", level);
    /* fread wrote the file through the CPU cache; the GPU reads vertices,
       indices and textures straight from it, so write it back first. */
    for (u32 i = 0; i < L->blocks->num; ++i)
        GSPGPU_FlushDataCache((void *)L->blocks->b[i].addr, L->blocks->b[i].size);
    L->loaded = true;
    unsigned unlinked = 0;
    for (u32 i = 0; i < L->num_trees; ++i) unlinked += !L->tree[i].drawable;
    u32 tex_rgba8 = 0, tex_bytes = 0;
    for (u32 i = 0; i < h->num_textures; ++i) {
        tex_rgba8 += bt[i].fmt == BG3_TEX_RGBA8 || bt[i].fmt == BG3_TEX_RGB8; /* the game's own texels */
        tex_bytes += bt[i].size;
    }
    gk_logf("BG3 %s textures: %lu bytes, %lu of %lu compressed", level, (unsigned long)tex_bytes,
            (unsigned long)(h->num_textures - tex_rgba8), (unsigned long)h->num_textures);
    gk_logf("BG3 %s loaded bytes=%lu textures=%lu trees=%lu colour_bytes=%lu unlinked_detail_trees=%u linear_free=%lu"
#if JAK_BG3_PREFETCH
            " prefetch(started=%lu adopted=%lu no_room=%lu failed=%lu)"
#endif
            ,
            level, (unsigned long)L->size, (unsigned long)h->num_textures,
            (unsigned long)h->num_trees, (unsigned long)color_bytes, unlinked,
            (unsigned long)linearSpaceFree()
#if JAK_BG3_PREFETCH
            , (unsigned long)bg3_pf.started, (unsigned long)bg3_pf.adopted, (unsigned long)bg3_pf.no_room,
            (unsigned long)bg3_pf.failed
#endif
            );
    bg3_log_heaps(level);
    return true;
}

#if JAK_BG3_BOTH
/* Moves more of a loaded level's textures to VRAM, where there is room that
 * its load did not find: it was read ahead while Geyser Rock still had its
 * own textures there, or another level has gone since. A block of the file
 * whose textures have all moved is freed, which is room for the second
 * level. Costs two comparisons when there is nothing to do. Between frames. */
static void bg3_vram_more(Bg3Level *L)
{
#if JAK_BG3_VRAM
    if (!L->loaded || BG3_HAND_BUILT(L->name)) return;
    const Bg3Header *h = bg3_header(L->file);
    const Bg3Texture *t = bg3_textures(L->file);
    if (!L->num_vram) L->vram_first = h->num_textures;
    const u32 had = L->vram_first;
    if (!had || vramSpaceFree() < t[had - 1u].size + BG3_VRAM_KEEP) return;
    u32 first = had;
    u8 **block = calloc(h->num_textures, sizeof *block); /* from texture 0 */
    if (!block) return;
    while (first && vramSpaceFree() >= t[first - 1u].size + BG3_VRAM_KEEP) {
        u8 *v = vramAlloc(t[first - 1u].size);
        if (!v) break;
        block[--first] = v;
    }
    if (first == had) { free(block); return; }
    C3D_FrameSync();
    gpu_drain(); /* the last frame may still be drawing from the old place */
    for (u32 i = first; i < had; ++i) {
        C3D_SyncTextureCopy((u32 *)(void *)BG3_AT(L->file, u8, t[i].data), 0, (u32 *)(void *)block[i], 0, t[i].size, 8);
        for (u32 v = 0; v < BG3_TEX_VIEWS; ++v) bg3_tex_view(&L->tex[i * BG3_TEX_VIEWS + v], t + i, block[i], v);
    }
    if (L->num_vram) memcpy(block + had, L->vram, L->num_vram * sizeof *block);
    memmove(block, block + first, (had - first + L->num_vram) * sizeof *block);
    free(L->vram);
    L->vram = block;
    L->num_vram += had - first;
    L->vram_first = first;
    const size_t was = L->size;
    Bg3BlockTable *b = L->blocks;
    while (b->num > 1u && b->b[b->num - 1u].start >= t[first].data) {
        linearFree((void *)b->b[--b->num].addr);
        b->b[b->num].addr = 0;
    }
    L->size = b->b[b->num - 1u].start + b->b[b->num - 1u].size;
    gk_logf("BG3 %s: %lu more textures to VRAM (%lu of %lu there), %lu bytes of linear memory back, vram_free=%lu "
            "linear_free=%lu", L->name, (unsigned long)(had - first), (unsigned long)L->num_vram,
            (unsigned long)h->num_textures, (unsigned long)(was - L->size), (unsigned long)vramSpaceFree(),
            (unsigned long)linearSpaceFree());
#else
    (void)L;
#endif
}

/* The level Jak is in. Crossing a border, it is already here as the
 * second one, and the two change places with nothing read. */
static bool bg3_load(const char *level)
{
    if (bg3_level.loaded && !strcmp(bg3_level.name, level)) return true;
    if (bg3_second.loaded && !strcmp(bg3_second.name, level)) {
        static Bg3Level t;
        t = bg3_level;
        bg3_level = bg3_second;
        bg3_second = t;
        memset(&t, 0, sizeof t);
        gk_logf("BG3 %s was the second level: no load", level);
        return true;
    }
    if (bg3_load_into(&bg3_level, level, 12u << 20)) return true;
    if (!bg3_second.loaded) return false;
    bg3_unload_level(&bg3_second);
    return bg3_load_into(&bg3_level, level, 12u << 20);
}

/* The other level the game holds (NULL: none). Called every frame before
 * the frame begins. With JAK_BG3_PREFETCH and a second core the file is
 * read there and taken up when it is all in; otherwise it is read here. */
static void bg3_second_update(const char *other, int core)
{
    static char refused[32];
    static u32 refused_free;
    if (bg3_second.loaded && (!other || strcmp(bg3_second.name, other))) {
        C3D_FrameSync(); /* the last frame may still be drawing from it */
        gpu_drain();
        gk_logf("BG3 %s: second level let go", bg3_second.name);
        bg3_unload_level(&bg3_second);
    }
    bg3_vram_more(&bg3_level);
#if JAK_BG3_PREFETCH
    if (!other && bg3_pf.part && bg3_pf.state != 1) bg3_pf_drop();
#endif
    if (!other || bg3_second.loaded || !bg3_level.loaded || !strcmp(other, bg3_level.name)) return;
    if (!strcmp(refused, other) && linearSpaceFree() < refused_free + (1u << 20)) return;
#if JAK_BG3_PREFETCH
    if (core >= 0) {
        if (!bg3_pf.state || strcmp(bg3_pf.name, other)) bg3_prefetch(other, core);
        if (bg3_pf.state && !strcmp(bg3_pf.name, other)) {
            if (__atomic_load_n(&bg3_pf.state, __ATOMIC_ACQUIRE) == 1) return;
            const u32 missing = bg3_pf_missing();
            if (missing && linearSpaceFree() < missing + BG3_SECOND_RESERVE) {
                /* what is read of it waits for the change of levels */
                if (strcmp(refused, other))
                    gk_logf("BG3 both: %s is NOT drawn beside %s: %lu bytes short, %lu of its %lu blocks ready", other,
                            bg3_level.name, (unsigned long)(missing + BG3_SECOND_RESERVE - linearSpaceFree()),
                            (unsigned long)bg3_pf.part, (unsigned long)bg3_pf.plan.kept->num);
                snprintf(refused, sizeof refused, "%s", other);
                refused_free = linearSpaceFree();
                return;
            }
        }
    }
#else
    (void)core;
#endif
    if (bg3_load_into(&bg3_second, other, BG3_SECOND_RESERVE)) {
        refused[0] = 0;
        return;
    }
    snprintf(refused, sizeof refused, "%s", other);
    refused_free = linearSpaceFree();
    gk_logf("BG3 both: %s is NOT drawn beside %s (linear_free=%lu)", other, bg3_level.name,
            (unsigned long)refused_free);
}

/* Which level's file holds the ground under a point (meters): the height
 * of the nearest most-detailed ground triangle at or below it. */
static void bg3_log_ground_under(const Bg3Level *L, const float p[3])
{
    if (!L->loaded) return;
    float best = -1e9f;
    for (u32 i = 0; i < L->num_trees; ++i) {
        const Bg3Tree *t = L->tree[i].t;
        if (t->geo != 0 || t->kind > BG3_KIND_ICE) continue;
        const Bg3Segment *sg = BG3_AT(L->file, Bg3Segment, t->segments);
        for (u32 s = 0; s < t->num_segments; ++s) {
            const Bg3Vertex *v = BG3_AT(L->file, Bg3Vertex, sg[s].verts);
            const u16 *ix = BG3_AT(L->file, u16, sg[s].indices);
            for (u32 k = 0; k + 2u < sg[s].num_indices; k += t->strips ? 1u : 3u) {
                const Bg3Vertex *a = v + ix[k], *b = v + ix[k + 1u], *c = v + ix[k + 2u];
                const float ax = a->x - p[0], az = a->z - p[2], bx = b->x - p[0], bz = b->z - p[2],
                            cx = c->x - p[0], cz = c->z - p[2];
                const float wa = bx * cz - bz * cx, wb = cx * az - cz * ax, wc = ax * bz - az * bx;
                if ((wa < 0.f || wb < 0.f || wc < 0.f) && (wa > 0.f || wb > 0.f || wc > 0.f)) continue;
                const float w = wa + wb + wc;
                if (w == 0.f) continue;
                const float y = (wa * a->y + wb * b->y + wc * c->y) / w;
                if (y <= p[1] + 1.f && y > best) best = y;
            }
        }
    }
    if (best > -1e8f)
        gk_logf("BG3 ground under %.1f/%.1f/%.1f: %s has it at %.2f", p[0], p[1], p[2], L->name, best);
    else
        gk_logf("BG3 ground under %.1f/%.1f/%.1f: none in %s", p[0], p[1], p[2], L->name);
}
#else
static bool bg3_load(const char *level) { return bg3_load_into(&bg3_level, level, 12u << 20); }
#endif

/* One draw's state, from OpenGOAL's DrawMode bits (common/dma/gs.h). */
static void bg3_apply_mode(u32 mode)
{
    const bool zwrite = mode & 1u;
    const bool ab = mode & (1u << 20);
    const u32 blend = (mode >> 24) & 7u;
    const bool at = mode & (1u << 18);
    const u32 atest = (mode >> 16) & 3u;
    const u32 aref = (mode >> 8) & 0xffu;
    /* OpenGOAL's setup_opengl_from_draw_mode (background_common.cpp), which
     * tfrag3, tie3, shrub and merc2 all use. The alpha channel keeps the
     * source alpha (ONE, ZERO) except in SRC_0_DST_DST, as there: later
     * draws that blend with destination alpha (envmap, ocean, sprites)
     * read it. */
    if (!ab || blend == 0 || blend == 6) /* off, or (S - S) * a + S = S */
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, GPU_ZERO, GPU_ONE, GPU_ZERO);
    else if (blend == 1) /* SRC_DST_SRC_DST: (S - D) * As + D */
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_SRC_ALPHA, GPU_ONE_MINUS_SRC_ALPHA,
                       GPU_ONE, GPU_ZERO);
    else if (blend == 2) /* SRC_0_SRC_DST: S * As + D */
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_SRC_ALPHA, GPU_ONE, GPU_ONE, GPU_ZERO);
    else if (blend == 3) /* SRC_0_FIX_DST: S + D */
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, GPU_ONE, GPU_ONE, GPU_ZERO);
    else if (blend == 4) { /* SRC_DST_FIX_DST: (S - D) * 0.5 + D, OpenGOAL's 0.5 constant */
        C3D_BlendingColor(0x80808080u);
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_CONSTANT_COLOR, GPU_CONSTANT_COLOR,
                       GPU_ONE, GPU_ZERO);
    } else if (blend == 5) /* ZERO_SRC_SRC_DST: D - S * As */
        C3D_AlphaBlend(GPU_BLEND_REVERSE_SUBTRACT, GPU_BLEND_REVERSE_SUBTRACT, GPU_SRC_ALPHA, GPU_ONE,
                       GPU_ONE, GPU_ZERO);
    else /* SRC_0_DST_DST: S * Ad + D, both channels */
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_DST_ALPHA, GPU_ONE, GPU_DST_ALPHA, GPU_ONE);
    /* The draw's own depth test. GEQUAL is what the game uses nearly
     * everywhere, and what a second pass over the same triangles (the
     * envmap shine on characters and scenery) needs: its depth is equal to
     * the first pass's, so GREATER hides all of it. */
    const u32 ztest = (mode >> 1) & 3u;
    C3D_DepthTest(true, ztest == 3u ? GPU_GREATER : ztest == 1u ? GPU_ALWAYS : GPU_GEQUAL,
                  zwrite ? GPU_WRITE_ALL : GPU_WRITE_COLOR);
    if (at && atest == 2u) {
        /* PS2 alpha 0x80 is opaque; the combiner maps it to 255. */
        int ref = (int)aref * 2 - 1;
        C3D_AlphaTest(true, GPU_GREATER, ref < 0 ? 0 : ref > 255 ? 255 : ref);
    } else if (at && atest == 0u) {
        C3D_AlphaTest(true, GPU_NEVER, 0);
    } else {
        C3D_AlphaTest(false, GPU_ALWAYS, 0);
    }
}

/* The rest of a ground, scenery or grass draw's state, as OpenGOAL's
 * background renderers set it on top of the mode:
 * - alpha fail FB_ONLY, "a texel that fails the test still shows but writes
 *   no depth". With the test NEVER that is every texel: the game's way to
 *   draw level water, dirt and see-through grass. With GEQUAL (the blended
 *   ground) the triangles are drawn a second time for the failing ones
 *   (DoubleDraw); returns true then, for bg3_second_pass.
 * - decal: the texture's own colour, without the vertex colour. */
static bool bg3_decal;
static void bg3_set_decal(bool on)
{
    if (bg3_decal == on) return;
    bg3_decal = on;
    C3D_TexEnv *e = C3D_GetTexEnv(0);
    C3D_TexEnvSrc(e, C3D_RGB, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
    C3D_TexEnvFunc(e, C3D_RGB, on ? GPU_REPLACE : GPU_MODULATE);
    C3D_TexEnvScale(e, C3D_RGB, on ? GPU_TEVSCALE_1 : GPU_TEVSCALE_2);
}
static bool bg3_ground_mode(u32 mode)
{
    bg3_apply_mode(mode);
    bg3_set_decal(!(mode & (1u << 28)));
    const u32 atest = (mode >> 16) & 3u;
    const bool fb_only = (mode & (1u << 18)) && ((mode >> 21) & 3u) == 1u && atest != 1u;
    if (!fb_only) return false;
    if (atest == 2u && (mode & 1u)) return true;
    const u32 ztest = (mode >> 1) & 3u;
    C3D_DepthTest(true, ztest == 3u ? GPU_GREATER : ztest == 1u ? GPU_ALWAYS : GPU_GEQUAL, GPU_WRITE_COLOR);
    C3D_AlphaTest(false, GPU_ALWAYS, 0);
    return false;
}
/* The texels the first pass left out, without depth. */
static void bg3_second_pass(u32 mode)
{
    const int ref = (int)((mode >> 8) & 0xffu) * 2 - 1;
    const u32 ztest = (mode >> 1) & 3u;
    C3D_DepthTest(true, ztest == 3u ? GPU_GREATER : ztest == 1u ? GPU_ALWAYS : GPU_GEQUAL, GPU_WRITE_COLOR);
    C3D_AlphaTest(true, GPU_LEQUAL, ref < 0 ? 0 : ref > 255 ? 255 : ref);
}
/* The index runs of the draw at hand, kept while it needs the second pass. */
typedef struct { const u16 *at; u32 count; } Bg3Again;
static Bg3Again *bg3_again;
static u32 bg3_num_again, bg3_again_room;
static bool bg3_again_on;
#if defined(JAK_C3D_AGAIN) && JAK_C3D_AGAIN
void fast_c3d_draw_elements(GPU_Primitive_t prim, int count, int type, const void *indices, bool same_state);
#else
#define fast_c3d_draw_elements(prim, count, type, indices, same) C3D_DrawElements(prim, count, type, indices)
#endif
/* again: only the indices are not the last draw's */
static void bg3_elements(GPU_Primitive_t prim, const u16 *at, u32 count, bool again)
{
    cmdbufGuard();
    fast_c3d_draw_elements(prim, (int)count, C3D_UNSIGNED_SHORT, at, again);
    if (!bg3_again_on) return;
    if (bg3_num_again == bg3_again_room) {
        const u32 room = bg3_again_room ? bg3_again_room * 2u : 256u;
        Bg3Again *a = realloc(bg3_again, room * sizeof *a);
        if (!a) {
            static bool told;
            if (!told) gk_logf("BG3 no memory for a draw's second pass: its soft edges are not drawn");
            told = true;
            return;
        }
        bg3_again = a;
        bg3_again_room = room;
    }
    bg3_again[bg3_num_again++] = (Bg3Again){at, count};
}
/* After a draw's last run. */
static void bg3_draw_done(Bg3Level *L, u32 mode, GPU_Primitive_t prim)
{
    if (bg3_again_on && bg3_num_again) {
        bg3_second_pass(mode);
        for (u32 i = 0; i < bg3_num_again; ++i) {
            cmdbufGuard();
            fast_c3d_draw_elements(prim, (int)bg3_again[i].count, C3D_UNSIGNED_SHORT, bg3_again[i].at, i != 0u);
        }
        L->calls += bg3_num_again;
    }
    bg3_num_again = 0;
    bg3_again_on = false;
}

/* Bind one of the level's textures for the ground program. A compressed
 * texture's sampled alpha times alpha_max / 255 is the game's
 * (bg3_format.h); the factor goes on the vertex alpha it is multiplied
 * with, so the combiner's result is unchanged. */
static u8 bg3_alpha_max;
static void bg3_ground_scale(u8 alpha_max)
{
    if (bg3_alpha_max == alpha_max) return;
    bg3_alpha_max = alpha_max;
    C3D_FVUnifSet(GPU_VERTEX_SHADER, bg3_u_clr, 1.f / 255.f, 1.f / 255.f, 1.f / 255.f,
                  (float)alpha_max / (255.f * 255.f));
}

#if defined(JAK_FAST_CHAIN) && JAK_FAST_CHAIN
/* Whether bg3_tod_blend gives the same with both: it reads the low eight
 * bits of each halfword. */
static bool bg3_same_times(const int32_t a[4][4], const int32_t b[4][4])
{
    u32 differ = 0;
    for (int i = 0; i < 16; ++i) differ |= (u32)(a[i / 4][i % 4] ^ b[i / 4][i % 4]);
    return !(differ & 0x00ff00ffu);
}
#endif
/* Recompute a tree's palette and, only when it changed, its vertex colours.
 * Called after FrameBegin, so the previous frame's reads have finished. */
static void bg3_update_colors(const Bg3Level *L, Bg3TreeRt *r, const int32_t itimes[4][4])
{
    const Bg3Tree *t = r->t;
    if (!t->tod_colors) return;
#if defined(JAK_FAST_CHAIN) && JAK_FAST_CHAIN
    /* the same weights give the same palette, which is the one drawn */
    if (r->colors_valid && bg3_same_times((const int32_t (*)[4])r->itimes, itimes)) return;
#if defined(JAK_BG3_LAMPS) && JAK_BG3_LAMPS
    const u32 parts = r->colors_valid ? bg3_tod_changed(&r->parts, (const int32_t (*)[4])r->itimes, itimes)
                                      : BG3_TOD_ALL;
    if (parts != BG3_TOD_ALL) {
        memcpy(r->itimes, itimes, sizeof r->itimes);
        if (!parts) return;
        bg3_tod_blend_parts(BG3_AT(L->file, u8, t->tod), t->tod_colors, itimes, r->parts_mask, parts, r->pal);
        const Bg3Segment *seg = BG3_AT(L->file, Bg3Segment, t->segments);
        for (u32 s = 0; s < t->num_segments; ++s)
            for (u32 b = 0; b <= seg[s].num_verts / BG3_COLOR_BLOCK; ++b)
                if (r->block_parts[s][b] & parts) r->old_colors[s][b] = 1;
        return;
    }
#endif
    memcpy(r->itimes, itimes, sizeof r->itimes);
#endif
    bg3_tod_blend(BG3_AT(L->file, u8, t->tod), t->tod_colors, itimes, r->pal);
#if !(defined(JAK_BG3_LAMPS) && JAK_BG3_LAMPS)
    if (r->colors_valid && !memcmp(r->pal, r->pal_drawn, t->tod_colors * 4u)) return;
#endif
    const Bg3Segment *sg = BG3_AT(L->file, Bg3Segment, t->segments);
    for (u32 s = 0; s < t->num_segments; ++s) {
#if JAK_BG3_FAST
        memset(r->old_colors[s], 1, sg[s].num_verts / BG3_COLOR_BLOCK + 1u);
#else
        bg3_expand_colors(L->file, sg + s, r->pal, r->seg_colors[s]);
        GSPGPU_FlushDataCache(r->seg_colors[s], sg[s].num_verts * 4u);
#endif
    }
#if !(defined(JAK_BG3_LAMPS) && JAK_BG3_LAMPS)
    memcpy(r->pal_drawn, r->pal, t->tod_colors * 4u);
#endif
    r->colors_valid = true;
}

static void bg3_mtx_rows(const C3D_Mtx *m, float out[4][4])
{
    for (int i = 0; i < 4; ++i) {
        out[i][0] = m->r[i].x;
        out[i][1] = m->r[i].y;
        out[i][2] = m->r[i].z;
        out[i][3] = m->r[i].w;
    }
}

/* Swaying scenery: each instance's matrix bent by the game's *wind-work*
 * this frame (bg3_wind_math, checked against OpenGOAL's Tie3), its groups
 * drawn with modelView = view * instance. Called inside bg3_draw with the
 * ground program, attributes and combiner already set. */
static void bg3_draw_wind(Bg3Level *L, const C3D_Mtx *view, const float planes[4][4],
                          const int32_t itimes[4][4])
{
    if (!L->num_wind) return;
    const u32 ww = gk_sym_value("*wind-work*");
    if (!ww || ww == GK_SYMTAB_OFF || ww < 0x10004u || ww - 4u > GK_EE_SIZE - sizeof(Bg3WindWork) ||
        (ww - 4u) % 16u)
        return;
    Bg3WindWork w;
    memcpy(&w, gk_ee_base + ww - 4u, sizeof w);
    for (u32 i = 0; i < L->num_wind; ++i) {
        const Bg3WindTree *t = L->wind[i].t;
        /* colours: palette entry per vertex, PS2 scale, as static tie */
#if defined(JAK_FAST_CHAIN) && JAK_FAST_CHAIN
        const bool same_times = L->wind[i].colors_valid &&
                                bg3_same_times((const int32_t (*)[4])L->wind[i].itimes, itimes);
#if defined(JAK_BG3_LAMPS) && JAK_BG3_LAMPS
        const u32 parts = L->wind[i].colors_valid
                              ? bg3_tod_changed(&L->wind[i].parts, (const int32_t (*)[4])L->wind[i].itimes, itimes)
                              : BG3_TOD_ALL;
#endif
        memcpy(L->wind[i].itimes, itimes, sizeof L->wind[i].itimes);
#else
        const bool same_times = false;
#endif
#if defined(JAK_BG3_LAMPS) && JAK_BG3_LAMPS
        const bool some = !same_times && parts != BG3_TOD_ALL;
        if (some && parts) {
            bg3_tod_blend_parts(BG3_AT(L->file, u8, t->tod), t->tod_colors, itimes, L->wind[i].parts_mask, parts,
                                L->wind[i].pal);
            const u16 *ci = BG3_AT(L->file, u16, t->color_index);
            u32 *o = (u32 *)(void *)L->wind[i].colors;
            const u32 *pal = (const u32 *)(const void *)L->wind[i].pal;
            u32 from = t->num_verts, to = 0;
            for (u32 b = 0; b <= t->num_verts / BG3_COLOR_BLOCK; ++b) {
                if (!(L->wind[i].block_parts[b] & parts)) continue;
                const u32 v0 = b * BG3_COLOR_BLOCK;
                const u32 v1 = v0 + BG3_COLOR_BLOCK < t->num_verts ? v0 + BG3_COLOR_BLOCK : t->num_verts;
                for (u32 v = v0; v < v1; ++v) o[v] = pal[ci[v]];
                if (v0 < from) from = v0;
                to = v1;
            }
            if (to > from) GSPGPU_FlushDataCache(L->wind[i].colors + 4u * from, 4u * (to - from));
        }
#else
        const bool some = false;
#endif
        if (!same_times && !some)
            bg3_tod_blend(BG3_AT(L->file, u8, t->tod), t->tod_colors, itimes, L->wind[i].pal);
        if (same_times || some) { /* as drawn */ }
        else if (!L->wind[i].colors_valid ||
#if defined(JAK_BG3_LAMPS) && JAK_BG3_LAMPS
            true || /* pal_drawn does not follow the lamps */
#endif
            memcmp(L->wind[i].pal, L->wind[i].pal_drawn, t->tod_colors * 4u)) {
            const u16 *ci = BG3_AT(L->file, u16, t->color_index);
            for (u32 v = 0; v < t->num_verts; ++v)
                memcpy(L->wind[i].colors + 4u * v, L->wind[i].pal + 4u * ci[v], 4);
            GSPGPU_FlushDataCache(L->wind[i].colors, t->num_verts * 4u);
            memcpy(L->wind[i].pal_drawn, L->wind[i].pal, t->tod_colors * 4u);
            L->wind[i].colors_valid = true;
        }
        const float st = 1.f / (float)(1u << t->st_shift);
        C3D_FVUnifSet(GPU_VERTEX_SHADER, bg3_u_tex, st, st, 0.f, 0.f);
        C3D_BufInfo *bi = C3D_GetBufInfo();
        BufInfo_Init(bi);
        BufInfo_Add(bi, BG3_AT(L->file, u8, t->verts), sizeof(Bg3Vertex), 2, 0x10);
        BufInfo_Add(bi, L->wind[i].colors, 4, 1, 0x2);
        const Bg3WindDraw *d = BG3_AT(L->file, Bg3WindDraw, t->draws);
        const Bg3WindGroup *g = BG3_AT(L->file, Bg3WindGroup, t->groups);
        const Bg3WindInstance *wi = BG3_AT(L->file, Bg3WindInstance, t->instances);
        const Bg3Node *n = BG3_AT(L->file, Bg3Node, t->nodes);
        const u16 *ix = BG3_AT(L->file, u16, t->indices);
        /* every instance's wind state advances once a frame, drawn or not,
           as the game's own wind would */
        static float bent[1024][4][4];
        const u32 ninst = t->num_instances < 1024u ? t->num_instances : 1024u;
        for (u32 k = 0; k < ninst; ++k) {
            memcpy(bent[k], wi[k].m, sizeof bent[k]);
            if (wi[k].wind_idx < L->wind[i].num_state)
                bg3_wind_math(wi[k].wind_idx, L->wind[i].state, &w, wi[k].stiffness, bent[k]);
        }
        for (u32 k = 0; k < t->num_draws; ++k) {
            const u32 mode = d[k].mode;
            if (d[k].tex < 0) { L->skipped_anim++; continue; }
            const u32 vw = ((mode >> 5) & 1u) | (((mode >> 23) & 1u) << 1);
            C3D_Tex *tx = &L->tex[(u32)d[k].tex * BG3_TEX_VIEWS + vw];
            C3D_TexSetFilter(tx, (mode & (1u << 6)) ? GPU_LINEAR : GPU_NEAREST, GPU_NEAREST);
            C3D_TexBind(0, tx);
            bg3_ground_scale(bg3_textures(L->file)[d[k].tex].alpha_max);
            /* (jak 1's scenery keeps failing texels out: no second pass) */
            (void)bg3_ground_mode(mode);
            for (u32 j = 0; j < d[k].num_groups; ++j) {
                const Bg3WindGroup *gg = g + d[k].first_group + j;
                if (gg->instance >= ninst || !gg->num_indices) continue;
                if (gg->vis_idx != 0xffffu && !bg3_sphere_in_planes(n[gg->vis_idx].sphere, planes)) continue;
                const float (*m)[4] = bent[gg->instance];
                C3D_Mtx inst, mv;
                for (int r = 0; r < 4; ++r) {
                    inst.r[r].x = m[0][r]; inst.r[r].y = m[1][r];
                    inst.r[r].z = m[2][r]; inst.r[r].w = m[3][r];
                }
                Mtx_Multiply(&mv, view, &inst);
                C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, bg3_u_view, &mv);
#if JAK_FOG
                if (fog_now.valid) {  /* the fog row through this instance's matrix */
                    const float *w = fog_now.world_row;
                    float fr[4];
                    for (int c = 0; c < 3; ++c)
                        fr[c] = w[0] * m[c][0] + w[1] * m[c][1] + w[2] * m[c][2];
                    fr[3] = w[0] * m[3][0] + w[1] * m[3][1] + w[2] * m[3][2] + w[3];
                    C3D_FVUnifSet(GPU_VERTEX_SHADER, bg3_u_fog_row, fr[0], fr[1], fr[2], fr[3]);
                }
#endif
                cmdbufGuard();
                C3D_DrawElements(GPU_TRIANGLES, (int)gg->num_indices, C3D_UNSIGNED_SHORT,
                                 ix + gg->first_index);
                L->tris += gg->num_indices / 3u;
                L->calls++;
                L->wind_instances_drawn++;
            }
        }
    }
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, bg3_u_view, view);
#if JAK_FOG
    if (fog_now.valid)
        C3D_FVUnifSet(GPU_VERTEX_SHADER, bg3_u_fog_row, fog_now.world_row[0], fog_now.world_row[1],
                      fog_now.world_row[2], fog_now.world_row[3]);
#endif
}

/* Hand the stock renderer its state back after a BG3 or merc pass. */
static void bg3_restore_stock(const C3D_Mtx *proj, const C3D_Mtx *view, const C3D_AttrInfo *saved_attrs)
{
    *C3D_GetAttrInfo() = *saved_attrs;
    C3D_BindProgram(&program);
    /* Vertex uniforms are shared between programs: restore the stock ones. */
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uLoc_projection, proj);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uLoc_modelView, view);
    C3D_TexEnv *env = C3D_GetTexEnv(0);
    C3D_TexEnvInit(env);
    C3D_TexEnvSrc(env, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
    C3D_TexEnvFunc(env, C3D_Both, GPU_MODULATE);
    C3D_TexEnvInit(C3D_GetTexEnv(1));
    /* (unit 1 keeps the fog ramp bound: stage 1 is a pass-through now,
       and citro3d's C3D_TexBind reads the texture's type before storing
       it, so binding NULL to unit 1 reads address 0xC; the PC run showed
       that fault with JAK_FOG) */
    source_original_rgb_active = false;
    source_lake_color_active = false;
    applied_state = 0xFFFFFFFFu;
    bound_tex_id = -2;
}

#if JAK_BG3_FAST
/* Cuts the next triangles of a level's runs into pieces, about steps of them
 * a frame, so that a level that has just loaded does not stop the game for
 * it. Draws that are not cut yet are sent whole. The grass first, which has
 * no nodes, then the scenery, then the ground. */
static void bg3_cut_some(Bg3Level *L, u32 steps)
{
    if (L->cut_logged) return;
    while (steps && !L->cut_failed && L->cut_tree < 3u * L->num_trees) {
        Bg3TreeRt *r = &L->tree[L->cut_tree % L->num_trees];
        const Bg3Tree *t = r->t;
        const u32 turn = t->kind == BG3_KIND_SHRUB ? 0u : t->kind >= BG3_KIND_TIE_NORMAL ? 1u : 2u;
        if (turn != L->cut_tree / L->num_trees) { ++L->cut_tree; continue; }
        if (!r->drawable || r->cut_draws >= t->num_draws) {
            if (r->cluster && r->clusters < r->cluster_room) {
                Bg3Cluster *c = realloc(r->cluster, (r->clusters ? r->clusters : 1u) * sizeof *c);
                if (c) { r->cluster = c; r->cluster_room = r->clusters; }
            }
            ++L->cut_tree;
            continue;
        }
        if (!r->cluster_count && !(r->cluster_count = calloc(t->num_groups + 1u, sizeof(u16)))) {
            L->cut_failed = true;
            break;
        }
        const Bg3Segment *sg = BG3_AT(L->file, Bg3Segment, t->segments);
        const Bg3Draw *d = BG3_AT(L->file, Bg3Draw, t->draws) + r->cut_draws;
        const Bg3Group *g = BG3_AT(L->file, Bg3Group, t->groups) + d->first_group;
        const u16 *ix = BG3_AT(L->file, u16, sg[d->segment].indices) + d->first_index;
        const u32 step = t->strips ? 2u : 3u;
        u32 need = 0;
        for (u32 j = 0; j < d->num_groups; ++j) need += g[j].num_inds / step / BG3_CLUSTER_MIN_STEPS + 1u;
        if (r->clusters + need > r->cluster_room) {
            const u32 room = r->clusters + need + r->cluster_room / 2u;
            Bg3Cluster *c = realloc(r->cluster, room * sizeof *c);
            if (!c) { L->cut_failed = true; break; }
            r->cluster = c;
            r->cluster_room = room;
        }
        const u32 before = r->clusters;
        u32 at = 0;
        bool fits = true;
        for (u32 j = 0; j < d->num_groups; ++j) {
            const u32 n = bg3_cluster_run(BG3_AT(L->file, Bg3Vertex, sg[d->segment].verts), ix + at,
                                          g[j].num_inds, t->strips, r->cluster + r->clusters);
            fits &= n <= 0xffffu;
            r->cluster_count[d->first_group + j] = (u16)n;
            r->clusters += n;
            at += g[j].num_inds;
        }
        if (!fits) { r->clusters = before; L->cut_failed = true; break; }
        r->cut_draws++;
        steps -= at / step < steps ? at / step : steps;
    }
    if (!L->cut_failed && L->cut_tree < 3u * L->num_trees) return;
    L->cut_logged = true;
    u32 n = 0;
    for (u32 i = 0; i < L->num_trees; ++i) n += L->tree[i].clusters;
    gk_logf("BG3 %s cut into pieces=%lu bytes=%lu%s", L->name, (unsigned long)n,
            (unsigned long)(n * sizeof(Bg3Cluster)), L->cut_failed ? " (no memory for more)" : "");
}
#endif

/* A draw's vertices, texture and mode. */
static void bg3_bind_draw(Bg3Level *L, Bg3TreeRt *r, const Bg3Segment *sg, const Bg3Draw *d, bool env,
                          u32 *bound_seg)
{
    if (*bound_seg != d->segment) {
        C3D_BufInfo *bi = C3D_GetBufInfo();
        BufInfo_Init(bi);
        BufInfo_Add(bi, BG3_AT(L->file, u8, sg[d->segment].verts), sizeof(Bg3Vertex), 2, 0x10);
        if (env)
            BufInfo_Add(bi, BG3_AT(L->file, u8, sg[d->segment].envmap),
                        sizeof(Bg3EnvVertex), 2, 0x32);
        else
            BufInfo_Add(bi, r->seg_colors[d->segment], 4, 1, 0x2);
        *bound_seg = d->segment;
    }
    const u32 mode = d->mode;
    const u32 vw = ((mode >> 5) & 1u) | (((mode >> 23) & 1u) << 1);
    C3D_Tex *tx = &L->tex[(u32)d->tex * BG3_TEX_VIEWS + vw];
    C3D_TexSetFilter(tx, (mode & (1u << 6)) ? GPU_LINEAR : GPU_NEAREST, GPU_NEAREST);
    C3D_TexBind(0, tx);
    /* (textures of the shiny passes keep their own alpha) */
    if (!env) {
        bg3_ground_scale(bg3_textures(L->file)[d->tex].alpha_max);
        bg3_again_on = bg3_ground_mode(mode);
    } else bg3_apply_mode(mode);
}

#if JAK_BG3_FAST
static Bg3ClusterPlane bg3_piece_planes[4]; /* this frame's view */

/* A run waiting to be drawn, counted by where its triangles start, which
 * grows while pieces follow one another. Up to BG3_GAP_STEPS steps outside
 * the view between two pieces are sent with them, which costs the GPU less
 * than another draw does the CPU; ones that the game's own tests leave out
 * never are. */
enum { BG3_GAP_STEPS = 16 };
typedef struct { u32 start, end, limit; bool gap_ok; } Bg3Run; /* limit: its last group's end */

/* The colours of vertices first to last of a segment, brought up to date. */
typedef struct { u32 from, to; } Bg3Span; /* bytes written, still in the CPU cache */
static inline void bg3_fresh_colors(const Bg3Level *L, Bg3TreeRt *r, const Bg3Segment *sg, u32 s,
                                    u32 first, u32 last, Bg3Span *wrote)
{
    u8 *old = r->old_colors[s];
    for (u32 b = first / BG3_COLOR_BLOCK; b <= last / BG3_COLOR_BLOCK; ++b) {
        if (!old[b]) continue;
        old[b] = 0;
        const u32 v = b * BG3_COLOR_BLOCK, all = sg[s].num_verts;
        const u32 end = v + BG3_COLOR_BLOCK < all ? v + BG3_COLOR_BLOCK : all;
        WORLD_SPAN_FROM();
        bg3_expand_colors_part(L->file, sg + s, r->pal, r->seg_colors[s], v, end);
        WORLD_SPAN_TO(ground_colours);
        if (wrote->from >= wrote->to) *wrote = (Bg3Span){v * 4u, end * 4u};
        else {
            if (v * 4u < wrote->from) wrote->from = v * 4u;
            if (end * 4u > wrote->to) wrote->to = end * 4u;
        }
    }
}

static void bg3_draw_pieces(Bg3Level *L, Bg3TreeRt *r, const u8 *choice, bool env)
{
    const Bg3Tree *t = r->t;
    const u8 *ic = L->tree[r->lod_owner].inst_choice;
    const Bg3Segment *sg = BG3_AT(L->file, Bg3Segment, t->segments);
    const Bg3Draw *d = BG3_AT(L->file, Bg3Draw, t->draws);
    const Bg3Group *g = BG3_AT(L->file, Bg3Group, t->groups);
    u32 bound_seg = 0xffffffffu;
    const Bg3Cluster *c = r->cluster; /* the group's first piece */
    const bool strips = t->strips;
    const u32 step = strips ? 2u : 3u;
    const bool lit = !env && t->tod_colors; /* the shiny pass has its own colours */
    Bg3Span wrote = {0};
    u32 wrote_seg = 0;
#define BG3_COLORS_OUT() do { \
            if (wrote.to > wrote.from) \
                GSPGPU_FlushDataCache(r->seg_colors[wrote_seg] + wrote.from, wrote.to - wrote.from); \
            wrote = (Bg3Span){0}; } while (0)
    for (u32 k = 0; k < t->num_draws; ++k) {
        const u16 *count = k < r->cut_draws ? r->cluster_count + d[k].first_group : NULL;
        if (d[k].tex < 0) {
            L->skipped_anim++;
            for (u32 j = 0; count && j < d[k].num_groups; ++j) c += count[j];
            continue;
        }
        const u16 *ix = BG3_AT(L->file, u16, sg[d[k].segment].indices);
        if (wrote_seg != d[k].segment) {
            BG3_COLORS_OUT();
            wrote_seg = d[k].segment;
        }
        Bg3Run run = {0};
        bool any = false;
        u32 at = d[k].first_index;
#define BG3_RUN_OUT() do { \
            if (run.end > run.start) { \
                const bool again = any; \
                if (!any) { bg3_bind_draw(L, r, sg, d + k, env, &bound_seg); any = true; } \
                /* a strip's last triangles end two indices on */ \
                const u32 to = strips && run.end + 2u <= run.limit ? run.end + 2u : run.end; \
                bg3_elements(strips ? GPU_TRIANGLE_STRIP : GPU_TRIANGLES, ix + run.start, to - run.start, again); \
                L->tris += (u32)((float)(run.end - run.start) * r->tris_per_index); \
                L->calls++; \
            } } while (0)
#define BG3_RUN_ADD(from, len) do { \
            if (run.end > run.start && ((from) == run.end || \
                (run.gap_ok && (from) - run.end <= step * BG3_GAP_STEPS))) run.end = (from) + (len); \
            else { BG3_RUN_OUT(); run.start = (from); run.end = (from) + (len); } \
            run.limit = at + gg->num_inds; \
            run.gap_ok = true; } while (0)
        for (u32 j = 0; j < d[k].num_groups; ++j) {
            const Bg3Group *gg = g + d[k].first_group + j;
            const bool on = bg3_group_on(t, gg, choice, ic);
            const u32 n = count ? count[j] : 0u;
            if (!on) run.gap_ok = false;
            else if (!n) { /* not cut yet */
                if (lit) bg3_fresh_colors(L, r, sg, wrote_seg, 0, sg[wrote_seg].num_verts - 1u, &wrote);
                BG3_RUN_ADD(at, gg->num_inds);
            }
            else {
                u32 from = at;
                for (u32 i = 0; i < n; ++i) {
                    const u32 len = c[i].num_steps * step;
                    if (bg3_cluster_visible(c + i, bg3_piece_planes)) {
                        if (lit) bg3_fresh_colors(L, r, sg, wrote_seg, c[i].first_vert, c[i].last_vert, &wrote);
                        BG3_RUN_ADD(from, len);
                    } else { L->pieces_out++; L->tris_out += (u32)((float)len * r->tris_per_index); }
                    from += len;
                }
                L->pieces += n;
            }
            c += n;
            at += gg->num_inds;
        }
        BG3_RUN_OUT();
        bg3_draw_done(L, d[k].mode, strips ? GPU_TRIANGLE_STRIP : GPU_TRIANGLES);
#undef BG3_RUN_ADD
#undef BG3_RUN_OUT
    }
    BG3_COLORS_OUT();
#undef BG3_COLORS_OUT
}
#endif

/* What the game's choice of each tie instance's model reads, as its own
 * camera code left it this frame (cam-update.gc): *math-camera* camera-rot,
 * *instance-tie-work* hmge-d z and guard-plane. */
static bool bg3_tie_view(Bg3TieView *v)
{
    const u32 c = gk_sym_value("*math-camera*"), w = gk_sym_value("*instance-tie-work*");
    if (!source_vs_span(c + 364u, 64) || (c + 364u) % 16u || !source_vs_span(w, 192) || w % 16u) return false;
    memcpy(v->camera_rot, gk_ee_base + c + 364u, sizeof v->camera_rot);
    memcpy(&v->near_z, gk_ee_base + w + 24u, 4);
    memcpy(v->guard, gk_ee_base + w + 128u, sizeof v->guard);
    /* before the camera has run once: nothing to go by */
    if (!(v->near_z > 0.f) || !(v->camera_rot[0][2] != 0.f || v->camera_rot[1][2] != 0.f || v->camera_rot[2][2] != 0.f))
        return false;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            if (!isfinite(v->camera_rot[i][j]) || !isfinite(v->guard[i][j])) return false;
    return true;
}

/* An owner tree with tie_lod: its instances' models this frame. */
static void bg3_tie_pick(Bg3Level *L, Bg3TreeRt *r, const u8 *node_choice, const float planes[4][4],
                         const u8 *occlusion, const Bg3TieView *view)
{
    if (!view && !L->tie_view_logged) {
        L->tie_view_logged = true;
        gk_logf("BG3 %s tie models: the game's camera could not be read, every instance takes model 0", L->name);
    }
    bg3_tie_choose(L->file, r->t, view, planes, occlusion, node_choice, r->inst_choice);
    const Bg3TieLod *lod = BG3_AT(L->file, Bg3TieLod, r->t->tie_lod);
    for (u32 k = 0; k < lod->num_instances; ++k) L->tie_models[r->inst_choice[k] < 4u ? r->inst_choice[k] : 4u]++;
}

/* One tree's draws: the index runs whose groups belong to the detail level
 * this tree is (choice per node). env: a tie envmap second-draw tree, with
 * its Bg3EnvVertex buffer in place of the colours. */
static void bg3_draw_tree_runs(Bg3Level *L, Bg3TreeRt *r, const u8 *choice, bool env)
{
#if JAK_BG3_FAST
    bg3_draw_pieces(L, r, choice, env);
#else
    const Bg3Tree *t = r->t;
    const Bg3Segment *sg = BG3_AT(L->file, Bg3Segment, t->segments);
    const Bg3Draw *d = BG3_AT(L->file, Bg3Draw, t->draws);
    const Bg3Group *g = BG3_AT(L->file, Bg3Group, t->groups);
    u32 bound_seg = 0xffffffffu;
    for (u32 k = 0; k < t->num_draws; ++k) {
        if (d[k].tex < 0) { L->skipped_anim++; continue; }
        /* Which index ranges of this draw belong to this detail level. */
        u32 at = d[k].first_index, run = 0, run_start = 0;
        bool any = false;
        for (u32 j = 0; j <= d[k].num_groups; ++j) {
            bool on = false;
            u32 len = 0;
            if (j < d[k].num_groups) {
                const Bg3Group *gg = g + d[k].first_group + j;
                len = gg->num_inds;
                on = bg3_group_on(t, gg, choice, L->tree[r->lod_owner].inst_choice);
            }
            if (on) {
                if (!run) run_start = at;
                run += len;
            } else if (run) {
                const bool again = any;
                if (!any) {
                    bg3_bind_draw(L, r, sg, d + k, env, &bound_seg);
                    any = true;
                }
                const u16 *ix = BG3_AT(L->file, u16, sg[d[k].segment].indices);
                bg3_elements(t->strips ? GPU_TRIANGLE_STRIP : GPU_TRIANGLES, ix + run_start, run, again);
                L->tris += (u32)((float)run * r->tris_per_index);
                L->calls++;
                run = 0;
            }
            at += len;
        }
        bg3_draw_done(L, d[k].mode, t->strips ? GPU_TRIANGLE_STRIP : GPU_TRIANGLES);
    }
#endif
}

#if JAK_BG3_ENVMAP
/* Tie3's envmap second draw for the trees of one kind: etie.vert's texture
 * coordinates from the camera-space point and normal (*math-camera*
 * camera-rot), colour = the prototype's tint * the game's envmap colour
 * (*time-of-day-context* current-sun env-color, / 128, * 2 for jak 1), as
 * pc-add-tie-envmap-info sends it. Returns whether it changed the program. */
static bool bg3_draw_envmap_second(Bg3Level *L, u8 kind, const C3D_Mtx *proj, const C3D_Mtx *view)
{
    bool any_tree = false;
    for (u32 i = 0; i < L->num_trees; ++i) any_tree |= L->tree[i].t->kind == kind && L->tree[i].drawable;
    if (!any_tree) return false;
    static u32 tod_t;
    if (!tod_t) tod_t = gk_type_offset("time-of-day-context");
    const u32 c = gk_sym_value("*math-camera*"), ctx = gk_sym_value("*time-of-day-context*");
    /* camera-rot at 364 (as merc reads it); env-color at layout 96 */
    if (!bg3_etie_ready || !tod_t || !source_vs_span(c + 364u, 64) || (c + 364u) % 16u ||
        !source_vs_span(ctx, 112u) || source_vs_word(ctx - 4) != tod_t) {
        for (u32 i = 0; i < L->num_trees; ++i) L->skipped_envmap += L->tree[i].t->kind == kind;
        return false;
    }
    float cr[4][4], envc[4];
    memcpy(cr, gk_ee_base + c + 364u, sizeof cr);
    memcpy(envc, gk_ee_base + ctx + 92u, sizeof envc);
    C3D_BindProgram(&bg3_etie_program);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, bg3_etie_u_proj, proj);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, bg3_etie_u_view, view);
    /* camera = c0 * x + c1 * y + c2 * z + c3, x in game units = meters * 4096 */
    C3D_FVec *cu = C3D_FVUnifWritePtr(GPU_VERTEX_SHADER, bg3_etie_u_cam, 3);
    C3D_FVec *nu = C3D_FVUnifWritePtr(GPU_VERTEX_SHADER, bg3_etie_u_camn, 3);
    for (int r = 0; r < 3; ++r) {
        cu[r].x = cr[0][r] * 4096.f; cu[r].y = cr[1][r] * 4096.f;
        cu[r].z = cr[2][r] * 4096.f; cu[r].w = cr[3][r];
        nu[r].x = cr[0][r]; nu[r].y = cr[1][r]; nu[r].z = cr[2][r]; nu[r].w = 0.f;
    }
    /* Tie3: env-color / 128 * 2; halved here, the combiner doubles back */
    C3D_FVUnifSet(GPU_VERTEX_SHADER, bg3_etie_u_env, envc[0] / 128.f, envc[1] / 128.f,
                  envc[2] / 128.f, envc[3] / 128.f);
    C3D_AttrInfo *ai = C3D_GetAttrInfo();
    AttrInfo_Init(ai);
    AttrInfo_AddLoader(ai, 0, GPU_FLOAT, 3);          /* position */
    AttrInfo_AddLoader(ai, 1, GPU_SHORT, 2);          /* st, unused */
    AttrInfo_AddLoader(ai, 2, GPU_SHORT, 4);          /* packed normal */
    AttrInfo_AddLoader(ai, 3, GPU_UNSIGNED_BYTE, 4);  /* tint */
    /* etie.frag: colour = vertex colour * texture */
    C3D_TexEnv *te = C3D_GetTexEnv(0);
    C3D_TexEnvInit(te);
    C3D_TexEnvSrc(te, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
    C3D_TexEnvFunc(te, C3D_Both, GPU_MODULATE);
    C3D_TexEnvScale(te, C3D_Both, GPU_TEVSCALE_2);
    C3D_TexEnvInit(C3D_GetTexEnv(1));
    bound_tex_id = -2;
    for (u32 i = 0; i < L->num_trees; ++i) {
        Bg3TreeRt *r = &L->tree[i];
        if (r->t->kind != kind || !r->drawable) continue;
        bg3_draw_tree_runs(L, r, L->choice + (size_t)r->lod_owner * L->max_nodes, true);
        L->envmap_trees++;
    }
    return true;
}
#endif

/* One level to draw this frame. dists: *tfrag-work* frag-dists in game
 * units (game's own values); itimes: the level's mood itimes. */
typedef struct {
    Bg3Level *L;
    const float *dists;
    const int32_t (*itimes)[4];
    const u8 *occlusion;
} Bg3View;

/* The ground of the levels in v, in the order the game holds them. */
static bool bg3_draw(const C3D_Mtx *proj, const C3D_Mtx *view, const Bg3View *v, u32 n)
{
    if (!n || !bg3_ready) return false;
    for (u32 q = 0; q < n; ++q) if (!v[q].L->loaded) return false;
    C3D_Mtx clip;
    Mtx_Multiply(&clip, proj, view);
    float clip_rows[4][4], view_rows[4][4], planes[4][4];
    bg3_mtx_rows(&clip, clip_rows);
    bg3_mtx_rows(view, view_rows);
    bg3_planes_from_clip(clip_rows, planes);
#if JAK_BG3_FAST
    bg3_cluster_planes(planes, bg3_piece_planes);
    for (u32 q = 0; q < n; ++q) bg3_cut_some(v[q].L, 8000u);
#endif

    Bg3TieView tie_view;
    const bool tie_view_ok = bg3_tie_view(&tie_view);
    /* Per most-detailed tree: node visibility and detail choice. */
    for (u32 q = 0; q < n; ++q) {
        Bg3Level *L = v[q].L;
        float dists_m[4];
        for (int i = 0; i < 4; ++i) dists_m[i] = v[q].dists[i] / 4096.f;
        for (u32 i = 0; i < L->num_trees; ++i) {
            Bg3TreeRt *r = &L->tree[i];
            if (r->t->geo != 0) continue;
            u8 *choice = L->choice + (size_t)i * L->max_nodes;
#if JAK_BG3_FAST
            if (r->lod_owner != (int)i) continue; /* another tree's, the same */
            const Bg3Node *node = BG3_AT(L->file, Bg3Node, r->t->nodes);
            const bool scenery = r->t->kind >= BG3_KIND_TIE_NORMAL;
            const u8 *seen = v[q].occlusion;
            for (u32 k = r->node_first; k < r->node_end; ++k) {
                const u16 id = node[k].my_id;
                if ((seen && (id == 0xffffu || !(seen[id / 8u] & (1u << (7u - (id & 7u)))))) ||
                    !bg3_sphere_in_planes(node[k].sphere, planes)) choice[k] = 3u;
                else if (scenery) choice[k] = 0u;
                else choice[k] = (u8)bg3_pick_geo(bg3_view_dist(view_rows[2], node[k].sphere),
                                                  node[k].sphere[3] / 4096.f, dists_m);
            }
            if (r->inst_choice)
                bg3_tie_pick(L, r, choice, planes, v[q].occlusion, tie_view_ok ? &tie_view : NULL);
            continue;
#endif
            bg3_cull_nodes_planes(L->file, r->t, planes, v[q].occlusion, L->vis);
            const Bg3Node *nd = BG3_AT(L->file, Bg3Node, r->t->nodes);
            const bool tie = r->t->kind >= BG3_KIND_TIE_NORMAL; /* tie and shrub */
            for (u32 k = 0; k < r->t->num_nodes; ++k) {
                /* 3 = not visible. tfrag follows the game's detail rule; tie is
                   drawn at its most detailed level, as Tie3 with lod-force-tie 0. */
                if (!L->vis[k]) choice[k] = 3u;
                else if (tie) choice[k] = 0u;
                else choice[k] = (u8)bg3_pick_geo(bg3_view_dist(view_rows[2], nd[k].sphere),
                                                  nd[k].sphere[3] / 4096.f, dists_m);
            }
            if (r->inst_choice)
                bg3_tie_pick(L, r, choice, planes, v[q].occlusion, tie_view_ok ? &tie_view : NULL);
        }
    }

    WORLD_LAP(ground_test);
    const C3D_AttrInfo saved_attrs = *C3D_GetAttrInfo();
    C3D_BindProgram(&bg3_program);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, bg3_u_proj, proj);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, bg3_u_view, view);
    bg3_alpha_max = 0;
    bg3_ground_scale(255);
    C3D_AttrInfo *ai = C3D_GetAttrInfo();
    AttrInfo_Init(ai);
    AttrInfo_AddLoader(ai, 0, GPU_FLOAT, 3);
    AttrInfo_AddLoader(ai, 1, GPU_SHORT, 2);
    AttrInfo_AddLoader(ai, 2, GPU_UNSIGNED_BYTE, 4);
    /* texture x vertex colour; PS2 modulate doubles colour, and alpha twice
       more because both factors use 0x80 as one. */
    C3D_TexEnv *env = C3D_GetTexEnv(0);
    C3D_TexEnvInit(env);
    C3D_TexEnvSrc(env, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
    C3D_TexEnvFunc(env, C3D_Both, GPU_MODULATE);
    C3D_TexEnvScale(env, C3D_RGB, GPU_TEVSCALE_2);
    C3D_TexEnvScale(env, C3D_Alpha, GPU_TEVSCALE_4);
    bg3_decal = false;
    C3D_TexEnvInit(C3D_GetTexEnv(1));
#if JAK_FOG
    /* tfrag3, tie3 and shrub apply fog to every draw */
    fog_frame();
    if (bg3_u_fog_row < 0 || bg3_u_fog_clamp < 0) fog_now.valid = false;
    if (fog_now.valid) {
        C3D_FVUnifSet(GPU_VERTEX_SHADER, bg3_u_fog_row, fog_now.world_row[0], fog_now.world_row[1],
                      fog_now.world_row[2], fog_now.world_row[3]);
        C3D_FVUnifSet(GPU_VERTEX_SHADER, bg3_u_fog_clamp, fog_now.min, fog_now.max, -1.f / 255.f, 0.f);
    }
    fog_stage(true);
#endif

    /* jak 1's buckets in OpenGOAL: the tfrag bucket draws normal and lowres
     * trees, the trans bucket trans and lowres trans trees, each in the
     * level's tree order (TFragment with {NORMAL, LOWRES}, SkyBlendHandler
     * with {TRANS, LOWRES_TRANS}). 0xff = no second kind. */
    static const u8 order[] = {BG3_KIND_NORMAL, BG3_KIND_DIRT, BG3_KIND_ICE, BG3_KIND_TIE_NORMAL,
                               BG3_KIND_SHRUB, BG3_KIND_TRANS, BG3_KIND_TIE_TRANS,
                               BG3_KIND_WATER, BG3_KIND_TIE_WATER};
#if JAK_BG3_LOWRES
    static const u8 also[] = {BG3_KIND_LOWRES, 0xff, 0xff, 0xff, 0xff, BG3_KIND_LOWRES_TRANS, 0xff, 0xff, 0xff};
#endif
    /* and its bucket order over the levels: each one's ground and scenery,
     * each one's grass, then each one's blended draws */
    static const u8 group_end[] = {4, 5, 9};
    for (u32 group = 0, begin = 0; group < sizeof group_end; begin = group_end[group++])
    for (u32 q = 0; q < n; ++q)
    for (u32 pass = begin; pass < group_end[group]; ++pass) {
        Bg3Level *L = v[q].L;
        const int32_t (*itimes)[4] = v[q].itimes;
        for (u32 i = 0; i < L->num_trees; ++i) {
            Bg3TreeRt *r = &L->tree[i];
            const Bg3Tree *t = r->t;
#if JAK_BG3_LOWRES
            if ((t->kind != order[pass] && t->kind != also[pass]) || !r->drawable) continue;
#else
            if (t->kind != order[pass] || !r->drawable) continue;
#endif
            const u8 *choice = L->choice + (size_t)r->lod_owner * L->max_nodes;
            WORLD_LAP(ground_draw);
            bg3_update_colors(L, r, itimes);
            WORLD_LAP(ground_light);
            const float st = 1.f / (float)(1u << t->st_shift);
            C3D_FVUnifSet(GPU_VERTEX_SHADER, bg3_u_tex, st, st, 0.f, 0.f);
            bg3_draw_tree_runs(L, r, choice, false);
        }
        WORLD_LAP(ground_draw);
        if (order[pass] == BG3_KIND_TIE_NORMAL) bg3_draw_wind(L, view, planes, itimes);
        WORLD_LAP(ground_wind);
        /* Tie3 draws each envmap category's second draw right after its
         * first draw; the first draws are in the tie passes above. */
        const u8 second = order[pass] == BG3_KIND_TIE_NORMAL ? BG3_KIND_TIE_ENVMAP_SECOND
                        : order[pass] == BG3_KIND_TIE_TRANS ? BG3_KIND_TIE_ENVMAP_SECOND_TRANS
                        : order[pass] == BG3_KIND_TIE_WATER ? BG3_KIND_TIE_ENVMAP_SECOND_WATER : 0;
#if JAK_BG3_ENVMAP
        if (second && bg3_draw_envmap_second(L, second, proj, view)) {
            /* back to the ground program and its state */
            C3D_BindProgram(&bg3_program);
            C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, bg3_u_proj, proj);
            C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, bg3_u_view, view);
            bg3_alpha_max = 0;
            bg3_ground_scale(255);
            ai = C3D_GetAttrInfo(); /* again: citro3d sends state only after a fresh get */
            AttrInfo_Init(ai);
            AttrInfo_AddLoader(ai, 0, GPU_FLOAT, 3);
            AttrInfo_AddLoader(ai, 1, GPU_SHORT, 2);
            AttrInfo_AddLoader(ai, 2, GPU_UNSIGNED_BYTE, 4);
            env = C3D_GetTexEnv(0);
            C3D_TexEnvInit(env);
            C3D_TexEnvSrc(env, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
            C3D_TexEnvFunc(env, C3D_Both, GPU_MODULATE);
            C3D_TexEnvScale(env, C3D_RGB, GPU_TEVSCALE_2);
            C3D_TexEnvScale(env, C3D_Alpha, GPU_TEVSCALE_4);
            bg3_decal = false;
            C3D_TexEnvInit(C3D_GetTexEnv(1));
#if JAK_FOG
            if (fog_now.valid) {
                C3D_FVUnifSet(GPU_VERTEX_SHADER, bg3_u_fog_row, fog_now.world_row[0], fog_now.world_row[1],
                              fog_now.world_row[2], fog_now.world_row[3]);
                C3D_FVUnifSet(GPU_VERTEX_SHADER, bg3_u_fog_clamp, fog_now.min, fog_now.max, -1.f / 255.f, 0.f);
            }
            fog_stage(true);
#endif
        }
#else
        if (second)
            for (u32 i = 0; i < L->num_trees; ++i)
                L->skipped_envmap += L->tree[i].t->kind == second;
#endif
        WORLD_LAP(ground_shine);
    }
    bg3_restore_stock(proj, view, &saved_attrs);
    (void)env;
    for (u32 q = 0; q < n; ++q) {
        Bg3Level *L = v[q].L;
#if !JAK_BG3_LOWRES
    for (u32 i = 0; i < L->num_trees; ++i) {
        const u8 k = L->tree[i].t->kind;
        if (k == BG3_KIND_LOWRES || k == BG3_KIND_LOWRES_TRANS) L->skipped_lowres++;
    }
#endif
    if (++L->frames == 120u) {
#if JAK_BG3_FAST
        gk_logf("BG3 %s outside the view: tris_per_frame=%lu pieces=%lu of %lu", L->name,
                (unsigned long)(L->tris_out / 120u), (unsigned long)(L->pieces_out / 120u),
                (unsigned long)(L->pieces / 120u));
        L->tris_out = L->pieces_out = L->pieces = 0;
#endif
        if (L->tie_models[0] + L->tie_models[1] + L->tie_models[2] + L->tie_models[3] + L->tie_models[4])
            gk_logf("BG3 %s tie instances per frame by model: 0=%lu 1=%lu 2=%lu 3=%lu hidden=%lu", L->name,
                    (unsigned long)(L->tie_models[0] / 120u), (unsigned long)(L->tie_models[1] / 120u),
                    (unsigned long)(L->tie_models[2] / 120u), (unsigned long)(L->tie_models[3] / 120u),
                    (unsigned long)(L->tie_models[4] / 120u));
        memset(L->tie_models, 0, sizeof L->tie_models);
#if JAK_BG3_ENVMAP
        gk_logf("BG3 %s envmap_trees_drawn=%lu", L->name, (unsigned long)(L->envmap_trees / 120u));
        L->envmap_trees = 0;
#endif
#if JAK_BG3_LOWRES
        gk_logf("BG3 %s frames=120 tris_per_frame=%lu calls_per_frame=%lu anim_draws_skipped=%lu envmap_trees_skipped=%lu",
                L->name, (unsigned long)(L->tris / 120u), (unsigned long)(L->calls / 120u),
                (unsigned long)(L->skipped_anim / 120u), (unsigned long)(L->skipped_envmap / 120u));
#else
        gk_logf("BG3 %s frames=120 tris_per_frame=%lu calls_per_frame=%lu anim_draws_skipped=%lu lowres_trees_skipped=%lu envmap_trees_skipped=%lu",
                L->name, (unsigned long)(L->tris / 120u), (unsigned long)(L->calls / 120u),
                (unsigned long)(L->skipped_anim / 120u), (unsigned long)(L->skipped_lowres / 120u),
                (unsigned long)(L->skipped_envmap / 120u));
#endif
#if JAK_BG3_LOWRES
        L->frames = L->tris = L->calls = L->skipped_anim = L->skipped_envmap = 0;
#else
        L->frames = L->tris = L->calls = L->skipped_anim = L->skipped_lowres = L->skipped_envmap = 0;
#endif
    }
    }
    return true;
}
#endif
