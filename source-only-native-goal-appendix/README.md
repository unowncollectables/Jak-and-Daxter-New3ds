# Append-only native Training gate candidate

Use this with one existing cumulative native build. Do not replace its
generated engine with a rebuild of the older reference. The existing
working code and fixes remain authoritative, including the eye and Eco
draws, stock title, save prompt, and journal.

## Source-only reproduction
1. Build the pinned user-project/OpenGOAL compiler at
   `acf0c39262c03b9df5f4e2b7ff377c593cd2ae88`. Work in a separate compiler
   copy. `enable-compiler-appendix.py` adds optional context-only GOAL
   parsing and an aligned static base switch without changing defaults.
2. Rebuild the original host-only B84 reference corpus through the
   repository's recorded ladder-b77-stop326 and B84 title corpus machinery.
   Use the normal ordered diagnostic blocks in `scripts/hostgate.sh`.
   This reference is declaration context only, not the playable source.
3. Use `derive-original-gate-admission-driver.py` on
   `tools/rung3/mkb84_title.py`. Run the derived driver with that reference,
   `ORIGINAL_RUNG_TOOLS` pointing to `tools/rung3`, `JAK_PROJECT` pointing to
   the pinned sources, and `LADDER_GOALC` pointing to the built driver.
   On current pinned files it admitted all 23 villagep-obs and 59
   training-part forms. Append `keep-original-gate-types.gc` to its result.
4. Export the *current playable build's* ordered seed via
   `audit-generated-layout.py base/source/gkmanifest.h --write-symbol-seed path`.
   Compile only the new forms with the new compiler, passing that seed
   and environment variables `GOALC_ARMV6_FRONTEND_CONTEXT` (the reference
   corpus) and `GOALC_ARMV6_APPENDIX_BASE=0xee600` for the exact existing
   image of 927,232 bytes. Recalculate the base on any changed runtime.
5. Run `prepare-appendix-layout.py` against the existing cumulative source
   and the generated appendix, with that same numeric address. It
   stages the augmented registry and image in a new folder, preserving
   old byte and index prefixes, and rebases only the new fixup rows.
   Run the existing `legalize_slice.py` on the **separate appendix only**.
   Use `install-authored-appendix-candidate.py` on a fresh copy of the
   cumulative source, then build 3DSX in that fresh copy. The native
   runtime runs the original GOAL gate top-level, not a substitute warp.

## Evidence at this source checkpoint
- Source-only fixture passed unchanged prior statics/registry, rebased
  new fixups, duplicate function name isolation, bounds, and rejection
  cases. Real appendix: 31 functions, 16 additional symbols, 266 new
  fixups and 26,032 bytes. Original training-part, village-cam,
  warp-gate-switch and warpgate types are appended in the runtime.
- GNU ARMv6 assembly passed (four normal assembler legalization sites).
  3DSX linked **994fc36783d13bf2b7f013d1c669bfbc0ac4982455cf1c4038fd1ece62c147bb**.
  On cold Azahar boot the real linked gate definitions initialized,
  exact original title and Load Game worked, and Training drew on an
  unmodified copied earned bank. Natural use of the gate was still
  under observation when this checkpoint was produced.
- The existing separate exact dial verification also proved the
  meter drains and disappears when charge expires away from the pickup.
  That result refers to the preceding exact build, not this new link.
- No original files, generated native binary or assembled retail content
  are included. No claim of hardware playability.
