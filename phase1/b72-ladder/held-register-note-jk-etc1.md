# HELD REGISTER — cross-port note from JK M5B17 lane (received Dec 8, 2026, during B72)

**Source:** JK M5B17 crew, bug-class sweep (cross-port, per Nate's Dec 4 rule).

**The conviction (JK side, closed):** JK's ETC1 codec's PACK-PIXIDX convention was wrong in three facets:
1. Colour blocks are **little-endian u64 words**.
2. The selector index is **((1−p1)<<1)|(p1^p2)**, not the raw index.
3. The selector scan runs **180°-rotated within the block**.

JK's fix made its encoder byte-identical to tex3ds on every byte-exact vector.

**Jak relevance (UNCHECKED):** the M5B17 crew's audit note flags that Jak's converter
(`fr3_to_tex.cpp`) may carry the same bug class.

**B72 disposition: HELD — outside B72 scope.** B72 is the ladder/compiler/global-family
build (CL1+CL2 fold-in, method-slot mechanism, patch regen); it does not touch texture
conversion or the colour-correctness thread (the ice-blue cast was already convicted to
the harness-line converter's vertex-colour bake, a different slice from the gk-lite line —
see build71-worklog / colour research). This note is recorded here so the check is not lost:
when a Jak build next touches texture conversion or colour correctness, audit
`fr3_to_tex.cpp` against the three facets above with byte-exact vectors before shipping.
