/* BG3 runtime core; see bg3_runtime.h. */
#include "bg3_runtime.h"
#include <math.h>
#include <string.h>

int bg3_in_one_piece(const uint8_t *f, size_t size, uint32_t off, uint64_t bytes)
{
    if ((uint64_t)off + bytes > size) return 0;
    if (!bg3_header(f)->blocks || !bytes) return 1;
    const Bg3BlockTable *t = (const Bg3BlockTable *)(uintptr_t)bg3_header(f)->blocks;
    for (uint32_t i = 0; i < t->num; ++i)
        if (off >= t->b[i].start && off - t->b[i].start < t->b[i].size)
            return bytes <= t->b[i].size - (off - t->b[i].start);
    return 0;
}

static int span_ok(const uint8_t *f, size_t size, uint32_t off, uint64_t bytes, uint32_t align)
{
    return (off % align) == 0 && bg3_in_one_piece(f, size, off, bytes);
}

const char *bg3_check_chunks(const Bg3Header *h, const uint32_t *start)
{
    if (!h->num_chunks || h->num_chunks > BG3_MAX_CHUNKS ||
        (uint64_t)h->chunk_table + (h->num_chunks + 1u) * 4u != h->file_size)
        return "chunk table";
    if (start[0] || start[h->num_chunks] != h->chunk_table || start[1] < sizeof(Bg3Header)) return "chunk table ends";
    for (uint32_t i = 0; i < h->num_chunks; ++i)
        if (start[i] % 128u || start[i + 1u] <= start[i]) return "chunk order";
    return 0;
}

uint32_t bg3_tex_bits(uint8_t fmt)
{
    static const uint8_t bits[BG3_TEX_FORMATS] = {32, 4, 8, 16, 24};
    return fmt < BG3_TEX_FORMATS ? bits[fmt] : 0u;
}

