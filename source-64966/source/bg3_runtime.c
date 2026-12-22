/* BG3 runtime core; see bg3_runtime.h. */
#include "bg3_runtime.h"
#include <math.h>
#include <string.h>

static int span_ok(size_t size, uint32_t off, uint64_t bytes, uint32_t align)
{
    return (off % align) == 0 && (uint64_t)off + bytes <= size;
}

const char *bg3_validate(const uint8_t *f, size_t size)
{
    if (!f || size < sizeof(Bg3Header)) return "short file";
    const Bg3Header *h = bg3_header(f);
    if (h->magic != BG3_MAGIC) return "bad magic";
    if (h->version != BG3_VERSION) return "unsupported version";
    if (h->tfrag3_version != BG3_TFRAG3_VERSION) return "built from another tfrag3 version";
    if (h->file_size != size) return "size mismatch";
    if (memchr(h->level, 0, sizeof h->level) == NULL) return "level name not terminated";
    if (!span_ok(size, h->texture_table, (uint64_t)h->num_textures * sizeof(Bg3Texture), 4))
        return "texture table";
    if (!span_ok(size, h->tree_table, (uint64_t)h->num_trees * sizeof(Bg3Tree), 4))
        return "tree table";
    const Bg3Texture *tx = bg3_textures(f);
    for (uint32_t i = 0; i < h->num_textures; ++i) {
        const Bg3Texture *t = tx + i;
        if (t->fmt != BG3_TEX_RGBA8 || t->w < 8 || t->h < 8 || t->w > 1024 || t->h > 1024 ||
            (t->w & (t->w - 1)) || (t->h & (t->h - 1)))
            return "texture shape";
        uint64_t want = 0;
        uint32_t w = t->w, hh = t->h;
        for (uint32_t l = 0; l <= t->levels; ++l) {
            if (w < 8 || hh < 8) return "texture levels";
            want += (uint64_t)w * hh * 4;
            w /= 2; hh /= 2;
        }
        if (want != t->size || !span_ok(size, t->data, t->size, 128)) return "texture data";
    }
    const Bg3Tree *tr = bg3_trees(f);
    for (uint32_t i = 0; i < h->num_trees; ++i) {
        const Bg3Tree *t = tr + i;
        const int tie = t->kind >= BG3_KIND_TIE_NORMAL && t->kind <= BG3_KIND_TIE_ENVMAP_SECOND;
        const int shrub = t->kind == BG3_KIND_SHRUB;
        if ((!tie && !shrub && (t->geo > 2 || t->kind > BG3_KIND_WATER)) ||
            (tie && t->geo > 3) || (shrub && t->geo != 0) || t->st_shift > 15)
            return "tree kind";
        if (!span_ok(size, t->segments, (uint64_t)t->num_segments * sizeof(Bg3Segment), 4) ||
            !span_ok(size, t->draws, (uint64_t)t->num_draws * sizeof(Bg3Draw), 4) ||
            !span_ok(size, t->groups, (uint64_t)t->num_groups * sizeof(Bg3Group), 4) ||
            !span_ok(size, t->nodes, (uint64_t)t->num_nodes * sizeof(Bg3Node), 16) ||
            !span_ok(size, t->tod, t->tod_size, 16))
            return "tree tables";
        if ((uint64_t)((t->tod_colors + 3u) / 4u) * 128u != t->tod_size) return "time-of-day size";
        const Bg3Segment *sg = BG3_AT(f, Bg3Segment, t->segments);
        for (uint32_t s = 0; s < t->num_segments; ++s) {
            if (!sg[s].num_verts || sg[s].num_verts > BG3_MAX_SEGMENT_VERTS ||
                sg[s].num_indices % 3 ||
                !span_ok(size, sg[s].verts, (uint64_t)sg[s].num_verts * sizeof(Bg3Vertex), 16) ||
                !span_ok(size, sg[s].color_index, (uint64_t)sg[s].num_verts * 2u, 2) ||
                !span_ok(size, sg[s].indices, (uint64_t)sg[s].num_indices * 2u, 16) ||
                (shrub != (sg[s].base_rgb != 0)) ||
                (sg[s].base_rgb && !span_ok(size, sg[s].base_rgb, (uint64_t)sg[s].num_verts * 4u, 4)))
                return "segment";
            const uint16_t *ix = BG3_AT(f, uint16_t, sg[s].indices);
            for (uint32_t k = 0; k < sg[s].num_indices; ++k)
                if (ix[k] >= sg[s].num_verts) return "index past segment";
            const uint16_t *ci = BG3_AT(f, uint16_t, sg[s].color_index);
            for (uint32_t k = 0; k < sg[s].num_verts; ++k)
                if (ci[k] >= t->tod_colors) return "colour index past palette";
        }
        const Bg3Draw *d = BG3_AT(f, Bg3Draw, t->draws);
        const Bg3Group *g = BG3_AT(f, Bg3Group, t->groups);
        for (uint32_t k = 0; k < t->num_draws; ++k) {
            if (d[k].segment >= t->num_segments) return "draw segment";
            if ((uint64_t)d[k].first_index + d[k].num_indices > sg[d[k].segment].num_indices)
                return "draw indices";
            if ((uint64_t)d[k].first_group + d[k].num_groups > t->num_groups) return "draw groups";
            if (d[k].tex >= 0 && (uint32_t)d[k].tex >= h->num_textures) return "draw texture";
            uint64_t sum = 0;
            for (uint32_t j = 0; j < d[k].num_groups; ++j) {
                const Bg3Group *gg = g + d[k].first_group + j;
                if (gg->num_inds % 3) return "group size";
                if (gg->vis_idx != 0xffffu && gg->vis_idx >= t->num_nodes) return "group node";
                sum += gg->num_inds;
            }
            if (sum != d[k].num_indices) return "groups do not cover the draw";
        }
    }
    if (!span_ok(size, h->merc_model_table, (uint64_t)h->num_merc_models * sizeof(Bg3MercModel), 4))
        return "merc table";
    const Bg3MercModel *mm = bg3_merc_models(f);
    for (uint32_t i = 0; i < h->num_merc_models; ++i) {
        const Bg3MercModel *m = mm + i;
        if (memchr(m->name, 0, sizeof m->name) == NULL || !m->name[0]) return "merc name";
        if (m->st_shift > 15 || m->num_verts > 65535u || m->num_indices % 3 || m->max_bones > 128)
            return "merc model";
        if (!span_ok(size, m->effects, (uint64_t)m->num_effects * sizeof(Bg3MercEffect), 4) ||
            !span_ok(size, m->draws, (uint64_t)m->num_draws * sizeof(Bg3MercDraw), 4) ||
            !span_ok(size, m->batches, (uint64_t)m->num_batches * sizeof(Bg3MercBatch), 4) ||
            !span_ok(size, m->verts, (uint64_t)m->num_verts * sizeof(Bg3MercVertex), 16) ||
            !span_ok(size, m->indices, (uint64_t)m->num_indices * 2u, 16))
            return "merc tables";
        const Bg3MercEffect *e = BG3_AT(f, Bg3MercEffect, m->effects);
        uint32_t draw_at = 0;
        for (uint32_t k = 0; k < m->num_effects; ++k) {
            if (e[k].first_draw != draw_at || (uint64_t)e[k].first_draw + e[k].num_draws > m->num_draws)
                return "merc effect draws";
            if (e[k].has_envmap && e[k].envmap_tex >= 0 && (uint32_t)e[k].envmap_tex >= h->num_textures)
                return "merc envmap texture";
            draw_at += e[k].num_draws;
        }
        if (draw_at != m->num_draws) return "merc effects do not cover the draws";
        const Bg3MercDraw *d = BG3_AT(f, Bg3MercDraw, m->draws);
        uint32_t batch_at = 0;
        for (uint32_t k = 0; k < m->num_draws; ++k) {
            if (d[k].first_batch != batch_at || (uint64_t)d[k].first_batch + d[k].num_batches > m->num_batches)
                return "merc draw batches";
            if (d[k].tex >= 0 && (uint32_t)d[k].tex >= h->num_textures) return "merc draw texture";
            batch_at += d[k].num_batches;
        }
        if (batch_at != m->num_batches) return "merc draws do not cover the batches";
        const Bg3MercBatch *b = BG3_AT(f, Bg3MercBatch, m->batches);
        const uint16_t *ix = BG3_AT(f, uint16_t, m->indices);
        const Bg3MercVertex *v = BG3_AT(f, Bg3MercVertex, m->verts);
        uint32_t index_at = 0;
        for (uint32_t k = 0; k < m->num_batches; ++k) {
            if (b[k].first_index != index_at || !b[k].num_indices || b[k].num_indices % 3 ||
                (uint64_t)b[k].first_index + b[k].num_indices > m->num_indices ||
                !b[k].num_bones || b[k].num_bones > BG3_MERC_MAX_BONES)
                return "merc batch";
            for (uint32_t j = 0; j < b[k].num_bones; ++j)
                if (b[k].bone[j] >= m->max_bones) return "merc batch bone";
            for (uint32_t j = 0; j < b[k].num_indices; ++j) {
                const uint32_t vi = ix[b[k].first_index + j];
                if (vi >= m->num_verts) return "merc index past vertices";
                for (int q = 0; q < 3; ++q)
                    if (v[vi].bone[q] >= b[k].num_bones) return "merc vertex bone";
                if ((unsigned)v[vi].w[0] + v[vi].w[1] + v[vi].w[2] != 255u) return "merc weights";
            }
            index_at += b[k].num_indices;
        }
        if (index_at != m->num_indices) return "merc batches do not cover the indices";
    }
    if (h->wind_table) {
        if (!span_ok(size, h->wind_table, sizeof(Bg3WindSet), 4)) return "wind table";
        const Bg3WindSet *ws = BG3_AT(f, Bg3WindSet, h->wind_table);
        if (!span_ok(size, ws->trees, (uint64_t)ws->num_trees * sizeof(Bg3WindTree), 4)) return "wind trees";
        const Bg3WindTree *wt = BG3_AT(f, Bg3WindTree, ws->trees);
        for (uint32_t i = 0; i < ws->num_trees; ++i) {
            const Bg3WindTree *t = wt + i;
            if (!t->num_verts || t->num_verts > BG3_MAX_SEGMENT_VERTS || t->num_indices % 3 ||
                t->st_shift > 15 ||
                !span_ok(size, t->verts, (uint64_t)t->num_verts * sizeof(Bg3Vertex), 16) ||
                !span_ok(size, t->color_index, (uint64_t)t->num_verts * 2u, 2) ||
                !span_ok(size, t->indices, (uint64_t)t->num_indices * 2u, 16) ||
                !span_ok(size, t->draws, (uint64_t)t->num_draws * sizeof(Bg3WindDraw), 4) ||
                !span_ok(size, t->groups, (uint64_t)t->num_groups * sizeof(Bg3WindGroup), 4) ||
                !span_ok(size, t->instances, (uint64_t)t->num_instances * sizeof(Bg3WindInstance), 16) ||
                !span_ok(size, t->nodes, (uint64_t)t->num_nodes * sizeof(Bg3Node), 16) ||
                !span_ok(size, t->tod, t->tod_size, 16) ||
                (uint64_t)((t->tod_colors + 3u) / 4u) * 128u != t->tod_size)
                return "wind tree tables";
            const uint16_t *ix = BG3_AT(f, uint16_t, t->indices);
            for (uint32_t k = 0; k < t->num_indices; ++k)
                if (ix[k] >= t->num_verts) return "wind index past vertices";
            const uint16_t *ci = BG3_AT(f, uint16_t, t->color_index);
            for (uint32_t k = 0; k < t->num_verts; ++k)
                if (ci[k] >= t->tod_colors) return "wind colour index";
            const Bg3WindInstance *wi = BG3_AT(f, Bg3WindInstance, t->instances);
            for (uint32_t k = 0; k < t->num_instances; ++k)
                if (wi[k].wind_idx >= 4096) return "wind index";
            const Bg3WindDraw *d = BG3_AT(f, Bg3WindDraw, t->draws);
            const Bg3WindGroup *g = BG3_AT(f, Bg3WindGroup, t->groups);
            for (uint32_t k = 0; k < t->num_draws; ++k) {
                if (d[k].tex >= 0 && (uint32_t)d[k].tex >= h->num_textures) return "wind texture";
                if ((uint64_t)d[k].first_group + d[k].num_groups > t->num_groups) return "wind draw groups";
            }
            for (uint32_t k = 0; k < t->num_groups; ++k)
                if (g[k].instance >= t->num_instances ||
                    (g[k].vis_idx != 0xffffu && g[k].vis_idx >= t->num_nodes) ||
                    g[k].num_indices % 3 ||
                    (uint64_t)g[k].first_index + g[k].num_indices > t->num_indices)
                    return "wind group";
        }
    }
    return 0;
}

