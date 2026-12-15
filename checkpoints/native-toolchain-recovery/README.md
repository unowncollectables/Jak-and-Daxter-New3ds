# Pinned compiler and B84 reference recovery

This is scratch recovery infrastructure, not the current playable tree.
Keep the cumulative renderer, native gameplay, animation, and packaging
patches independently backed up. Do not use the old context as the
next console package or graft its static addresses into another build.

1. Check out the commit in tools/opengoal/UPSTREAM_COMMIT. Apply the
   project armv6-goalc-target.patch and the optional appendix compiler
   helper from source-only-native-goal-appendix. Configure the compiler
   with the project console setting and a local NASM executable. Build
   goalc-armv6-slice. Its executable looks for a sibling data folder or
   an ancestor named jak-project. In an external Linux build directory
   add a sibling data symlink pointing to the pinned OpenGOAL root.
2. Run rebuild-b84-context.sh with absolute inputs and a new output
   directory. It reconstructs the recorded 6,502-form ladder and 33
   title forms. It inherits the B83 test fragments, applies the saved
   symbol-string constant rewrite and legalizes the generated assembly.
   It also emits `compile/gk_gapfns.h` from that pinned checkout. Do not
   copy this header from an earlier replay: a ladder run on a fresh
   account formerly omitted the PC-only callback declarations by
   searching a default checkout under HOME, even when the declared
   checkout was correctly supplied. The replay now searches the
   declared checkout and refuses to proceed without the expected
   texture and ripple callback names. These are fallback declarations
   for the reference runtime, not implementations of the ripple effects.
3. With devkitARM, a baseline validation tree can copy the existing B83
   source support and heap patcher, then overlay tracked B84 source and
   Makefile. Install the regenerated assembly/manifest/infofix and the
   new gap declarations as a set. For private testing disable Witness
   at build time (both JAK_WITNESS and JAK_WITNESS_NET set to zero).
4. Keep compilation receipts distinct from runtime verification. The
   reference build and STR change linked to 3DSX, but the regenerated
   image hashes do not equal the later integrated port pins in the
   reset-merge manifest. Recheck layout before applying absolute native
   locations; do not assume these files replace a saved cumulative tree.

The local extractor target reuses the same compiler dependencies. To
build it, configure with the repository's OpenGOAL-Owner-Preview.cmake
as CMAKE_PROJECT_jak_INCLUDE, then build jak_owner_extract, jak_owner_merc,
and jak_owner_face. Private startup preparation reproduced the original
title roster and 39 parts; conversion then generated 96 actor/camera
clips and seven drawables. The verified original GAME.CGO and exact
baseline hero rigs also regenerated both 27-track gameplay banks.
No generated code, asset, model, save, or executable is included here.

The old non-Witness baseline smoke test did not reach STR playback:
it linked and started native boot, then hit an ARM undefined instruction
before the first stream request. The rebuilt code, archives, and receipts
are recovery inputs only, not a substitute for the verified cumulative
build. Keep emulator exception output capped in repeated smoke runs.
