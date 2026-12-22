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

The 3DS side is wired behind `JAK_MIPS2C` (off in `build.sh`):

- `check.sh` builds `build/libmips2c_gk.a` (set `ARM_CXX` and `ARM_AR` to
  devkitARM's tools for a real build), and the 3DS Makefile links it with
  `JAK_MIPS2C=1`, stopping with a message if it is missing.
- `gklite.c` answers `gk_m2c_symbol_cell` from its symbol table and, before
  binding the gap stubs, binds `gk_m2c_entry_N` for each function the
  library registers (`particle-adgif`, `sp-launch-particles-var`,
  `sp-process-block-2d`, `sp-process-block-3d`), so the
  game's own particle launcher runs instead of a stub.

Still to do before particles show: run the game's own sprite step in the
port's draw tail and draw the sprites it sends (OpenGOAL's Sprite3 reads
that data on the PC).
