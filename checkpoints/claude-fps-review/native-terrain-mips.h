/* DRAFT, NOT COMPILED: the 64945 source tree is owner-local.
 * Opt-in mip levels for the Training terrain atlas (JAK_TERRAIN_MIPS=1).
 * Pinned citro3d 9f21cf7 generates RGBA8/RGB8 mips on the CPU from the
 * tiled level 0 (C3D_TexGenerateMipmap), so the J3DL format is unchanged.
 *
 * Use in source_world_atlas_load, after the JAK_TRAINING_RGB8 block and
 * before the wrap/filter/flush lines:
 *     #if JAK_TERRAIN_MIPS
 *         if(rgb_atlas && source_terrain_mipmap(t)) ++mip_count;
 *     #endif
 * then, with the existing wrap and filter calls:
 *     if(t->maxLevel) C3D_TexSetFilterMipmap(t,GPU_LINEAR);
 * C3D_TexFlush already flushes every level (C3D_TexCalcTotalSize).
 * Note: native-opaque-fps's predicate requires maxLevel==0 and will
 * exclude mipmapped draws; keep that flag off for this test. */
#ifndef NATIVE_TERRAIN_MIPS_H
#define NATIVE_TERRAIN_MIPS_H
#if defined(JAK_TERRAIN_MIPS) && JAK_TERRAIN_MIPS
static bool source_terrain_mipmap(C3D_Tex *t)
{
    if(!t||!t->data||t->maxLevel||(t->fmt!=GPU_RGBA8&&t->fmt!=GPU_RGB8))
        return false;
    const int levels=C3D_TexCalcMaxLevel(t->width,t->height);
    if(levels<1)return false;                     /* 8 texels on a side: nothing to add */
    C3D_Tex m;
    if(!C3D_TexInitMipmap(&m,t->width,t->height,(GPU_TEXCOLOR)t->fmt))
        return false;                             /* out of linear heap: keep level 0 only */
    if(m.size!=t->size||m.maxLevel!=levels){C3D_TexDelete(&m);return false;}
    memcpy(m.data,t->data,t->size);               /* level 0, same tiled layout */
    C3D_TexGenerateMipmap(&m,GPU_TEXFACE_2D);     /* box filter, levels 1..n */
    C3D_TexDelete(t);
    *t=m;                                         /* caller sets wrap/filter and flushes */
    return true;
}
#endif
#endif