int bg3_merc_find(const uint8_t *f, const char *name)
{
    const Bg3Header *h = bg3_header(f);
    const Bg3MercModel *mm = bg3_merc_models(f);
    for (uint32_t i = 0; i < h->num_merc_models; ++i)
        if (!strncmp(mm[i].name, name, sizeof mm[i].name)) return (int)i;
    return -1;
}

int bg3_sphere_in_view(const float s[4], const float p[4][4])
{
    for (int i = 0; i < 4; ++i) {
        const float acc = p[0][i] * s[0] + p[1][i] * s[1] + p[2][i] * s[2] - p[3][i];
        if (!(acc > -s[3])) return 0;
    }
    return 1;
}

void bg3_cull_nodes(const uint8_t *f, const Bg3Tree *t, const float planes[4][4],
                    const uint8_t *occlusion, uint8_t *vis)
{
    const Bg3Node *n = BG3_AT(f, Bg3Node, t->nodes);
    for (uint32_t i = 0; i < t->num_nodes; ++i) {
        int ok = 1;
        if (occlusion) {
            const uint16_t id = n[i].my_id;
            ok = id != 0xffffu && (occlusion[id / 8] & (1u << (7 - (id & 7))));
        }
        vis[i] = (uint8_t)(ok && bg3_sphere_in_view(n[i].sphere, planes));
    }
}