const char *bg3_validate(const uint8_t *f, size_t size)
{
    if (!f || size < sizeof(Bg3Header)) return "short file";
    const Bg3Header *h = bg3_header(f);
    if (h->magic != BG3_MAGIC) return "bad magic";
    if (h->version < BG3_VERSION_OLDEST || h->version > BG3_VERSION) return "unsupported version";
    if (h->tfrag3_version != BG3_TFRAG3_VERSION) return "built from another tfrag3 version";
    if (h->file_size != size) return "size mismatch";
    if (memchr(h->level, 0, sizeof h->level) == NULL) return "level name not terminated";
    /* the textures' data comes last and is not read here, so that a level can
       be checked with some of it elsewhere (the 3DS's VRAM) */
    const size_t whole = size;
    if (h->front_size < sizeof(Bg3Header) || h->front_size > size || h->front_size % 128u) return "front size";
    size = h->front_size;
    if (!span_ok(f, size, h->texture_table, (uint64_t)h->num_textures * sizeof(Bg3Texture), 4))
        return "texture table";
    if (!span_ok(f, size, h->tree_table, (uint64_t)h->num_trees * sizeof(Bg3Tree), 4))
        return "tree table";
    const Bg3Texture *tx = bg3_textures(f);
    uint64_t tex_end = size;
    for (uint32_t i = 0; i < h->num_textures; ++i) {
        const Bg3Texture *t = tx + i;
        if (t->fmt >= BG3_TEX_FORMATS || !t->alpha_max || t->w < 8 || t->h < 8 || t->w > 1024 || t->h > 1024 ||
            (t->w & (t->w - 1)) || (t->h & (t->h - 1)))
            return "texture shape";
        uint64_t want = 0;
        uint32_t w = t->w, hh = t->h;
        for (uint32_t l = 0; l <= t->levels; ++l) {
            if (w < 8 || hh < 8) return "texture levels";
            want += (uint64_t)w * hh * bg3_tex_bits(t->fmt) / 8u;
            w /= 2; hh /= 2;
        }
        if (want != t->size || t->data < tex_end || t->data % 128u || (uint64_t)t->data + t->size > whole) return "texture data";
        tex_end = (uint64_t)t->data + t->size;
    }
    if (h->num_trees > BG3_MAX_TREES) return "too many trees";
    const Bg3Tree *tr = bg3_trees(f);
    for (uint32_t i = 0; i < h->num_trees; ++i) {
        const Bg3Tree *t = tr + i;
        const int env = t->kind == BG3_KIND_TIE_ENVMAP_SECOND ||
                        t->kind == BG3_KIND_TIE_ENVMAP_SECOND_TRANS ||
                        t->kind == BG3_KIND_TIE_ENVMAP_SECOND_WATER;
        const int tie = (t->kind >= BG3_KIND_TIE_NORMAL && t->kind <= BG3_KIND_TIE_ENVMAP_SECOND) || env;
        const int shrub = t->kind == BG3_KIND_SHRUB;
        if ((!tie && !shrub && (t->geo > 2 || t->kind > BG3_KIND_WATER)) ||
            (tie && t->geo > 3) || (shrub && t->geo != 0) || t->st_shift > 15 || t->strips > 1)
            return "tree kind";
        if (!span_ok(f, size, t->segments, (uint64_t)t->num_segments * sizeof(Bg3Segment), 4) ||
            !span_ok(f, size, t->draws, (uint64_t)t->num_draws * sizeof(Bg3Draw), 4) ||
            !span_ok(f, size, t->groups, (uint64_t)t->num_groups * sizeof(Bg3Group), 4) ||
            !span_ok(f, size, t->nodes, (uint64_t)t->num_nodes * sizeof(Bg3Node), 16) ||
            !span_ok(f, size, t->tod, t->tod_size, 16))
            return "tree tables";
        if ((uint64_t)((t->tod_colors + 3u) / 4u) * 128u != t->tod_size) return "time-of-day size";
        const Bg3Segment *sg = BG3_AT(f, Bg3Segment, t->segments);
        for (uint32_t s = 0; s < t->num_segments; ++s) {
            if (!sg[s].num_verts || sg[s].num_verts > BG3_MAX_SEGMENT_VERTS ||
                sg[s].num_indices % (t->strips ? 2 : 3) ||
                !span_ok(f, size, sg[s].verts, (uint64_t)sg[s].num_verts * sizeof(Bg3Vertex), 16) ||
                !span_ok(f, size, sg[s].color_index, (uint64_t)sg[s].num_verts * 2u, 2) ||
                !span_ok(f, size, sg[s].indices, (uint64_t)sg[s].num_indices * 2u, 16) ||
                (shrub != (sg[s].base_rgb != 0)) ||
                (sg[s].base_rgb && !span_ok(f, size, sg[s].base_rgb, (uint64_t)sg[s].num_verts * 4u, 4)) ||
                (env != (sg[s].envmap != 0)) ||
                (sg[s].envmap &&
                 !span_ok(f, size, sg[s].envmap, (uint64_t)sg[s].num_verts * sizeof(Bg3EnvVertex), 4)))
                return "segment";
            if (sg[s].envmap) {
                const Bg3EnvVertex *ev = BG3_AT(f, Bg3EnvVertex, sg[s].envmap);
                for (uint32_t k = 0; k < sg[s].num_verts; ++k)
                    for (int q = 0; q < 3; ++q)
                        if (ev[k].n[q] < -511 || ev[k].n[q] > 511) return "envmap normal";
            }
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
                if (gg->num_inds % (t->strips ? 2 : 3)) return "group size";
                if (gg->vis_idx != 0xffffu && gg->vis_idx >= t->num_nodes) return "group node";
                sum += gg->num_inds;
            }
            if (sum != d[k].num_indices) return "groups do not cover the draw";
        }
        if (t->tie_lod) {
            if (!tie || h->version < 11u) return "levels of detail on a tree that has none";
            if (!span_ok(f, size, t->tie_lod, sizeof(Bg3TieLod), 4)) return "tie lod";
            const Bg3TieLod *lod = BG3_AT(f, Bg3TieLod, t->tie_lod);
            if (lod->num_instances >= 0xffffu ||
                !span_ok(f, size, lod->instances, (uint64_t)lod->num_instances * sizeof(Bg3TieInstance), 4) ||
                !span_ok(f, size, lod->protos, (uint64_t)lod->num_protos * sizeof(Bg3TieProto), 4))
                return "tie lod tables";
            const Bg3TieInstance *in = BG3_AT(f, Bg3TieInstance, lod->instances);
            for (uint32_t k = 0; k < lod->num_instances; ++k)
                if (in[k].proto >= lod->num_protos || (in[k].parent != 0xffffu && in[k].parent >= t->num_nodes) ||
                    !(in[k].sphere[3] >= 0.f))
                    return "tie instance";
            for (uint32_t k = 0; k < t->num_groups; ++k)
                if (g[k].inst != 0xffffu &&
                    (g[k].inst >= lod->num_instances || in[g[k].inst].parent != g[k].vis_idx))
                    return "group instance";
        }
    }
    if (!span_ok(f, size, h->merc_model_table, (uint64_t)h->num_merc_models * sizeof(Bg3MercModel), 4))
        return "merc table";
    const Bg3MercModel *mm = bg3_merc_models(f);
    for (uint32_t i = 0; i < h->num_merc_models; ++i) {
        const Bg3MercModel *m = mm + i;
        if (memchr(m->name, 0, sizeof m->name) == NULL || !m->name[0]) return "merc name";
        if (m->st_shift > 15 || m->num_verts > 65535u || m->num_indices % 3 || m->max_bones > 128)
            return "merc model";
        if (!span_ok(f, size, m->effects, (uint64_t)m->num_effects * sizeof(Bg3MercEffect), 4) ||
            !span_ok(f, size, m->draws, (uint64_t)m->num_draws * sizeof(Bg3MercDraw), 4) ||
            !span_ok(f, size, m->batches, (uint64_t)m->num_batches * sizeof(Bg3MercBatch), 4) ||
            !span_ok(f, size, m->verts, (uint64_t)m->num_verts * sizeof(Bg3MercVertex), 16) ||
            !span_ok(f, size, m->indices, (uint64_t)m->num_indices * 2u, 16))
            return "merc tables";
        const Bg3MercEffect *e = BG3_AT(f, Bg3MercEffect, m->effects);
        const Bg3MercDraw *d = BG3_AT(f, Bg3MercDraw, m->draws);
        const Bg3MercBatch *b = BG3_AT(f, Bg3MercBatch, m->batches);
        const uint16_t *ix = BG3_AT(f, uint16_t, m->indices);
        const Bg3MercVertex *v = BG3_AT(f, Bg3MercVertex, m->verts);
        uint32_t draw_at = 0, batch_at = 0, index_at = 0;
        for (uint32_t k = 0; k < m->num_effects; ++k) {
            const Bg3MercEffect *ek = e + k;
            const uint64_t nd = (uint64_t)ek->num_draws + ek->num_fix_draws + ek->num_mod_draws;
            if (ek->first_draw != draw_at || (uint64_t)ek->first_draw + nd > m->num_draws)
                return "merc effect draws";
            if (ek->has_envmap && ek->envmap_tex >= 0 && (uint32_t)ek->envmap_tex >= h->num_textures)
                return "merc envmap texture";
            if (ek->has_mod_draw) {
                if ((uint64_t)ek->mod_first_vert + ek->mod_num_verts > m->num_verts ||
                    ek->num_mod_vertices > 65535u)
                    return "merc mod vertices";
                if (!span_ok(f, size, ek->mod_copy_first, ((uint64_t)ek->num_mod_vertices + 1u) * 4u, 4) ||
                    !span_ok(f, size, ek->mod_copy_list, (uint64_t)ek->mod_num_verts * 2u, 4) ||
                    !span_ok(f, size, ek->blerc_int, (uint64_t)ek->num_blerc_int * 4u, 4) ||
                    !span_ok(f, size, ek->blerc_float, (uint64_t)ek->num_blerc_float * 32u, 16))
                    return "merc mod tables";
                const uint32_t *cf = BG3_AT(f, uint32_t, ek->mod_copy_first);
                const uint16_t *cl = BG3_AT(f, uint16_t, ek->mod_copy_list);
                if (cf[0] != 0 || cf[ek->num_mod_vertices] != ek->mod_num_verts) return "merc mod copies";
                for (uint32_t i = 0; i < ek->num_mod_vertices; ++i)
                    if (cf[i + 1] < cf[i]) return "merc mod copies";
                for (uint32_t i = 0; i < ek->mod_num_verts; ++i)
                    if (cl[i] >= ek->mod_num_verts) return "merc mod copies";
                /* blerc streams: every target index below 40, every vertex in
                 * range, and the float stream exactly as long as they say */
                const uint32_t *bi = BG3_AT(f, uint32_t, ek->blerc_int);
                uint64_t nf = 0;
                for (uint32_t i = 0; i < ek->num_blerc_int;) {
                    ++nf;
                    while (i < ek->num_blerc_int && bi[i] != 0xffffffffu) {
                        if (bi[i] >= 40u) return "blerc target";
                        ++nf;
                        ++i;
                    }
                    if (i + 1u >= ek->num_blerc_int || bi[i + 1u] >= ek->num_mod_vertices)
                        return "blerc vertex";
                    i += 2u;
                }
                if (nf != ek->num_blerc_float) return "blerc floats";
                if (!span_ok(f, size, ek->frag_mask, ek->num_frag_mask, 4) ||
                    !span_ok(f, size, ek->lump4, (uint64_t)ek->num_mod_vertices * 2u, 4) ||
                    ek->num_frag_mask > 65535u || ek->expect_vidx_end > 65535u)
                    return "merc update-verts tables";
            } else if (ek->num_fix_draws || ek->num_mod_draws || ek->mod_num_verts ||
                       ek->num_blerc_int || ek->num_blerc_float || ek->num_frag_mask) {
                return "merc mod tables";
            }
            for (uint64_t j = 0; j < nd; ++j, ++draw_at) {
                const Bg3MercDraw *dk = d + draw_at;
                const int mod = j >= (uint64_t)ek->num_draws + ek->num_fix_draws;
                const uint32_t base = mod ? ek->mod_first_vert : 0u;
                const uint32_t limit = mod ? ek->mod_num_verts : m->num_verts;
                if (dk->first_batch != batch_at || (uint64_t)dk->first_batch + dk->num_batches > m->num_batches)
                    return "merc draw batches";
                if (dk->tex >= 0 && (uint32_t)dk->tex >= h->num_textures) return "merc draw texture";
                for (uint32_t q2 = 0; q2 < dk->num_batches; ++q2, ++batch_at) {
                    const Bg3MercBatch *bk = b + batch_at;
                    if (bk->first_index != index_at || !bk->num_indices || bk->num_indices % 3 ||
                        (uint64_t)bk->first_index + bk->num_indices > m->num_indices ||
                        !bk->num_bones || bk->num_bones > BG3_MERC_MAX_BONES)
                        return "merc batch";
                    for (uint32_t jj = 0; jj < bk->num_bones; ++jj)
                        if (bk->bone[jj] >= m->max_bones) return "merc batch bone";
                    for (uint32_t jj = 0; jj < bk->num_indices; ++jj) {
                        const uint32_t vi = ix[bk->first_index + jj];
                        if (vi >= limit) return "merc index past vertices";
                        const Bg3MercVertex *vv = v + base + vi;
                        for (int q = 0; q < 3; ++q)
                            if (vv->bone[q] >= bk->num_bones) return "merc vertex bone";
                        if ((unsigned)vv->w[0] + vv->w[1] + vv->w[2] != 255u) return "merc weights";
                    }
                    index_at += bk->num_indices;
                }
            }
        }
        if (draw_at != m->num_draws) return "merc effects do not cover the draws";
        if (batch_at != m->num_batches) return "merc draws do not cover the batches";
        if (index_at != m->num_indices) return "merc batches do not cover the indices";
    }
    if (h->wind_table) {
        if (!span_ok(f, size, h->wind_table, sizeof(Bg3WindSet), 4)) return "wind table";
        const Bg3WindSet *ws = BG3_AT(f, Bg3WindSet, h->wind_table);
        if (!span_ok(f, size, ws->trees, (uint64_t)ws->num_trees * sizeof(Bg3WindTree), 4)) return "wind trees";
        const Bg3WindTree *wt = BG3_AT(f, Bg3WindTree, ws->trees);
        for (uint32_t i = 0; i < ws->num_trees; ++i) {
            const Bg3WindTree *t = wt + i;
            if (!t->num_verts || t->num_verts > BG3_MAX_SEGMENT_VERTS || t->num_indices % 3 ||
                t->st_shift > 15 ||
                !span_ok(f, size, t->verts, (uint64_t)t->num_verts * sizeof(Bg3Vertex), 16) ||
                !span_ok(f, size, t->color_index, (uint64_t)t->num_verts * 2u, 2) ||
                !span_ok(f, size, t->indices, (uint64_t)t->num_indices * 2u, 16) ||
                !span_ok(f, size, t->draws, (uint64_t)t->num_draws * sizeof(Bg3WindDraw), 4) ||
                !span_ok(f, size, t->groups, (uint64_t)t->num_groups * sizeof(Bg3WindGroup), 4) ||
                !span_ok(f, size, t->instances, (uint64_t)t->num_instances * sizeof(Bg3WindInstance), 16) ||
                !span_ok(f, size, t->nodes, (uint64_t)t->num_nodes * sizeof(Bg3Node), 16) ||
                !span_ok(f, size, t->tod, t->tod_size, 16) ||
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

int bg3_tie_geom(const Bg3TieView *v, const Bg3TieInstance *in, const Bg3TieProto *p)
{
    if (p->flags & 1u) return -1;
    const float *s = in->sphere;
    const float (*r)[4] = v->camera_rot;
    /* the instance's centre in the camera's space (vf6) */
    float c[3];
    for (int j = 0; j < 3; ++j) c[j] = r[0][j] * s[0] + r[1][j] * s[1] + r[2][j] * s[2] + r[3][j];
    const float d = c[2] - s[3];        /* the sphere's near edge along the view axis (vf8) */
    const float mid = d - p->dists[2];  /* the work's dist-test z and w */
    const float far = d - p->dists[3];
    const int lod = far > 0.f ? 3 : mid > 0.f ? 2 : 1;
    if (p->flags & 2u) {
        /* shiny: the shine's fade, 0..128 by the distance to the centre; with any
           shine at all the instance goes to generic, which takes no model 0 */
        const float len = sqrtf(c[0] * c[0] + c[1] * c[1] + c[2] * c[2]);
        float fade = (p->envmap_fade_far + s[3] - len) * p->envmap_rfade;
        if (!(fade > 0.f)) fade = 0.f;
        if (fade > 128.f) fade = 128.f;
        if ((int)fade & 255) return lod;
    }
    /* tie-near: the sphere comes nearer than hmge-d z, or reaches outside any
       of the four guard planes (the game tests the sign bits) */
    if (signbit(d - v->near_z)) return 0;
    for (int i = 0; i < 4; ++i) {
        const float g = v->guard[0][i] * s[0] + v->guard[1][i] * s[1] + v->guard[2][i] * s[2] - v->guard[3][i] - s[3];
        if (signbit(g)) return 0;
    }
    return lod;
}

void bg3_tie_choose(const uint8_t *f, const Bg3Tree *t, const Bg3TieView *v, const float planes[4][4],
                    const uint8_t *occlusion, const uint8_t *node_choice, uint8_t *inst_choice)
{
    const Bg3TieLod *lod = BG3_AT(f, Bg3TieLod, t->tie_lod);
    const Bg3TieInstance *in = BG3_AT(f, Bg3TieInstance, lod->instances);
    const Bg3TieProto *pr = BG3_AT(f, Bg3TieProto, lod->protos);
    for (uint32_t i = 0; i < lod->num_instances; ++i) {
        const Bg3TieInstance *x = in + i;
        uint8_t c = 0xffu;
        if (x->parent != 0xffffu && node_choice[x->parent] != 3u &&
            (!occlusion || (occlusion[x->vis_id / 8u] & (1u << (7u - (x->vis_id & 7u))))) &&
            bg3_sphere_in_planes(x->sphere, planes)) {
            if (!v) c = 0;
            else {
                const int g = bg3_tie_geom(v, x, pr + x->proto);
                c = g < 0 ? 0xffu : (uint8_t)g;
            }
        }
        inst_choice[i] = c;
    }
}

/* The weights of each palette and colour channel, as the game's vector code
 * reads them: the low eight bits of sixteen halfwords. */
static void bg3_tod_weights(const int32_t itimes[4][4], uint16_t weights[8][4])
{
    for (int component = 0; component < 8; ++component) {
        const int quad = component / 2, word_off = (component % 2) * 2;
        for (int ch = 0; ch < 4; ++ch) {
            const uint32_t word = (uint32_t)itimes[quad][word_off + ch / 2];
            const uint32_t hw = (ch % 2) ? (word >> 16) : word;
            weights[component][ch] = (uint16_t)(hw & 0xffu);
        }
    }
}

/* The usual case: weights that cannot pass 16 bits (the game's add up to 64).
 * Weights of zero are left out, and two channels are added at a time. Returns
 * whether it is that case. */
typedef struct { uint32_t used[8], num_used; } Bg3TodUsed;
static int bg3_tod_usual(uint16_t weights[8][4], Bg3TodUsed *u)
{
    uint32_t sum[4] = {0};
    u->num_used = 0;
    for (uint32_t component = 0; component < 8; ++component) {
        uint32_t any = 0;
        for (int ch = 0; ch < 4; ++ch) { any |= weights[component][ch]; sum[ch] += weights[component][ch]; }
        if (any) u->used[u->num_used++] = component;
    }
    return sum[0] <= 257u && sum[1] <= 257u && sum[2] <= 257u && sum[3] <= 257u;
}

static inline void bg3_tod_one(const uint8_t *tod, uint32_t i, uint16_t weights[8][4], const Bg3TodUsed *use,
                               uint8_t *out)
{
    const uint8_t *in = tod + (i / 4u) * 128u + (i & 3u) * 4u;
    uint32_t rb = 0, ga = 0;
    for (uint32_t u = 0; u < use->num_used; ++u) {
        const uint8_t *c = in + use->used[u] * 16u;
        const uint16_t *w = weights[use->used[u]];
        rb += (uint32_t)c[0] * w[0] + ((uint32_t)c[2] * w[2] << 16);
        ga += (uint32_t)c[1] * w[1] + ((uint32_t)c[3] * w[3] << 16);
    }
    const uint32_t r = (rb & 0xffffu) >> 6, g = (ga & 0xffffu) >> 6, b = rb >> 22, a = ga >> 22;
    uint8_t *o = out + i * 4u;
    o[0] = (uint8_t)(r > 255u ? 255u : r);
    o[1] = (uint8_t)(g > 255u ? 255u : g);
    o[2] = (uint8_t)(b > 255u ? 255u : b);
    o[3] = (uint8_t)(a > 128u ? 128u : a);
}

void bg3_tod_blend(const uint8_t *tod, uint32_t colors, const int32_t itimes[4][4], uint8_t *out)
{
    uint16_t weights[8][4];
    Bg3TodUsed use;
    bg3_tod_weights(itimes, weights);
    if (bg3_tod_usual(weights, &use)) {
        for (uint32_t i = 0; i < colors; ++i) bg3_tod_one(tod, i, weights, &use, out);
        return;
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

void bg3_tod_parts(const uint8_t *tod, uint32_t colors, Bg3TodParts *p, uint8_t *mask)
{
    p->num_alpha = 0;
    p->many_alpha = 0;
    for (uint32_t i = 0; i < colors; ++i) {
        const uint8_t *in = tod + (i / 4u) * 128u + (i & 3u) * 4u;
        uint8_t m = 0, alpha[8];
        for (uint32_t k = 0; k < 8u; ++k) {
            const uint8_t *c = in + k * 16u;
            if (c[0] | c[1] | c[2]) m = (uint8_t)(m | 1u << k);
            alpha[k] = c[3];
        }
        mask[i] = m;
        if (p->many_alpha) continue;
        uint32_t j = 0;
        while (j < p->num_alpha && memcmp(p->alpha[j], alpha, 8)) ++j;
        if (j < p->num_alpha) continue;
        if (j == BG3_TOD_ALPHAS) p->many_alpha = 1;
        else memcpy(p->alpha[p->num_alpha++], alpha, 8);
    }
}

uint32_t bg3_tod_changed(const Bg3TodParts *p, const int32_t was[4][4], const int32_t now[4][4])
{
    uint16_t a[8][4], b[8][4];
    Bg3TodUsed use;
    uint32_t parts = 0, alpha = 0;
    bg3_tod_weights(was, a);
    bg3_tod_weights(now, b);
    if (!bg3_tod_usual(a, &use) || !bg3_tod_usual(b, &use)) return BG3_TOD_ALL;
    for (uint32_t k = 0; k < 8u; ++k) {
        if (a[k][0] != b[k][0] || a[k][1] != b[k][1] || a[k][2] != b[k][2]) parts |= 1u << k;
        alpha |= (uint32_t)(a[k][3] ^ b[k][3]);
    }
    if (!alpha) return parts;
    if (p->many_alpha) return BG3_TOD_ALL;
    for (uint32_t j = 0; j < p->num_alpha; ++j) {
        uint32_t x = 0, y = 0;
        for (uint32_t k = 0; k < 8u; ++k) {
            x += (uint32_t)p->alpha[j][k] * a[k][3];
            y += (uint32_t)p->alpha[j][k] * b[k][3];
        }
        x >>= 6; y >>= 6;
        if ((x > 128u ? 128u : x) != (y > 128u ? 128u : y)) return BG3_TOD_ALL;
    }
    return parts;
}

void bg3_tod_blend_parts(const uint8_t *tod, uint32_t colors, const int32_t itimes[4][4], const uint8_t *mask,
                         uint32_t parts, uint8_t *out)
{
    uint16_t weights[8][4];
    Bg3TodUsed use;
    bg3_tod_weights(itimes, weights);
    bg3_tod_usual(weights, &use);
    const uint32_t four = parts * 0x01010101u;
    uint32_t i = 0;
    for (; i + 4u <= colors; i += 4u) {
        uint32_t m;
        memcpy(&m, mask + i, 4);
        if (!(m & four)) continue;
        for (uint32_t k = 0; k < 4u; ++k)
            if (mask[i + k] & parts) bg3_tod_one(tod, i + k, weights, &use, out);
    }
    for (; i < colors; ++i)
        if (mask[i] & parts) bg3_tod_one(tod, i, weights, &use, out);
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

/* A run goes from one placed object to the next somewhere: a triangle that
 * makes the box's sides much longer starts a new piece, unless the piece is
 * small in the world or has too few triangles to be worth its own test.
 * A step is one triangle of a list, or the two triangles that start at an
 * even place in strips. Triangles that name a vertex twice, as those between
 * two strips do, have no area and count for nothing. */
uint32_t bg3_cluster_run(const Bg3Vertex *v, const uint16_t *ix, uint32_t inds, int strips, Bg3Cluster *out)
{
    const uint32_t step = strips ? 2u : 3u;
    uint32_t n = 0;
    float lo[3] = {0}, hi[3] = {0};
    uint32_t in = 0, seen = 0, low = 0, high = 0; /* steps, ones with an area, vertex numbers */
    for (uint32_t at = 0; at <= inds; at += step) {
        float a[3] = {0}, b[3] = {0};
        uint32_t l = 0xffffffffu, h = 0;
        const int last = at >= inds;
        for (uint32_t t = at; !last && t < at + (strips ? 2u : 1u) && t + 2u < inds; ++t) {
            const uint32_t i[3] = {ix[t], ix[t + 1u], ix[t + 2u]};
            if (i[0] == i[1] || i[1] == i[2] || i[0] == i[2]) continue;
            for (int c = 0; c < 3; ++c) {
                const float *p = &v[i[c]].x;
                for (int k = 0; k < 3; ++k) {
                    if (h < l || p[k] < a[k]) a[k] = p[k];
                    if (h < l || p[k] > b[k]) b[k] = p[k];
                }
                if (h < l) l = h = i[c];
                if (i[c] < l) l = i[c];
                if (i[c] > h) h = i[c];
            }
        }
        int cut = last || in >= BG3_CLUSTER_MAX_STEPS;
        if (!cut && l <= h && seen >= BG3_CLUSTER_MIN_STEPS) {
            float now = 0.f, with = 0.f;
            for (int k = 0; k < 3; ++k) {
                now += hi[k] - lo[k];
                with += (b[k] > hi[k] ? b[k] : hi[k]) - (a[k] < lo[k] ? a[k] : lo[k]);
            }
            cut = (with > 12.f && with > 1.5f * now) ||
                  (seen >= 4u * BG3_CLUSTER_MIN_STEPS && with > 60.f && with > now);
        }
        if (cut && in) {
            Bg3Cluster *c = out + n++;
            c->num_steps = (uint8_t)in;
            c->always = 0;
            c->first_vert = (uint16_t)low;
            c->last_vert = (uint16_t)high;
            for (int k = 0; k < 3; ++k) {
                const float f = floorf(lo[k] * 8.f), g = ceilf(hi[k] * 8.f);
                if (!(f >= -32768.f && g <= 32767.f)) { c->always = 1; c->box[k] = c->box[k + 3] = 0; }
                else { c->box[k] = (int16_t)f; c->box[k + 3] = (int16_t)g; }
            }
            in = seen = 0;
        }
        if (last) break;
        ++in;
        if (l > h) continue; /* nothing with an area */
        for (int k = 0; k < 3; ++k) {
            if (!seen || a[k] < lo[k]) lo[k] = a[k];
            if (!seen || b[k] > hi[k]) hi[k] = b[k];
        }
        if (!seen || l < low) low = l;
        if (!seen || h > high) high = h;
        ++seen;
    }
    return n;
}

/* Normals * 2^14 against boxes in 1/8 m: each product below 2^29, and the
 * rounded normal moves a point of the box by at most 3 * 4096 / 2^15 =
 * 0.375 m, under the half meter added. A plane too far to be written down
 * leaves nothing out. */
void bg3_cluster_planes(const float planes[4][4], Bg3ClusterPlane out[4])
{
    for (int i = 0; i < 4; ++i) {
        const float d = (planes[i][3] + 0.5f) * (8.f * 16384.f);
        const int ok = d > -1.0e9f && d < 1.0e9f;
        for (int k = 0; k < 3; ++k) {
            out[i].n[k] = ok ? (int32_t)lrintf(planes[i][k] * 16384.f) : 0;
            out[i].at[k] = (uint8_t)(out[i].n[k] > 0 ? k + 3 : k);
        }
        out[i].d = ok ? (int32_t)d : 0;
    }
}

void bg3_expand_colors(const uint8_t *f, const Bg3Segment *sg, const uint8_t *pal, uint8_t *out)
{
    bg3_expand_colors_part(f, sg, pal, out, 0, sg->num_verts);
}

void bg3_expand_colors_part(const uint8_t *f, const Bg3Segment *sg, const uint8_t *pal, uint8_t *out,
                            uint32_t first, uint32_t end)
{
    const uint16_t *ci = BG3_AT(f, uint16_t, sg->color_index);
    if (!sg->base_rgb) {
        uint32_t *o = (uint32_t *)(void *)out;
        const uint32_t *p = (const uint32_t *)(const void *)pal;
        uint32_t v = first;
        for (; v < end && (v & 3u); ++v) o[v] = p[ci[v]];
        for (; v + 4u <= end; v += 4u) { /* two indices to a read */
            uint32_t i[2];
            memcpy(i, ci + v, 8);
            const uint32_t c0 = p[i[0] & 0xffffu], c1 = p[i[0] >> 16], c2 = p[i[1] & 0xffffu], c3 = p[i[1] >> 16];
            o[v] = c0; o[v + 1u] = c1; o[v + 2u] = c2; o[v + 3u] = c3;
        }
        for (; v < end; ++v) o[v] = p[ci[v]];
        return;
    }
    /* (base * colour * 2 + 127) / 255, no more than 255: x / 255 is
     * (x + 1) * 257 >> 16 as far as x = 255 * 257 (halved throughout) */
    const uint32_t *b = BG3_AT(f, uint32_t, sg->base_rgb), *p = (const uint32_t *)(const void *)pal;
    uint32_t *o = (uint32_t *)(void *)out;
    for (uint32_t v = first; v < end; ++v) {
        const uint32_t w = b[v], c = p[ci[v]];
        const uint32_t w2 = w & 0xff00ffu, c2 = c & 0xff00ffu;
        uint32_t x = (w2 & 0xffffu) * (c2 & 0xffffu) + 64u, z = (w2 >> 16) * (c2 >> 16) + 64u;
        uint32_t y = (w >> 8 & 0xffu) * (c >> 8 & 0xffu) + 64u;
        x += x << 8;
        y += y << 8;
        z += z << 8;
#if defined(__ARM_FEATURE_SAT) || defined(__ARM_ARCH_6K__)
        __asm__("usat %0, #8, %0, asr #15" : "+r"(x));
        __asm__("usat %0, #8, %0, asr #15" : "+r"(y));
        __asm__("usat %0, #8, %0, asr #15" : "+r"(z));
#else
        x >>= 15; y >>= 15; z >>= 15;
        x = x > 255u ? 255u : x; y = y > 255u ? 255u : y; z = z > 255u ? 255u : z;
#endif
        o[v] = x | y << 8 | z << 16 | (c & 0xff000000u);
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
    if (r->bit_flags & 4u) {  /* pc-merc-bits pc-blerc (bit 2) */
        if (p + 160 > end) return "blerc weights";
        memcpy(r->blerc, p, 160);
        p += 160;
    }
    const uint32_t f = (r->effect_count + 3u) / 4u;
    if (p + (size_t)f * 32u > end) return "fades";
    memcpy(r->fade, p, (size_t)r->effect_count * 4u);
    memcpy(r->effect_addr, p + (size_t)f * 16u, (size_t)r->effect_count * 4u);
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

void bg3_merc_blerc(const uint8_t *f, const Bg3MercEffect *e, const float weights[40],
                    Bg3MercVertex *region)
{
    const uint32_t *bi = BG3_AT(f, uint32_t, e->blerc_int);
    const float *bf = BG3_AT(f, float, e->blerc_float);
    const uint32_t *cf = BG3_AT(f, uint32_t, e->mod_copy_first);
    const uint16_t *cl = BG3_AT(f, uint16_t, e->mod_copy_list);
    uint32_t i = 0;
    while (i < e->num_blerc_int) {
        float p[3] = {bf[0], bf[1], bf[2]}, n[3] = {bf[4], bf[5], bf[6]};
        bf += 8;
        while (bi[i] != 0xffffffffu) {
            const float w = weights[bi[i]];
            for (int k = 0; k < 3; ++k) {
                p[k] = p[k] + bf[k] * w;
                n[k] = n[k] + bf[4 + k] * w;
            }
            bf += 8;
            ++i;
        }
        const uint32_t dest = bi[i + 1u];
        i += 2u;
        /* the shader normalizes the skinned normal; quantize the direction */
        const float len2 = n[0] * n[0] + n[1] * n[1] + n[2] * n[2];
        int8_t qn[3];
        const int have_n = len2 > 1e-20f && isfinite(len2);
        if (have_n) {
            const float s = 127.f / sqrtf(len2);
            for (int k = 0; k < 3; ++k) {
                long q = lroundf(n[k] * s);
                qn[k] = (int8_t)(q < -127 ? -127 : q > 127 ? 127 : q);
            }
        }
        for (uint32_t c = cf[dest]; c < cf[dest + 1u]; ++c) {
            Bg3MercVertex *out = region + cl[c];
            out->x = p[0];
            out->y = p[1];
            out->z = p[2];
            if (have_n) {
                out->n[0] = qn[0];
                out->n[1] = qn[1];
                out->n[2] = qn[2];
            }
        }
    }
}

static float bg3_bits(uint32_t u)
{
    float f;
    memcpy(&f, &u, 4);
    return f;
}

const char *bg3_merc_update_verts(const uint8_t *f, const Bg3MercModel *m,
                                  const Bg3MercEffect *e, const uint8_t *ee, uint32_t ee_size,
                                  uint32_t effect_addr, Bg3MercVertex *region)
{
    /* merc-effect: frag-geo pointer at 0, frag-ctrl pointer at 4, frag-count
     * u16 at 18 (as Merc2 reads it) */
    if ((uint64_t)effect_addr + 20u > ee_size) return "merc-effect address";
    uint32_t frag_addr, ctrl_addr;
    uint16_t frag_cnt;
    memcpy(&frag_addr, ee + effect_addr, 4);
    memcpy(&ctrl_addr, ee + effect_addr + 4, 4);
    memcpy(&frag_cnt, ee + effect_addr + 18, 2);
    if (frag_cnt < e->num_frag_mask) return "fragment count";
    const uint8_t *mask = BG3_AT(f, uint8_t, e->frag_mask);
    const uint16_t *lump4 = BG3_AT(f, uint16_t, e->lump4);
    const uint32_t *cf = BG3_AT(f, uint32_t, e->mod_copy_first);
    const uint16_t *cl = BG3_AT(f, uint16_t, e->mod_copy_list);
    /* Where each unpacked vertex lives: vertices are numbered across the
     * masked fragments in order, as Merc2's vidx. */
    enum { MAX_FRAGS = 512 };
    static struct { uint32_t addr, word, first, count; float off[3]; } fr[MAX_FRAGS];
    uint32_t nfr = 0, vidx = 0;
    for (uint32_t fi = 0; fi < e->num_frag_mask; ++fi) {
        if ((uint64_t)ctrl_addr + 4u > ee_size || (uint64_t)frag_addr + 12u > ee_size)
            return "fragment address";
        const uint8_t *ctrl = ee + ctrl_addr;
        const uint8_t *frag = ee + frag_addr;
        const uint32_t mat_xfer_count = ctrl[3];
        if (mask[fi]) {
            const uint32_t u4 = ((ctrl[0] + 3u) / 4u) * 16u;
            const uint32_t l4 = u4 + ((ctrl[1] + 3u) / 4u) * 16u;
            const uint32_t mm_off = frag[10];
            if ((uint64_t)frag_addr + (uint64_t)mm_off * 16u + 12u > ee_size ||
                (uint64_t)frag_addr + l4 > ee_size)
                return "fragment data";
            if (nfr == MAX_FRAGS) return "too many fragments";
            uint32_t n = 0;
            for (uint32_t w = u4 / 4u; w + 2u < l4 / 4u; w += 3u) n++;
            fr[nfr].addr = frag_addr;
            fr[nfr].word = u4 / 4u;
            fr[nfr].first = vidx;
            fr[nfr].count = n;
            memcpy(fr[nfr].off, frag + mm_off * 16u, 12);
            vidx += n;
            nfr++;
        }
        ctrl_addr += 4u + 2u * mat_xfer_count;
        frag_addr += (uint32_t)frag[11] * 16u;
    }
    if (vidx != e->expect_vidx_end) return "vertex count";
    const float st_scale = (float)(1u << m->st_shift);
    for (uint32_t vi = 0; vi < e->num_mod_vertices; ++vi) {
        const uint32_t a = lump4[vi];
        if (a >= vidx) continue;  /* Merc2 keeps the model's vertex */
        uint32_t lo = 0, hi = nfr;
        while (hi - lo > 1u) {
            const uint32_t mid = (lo + hi) / 2u;
            if (fr[mid].first <= a) lo = mid;
            else hi = mid;
        }
        const uint8_t *q = ee + fr[lo].addr + 4u * (fr[lo].word + 3u * (a - fr[lo].first));
        float p[3], n[3], uv[2];
        for (int k = 0; k < 3; ++k) {
            p[k] = bg3_bits(0x4b010000u + q[4 * k + 3]);
            p[k] = p[k] + fr[lo].off[k];
            p[k] = p[k] * m->xyz_scale;
            n[k] = bg3_bits(0x47800000u + q[4 * k + 2]);
            n[k] = n[k] + -65537.f;
        }
        uv[0] = bg3_bits(m->st_vif_add + q[8]) + m->st_magic;
        uv[1] = bg3_bits(m->st_vif_add + q[9]) + m->st_magic;
        int8_t qn[3];
        int16_t qs[2];
        for (int k = 0; k < 3; ++k) {
            long t = lroundf(n[k] * 127.f);
            qn[k] = (int8_t)(t < -127 ? -127 : t > 127 ? 127 : t);
        }
        for (int k = 0; k < 2; ++k) {
            const float x = uv[k] * st_scale;
            long t = isfinite(x) ? lroundf(x < -32768.f ? -32768.f : x > 32767.f ? 32767.f : x) : 0;
            qs[k] = (int16_t)t;
        }
        for (uint32_t c = cf[vi]; c < cf[vi + 1u]; ++c) {
            Bg3MercVertex *o = region + cl[c];
            o->x = p[0];
            o->y = p[1];
            o->z = p[2];
            o->n[0] = qn[0];
            o->n[1] = qn[1];
            o->n[2] = qn[2];
            o->s = qs[0];
            o->t = qs[1];
        }
    }
    return 0;
}
