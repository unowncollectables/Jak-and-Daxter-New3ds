# Build 19 convergence — merge record (Lane H, night shift 1, Dec 4, 2026)

Three-way merge of the Build 18 lane trees into `phase1/spike2-b19/`.
Base for the merged tree: `spike2-b18-citadel` (carries the level
table, `setupCharsCitadel()`, `MAX_CHARS` 13→16). Onto it, both
lane diffs against `spike2-b17` (source files only) were applied:

- **Skin** (`spike2-b18-skin` vs b17): 15 hunks in main.c — 13 applied
  clean, 2 hand-resolved (below); `skin_asm.s` and `skin_opt.h`
  taken wholesale from the skin tree (verified byte-identical to
  `spike2-b18-skin/source/` after the merge; no other lane touched
  them).
- **Lavatube** (`spike2-b18-lavatube` vs b17): 18 hunks in main.c —
  14 applied (several with offsets/fuzz from the citadel + skin
  growth), 4 hand-resolved (below). No other source file differs.

## Collisions and resolutions

1. **BUILD_NUM banner block (both lanes).** Both diffs replace
   `#define BUILD_NUM 17`; the citadel base already read 18, so both
   hunks failed on context. Resolved by hand: both lanes' banner
   comments (Lane C skin-round-2 summary, Lane B lavatube-cast +
   culling summary) are stacked above the define, and the define
   itself is **`#define BUILD_NUM 19`**. It is the only BUILD_NUM
   define in the tree.
2. **Char struct / MAX_CHARS (skin hunk 4).** Skin adds its sub-timer
   fields at the end of `Char` plus `skin_rate_init`, anchored on
   `#define MAX_CHARS 13` — the citadel base has 16. Resolved by
   hand: skin fields inserted verbatim, `MAX_CHARS 16` kept,
   `skin_rate_init` declared after it.
3. **LEVELS[] table (lavatube hunks 13–14).** The deliberate
   resolution, per the convergence brief:
   - `LevelDef` gains Lane B's `int cull; float cell;` fields.
   - village1 / village2 rows: unchanged except trailing `0, 0.0f`.
   - **lavatube row: title "Lavatube", cast=4, cull=1, cell=100.0f.**
   - **citadel row: keeps Lane A's title "The Citadel" and cast=3**,
     trailing `0, 0.0f` (no culling).
   - The cast-code comment now documents 3 = citadel, 4 = lavatube,
     plus the cull/cell semantics.
4. **applyLevel() (lavatube hunk 15).** The `cfg_cast` strncpy
   differed (citadel's `cast==3` ternary). Resolved as one chain:
   `cast==2 → "village2"`, `cast==3 → "citadel"`,
   `cast==4 → "lavatube"`, followed by Lane B's cull resolution
   (`cfg_cull_active` = config `cull=` if set, else the table flag;
   `cfg_cell_size = lv->cell`).
5. **FINAL/STAT printers (adjacent regions, no textual conflict).**
   Both survive: Lane B's `cull=%s drawn_tris_avg drawn_draws_avg`
   fields are in the main FINAL frame line, and Lane C's per-char
   `sub_tq/sub_walk/sub_fold/sub_bucket/sub_flush …` line is the
   appended per-character line right after it (its A/B-stability
   design preserved).
6. **Merge-introduced fix — skin-field init in the two new cast
   setups.** Lane C initialised its new `Char` fields
   (rate_div / skinned_once / sub-timers / skip counters /
   `skin_rate_init=false`) only in `setupChars()` and
   `setupCharsVillage2()`. `chars[]` is reused across levels within
   one launch, so the citadel and lavatube setups would have
   inherited stale `skinned_once`/`rate_div` from a previous level's
   cast (a stale `skinned_once` + half-rate could skip a character's
   first skinned frame onto another model's buffer). The same init
   block was added to `setupCharsCitadel()` and
   `setupCharsLavatube()`. This is the only code in the merged tree
   that is not verbatim from one of the three lane trees.

## Verification

- **Build:** clean `make` (devkitARM) in `phase1/spike2-b19/` —
  `spike2-b19.elf` / `spike2-b19.3dsx` produced. Warnings are the
  pre-existing strncpy-truncation notes and the linker GNU-stack
  note, same class as prior builds; no errors, no new warnings from
  merged code.
- **BUILD_NUM=19 at all three banner sites (disassembly, Lane D
  method):** `arm-none-eabi-objdump -d` on the compiled ELF —
  printStats console printf: `mov r1, #19` @0x103214;
  selector printf: `mov r1, #19` @0x105c64 (after consoleClear);
  log-header snprintf: `mov r3, #19` @0x105af0 with buffer size
  `mov r1, #320`. No `mov r1, #17/#18` banner remnants (the single
  #17 in the binary is an unrelated library IPC constant).
- **Host validators:** `citadel/validate_citadel_cast.py` —
  **PASS 14/14 cast rows valid**; `lavatube/census_lavatube_cast.py`
  ran clean (exit 0). Note: these validators check their lanes' own
  data/spec files, not the merged main.c table directly; the merged
  table was verified by the diff/collision audit above.
- **qemu bit-exact check for the bucket-1 unit asm — STILL OWED.**
  `which qemu-arm` / `qemu-arm-static`: absent from the VM at
  convergence time (it disappeared mid-shift during Lane C's work
  and has not returned). Not faked, not substituted: the debt from
  `phase1/merc/skin-round2.md` carries to the next convergence or
  any session where qemu-arm exists. Lane C's disassembly-diff +
  C-mirror proof stands in the meantime; hardware FINALs will show
  `b1_unit=` per character.

## Package

`builds/sdcard-b19/` = `builds/sdcard-b18/` contents with:

- `3ds/JakP0-Build18.3dsx` → `3ds/JakP0-Build19.3dsx` (new build).
- Added `jakp0/assistant-lavatube-start-lod0.j3da`,
  `jakp0/energyhub-lod0.j3da`, `jakp0/energybase-lod0.j3da`
  (from `phase1/lavatube/artgroup/`).
- **Added `jakp0/lavatube-merc.j3dm`** (from `phase1/lavatube/`) —
  DEVIATION FROM BRIEF, flagged: the brief stated it was already in
  the b18 package; it was not (verified by file-list diff).
  `setupCharsLavatube()` loads every cast model from it, so without
  it the lavatube cast cannot load at all. Energy doors need no
  .j3da (bind pose, clip = NULL in the CastEntry table).

Texture bundles verified before zipping — all five `.j3dt` md5s in
sdcard-b19 match Lane G's corrected values in
`phase1/textures/etc1a4-reissue.md` §4 exactly:
village1 `f942d4f7…`, combined `bd9f3fde…`, village2 `21b0b22f…`,
citadel `ac32b704…`, lavatube `0a2914a4…`.

Zip: `builds/jakp0-build19-sdcard.zip` — full package only,
44 files, 181,874,199 bytes unpacked (~174 MB), 60,002,572 bytes
zipped.