float bg3_view_z(const float r[4][4], const float s[4])
{
    return r[0][2] * s[0] + r[1][2] * s[1] + r[2][2] * s[2] + r[3][2];
}

int bg3_pick_geo(float view_z, float radius, const float dists[4])
{
    const float near_edge = view_z - radius;
    if (near_edge + dists[0] >= 0.f) return 2;
    if (near_edge + dists[1] >= 0.f) return 1;
    return 0;
}

void bg3_tod_blend(const uint8_t *tod, uint32_t colors, const int32_t itimes[4][4], uint8_t *out)
{
    uint16_t weights[8][4];
    for (int component = 0; component < 8; ++component) {
        const int quad = component / 2, word_off = (component % 2) * 2;
        for (int ch = 0; ch < 4; ++ch) {
            const uint32_t word = (uint32_t)itimes[quad][word_off + ch / 2];
            const uint32_t hw = (ch % 2) ? (word >> 16) : word;
            weights[component][ch] = (uint16_t)(hw & 0xffu);
        }
    }
    const uint32_t quads = (colors + 3u) / 4u;
    for (uint32_t q = 0; q < quads; ++q) {
        uint16_t temp[4][4] = {{0}};
        const uint8_t *in = tod + q * 128u;
        for (int component = 0; component < 8; ++component)
            for (int c = 0; c < 4; ++c)
                for (int ch = 0; ch < 4; ++ch)
                    temp[c][ch] = (uint16_t)(temp[c][ch] + weights[component][ch] * *in++);
        for (int c = 0; c < 4; ++c) {
            const uint32_t idx = q * 4u + (uint32_t)c;
            if (idx >= colors) break;
            uint8_t *o = out + idx * 4u;
            for (int ch = 0; ch < 3; ++ch) {
                const uint32_t v = temp[c][ch] >> 6;
                o[ch] = (uint8_t)(v > 255u ? 255u : v);
            }
            const uint32_t a = temp[c][3] >> 6;
            o[3] = (uint8_t)(a > 128u ? 128u : a);
        }
    }
}

