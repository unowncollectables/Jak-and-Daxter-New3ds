/* The ground renderer (native-bg3.inc) as the game's build has it, with the
 * real citro3d, on a made-up level: hills in the game's three details,
 * scenery in two categories over one set of nodes, a shiny second draw,
 * grass with no nodes; scenery and grass as triangle strips. For each frame of a camera walk it reads back the GPU
 * commands and writes, for every draw, a sum of everything the GPU's
 * registers and shader constants hold, and the triangles. ground_check.sh
 * builds it with and without JAK_BG3_FAST, compares the two with
 * ground_compare.c, and counts the instructions with armcount. */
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
static u32 gk_sym_value(const char *n) { (void)n; return 0; }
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

enum { CELLS = 24, CELL_M = 25, GEOS = 3 }; /* 600 m square of ground */
typedef struct { Bg3Tree *t; Bg3Segment *sg; Bg3Vertex *v; u16 *ix, *ci; u8 *base; Bg3EnvVertex *ev; Bg3Draw *d; Bg3Group *g;
                 u32 nv, ni, nd, ng, tris; } Tb;
static void tree_begin(Tb *b, Bg3Tree *t, u8 kind, u8 geo, u32 verts, u32 idx, u32 draws, u32 groups, u32 colors)
{
    memset(b, 0, sizeof *b); memset(t, 0, sizeof *t);
    b->t = t; t->kind = kind; t->geo = geo; t->st_shift = 10; t->num_segments = 1;
    b->sg = put(sizeof *b->sg, &t->segments);
    b->v = put(verts * sizeof *b->v, &b->sg->verts); b->ci = put(verts * 2u, &b->sg->color_index);
    b->ix = put(idx * 2u, &b->sg->indices);
    if (kind == BG3_KIND_SHRUB) b->base = put(verts * 4u, &b->sg->base_rgb);
    if (kind == BG3_KIND_TIE_ENVMAP_SECOND) b->ev = put(verts * sizeof *b->ev, &b->sg->envmap);
    b->d = put(draws * sizeof *b->d, &t->draws); b->g = put(groups * sizeof *b->g, &t->groups);
    t->tod_colors = colors; t->tod_size = (colors + 3u) / 4u * 128u;
    u8 *tod = put(t->tod_size, &t->tod);
    for (u32 i = 0; i < t->tod_size; ++i) tod[i] = (u8)rnd(0, 256);
    /* alpha full everywhere, and lamps (the last four palettes) on a stretch
     * of the colours alone */
    for (u32 i = 0; i < t->tod_size; i += 4u) {
        tod[i + 3u] = 128;
        if (i % 128u >= 64u && (i / 128u) % 16u > 1u) tod[i] = tod[i + 1u] = tod[i + 2u] = 0;
    }
}
static u16 vert(Tb *b, float x, float y, float z)
{
    b->v[b->nv] = (Bg3Vertex){x, y, z, (int16_t)rnd(-3000, 3000), (int16_t)rnd(-3000, 3000)};
    /* neighbours share a stretch of the palette, as a level's do */
    b->ci[b->nv] = (u16)((b->nv / 40u * 37u + (u32)rnd(0, 32)) % b->t->tod_colors);
    if (b->base) for (int k = 0; k < 4; ++k) b->base[4u * b->nv + k] = (u8)rnd(0, 256);
    if (b->ev) b->ev[b->nv] = (Bg3EnvVertex){{(int16_t)rnd(-511, 511), (int16_t)rnd(-511, 511), 3, 0}, {128, 90, 60, 128}};
    return (u16)b->nv++;
}
static void tri(Tb *b, u32 p, u32 q, u32 r) { b->ix[b->ni++] = (u16)p; b->ix[b->ni++] = (u16)q; b->ix[b->ni++] = (u16)r; b->g[b->ng - 1u].num_inds += 3u; }
/* one strip, as fr3_to_bg3.cpp joins them: even, its last vertex again, the
 * next strip's first in the last place */
