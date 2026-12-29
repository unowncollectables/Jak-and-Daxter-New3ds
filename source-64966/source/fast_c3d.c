/* Two citro3d and libctru calls that every draw makes, with the same GPU
 * commands for fewer instructions (JAK_FAST_C3D; the Makefile's --wrap sends
 * their callers here). citro3d looks at each of the 96 + 4 shader constants
 * of both shader types one by one before every draw, about 1500
 * instructions, though most draws change one or none.
 * tools/speed/ground_check.sh compares the command words. */
#if defined(JAK_FAST_C3D) && JAK_FAST_C3D
#include <3ds.h>
#include <citro3d.h>
#include <string.h>

void __real_GPUCMD_Add(u32 header, const u32 *param, u32 paramlength);
void __real_C3D_UpdateUniforms(GPU_SHADER_TYPE type);

void __wrap_GPUCMD_Add(u32 header, const u32 *param, u32 n)
{
    const u32 at = gpuCmdBufOffset;
    if (n <= 1u && param && gpuCmdBuf && at + 2u <= gpuCmdBufSize) {
        u32 *o = gpuCmdBuf + at;
        o[0] = param[0];
        o[1] = header;
        gpuCmdBufOffset = at + 2u;
        return;
    }
    __real_GPUCMD_Add(header, param, n);
}

/* citro3d keeps two things to itself: whether the bound shader's own
 * constants still have to go out, which it only ever sets together with
 * C3D_BoolUnifsDirty, and which constants were ever sent, which it needs
 * when the console comes back from the HOME menu. So a call with the first,
 * or with a constant not seen here before, is citro3d's own. */
void __wrap_C3D_UpdateUniforms(GPU_SHADER_TYPE type)
{
    _Static_assert(sizeof(bool) == 1 && C3D_FVUNIF_COUNT % 4 == 0 && C3D_IVUNIF_COUNT == 4, "citro3d's flags");
    static bool sent[2][C3D_FVUNIF_COUNT];
    bool *const dirty = C3D_FVUnifDirty[type];
    u32 any;
    memcpy(&any, C3D_IVUnifDirty[type], 4);
    if (any || C3D_BoolUnifsDirty[type]) goto theirs;
    u32 first = C3D_FVUNIF_COUNT, end = 0;
    for (u32 i = 0; i < C3D_FVUNIF_COUNT; i += 8u) {
        u32 a, b;
        memcpy(&a, dirty + i, 4);
        memcpy(&b, dirty + i + 4u, 4);
        if (a | b) { if (first > i) first = i; end = i + 8u; }
    }
    if (!end) return;
    for (u32 i = first; i < end; ++i) if (dirty[i] && !sent[type][i]) goto theirs;
    const u32 offset = type == GPU_GEOMETRY_SHADER ? GPUREG_GSH_BOOLUNIFORM - GPUREG_VSH_BOOLUNIFORM : 0u;
    for (u32 i = first; i < end;) {
        if (!dirty[i]) { ++i; continue; }
        u32 j = i;
        while (j < end && dirty[j]) dirty[j++] = false;
        GPUCMD_AddWrite(GPUREG_VSH_FLOATUNIFORM_CONFIG + offset, 0x80000000u | i);
        GPUCMD_AddWrites(GPUREG_VSH_FLOATUNIFORM_DATA + offset, (const u32 *)&C3D_FVUnif[type][i], (j - i) * 4u);
        i = j;
    }
    return;
theirs:
    for (u32 i = 0; i < C3D_FVUNIF_COUNT; ++i) sent[type][i] |= dirty[i];
    __real_C3D_UpdateUniforms(type);
}

#if defined(JAK_C3D_AGAIN) && JAK_C3D_AGAIN
/* C3D_DrawElements for a run of draws that differ only in their indices
 * (JAK_C3D_AGAIN). With no state changed since the last one, citro3d's
 * commands for the next are the last one's but for the index address and the
 * count, so those words are copied. The caller says when nothing changed;
 * the words themselves are checked, and anything else is citro3d's own. */
void fast_c3d_draw_elements(GPU_Primitive_t prim, int count, int type, const void *indices, bool same_state)
{
    static u32 *buf;
    static u32 end;
    static GPU_Primitive_t last_prim;
    static int last_type;
    const u32 n = prim == GPU_TRIANGLES ? 30u : 22u, at = gpuCmdBufOffset, pa = osConvertVirtToPhys(indices);
    static u32 last_pa;
    if (same_state && buf == gpuCmdBuf && end == at && last_prim == prim && last_type == type && at >= n &&
        at + n <= gpuCmdBufSize) {
        const u32 *from = gpuCmdBuf + at - n;
        u32 *o = gpuCmdBuf + at;
        if (from[5] == GPUCMD_HEADER(0, 0xF, GPUREG_INDEXBUFFER_CONFIG) &&
            from[7] == GPUCMD_HEADER(0, 0xF, GPUREG_NUMVERTICES)) {
            memcpy(o, from, n * 4u);
            o[4] += pa - last_pa;
            o[6] = (u32)count;
            gpuCmdBufOffset = end = at + n;
            last_pa = pa;
            return;
        }
    }
    C3D_DrawElements(prim, count, type, indices);
    buf = gpuCmdBuf; end = gpuCmdBufOffset; last_prim = prim; last_type = type; last_pa = pa;
}
#endif
#endif
