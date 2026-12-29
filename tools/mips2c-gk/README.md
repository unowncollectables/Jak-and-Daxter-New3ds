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
  library registers whose group's switch is on, so the game's own code
  runs instead of a stub:
  - `JAK_MIPS2C`: the particle system (`particle-adgif`,
    `sp-launch-particles-var`, `sp-process-block-2d`, `sp-process-block-3d`,
    from `sparticle_launcher.cpp` and `sparticle.cpp`);
  - `JAK_MIPS2C_JOINT`: the joint animation (`calc-animation-from-spr`
    with the decompression helpers it calls, and
    `cspace<-parented-transformq-joint!`, from `joint.cpp`);
  - `JAK_MIPS2C_TEXTURE`: `adgif-shader<-texture-with-update!`, which the
    game's art login uses to point every shader at its texture
    (`texture.cpp`).
  - `JAK_MIPS2C_SKY`: the sky renderer's helpers that the game's own
    `render-sky-tng` calls (`init-sky-regs`, `set-tex-offset`,
    `render-sky-quad`, `render-sky-tri`, `set-sky-vf27`,
    `set-sky-vf23-value`, with the polygon clipping they use, from
    `sky_tng.cpp`). The load-boundary debug drawers in that file are not
    built.
  - `JAK_MIPS2C` also: six methods no compiled function has a name for
    (`collide-mesh` 11, 12, 14, 15 and `collide-puss-work` 9, 10, from
    `collide_mesh.cpp` and `collide_cache.cpp`): standing on and pushed by a
    moving mesh, spheres against one, room to stand up. `gklite.c` puts them
    into the types' method slots once the engine has run its top level.
- `check.sh` also links the library into a test program with only libc
  and libstdc++ (`link_check.c` stands in for the port's own symbols), so
  a symbol the library needs and nothing supplies stops the check. That
  found one: the translated files' `ASSERT` needs `private_assert_failed`
  (OpenGOAL's `common/util/Assert.cpp`), which `mips2c_gk.cpp` now
  supplies; before this the particle library would not have linked.

The sprite step and its renderer, which make the particles show, are
`JAK_SPRITE` (see `../sprite`).

## Shadows

`check.sh` also builds OpenGOAL's `shadow.cpp` (mips2c) and its
`game/graphics/opengl_renderer/Shadow_PS2.cpp`, the shadow VU1 microcode
translated to C++, from the pinned checkout. `Shadow_PS2.cpp` compiles
against `shim/game/graphics/opengl_renderer/ShadowRenderer.h`, the port's
own stand-in for the class it belongs to (VU1 memory, registers, the
load/store helpers; no OpenGL). `shadow_vu1_gk.cpp` is the port's xgkick:
it reads the GIF fans the program kicks and solves each screen vertex back
to the point it came from, in the game's camera space, with the program's
matrix (VU1 0..3, `*math-camera*` perspective alone), scale (885.x) and
offset (884). `shadow_test.cpp` checks that round trip on the host.
`shadow_frame_test.cpp` checks a whole shadow: `shadow.cpp`'s
`shadow-execute` builds a two-joint box's volume from the memory the game
gives it, `gs_ps2.c` walks the DMA, the VU1 program runs, and the volume,
through the port's own `merc_clip_matrix`, has to hold the box's corners
and their projection, and to count to one exactly on the ground points the
box hides from the light.

## The port's own code for the busiest two (fast_gk.cpp)

`JAK_MIPS2C_FAST=1` sets `gk_m2c_fast`, and calls to `sp-process-block-2d`
(moves the particles) and `render-ocean-quad` (the far sea's squares) run
`fast_gk.cpp` in place of the translation: the same reads, sums, writes and
calls back into the game, on a structure's fields where the translation
goes through the PS2's registers one instruction at a time.
`fast_test.cpp` runs both on the same random memory as ARM programs and
compares every byte, result and call (check.sh). Instructions there: a
block of 64 particles 20.9k -> 6.7k, a sea square 3.9k -> 0.8k.