static void strip(Tb *b, const u16 *s, u32 n)
{
    const u32 from = b->ni;
    if (b->ni > b->d[b->nd - 1u].first_index) b->ix[b->ni - 1u] = s[0];
    for (u32 i = 0; i < n; ++i) b->ix[b->ni++] = s[i];
    for (u32 k = 0; k < 2u + n % 2u; ++k) b->ix[b->ni++] = s[n - 1u];
    b->g[b->ng - 1u].num_inds += b->ni - from;
    b->tris += n - 2u;
}
static void draw_open(Tb *b, u32 mode, int tex) { b->d[b->nd++] = (Bg3Draw){mode, tex, 0, b->ni, 0, b->ng, 0}; }
static void group_open(Tb *b, u32 vis) { b->g[b->ng++] = (Bg3Group){0, (u16)vis, 0}; b->d[b->nd - 1u].num_groups++; }
static void draw_close(Tb *b) { Bg3Draw *d = b->d + b->nd - 1u; d->num_indices = b->ni - d->first_index; }
static void tree_end(Tb *b) { b->sg->num_verts = b->nv; b->sg->num_indices = b->ni; b->t->num_draws = b->nd; b->t->num_groups = b->ng; b->t->num_tris = b->t->strips ? b->tris : b->ni / 3u; }
/* one placed object: a ball of triangles */
static void object(Tb *b, float x, float z, float size, u32 rings)
{
    const float y = ground_at(x, z);
    const u32 first = b->nv, around = 8;
    for (u32 i = 0; i <= rings; ++i) for (u32 k = 0; k < around; ++k) {
        const float a = 3.14159f * (float)i / (float)rings, c = 6.28319f * (float)k / (float)around;
        vert(b, x + size * sinf(a) * cosf(c), y + size * (1.f - cosf(a)), z + size * sinf(a) * sinf(c));
    }
    for (u32 i = 0; i < rings; ++i) {
        u16 s[2 * 8 + 3];
        u32 n = 0;
        for (u32 k = 0; k <= around; ++k) {
            const u32 at = first + i * around + k % around;
            s[n++] = (u16)at;
            s[n++] = (u16)(at + around);
        }
        strip(b, s, n - i % 2u); /* odd and even ones */
    }
}
static const u32 modes[4] = {0x00d4847fu | 1u, 0x01154047u, 0x02840006u | (1u << 20), 0x000404c5u};
enum { TREES = 7, LEAVES = CELLS * CELLS, NODES = 1 + LEAVES, OBJECTS = 700 };
static u32 nodes(Bg3Tree *t, u32 share)
{
    if (!share) {
        Bg3Node *n = put(NODES * sizeof *n, &t->nodes);
        n[0] = (Bg3Node){{0, 0, 0, 500.f * 4096.f}, 1, 0, 8, 1, 0};
        for (u32 i = 0; i < LEAVES; ++i) {
            const float x = ((float)(i % CELLS) + .5f - CELLS / 2) * CELL_M, z = ((float)(i / CELLS) + .5f - CELLS / 2) * CELL_M;
            n[1 + i] = (Bg3Node){{x * 4096.f, (ground_at(x, z) + 4.f) * 4096.f, z * 4096.f, 30.f * 4096.f}, 0, (u16)(8u + i), 0, 0, 0};
        }
    } else t->nodes = share;
    t->num_nodes = NODES; t->first_leaf = 1; t->last_leaf = NODES;
    return t->nodes;
}
static void make_level(void)
{
    lv = calloc(1, 14u << 20);
    Bg3Header *h = (Bg3Header *)lv;
    lv_at = sizeof *h;
    h->magic = BG3_MAGIC; h->version = BG3_VERSION; h->tfrag3_version = BG3_TFRAG3_VERSION;
    strcpy(h->level, "bench");
    h->num_textures = 40; h->num_trees = TREES;
    Bg3Texture *tx = put(40 * sizeof *tx, &h->texture_table);
    Bg3Tree *t = put(TREES * sizeof *t, &h->tree_table);
    Tb b;
    u32 ground_nodes = 0, scenery_nodes = 0;
    for (u32 geo = 0; geo < GEOS; ++geo) {
        const u32 n = 6u >> geo; /* quads a side of each cell */
        tree_begin(&b, t + geo, BG3_KIND_NORMAL, (u8)geo, LEAVES * (n + 1u) * (n + 1u), LEAVES * n * n * 6u, 20, LEAVES, 900);
        for (u32 d = 0; d < 20; ++d) {
            draw_open(&b, modes[0], (int)d);
            for (u32 c = d; c < LEAVES; c += 20u) {
                group_open(&b, 1u + c);
                const float x0 = ((float)(c % CELLS) - CELLS / 2) * CELL_M, z0 = ((float)(c / CELLS) - CELLS / 2) * CELL_M;
                const u32 first = b.nv;
                for (u32 i = 0; i <= n; ++i) for (u32 k = 0; k <= n; ++k) {
                    const float x = x0 + (float)(k * CELL_M) / (float)n, z = z0 + (float)(i * CELL_M) / (float)n;
                    vert(&b, x, ground_at(x, z), z);
                }
                for (u32 i = 0; i < n; ++i) for (u32 k = 0; k < n; ++k) {
                    const u32 p = first + i * (n + 1u) + k;
                    tri(&b, p, p + 1u, p + n + 1u); tri(&b, p + 1u, p + n + 2u, p + n + 1u);
                }
            }
            draw_close(&b);
        }
        tree_end(&b);
        ground_nodes = nodes(t + geo, ground_nodes);
    }
    static const u8 kind[3] = {BG3_KIND_TIE_NORMAL, BG3_KIND_TIE_TRANS, BG3_KIND_TIE_ENVMAP_SECOND};
    for (u32 q = 0; q < 3; ++q) {
        const u32 many = q ? 120 : OBJECTS;
        tree_begin(&b, t + 3 + q, kind[q], 0, many * 56, many * 6 * 20, 30, 30 * 40, 1200);
        t[3 + q].strips = 1;
        for (u32 d = 0; d < 30; ++d) {
            draw_open(&b, modes[q == 1 ? 1 : 3], (int)(20u + d % 20u));
            for (u32 o = 0; o < many / 30u; ) {
                const u32 leaf = (u32)rnd(0, LEAVES), here = 1u + (u32)rnd(0, 3);
                const float x0 = ((float)(leaf % CELLS) - CELLS / 2) * CELL_M, z0 = ((float)(leaf / CELLS) - CELLS / 2) * CELL_M;
                group_open(&b, d == 7 ? 0xffffu : 1u + leaf);
                for (u32 k = 0; k < here && o < many / 30u; ++k, ++o)
                    object(&b, x0 + rnd(0, CELL_M), z0 + rnd(0, CELL_M), rnd(.5f, 4.f), 6);
            }
            draw_close(&b);
        }
        tree_end(&b);
        scenery_nodes = nodes(t + 3 + q, scenery_nodes);
    }
    /* grass: thousands of tufts over the whole level, four draws */
    tree_begin(&b, t + 6, BG3_KIND_SHRUB, 0, 3000 * 16, 3000 * 20, 4, 4, 600);
    t[6].strips = 1;
    for (u32 d = 0; d < 4; ++d) {
        draw_open(&b, modes[1], (int)d);
        group_open(&b, 0xffffu);
        float x = rnd(-300, 300), z = rnd(-300, 300);
        for (u32 k = 0; k < 750; ++k) {
            if (rnd(0, 10) < 1.f) { x = rnd(-300, 300); z = rnd(-300, 300); }
            object(&b, x += rnd(-2, 2), z += rnd(-2, 2), rnd(.2f, .8f), 1);
        }
        draw_close(&b);
    }
    tree_end(&b);
    t[6].nodes = (lv_at + 15u) & ~15u;
    lv_at = (lv_at + 127u) & ~127u;
    h->front_size = lv_at;
    u32 chunk[64], chunks = 0;
    chunk[chunks++] = 0;
    for (u32 i = 0; i < 40; ++i) {
        tx[i] = (Bg3Texture){32, 32, i % 3u ? BG3_TEX_ETC1 : BG3_TEX_RGBA8, 0, 0, (u8)(i % 5u ? 255 : 128), lv_at, 0, i};
        tx[i].size = 32u * 32u * bg3_tex_bits(tx[i].fmt) / 8u;
        lv_at += (tx[i].size + 127u) & ~127u;
    }
    /* everything but the textures in one chunk, those in two */
    chunk[chunks++] = tx[0].data; chunk[chunks++] = tx[17].data; chunk[chunks] = lv_at;
    h->num_chunks = chunks; h->chunk_table = lv_at;
    memcpy(lv + lv_at, chunk, (chunks + 1u) * 4u);
    lv_at += (chunks + 1u) * 4u;
    h->file_size = lv_at;
}

