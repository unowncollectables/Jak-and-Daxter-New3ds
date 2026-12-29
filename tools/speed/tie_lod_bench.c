/* Scenery with all four of its models (TIE-DISTANCE.md), drawn by the game
 * tree's own native-bg3.inc and the real citro3d, for ARM, on the Unicorn
 * emulator: a made-up level of tie instances, each a ball with fewer rings in
 * each model, under leaf nodes; the game's camera in its own memory
 * (*math-camera* camera-rot, *instance-tie-work* hmge-d and guard-plane) as
 * its camera code leaves it. For every frame of a camera walk, the GPU's
 * draws are read back and each triangle traced to its instance and model:
 * every instance in view is drawn in the model bg3_tie_geom gives it, by
 * that model's tree alone, whole (without JAK_BG3_FAST, or no more than
 * whole with it, which leaves out pieces outside the view); a hidden one not
 * at all. tie_lod_check.sh builds it with and without JAK_BG3_FAST. */
#include <3ds.h>
#include <citro3d.h>
#include <malloc.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* what main.c has before native-bg3.inc */
static void gk_logf(const char *f, ...) { va_list a; va_start(a, f); vfprintf(stderr, f, a); va_end(a); fputc('\n', stderr); }
#define GK_SYMTAB_OFF 0x147d24u
#define GK_EE_SIZE (1u << 20)
static u8 ee_mem[GK_EE_SIZE], *gk_ee_base = ee_mem;
enum { CAM = 0x10004, WORK = 0x11000 }; /* *math-camera* (a basic), *instance-tie-work* */
static u32 gk_sym_value(const char *n)
{
    if (!strcmp(n, "*math-camera*")) return CAM;
    if (!strcmp(n, "*instance-tie-work*")) return WORK;
    return 0;
}
static u32 gk_type_offset(const char *n) { (void)n; return 0; }
static bool source_vs_span(u32 p, size_t n) { return p && p < GK_EE_SIZE && p + n <= GK_EE_SIZE; }
static u32 source_vs_word(u32 p) { u32 w; memcpy(&w, gk_ee_base + p, 4); return w; }
static void cmdbufGuard(void) {}
static void gpu_drain(void) {}
static shaderProgram_s program;
static int uLoc_projection, uLoc_modelView, bound_tex_id;
static bool source_original_rgb_active, source_lake_color_active;
static u32 applied_state;
#define WORLD_LAP(n) ((void)0)
#define WORLD_SPAN_FROM() ((void)0)
#define WORLD_SPAN_TO(n) ((void)0)
#include "bg3_runtime.c"
#include "native-bg3.inc"

/* The system calls the libraries above end in. */
static u8 *arena, *arena_at;
enum { ARENA = 34 << 20 };
void *linearMemAlign(size_t n, size_t a)
{
    u8 *p = (u8 *)(((uintptr_t)arena_at + a - 1u) & ~(uintptr_t)(a - 1u));
    if (p + n > arena + ARENA) { fprintf(stderr, "arena full\n"); exit(1); }
    arena_at = p + n;
    return p;
}
void *linearAlloc(size_t n) { return linearMemAlign(n, 128); }
void linearFree(void *p) { (void)p; }
u32 linearSpaceFree(void) { return 64u << 20; }
void *vramAlloc(size_t n) { (void)n; return NULL; }
void vramFree(void *p) { (void)p; }
u32 vramSpaceFree(void) { return 0; }
u32 __ctru_heap_size;
u32 osConvertVirtToPhys(const void *p) { return (u32)((const u8 *)p - arena) + 0x18000000u; }
Result GSPGPU_FlushDataCache(const void *p, u32 n) { (void)p; (void)n; return 0; }
void C3Di_RenderQueueInit(void) {}
void C3Di_RenderQueueExit(void) {}
void C3Di_RenderQueueWaitDone(void) {}
void C3Di_RenderQueueEnableVBlank(void) {}
void C3Di_RenderQueueDisableVBlank(void) {}
void C3D_SyncTextureCopy(u32 *a, u32 b, u32 *c, u32 d, u32 e, u32 f) { (void)a; (void)b; (void)c; (void)d; (void)e; (void)f; }
void C3D_FrameSync(void) {}
void aptHook(aptHookCookie *c, aptHookFn f, void *p) { (void)c; (void)f; (void)p; }
void aptUnhook(aptHookCookie *c) { (void)c; }
void svcBreak(UserBreakType t) { (void)t; exit(1); }
bool gspHasGpuRight(void) { return true; }