void bg3_planes_from_clip(const float m[4][4], float planes[4][4])
{
    static const int row[4] = {0, 0, 1, 1};
    static const float sign[4] = {1.f, -1.f, 1.f, -1.f};
    for (int i = 0; i < 4; ++i) {
        float n = 0.f;
        for (int k = 0; k < 4; ++k) planes[i][k] = m[3][k] + sign[i] * m[row[i]][k];
        for (int k = 0; k < 3; ++k) n += planes[i][k] * planes[i][k];
        n = n > 0.f ? 1.f / sqrtf(n) : 0.f;
        for (int k = 0; k < 4; ++k) planes[i][k] *= n;
    }
}

int bg3_sphere_in_planes(const float s[4], const float p[4][4])
{
    const float k = 1.f / 4096.f;
    const float x = s[0] * k, y = s[1] * k, z = s[2] * k, r = s[3] * k;
    for (int i = 0; i < 4; ++i)
        if (!(p[i][0] * x + p[i][1] * y + p[i][2] * z + p[i][3] > -r)) return 0;
    return 1;
}

void bg3_cull_nodes_planes(const uint8_t *f, const Bg3Tree *t, const float planes[4][4],
                           const uint8_t *occlusion, uint8_t *vis)
{
    const Bg3Node *n = BG3_AT(f, Bg3Node, t->nodes);
    for (uint32_t i = 0; i < t->num_nodes; ++i) {
        int ok = 1;
        if (occlusion) {
            const uint16_t id = n[i].my_id;
            ok = id != 0xffffu && (occlusion[id / 8] & (1u << (7 - (id & 7))));
        }
        vis[i] = (uint8_t)(ok && bg3_sphere_in_planes(n[i].sphere, planes));
    }
}

float bg3_view_dist(const float r[4], const float s[4])
{
    const float k = 1.f / 4096.f;
    return -(r[0] * s[0] * k + r[1] * s[1] * k + r[2] * s[2] * k + r[3]);
}

