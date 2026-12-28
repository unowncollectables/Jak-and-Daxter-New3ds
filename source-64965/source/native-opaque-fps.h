/* Pure stock-state predicate used by the CPU gate and the linked tests.
 * The caller separately authenticates native sparse Training & direct atlas. */
static inline unsigned source_opaque_fps_state(unsigned flags, unsigned param,
                                              unsigned lod, bool proven_rgb8)
{
    if (!proven_rgb8 || lod || (flags & ~0x10030000u) != 0x24002504u)
        return flags;
    /* Exact 2D, linear mag/min, ordinary repeat/edge clamp, no border or mip. */
    if ((param & ~0x2200u) != 6u)
        return flags;
    return flags & ~0x0000ff04u;
}
