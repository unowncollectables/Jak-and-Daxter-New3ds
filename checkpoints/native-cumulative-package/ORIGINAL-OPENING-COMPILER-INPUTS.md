# Original opening admission recipe, source-only
This is a compiler reproduction aid, not a build or a release. Use the
pinned OpenGOAL compiler and shared library with `eager-static-pairs.patch`
applied; the prepatch compiler aliased quoted title lists. Falling back
to the old `libcompiler.so` can silently reintroduce the same error.

Start from the coherent B84 reference corpus. Use the repository
`tools/rung3/mkb84_title.py` form-admission tool, replacing its two
input files with, in order, `engine/ui/credits.gc` and
`levels/village1/sequence-a-village1.gc`. Its admission reported zero
missing forms and added 21 original forms. Verify that both the linked
function and the top-level store of `start-sequence-a` are present.

Append that result, then repeat admission in this file order:
1. levels/village_common/villagep-obs.gc
2. levels/village1/assistant.gc
3. levels/village1/fishermans-boat.gc
4. levels/village1/village1-part.gc
5. levels/village1/village1-part2.gc
6. levels/village1/sage.gc
7. levels/intro/evilbro.gc
8. levels/misty/misty-part.gc
9. levels/misty/sidekick-human.gc

All 405 selected forms compiled, with no gaps. Recompile the complete
result with the same compiler, symbol seed, ELF target, and copied
native code; rerun legalize and regenerate the manifest and level-info
fixups together. Never reuse absolute addresses from a different
assembly. The added game statics require the checked layout expansion
in `recovered-title-horizon-and-opening-capacity.patch`. The historical
symbol-to-string pointer table and symbol layout remain fixed.

The resulting ARM slice contained 38 exact unbalanced right shift
expansions and 32 already-balanced blocks. Repair only the exact 38
using the existing four-byte right shift helper and preserve the 32
byte-for-byte. In the host fixture all 38 matched all 256 input vectors,
ARM stack and registers, instruction count, and all uncovered lines.
Apply the existing original random-generator stack correction if not
already installed, and retain previous authored and title queue hooks.
No original assets, generated assembly, diagnostic program, or owner
data is published here.
