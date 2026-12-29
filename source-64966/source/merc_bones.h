/* A merc batch's bones as shader constants (native-merc.inc), kept apart so
 * that tools/speed/merc_bones_test.c runs the same code. */
#ifndef MERC_BONES_H
#define MERC_BONES_H
#define MERC_BONES_MAX 64u

/* One bone's six rows, X rows 0..2 and R rows 0..2, from its pris-mtx: t-mtx
 * (4 quadwords, vector k = column k) then n-mtx (3 quadwords). */
static inline void merc_bone_rows(C3D_FVec *u, const u8 *pris)
{
    float m[7][4];
    memcpy(m, pris, sizeof m);
    for (int r = 0; r < 3; ++r) {
        C3D_FVec *x = &u[r], *n = &u[3 + r];
        x->x = m[0][r]; x->y = m[1][r]; x->z = m[2][r]; x->w = m[3][r];
        /* a bone scaled to nothing has no inverse: the PS2's largest
         * number times zero is a zero normal (ambient light only), where
         * 1/0 here made NaN, and a NaN colour drops the whole triangle */
        n->x = isfinite(m[4][r]) ? m[4][r] : 0.f;
        n->y = isfinite(m[5][r]) ? m[5][r] : 0.f;
        n->z = isfinite(m[6][r]) ? m[6][r] : 0.f;
        n->w = 0.f;
    }
}

/* What the bone constants hold: for each place, the matrix it came from.
 * With JAK_BONES_KEEP a place that holds the same matrix already is left:
 * a model's batches share most of their bones, and the matrices of a frame
 * are finished before it is drawn. count goes back to 0 whenever another
 * program has been in use or a frame begins. */
typedef struct { u32 count, addr[MERC_BONES_MAX]; } MercBonesHeld;

/* false: a matrix is missing, and the batch cannot be drawn */
static bool merc_bones_write(const Bg3MercBatch *b, const u32 *addr_by_slot, int loc, MercBonesHeld *held)
{
#if defined(JAK_BONES_KEEP) && JAK_BONES_KEEP
    for (u32 j = 0; j < b->num_bones; ++j) {
        const u32 a = addr_by_slot[b->bone[j]];
        if (!a || !source_vs_span(a, 112)) return false;
        if (j < held->count && held->addr[j] == a) continue;
        merc_bone_rows(C3D_FVUnifWritePtr(GPU_VERTEX_SHADER, loc + (int)j * 6, 6), gk_ee_base + a);
        if (j < MERC_BONES_MAX && j <= held->count) {
            held->addr[j] = a;
            if (j == held->count) held->count = j + 1u;
        }
    }
#else
    (void)held;
    C3D_FVec *u = C3D_FVUnifWritePtr(GPU_VERTEX_SHADER, loc, (int)b->num_bones * 6);
    for (u32 j = 0; j < b->num_bones; ++j) {
        const u32 a = addr_by_slot[b->bone[j]];
        if (!a || !source_vs_span(a, 112)) return false;
        merc_bone_rows(u + j * 6u, gk_ee_base + a);
    }
#endif
    return true;
}
#endif
