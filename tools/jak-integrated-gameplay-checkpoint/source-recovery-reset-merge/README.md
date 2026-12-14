# Reset recovery: cumulative source candidate

The port's owner-authorized baseline and the same authored source patches
were replayed from retained checkpoints after the cloud reset. This is
a rebuildable source recovery point, not a new release, not the pre-reset
v218 executable, and not proof of a new native save, Blue Eco, or handheld
playthrough. The restored earlier native title was observed in Azahar;
the newest recovered gameplay source compiled and its exact guarded
crate, reward-state and sampler fixtures passed. The fresh save and
movement check remains separate.

The overlay is ordinary port source. No original data files, generated
game code, archive of extracted game assets, visual bundle, save,
executable, emulator output, or private paths belong here. The INPUT
entries identify files you must already supply from the matching local
opening ladder. They are not delivered by this checkpoint.

## Repeatable build

1. Verify the original opening compiler inputs against the INPUT rows of
   Recovery-SHA256SUMS.txt. In a new blank project create source/ and copy
   ordinary overlay files there. Copy Makefile and patch_linear_heap.py
   to the project root. Copy the three verified input source files into
   source/. The generated opening assembly stays separate from the backup.
2. In the new source/ only, check then apply recovered-authored-arm-delta.patch
   using patch --dry-run --fuzz=0 -p1 and then patch --fuzz=0 -p1.
   Verify final assembly against the GENERATED gkslice.s digest. The
   delta includes routine edits already saved individually, not a full
   generated game file.
3. Generate the private coast header, in order, with
   tools/jak-integrated-gameplay-checkpoint/export_typed_level_boundaries.py
   against the pinned OpenGOAL goal_src/jak1/engine/level/load-boundary-data.gc
   and source-coast-vis-v99/emit-authored-coastal-c.py against its typed output.
   Name the resulting private file private-coast-authored.inc and compare its
   GENERATED digest. Do not upload that generated file.
4. Reproduce the journal graphic and two autosave cards with the prior
   precursor-journal/make_journal_art.py and
   native-first-autosave-new3ds-wording/make_autosave_notice.py.
   The journal font-inputs.txt pins all three SIL OFL fonts.
   The first output is 355970 bytes; both native autosave cards are 109344.
   Validate all three digests in the GENERATED section before first build.
5. Run make NO_SMDH=1 using the known devkitARM / devkitPro installation.
   Source recovery is checked by source digests, successful native linking
   and independent tests; the executable must still show ordinary gameplay
   and progression with exact authorized assets.
