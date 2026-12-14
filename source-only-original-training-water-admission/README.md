# Restore the original Geyser Rock inland pond actor

The same integrated Azahar build that opened and crossed the real Blue
Eco door also earned its Power Cell. Continuing down the original shore
rather than trying to cut through the overlapping cliff, Jak walked to
the bottom below the visible pond. His feet settled at y=9.87 m, inside
the authored water region, whose original surface is y=16.0 m. The
engine already contains the water-volume base methods and original
`water-anim` parent; the Training-specific type was not linked.

This addition runs just the original Training water type, its ripple
definition, and the original override, after the established top level.
It uses the level's own original volume, height, flags and spawn rules.
It does not move the player or create an alternate wake or door route.
The existing separate New 3DS rendering of the pond is left in place.

## Source-only reproduction

1. Extract into a private file using
   `extract-authored-training-water-forms.py <pinned training-obs.gc> <new forms>`.
2. Use the existing pinned append-only OpenGOAL ARMv6 compiler, front-end
   context from the existing stock gate compiler-only corpus and the
   *current integrated candidate's* ordered symbol seed.
   Compile only these forms, with `GOALC_ARMV6_APPENDIX_BASE=0xf4c20`.
   The exact prior image ends at `0xf4c18`; two zero words align only the
   new section. No original static word or prior registry entry changes.
3. Run `stage-authored-training-pond-appendix.py <prior candidate>
   <work containing water-appendix.s and water-appendix.h>
   <existing prepare-appendix-boundary.py> <new candidate folder>`.
   It checks the prior 3DSX digest, expected stats, and unchanged static
   prefix. Run the existing `legalize_slice.py` on the separate
   `training-pond-distinct.s` into `source/goalc_training_pond_appendix.s`.
4. In the staged folder the prior `source/gkslice.s` is a link for Make
   dependency tracking only. Assemble the new merged instructions from
   `merged-gkslice.s.gz` into `build/gkslice.o` before running
   `make NO_SMDH=1`. Specifically, pipe the decompressed assembler into
   `arm-none-eabi-gcc -g -march=armv6k -mtune=mpcore -mfloat-abi=hard
   -mtp=soft -x assembler -c - -o build/gkslice.o`. Keep the sealed base
   unchanged; do not rebuild its shared object paths in place. Restore
   the full merged source from that gzip before regenerating its object.

The 132-byte appendix adds one original type, two symbols, two native
functions and two typed fixups. The exact resulting 3DSX built with the
same toolchain and 48 MiB linear allocation, SHA-256
`21705b6251217f698cbabfae2d9d00ddf3179eec378d9c9f9f088a5c514be557`.
Runtime behavior and the end of Training were not verified by this
compile checkpoint. No original game contents, save, or binary are
included.

Initial isolated checks cold-loaded the genuine two-Cell test bank and
confirmed that the original Training entity resolves to the newly linked
native type. It remained dormant at both the edge and center of the
original pond, so its volume was not assigned to Jak yet. This is a
narrowed-down activation blocker, not a verified swimming fix.