void bg3_expand_colors(const uint8_t *f, const Bg3Segment *sg, const uint8_t *pal, uint8_t *out)
{
    const uint16_t *ci = BG3_AT(f, uint16_t, sg->color_index);
    if (!sg->base_rgb) {
        uint32_t *o = (uint32_t *)(void *)out;
        const uint32_t *p = (const uint32_t *)(const void *)pal;
        for (uint32_t v = 0; v < sg->num_verts; ++v) o[v] = p[ci[v]];
        return;
    }
    const uint8_t *b = f + sg->base_rgb;
    for (uint32_t v = 0; v < sg->num_verts; ++v) {
        const uint8_t *c = pal + 4u * ci[v];
        for (int ch = 0; ch < 3; ++ch) {
            const uint32_t x = ((uint32_t)b[4u * v + ch] * c[ch] * 2u + 127u) / 255u;
            out[4u * v + ch] = (uint8_t)(x > 255u ? 255u : x);
        }
        out[4u * v + 3] = c[3];
    }
}

const char *bg3_merc_parse(const uint8_t *ee, uint32_t ee_size, uint32_t data, uint32_t qwc,
                           Bg3MercRequest *r)
{
    if (data % 16 || (uint64_t)data + (uint64_t)qwc * 16u > ee_size) return "request outside memory";
    const uint8_t *p = ee + data, *end = p + (size_t)qwc * 16u;
    if (qwc < 8 + 7 + 1 + 8 + 2) return "request too short";
    memset(r, 0, sizeof *r);
    memcpy(r->name, p, 128);
    if (!memchr(r->name, 0, 128) || !r->name[0]) return "model name";
    p += 128;
    memcpy(r->lights, p, sizeof r->lights);
    p += 7 * 16;
    memcpy(&r->uses_water, p, 4);
    p += 16;
    const uint8_t *slots = p;
    p += 128;
    uint32_t n = 0;
    while (n < 128 && slots[n] != 0xff) n++;
    if (p + (size_t)n * 16u + 32u > end) return "matrix list";
    for (uint32_t i = 0; i < n; ++i) {
        r->slot[i] = slots[i];
        uint32_t a;
        memcpy(&a, p + 16u * i, 4);
        if (a % 16 || (uint64_t)a + 112u > ee_size) return "matrix address";
        r->mat_addr[i] = a;
        if (slots[i] >= 128) return "matrix slot";
    }
    r->num_mats = n;
    p += (size_t)n * 16u;
    memcpy(&r->enable_mask, p, 8);
    memcpy(&r->ignore_alpha_mask, p + 8, 8);
    r->effect_count = p[16];
    r->bit_flags = p[17];
    p += 32;
    if (r->effect_count > 64) return "effect count";
    if (r->bit_flags & 2u) {
        if (p + 160 > end) return "blerc weights";
        memcpy(r->blerc, p, 160);
        p += 160;
    }
    const uint32_t f = (r->effect_count + 3u) / 4u;
    if (p + (size_t)f * 32u > end) return "fades";
    memcpy(r->fade, p, (size_t)r->effect_count * 4u);
    p += (size_t)f * 32u;  /* fades, then effect pointers */
    if (p != end) return "request size";
    return 0;
}

void bg3_wind_math(uint16_t wind_idx, float *state, const Bg3WindWork *w, float stiffness,
                   float m[4][4])
{
    float *v = state + 4u * wind_idx;
    const float *work = w->wind_array[(w->wind_time + wind_idx) & 63u];
    const float cx = 0.5f, cy = 100.0f, cz = 0.0166f, cw = -1.0f;
    const float s18x = v[2], s18z = v[3], s17x = v[0], s17z = v[1];
    const float f16x = work[0] - (cx * s18x + cy * s17x);
    const float f16z = work[2] - (cx * s18z + cy * s17z);
    const float n18x = s18x + f16x * cz, n18z = s18z + f16z * cz;
    float n17x = s17x + n18x * cz, n17z = s17z + n18z * cz;
    n17x = n17x < 1.f ? n17x : 1.f;
    n17z = n17z < 1.f ? n17z : 1.f;
    const float b27x = (n17x > cw ? n17x : cw) * stiffness;
    const float b27z = (n17z > cw ? n17z : cw) * stiffness;
    for (int k = 0; k < 3; ++k) {
        m[k][0] += b27x * m[k][1];
        m[k][2] += b27z * m[k][1];
    }
    if (!w->paused) {
        v[0] = b27x; v[1] = b27z; v[2] = n18x; v[3] = n18z;
    }
}
