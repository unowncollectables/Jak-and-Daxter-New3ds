# Makes the VU arithmetic of OpenGOAL's vu.h and mips2c_private.h compile
# to straight-line code, in build copies of the two headers (the checkout
# itself is not changed, and no arithmetic is: the same operations on the
# same lanes in the same order).
#
# Every operation there is a member function with a run-time loop over the
# four lanes that tests a mask, and the mask is a constant at every call.
# GCC -O2 leaves most of them out of line for ARM, so one four-lane add
# costs a call and about forty instructions for four additions. Inlined
# and unrolled, the mask tests fold away.
s/^  void \([a-z0-9_]*\)(\(Mask\|DEST\) /  __attribute__((always_inline)) inline void \1(\2 /
s/^  \(u32\|u16\) \([a-z0-9_]*\)(\(Mask\|DEST\) /  __attribute__((always_inline)) inline \1 \2(\3 /
s/^    for (int i = 0; i < 4; i++) {$/#pragma GCC unroll 4\n&/
