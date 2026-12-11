# Native bottom-screen field guide

Replace the diagnostic bottom painter with a 320×240 companion HUD. The
native game owns the numbers, not the save file at the bottom: collectible
cards display overall Power Cells, Precursor Orbs collected, and Scout Flies.
Controls are a reference rather than a new input mode. Text is drawn
directly at the physical screen resolution. Title and cinematic intro
screens do not show a misleading empty collection.

Leave exit to the 3DS application lifecycle. The only removed live-loop
behavior is the old 60-held-frame START harness exit. Stock input forwarding
and the APT lifecycle path are untouched. The companion renderer uses
existing private emulator ABI signatures and guarded native state, with no
write to gameplay or the save. Captures and the console package stay out
of this source-only checkpoint.

Build authored fragments with `bash build_companion_hud.sh /path/to/arm-none-eabi`.
The linker asserts the bounds of each replaced debug routine. Verify the
fragments with `test_companion_hud_arm.py DIR` and Unicorn. The patcher
takes only the exact already tested coherent Sage emulator image; it changes
only the previous bottom painter ranges, the hold exit, the frame callback
and the required container hashes. Actual Nintendo 3DS HOME behavior still
needs hardware verification.