/* ---- the GPU's side: registers, constants, draws ---- */
static u32 reg[0x300], uni[96][4], uni_at, uni_word, uni_f32;
static FILE *out;
static u32 total_draws, total_tris;
static u32 sum_state(void)
{
    u32 s = 2166136261u;
#define ADD(x) (s = (s ^ (x)) * 16777619u, s ^= s >> 15)
    for (u32 i = 0x40; i < 0x300; ++i) {
        if (i == 0x227 || i == 0x228 || i == 0x22e || i == 0x22f || i == 0x231 || i == 0x245 || i == 0x25f || i == 0x110 || i == 0x111 ||
            i == 0x063 || i == 0x253 || (i >= 0x2c0 && i <= 0x2c8) || (i >= 0x2cb && i <= 0x2dd)) continue; /* triggers and queues */
        ADD(reg[i]);
    }
    for (u32 i = 0; i < 96; ++i) for (u32 k = 0; k < 4; ++k) ADD(uni[i][k]);
    return s;
}
static u32 state, state_old = 1;
static void gpu_write(u32 id, u32 v, u32 mask)
{
    u32 m = 0;
    for (int i = 0; i < 4; ++i) if (mask & (1u << i)) m |= 0xffu << (8 * i);
    if (id >= 0x300) return;
    if (id == 0x2c0) { uni_at = v & 0xffu; uni_word = 0; uni_f32 = v >> 31; }
    else if (id >= 0x2c1 && id <= 0x2c8) {
        if (uni_at < 96) uni[uni_at][uni_word] = v;
        if (++uni_word == (uni_f32 ? 4u : 3u)) { uni_word = 0; uni_at++; }
    } else if (id == 0x22f) {
        if (state_old) { state = sum_state(); state_old = 0; }
        const u32 topology = reg[0x25e] >> 8 & 3u;
        const u32 rec[4] = {state, reg[0x200] * 8u + (reg[0x227] & 0x7fffffffu) - 0x18000000u, reg[0x228], topology};
        if (topology != 1u && topology != 3u) { fprintf(stderr, "topology %lu\n", (unsigned long)topology); exit(1); }
        fwrite(rec, 4, 4, out);
        /* and each corner's colour (the second vertex buffer), after them */
        const u16 *ix = (const u16 *)(arena + rec[1]);
        const u32 *color = (const u32 *)(arena + reg[0x200] * 8u + reg[0x206] - 0x18000000u);
        const u32 step = (reg[0x208] >> 16 & 0xffu) / 4u;
        static u32 c[0x10000];
        for (u32 i = 0; i < rec[2];) {
            u32 n = 0;
            while (n < 0x10000u && i < rec[2]) c[n++] = color[ix[i++] * step];
            fwrite(c, 4, n, out);
        }
        total_draws++; total_tris += topology == 1u ? rec[2] - 2u : rec[2] / 3u;
        return;
    }
    const u32 now = (reg[id] & ~m) | (v & m);
    if (now != reg[id] || (id >= 0x2c1 && id <= 0x2c8)) state_old = 1;
    reg[id] = now;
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
__attribute__((noinline, noclone)) void roi_begin(void) { __asm__ volatile(""); }
__attribute__((noinline, noclone)) void roi_end(void) { __asm__ volatile(""); }

int main(int argc, char **argv)
{
    if (argc < 4) return 2;
    const u32 frames = (u32)atoi(argv[2]), warm = (u32)atoi(argv[3]);
    arena = arena_at = memalign(4096, ARENA);
    out = fopen(argv[1], "wb");
    if (!arena || !out) return 1;
    make_level();
    C3D_Init(1u << 16);
    /* the level goes in as the file would, less the reading of it */
    bg3_gfx_init();
    program = bg3_program;
    {
        FILE *f = fopen("sdmc:/jak3ds/bg3/bench.bg3", "wb");
        if (!f || fwrite(lv, 1, lv_at, f) != lv_at) return 1;
        fclose(f);
        free(lv);
        if (!bg3_load("bench")) return 1;
    }
    u32 *const commands = malloc(4u << 20);
    if (!commands) return 1;
    float dists[4] = {-60.f * 4096.f, -160.f * 4096.f, -1.f, -1.f};
    int32_t itimes[4][4] = {{0}};
    u8 seen[2048];
    memset(seen, 0xff, sizeof seen);
    for (u32 i = 0; i < 40; ++i) seen[2u + 3u * i % 80u] &= (u8)~(1u << (i % 8u));
    fwrite(&frames, 4, 1, out);
    const Bg3Block *front = bg3_level.blocks->b; /* all the vertices and indices */
    fwrite(&front->size, 4, 1, out);
    const u32 base = front->addr - (u32)arena;
    fwrite(&base, 4, 1, out);
    fwrite((const void *)front->addr, 1, front->size, out);
    for (u32 f = 0; f < warm + frames; ++f) {
        const float a = (float)f * .21f, x = 170.f * cosf(a * .4f), z = 170.f * sinf(a * .3f);
        C3D_Mtx proj, view;
        Mtx_PerspTilt(&proj, .9f, C3D_AspectRatioTop, .5f, 900.f, false);
        const C3D_FVec eye = FVec4_New(x, ground_at(x, z) + 6.f, z, 1.f);
        Mtx_LookAt(&view, eye, FVec4_New(x + 30.f * cosf(a * 1.7f), eye.y - 2.f + 6.f * sinf(a), z + 30.f * sinf(a * 1.7f), 1.f),
                   FVec4_New(0.f, 1.f, 0.f, 0.f), false);
        /* the light moves on every eighth frame, two palettes at a time; a
         * lamp flickers every frame, as the game's villages' */
        const int32_t w = (int32_t)(f / 8u * 5u % 65u);
        itimes[2][2] = itimes[2][3] = (int32_t)(16.f + 15.f * sinf((float)f * 1.3f)) * 0x10001;
        itimes[0][0] = itimes[0][1] = (64 - w) * 0x10001;
        itimes[0][2] = itimes[0][3] = w * 0x10001;
        const Bg3View v = {&bg3_level, dists, (const int32_t (*)[4])itimes, f & 1u ? seen : NULL};
        GPUCMD_SetBuffer(commands, 1u << 20, 0);
        if (f >= warm) roi_begin();
        if (!bg3_draw(&proj, &view, &v, 1)) return 1;
        roi_end();
        if (f >= warm) {
            C3D_Mtx clip;
            Mtx_Multiply(&clip, &proj, &view);
            u32 sum = 2166136261u; /* of the command words themselves */
            for (u32 i = 0; i < gpuCmdBufOffset; ++i) sum = (sum ^ gpuCmdBuf[i]) * 16777619u;
            const u32 mark[4] = {0xffffffffu, f, 0, sum};
            fwrite(mark, 4, 4, out);
            for (int r = 0; r < 4; ++r) { const float row[4] = {clip.r[r].x, clip.r[r].y, clip.r[r].z, clip.r[r].w}; fwrite(row, 4, 4, out); }
        }
        const u32 d0 = total_draws, t0 = total_tris;
        const long at = ftell(out);
        gpu_run(gpuCmdBuf, gpuCmdBufOffset);
        if (f < warm) { fseek(out, at, SEEK_SET); total_draws = d0; total_tris = t0; }
    }
    fclose(out);
    printf("frames=%lu draws=%lu tris=%lu\n", (unsigned long)frames, (unsigned long)(total_draws / frames), (unsigned long)(total_tris / frames));
    return 0;
}