/* ---- the made-up level ---- */
static u32 rnd_at = 12345u;
static float rnd(float a, float b) { rnd_at = rnd_at * 1664525u + 1013904223u; return a + (b - a) * (float)(rnd_at >> 8) / 16777216.f; }
static u8 *lv;
static u32 lv_at;
static void *put(size_t n, u32 *at) { lv_at = (lv_at + 15u) & ~15u; *at = lv_at; void *p = lv + lv_at; lv_at += n; return p; }
static float ground_at(float x, float z) { return 18.f * sinf(x * .021f) + 11.f * cosf(z * .033f) + 3.f * sinf((x + z) * .17f); }

enum { CELLS = 16, CELL_M = 30, LEAVES = CELLS * CELLS, NODES = 1 + LEAVES, FIRST_ID = 264, INSTANCES = 600,
       PROTOS = 6, DRAWS = 12, GEOS = 4 };
static Bg3TieInstance inst[INSTANCES];
static Bg3TieProto proto[PROTOS];
static u32 ball_tris[GEOS];             /* each model's triangles (the same for every instance) */
static u32 idx_at[GEOS], idx_n[GEOS];   /* each tree's indices in the file */
static u16 *vert_inst[GEOS];            /* each tree's vertices: their instance */

typedef struct { Bg3Tree *t; Bg3Segment *sg; Bg3Vertex *v; u16 *ix, *ci; Bg3Draw *d; Bg3Group *g; u32 nv, ni, nd, ng, tris; } Tb;
static void tree_begin(Tb *b, Bg3Tree *t, u8 geo, u32 verts, u32 idx, u32 draws, u32 groups, u32 colors)
{
    memset(b, 0, sizeof *b); memset(t, 0, sizeof *t);
    b->t = t; t->kind = BG3_KIND_TIE_NORMAL; t->geo = geo; t->st_shift = 10; t->num_segments = 1; t->strips = 1;
    b->sg = put(sizeof *b->sg, &t->segments);
    b->v = put(verts * sizeof *b->v, &b->sg->verts); b->ci = put(verts * 2u, &b->sg->color_index);
    b->ix = put(idx * 2u, &b->sg->indices);
    b->d = put(draws * sizeof *b->d, &t->draws); b->g = put(groups * sizeof *b->g, &t->groups);
    t->tod_colors = colors; t->tod_size = (colors + 3u) / 4u * 128u;
    u8 *tod = put(t->tod_size, &t->tod);
    for (u32 i = 0; i < t->tod_size; ++i) tod[i] = (u8)rnd(0, 256);
}
static u16 vert(Tb *b, float x, float y, float z, u16 who)
{
    b->v[b->nv] = (Bg3Vertex){x, y, z, (int16_t)rnd(-3000, 3000), (int16_t)rnd(-3000, 3000)};
    b->ci[b->nv] = (u16)((u32)rnd(0, 200) % b->t->tod_colors);
    vert_inst[b->t->geo][b->nv] = who;
    return (u16)b->nv++;
}
/* one strip, as fr3_to_bg3.cpp joins them */
static void strip(Tb *b, const u16 *s, u32 n)
{
    const u32 from = b->ni;
    if (b->ni > b->d[b->nd - 1u].first_index) b->ix[b->ni - 1u] = s[0];
    for (u32 i = 0; i < n; ++i) b->ix[b->ni++] = s[i];
    for (u32 k = 0; k < 2u + n % 2u; ++k) b->ix[b->ni++] = s[n - 1u];
    b->g[b->ng - 1u].num_inds += b->ni - from;
    b->tris += n - 2u;
}
/* half of a ball (top or bottom rings), the instance's model geo */
static void half_ball(Tb *b, u32 i, u32 rings, bool top)
{
    const float x = inst[i].sphere[0] / 4096.f, y0 = inst[i].sphere[1] / 4096.f, z = inst[i].sphere[2] / 4096.f,
                size = inst[i].sphere[3] / 4096.f;
    const u32 around = 8, first = b->nv;
    const u32 r0 = top ? 0u : rings / 2u, r1 = top ? rings / 2u : rings;
    for (u32 r = r0; r <= r1; ++r) for (u32 k = 0; k < around; ++k) {
        const float a = 3.14159f * (float)r / (float)rings, c = 6.28319f * (float)k / (float)around;
        vert(b, x + size * sinf(a) * cosf(c), y0 + size * cosf(a), z + size * sinf(a) * sinf(c), (u16)i);
    }
    for (u32 r = 0; r < r1 - r0; ++r) {
        u16 s[2 * 8 + 3];
        u32 n = 0;
        for (u32 k = 0; k <= around; ++k) {
            const u32 at = first + r * around + k % around;
            s[n++] = (u16)at;
            s[n++] = (u16)(at + around);
        }
        strip(b, s, n);
    }
}
static void make_level(void)
{
    lv = calloc(1, 24u << 20);
    Bg3Header *h = (Bg3Header *)lv;
    lv_at = sizeof *h;
    h->magic = BG3_MAGIC; h->version = BG3_VERSION; h->tfrag3_version = BG3_TFRAG3_VERSION;
    strcpy(h->level, "tielod");
    h->num_textures = DRAWS; h->num_trees = GEOS;
    Bg3Texture *tx = put(DRAWS * sizeof *tx, &h->texture_table);
    Bg3Tree *t = put(GEOS * sizeof *t, &h->tree_table);
    /* the prototypes: the game's distances, one of them shiny */
    for (u32 p = 0; p < PROTOS; ++p) {
        const float mid = (20.f + 15.f * (float)p) * 4096.f, far = mid + (30.f + 10.f * (float)p) * 4096.f;
        proto[p] = (Bg3TieProto){p == 5 ? 2u : 0u, {5.f * 4096.f, 10.f * 4096.f, mid, far}, 1.f / (20.f * 4096.f), 40.f * 4096.f};
    }
    /* the instances, each under the leaf node of its cell */
    for (u32 i = 0; i < INSTANCES; ++i) {
        const float x = rnd(-CELLS * CELL_M / 2.f, CELLS * CELL_M / 2.f), z = rnd(-CELLS * CELL_M / 2.f, CELLS * CELL_M / 2.f);
        const u32 cx = (u32)((x + CELLS * CELL_M / 2.f) / CELL_M), cz = (u32)((z + CELLS * CELL_M / 2.f) / CELL_M);
        const float r = rnd(.6f, 3.f);
        inst[i] = (Bg3TieInstance){{x * 4096.f, (ground_at(x, z) + r) * 4096.f, z * 4096.f, r * 4096.f},
                                   (u16)(FIRST_ID + i), (u16)(i % PROTOS),
                                   (u16)(1u + (cz < CELLS ? cz : CELLS - 1u) * CELLS + (cx < CELLS ? cx : CELLS - 1u)), 0};
    }
    u32 lod_at;
    {
        Bg3TieLod *lod = put(sizeof *lod, &lod_at);
        lod->num_instances = INSTANCES; lod->num_protos = PROTOS;
        u32 ia, pa;
        memcpy(put(sizeof inst, &ia), inst, sizeof inst);
        memcpy(put(sizeof proto, &pa), proto, sizeof proto);
        lod = (Bg3TieLod *)(lv + lod_at);
        lod->instances = ia; lod->protos = pa;
    }
    u32 node_at = 0;
    {
        Bg3Node *n = put(NODES * sizeof *n, &node_at);
        n[0] = (Bg3Node){{0, 0, 0, 500.f * 4096.f}, 1, 0, 8, 1, 0};
        for (u32 c = 0; c < LEAVES; ++c) {
            const float x = ((float)(c % CELLS) + .5f - CELLS / 2) * CELL_M, z = ((float)(c / CELLS) + .5f - CELLS / 2) * CELL_M;
            n[1 + c] = (Bg3Node){{x * 4096.f, (ground_at(x, z) + 4.f) * 4096.f, z * 4096.f, 32.f * 4096.f}, 0, (u16)(1u + c), 0, 0, 0};
        }
    }
    /* each model's tree: every instance's ball in two draws (top and bottom
       halves), one group each, rings 10, 7, 4, 2 */
    static const u32 rings[GEOS] = {10, 7, 4, 2};
    for (u32 geo = 0; geo < GEOS; ++geo) {
        const u32 verts = INSTANCES * (rings[geo] + 2u) * 8u;
        vert_inst[geo] = calloc(verts, sizeof(u16));
        Tb b;
        tree_begin(&b, t + geo, (u8)geo, verts, INSTANCES * rings[geo] * 24u + 64u, DRAWS, 2u * INSTANCES, 300);
        for (u32 d = 0; d < DRAWS; ++d) {
            b.d[b.nd++] = (Bg3Draw){d % 4u == 3u ? 0x000404c5u : 0x00d4847fu | 1u, (int)d, 0, b.ni, 0, b.ng, 0};
            for (u32 i = 0; i < INSTANCES; ++i) {
                const bool top = i % DRAWS == d, bottom = (i * 7u + 3u) % DRAWS == d;
                if (!top && !bottom) continue;
                for (int half = 0; half < 2; ++half) {
                    if (!(half ? bottom : top)) continue;
                    b.g[b.ng++] = (Bg3Group){0, inst[i].parent, (u16)i};
                    b.d[b.nd - 1u].num_groups++;
                    half_ball(&b, i, rings[geo], !half);
                }
            }
            b.d[b.nd - 1u].num_indices = b.ni - b.d[b.nd - 1u].first_index;
        }
        b.sg->num_verts = b.nv; b.sg->num_indices = b.ni; t[geo].num_draws = b.nd; t[geo].num_groups = b.ng;
        t[geo].num_tris = b.tris;
        ball_tris[geo] = b.tris / INSTANCES;
        idx_at[geo] = b.sg->indices; idx_n[geo] = b.ni;
        t[geo].nodes = node_at; t[geo].num_nodes = NODES; t[geo].first_leaf = 1; t[geo].last_leaf = NODES;
        t[geo].tie_lod = lod_at;
    }
    lv_at = (lv_at + 127u) & ~127u;
    h->front_size = lv_at;
    u32 chunk[64], chunks = 0;
    chunk[chunks++] = 0;
    for (u32 i = 0; i < DRAWS; ++i) {
        tx[i] = (Bg3Texture){32, 32, BG3_TEX_RGBA8, 0, 0, 255, lv_at, 0, i};
        tx[i].size = 32u * 32u * 4u;
        lv_at += (tx[i].size + 127u) & ~127u;
    }
    chunk[chunks++] = tx[0].data; chunk[chunks] = lv_at;
    h->num_chunks = chunks; h->chunk_table = lv_at;
    memcpy(lv + lv_at, chunk, (chunks + 1u) * 4u);
    lv_at += (chunks + 1u) * 4u;
    h->file_size = lv_at;
    const char *why = bg3_validate(lv, lv_at);
    if (why) { fprintf(stderr, "made-up level: %s\n", why); exit(1); }
}

