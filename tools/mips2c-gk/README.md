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

The call bridge is written and compiles for ARMv6 (`check.sh` builds the
objects):

- `mips2c_gk_arm.s`: `gk_m2c_entry_N`, what a GOAL call lands on for
  function N (GOAL passes arguments in r0 to r7, the process in r9, the
  memory base in r10, the symbol table in r11, and takes the result in r0;
  see `tools/opengoal/armv6-goalc-target.patch`), and `gk_m2c_call_goal8`
  for calls from a translated function back into GOAL.
- `mips2c_gk.cpp`: builds the translated function's registers from that
  call (a0 to a3, t0 to t3, s6 process, s7 symbol table, a 64 KiB stack in
  game memory), runs it and returns v0. It also answers `intern_from_c`
  and the function table's `reg` from the port.
- `jalr-arm.sed`: adds the 32-bit ARM case to mips2c's `jalr` in a build
  copy of `mips2c_private.h`. The checkout itself is not changed.

Still to do before any of it runs:

1. Add these files to the 3DS build (C++ next to the port's C) behind a
   switch, `JAK_MIPS2C`, and have the port supply `gk_m2c_symbol_cell`.
2. Bind `gk_m2c_entry_N` in place of the gap stubs for the functions
   `gk_m2c_init` registers.
3. Run the game's own sprite step in the draw tail and draw its sprites.
