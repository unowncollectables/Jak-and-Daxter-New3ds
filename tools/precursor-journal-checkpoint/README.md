# Native Precursor Field Journal (emulator checkpoint)

The new lower screen replaces the old slab layout with one engraved journal page. Original authored art: copper frame, contour engraving, collectible medallions, hardware button glyphs, and 4×-sampled lettering composited at the native 320×240 resolution. It includes real areas, counts, and a controls reference. It is not an interactive menu. Before a valid game state, the journal displays a title page with no misleading zero collection totals.

The UI still reads the original native game-info statistics: Power Cells, total Precursor Orbs collected (not current wallet), and Scout Flies. No writes to gameplay fields or saves. No changed input mapping. The previous removal of the harness's START hold remains, and the normal APT/HOME code remains byte-identical. A real 3DS HOME-button test is not implied by the emulator check.

## Build locally without original game assets

1. Install Pillow, Unicorn for the tests, and the existing ARM cross-compiler (devkitARM).
2. Under a font root, provide Eczar Bold as `eczar/Eczar_700Bold.ttf`, DM Sans Regular as `dm-sans/DMSans_400Regular.ttf`, and DM Sans Bold as `dm-sans/DMSans_700Bold.ttf`. Both SIL OFL license texts are beside this source. The verified font SHA-256 values, in order, are in `font-inputs.txt`.
3. Run `python3 make_journal_art.py . --fonts /absolute/fonts/root` and `bash build_companion_hud.sh /path/to/arm-none-eabi`.
4. Run `python3 test_journal_arm.py .` for native ARM draw/control and buffer checks. No original disc, dump, or save is an input.
5. For the private emulator bridge only, run `python3 make_journal_candidate.py <exact verified V2b CXI> . <new private CXI>`. The bridge accepts only the exact V2b baseline hash already recorded in code. Source release builds should link the same authored data normally, rather than rely on this absolute-address bridge.

The patcher grows the initialized data segment over the prior exactly zero-filled BSS and puts only the new art beyond it. Stock objects keep their old addresses. An inverse byte comparison proves that existing payloads, services, HOME path and all non-UI code are unchanged. The original icon and other ExeFS data are moved intact, and both content and header hashes are checked/rebuilt. The artwork is pre-rendered into the framebuffer format, not redrawn with dynamic geometry. The renderer still checks only every eighth tick and skips framebuffer writes when area, totals and dirty state are unchanged.

Do not commit any assembled fragment, generated artwork, rendered screenshot, game files, saves, or patched executable. This checkpoint does not change main or the builder.