/* ---- the GPU's side: each draw's triangles, traced to instance and model ---- */
static u32 reg[0x300], front_base;
static u32 *got;                 /* per instance and model: triangles drawn this frame */
static u32 draws_frame;
static void gpu_draw(void)
{
    const u32 at = reg[0x200] * 8u + (reg[0x227] & 0x7fffffffu) - 0x18000000u, n = reg[0x228];
    const u32 fo = at - front_base; /* in the file */
    int geo = -1;
    for (int g = 0; g < GEOS; ++g) if (fo >= idx_at[g] && fo < idx_at[g] + 2u * idx_n[g]) geo = g;
    if (geo < 0 || (reg[0x25e] >> 8 & 3u) != 1u) { fprintf(stderr, "a draw that is no scenery strip\n"); exit(1); }
    const u16 *ix = (const u16 *)(arena + at);
    for (u32 k = 0; k + 2u < n; ++k) {
        const u16 a = ix[k], b = ix[k + 1u], c = ix[k + 2u];
        if (a == b || b == c || a == c) continue;
        const u16 who = vert_inst[geo][a];
        if (vert_inst[geo][b] != who || vert_inst[geo][c] != who) { fprintf(stderr, "a triangle across instances\n"); exit(1); }
        got[who * GEOS + (u32)geo]++;
    }
    draws_frame++;
}
static void gpu_write(u32 id, u32 v, u32 mask)
{
    u32 m = 0;
    for (int i = 0; i < 4; ++i) if (mask & (1u << i)) m |= 0xffu << (8 * i);
    if (id >= 0x300) return;
    if (id == 0x22f) { gpu_draw(); return; }
    reg[id] = (reg[id] & ~m) | (v & m);
}
static void gpu_run(const u32 *p, u32 words)
{
    for (u32 i = 0; i + 1u < words;) {
        const u32 v = p[i], hd = p[i + 1u], id = hd & 0xffffu, mask = (hd >> 16) & 15u, n = (hd >> 20) & 0xffu, inc = hd >> 31;
        i += 2;
        gpu_write(id, v, mask);
        for (u32 k = 0; k < n; ++k) gpu_write(inc ? id + k + 1u : id, p[i + k], mask);
        i += n + (n & 1u);
    }
}

