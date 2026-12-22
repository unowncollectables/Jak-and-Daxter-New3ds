# mips2c on the 3DS port (work in progress)

The port leaves some of the game's helper functions as gap stubs
(`source-*/source/gk_gapfns.h`): routines the original game wrote in MIPS
assembly, which OpenGOAL ships as C++ translations in
`game/mips2c/jak1_functions/`. Particles, sky, water and shadows all need
them. This folder builds those translations, unchanged, from the pinned
jak-project checkout (`tools/opengoal/UPSTREAM_COMMIT`) for the port's ARMv6
target. Nothing from jak-project is copied here.

What the port supplies instead of OpenGOAL's PC runtime:

- `shim/immintrin.h`: the eight SSE intrinsics `vu.h` uses, as plain C.
  `test_shim.cpp` checks them against real SSE bit for bit (800,000 lanes,
  with NaN, infinities and signed zeros).
- `shim/game/runtime.h`: only `g_ee_main_mem`, set to the port's game memory.
- `shim/game/kernel/jak1/kscheme.h`: only `intern_from_c`, answered from the
  port's own symbol table.

With those three, `sparticle_launcher.cpp` (`particle-adgif`,
`sp-launch-particles-var`) compiles for ARMv6 with no errors. Its one
warning, an unused `args` in mips2c's `jalr`, is the missing 32-bit ARM call
path in step 1 below:

    JAK_PROJECT=/path/to/jak-project sh check.sh

Still to do before any of it runs:

1. A call bridge: an ARM entry per function that copies the port's GOAL
   call (arguments r0 to r7, process r9, memory base r10, symbol table r11)
   into the function's registers (a0 to a3, t0 to t3, s6, s7), runs it and
   returns v0 in r0; and a `jalr` path back into GOAL with the same mapping
   (mips2c's `jalr` has no 32-bit ARM case).
2. Binding those entries in place of the gap stubs, behind a switch.
3. The renderer for what the functions feed (sprites for particles).
