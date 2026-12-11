# Build 66 worklog: texture IDs / art constants + ladder to 286

Dec 7, 2026 (batch; qemu-gated; no hardware test planned). Tree `phase1/spike2-b66`.

## Texture-ID decision (defpart `(:texture (name tpage))`)
Root cause: the IDs were never missing data. OpenGOAL's own source tree already
carries them. `engine/gfx/texture/texture-h.gc` does
`(import "goal_src/jak1/engine/data/tpages.gc")` and `.../textures.gc`
(`def-tex name tpage idx` -> constants such as `starflash-effects`).
`engine/data/art-h.gc` imports `art-elts.gc`, `joint-nodes.gc` and `part-groups.gc`
(the `*-ja` and `group-*` names). The ladder classified `import` as load-time exec
and dropped it.

**Approach:** the ladder now accepts `(import "goal_src/jak1/engine/data/*.gc")`.
That includes texture-h, which sits in the B59 base, so it was handled specially.
goalc reads those files from the jak-project checkout at compile time.
- Nothing new is committed to this repo. The ladder record stores only form indices.
- The tables are metadata only: names to (tpage, index) integers, with no pixels or
  disc bytes. They have the same provenance as the rest of the goal_src we already
  compile and ship.
- The texture *pixels* (tpage files) still load at runtime from the user's own ISO/DGO.

**Alternative, if Nate wants it stricter:** build the name -> id table at install
time from the user's ISO tpage directory (`tpage-dir`) and resolve at runtime.
That needs a runtime lookup in place of compile-time constants (~1 batch).
To revert: drop 'import' from DEF_HEADS and re-run the ladder.

## Ladder
- The imports added texture-h (2) and art-h (3).
- Walked gd 282..286: progress-static, progress-part (72/72), progress-draw,
  progress and progress-pc.
- The retry of 16 texture/art-blocked objects recovered:
  - collectables-part 89/89, target-part 71/71, weather-part 19/19, powerups 20/20
  - hud-classes 34/38, generic-obs 23/26, water 22/23, target 15/26, target2 20/30
  - crates 15/18, collectables 8/10, ambient 8/10, game-save 5/6
  - target-handler 4/6, target-death 4/6, cam-states 3/10
- Totals: 249 objects, 4,387 forms (+573), 1,204 defuns, 295 gaps.
- Record `gklite/ladder-b66-stop286.json`. Replay is byte-identical.

## Fixes
- **Statics overflow** (295,616 B > 256 KiB): the region is now 0xC000..0x80000
  (464 KiB). The manifest fixup word index is u32 (goalc) and the u16 cap is gone.
  Without this, all statics were refused.
- **`_M_range_check` diagnosed:** both register allocators fail on 8-argument
  calls (process-spawn / part-tracker-init). r0-r7 carry the args, leaving only
  r8/r9 for values live across the call. The v1 fallback's partial result then
  crashed codegen. It now fails with a named error
  "register allocation failed ... (GPR pressure; 8-arg call?)". Fixing it needs
  spill support around 8-arg calls in the allocator (12 forms).
- Gate ALL-PASS (W64 23/23). syms=3734 funcs=3275 types=391 statics=295616 fixups=6284.

## Remaining gaps
- 264 legacy (pre-B64, reason unrecorded; many are likely fixed now). A full retry costs about 1-2 hours of compiles.
- 12 from the 8-arg register-allocation failure.
- Names used before they are defined: *temp-options* (5), draw-string-xy-scaled (3), *pc-temp-string*, and others.
- 2 shifts >= 32 where wide mode had to bail (frame > 4 KiB or asm push).
- 2 `get_size_in_memory on NullType`.
- 64-bit args/returns: no form is blocked on this yet.