int main(int argc, char **argv)
{
    const u32 frames = argc > 1 ? (u32)atoi(argv[1]) : 40u;
    /* "model0": the game's camera left unwritten, so every instance takes
       model 0, as without levels of detail: the draws to compare with */
    const bool model0 = argc > 2 && !strcmp(argv[2], "model0");
    arena = arena_at = memalign(4096, ARENA);
    if (!arena) return 1;
    make_level();
    got = calloc(INSTANCES * GEOS, sizeof *got);
    C3D_Init(1u << 16);
    bg3_gfx_init();
    program = bg3_program;
    {
        FILE *f = fopen("sdmc:/jak3ds/bg3/tielod.bg3", "wb");
        if (!f || fwrite(lv, 1, lv_at, f) != lv_at) return 1;
        fclose(f);
        free(lv);
        if (!bg3_load("tielod")) return 1;
    }
    front_base = bg3_level.blocks->b[0].addr - (u32)arena;
    u32 *const commands = malloc(4u << 20);
    if (!commands) return 1;
    float dists[4] = {-60.f * 4096.f, -160.f * 4096.f, -1.f, -1.f};
    int32_t itimes[4][4] = {{0}};
    u8 seen[2048];
    memset(seen, 0xff, sizeof seen);
    for (u32 i = 0; i < 60; ++i) seen[(FIRST_ID + 13u * i) / 8u] &= (u8)~(1u << (7u - (FIRST_ID + 13u * i) % 8u));
    u32 bad = 0, hidden_drawn = 0, wrong_model = 0, short_drawn = 0, in_view = 0, by_model[GEOS] = {0}, draws = 0;
    unsigned long long tris = 0;
    for (u32 f = 0; f < frames; ++f) {
        const float a = (float)f * .37f, x = 120.f * cosf(a * .4f), z = 120.f * sinf(a * .3f);
        C3D_Mtx proj, view;
        Mtx_PerspTilt(&proj, .9f, C3D_AspectRatioTop, .5f, 900.f, false);
        const C3D_FVec eye = FVec4_New(x, ground_at(x, z) + 6.f, z, 1.f);
        const C3D_FVec at = FVec4_New(x + 30.f * cosf(a * 1.7f), eye.y - 2.f + 6.f * sinf(a), z + 30.f * sinf(a * 1.7f), 1.f);
        Mtx_LookAt(&view, eye, at, FVec4_New(0.f, 1.f, 0.f, 0.f), false);
        /* the game's camera for the same view, in game units: camera-rot
           (world * rot + its last row), hmge-d z = 32 * near, four guard planes */
        Bg3TieView tv;
        {
            float fw[3] = {at.x - eye.x, at.y - eye.y, at.z - eye.z}, l = sqrtf(fw[0] * fw[0] + fw[1] * fw[1] + fw[2] * fw[2]);
            for (int k = 0; k < 3; ++k) fw[k] /= l;
            float rt[3] = {-fw[2], 0.f, fw[0]};
            l = sqrtf(rt[0] * rt[0] + rt[2] * rt[2]);
            rt[0] /= l; rt[2] /= l;
            const float up[3] = {rt[1] * fw[2] - rt[2] * fw[1], rt[2] * fw[0] - rt[0] * fw[2], rt[0] * fw[1] - rt[1] * fw[0]};
            const float pos[3] = {eye.x * 4096.f, eye.y * 4096.f, eye.z * 4096.f};
            for (int i = 0; i < 3; ++i) {
                tv.camera_rot[i][0] = rt[i]; tv.camera_rot[i][1] = up[i]; tv.camera_rot[i][2] = fw[i]; tv.camera_rot[i][3] = 0.f;
            }
            for (int j = 0; j < 3; ++j) {
                const float *ax = j == 0 ? rt : j == 1 ? up : fw;
                tv.camera_rot[3][j] = -(ax[0] * pos[0] + ax[1] * pos[1] + ax[2] * pos[2]);
            }
            tv.camera_rot[3][3] = 1.f;
            tv.near_z = 32.f * .5f * 4096.f;
            const float kx = 4.f * tanf(.45f) * C3D_AspectRatioTop, ky = 4.f * tanf(.45f);
            const float n[4][3] = {{1, 0, kx}, {-1, 0, kx}, {0, 1, ky}, {0, -1, ky}};
            for (int i = 0; i < 4; ++i) {
                float w[3];
                for (int k = 0; k < 3; ++k) w[k] = n[i][0] * rt[k] + n[i][1] * up[k] + n[i][2] * fw[k];
                const float wl = sqrtf(w[0] * w[0] + w[1] * w[1] + w[2] * w[2]);
                for (int k = 0; k < 3; ++k) tv.guard[k][i] = w[k] / wl;
                tv.guard[3][i] = (w[0] * pos[0] + w[1] * pos[1] + w[2] * pos[2]) / wl;
            }
            if (!model0) memcpy(gk_ee_base + CAM + 364u, tv.camera_rot, 64);
            const float hmge[4] = {1e5f, 1e6f, tv.near_z, 1.f};
            memcpy(gk_ee_base + WORK + 16u, hmge, 16);
            memcpy(gk_ee_base + WORK + 128u, tv.guard, 64);
        }
        const u8 *occ = f & 1u ? seen : NULL;
        const Bg3View v = {&bg3_level, dists, (const int32_t (*)[4])itimes, occ};
        GPUCMD_SetBuffer(commands, 1u << 20, 0);
        memset(got, 0, INSTANCES * GEOS * sizeof *got);
        draws_frame = 0;
        if (!bg3_draw(&proj, &view, &v, 1)) return 1;
        gpu_run(gpuCmdBuf, gpuCmdBufOffset);
        draws += draws_frame;
        /* what the game would draw: the same planes as the nodes' */
        C3D_Mtx clip;
        Mtx_Multiply(&clip, &proj, &view);
        float rows[4][4], planes[4][4];
        bg3_mtx_rows(&clip, rows);
        bg3_planes_from_clip(rows, planes);
        const Bg3Node *nd = BG3_AT(bg3_level.file, Bg3Node, bg3_level.tree[0].t->nodes);
        for (u32 i = 0; i < INSTANCES; ++i) {
            const Bg3TieInstance *x = inst + i;
            const Bg3Node *p = nd + x->parent;
            const u16 pid = p->my_id;
            bool vis = bg3_sphere_in_planes(p->sphere, planes) && bg3_sphere_in_planes(x->sphere, planes);
            if (occ && (!(occ[pid / 8u] & (1u << (7u - pid % 8u))) || !(occ[x->vis_id / 8u] & (1u << (7u - x->vis_id % 8u)))))
                vis = false;
            const int want = vis ? model0 ? 0 : bg3_tie_geom(&tv, x, proto + x->proto) : -1;
            u32 total = 0;
            for (int g = 0; g < GEOS; ++g) {
                total += got[i * GEOS + (u32)g];
                tris += got[i * GEOS + (u32)g];
                if (g != want && got[i * GEOS + (u32)g]) wrong_model++;
            }
            if (want < 0) { hidden_drawn += total != 0; continue; }
            in_view++;
            by_model[want]++;
            const u32 whole = ball_tris[want];
#if JAK_BG3_FAST
            if (total > whole) short_drawn++; /* never more than whole */
#else
            if (total != whole) short_drawn++;
#endif
        }
    }
    bad = hidden_drawn + wrong_model + short_drawn;
    printf("tie lod frames=%lu in view per frame=%lu by model 0..3: %lu %lu %lu %lu draws per frame=%lu "
           "triangles per frame=%llu drawn while hidden=%lu in another model=%lu not whole=%lu\n",
           (unsigned long)frames, (unsigned long)(in_view / frames), (unsigned long)by_model[0], (unsigned long)by_model[1],
           (unsigned long)by_model[2], (unsigned long)by_model[3], (unsigned long)(draws / frames), tris / frames,
           (unsigned long)hidden_drawn, (unsigned long)wrong_model, (unsigned long)short_drawn);
    const bool all = model0 ? by_model[0] && !by_model[1] && !by_model[2] && !by_model[3]
                            : by_model[0] && by_model[1] && by_model[2] && by_model[3];
    printf(!bad && all ? "tie lod drawing: ALL PASS\n" : "tie lod drawing: FAIL\n");
    return !bad && all ? 0 : 1;
}
