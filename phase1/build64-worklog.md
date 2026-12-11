# Build 64 worklog: display-loop links

Dec 7, 2026. Tree `phase1/spike2-b64`. Follows the B63 hardware PASS.

## Done
1. **debug-segment unwrap** (game_ladder `expand`): top-level
   `(when *debug-segment* ...)` blocks are split into their inner forms
   (debug segment treated as on). Inside such a block, a
   `(define X (new 'debug 'T))` is allowed. It runs through the type's `new`
   method and then `bridge_new_method`, which allocates from the global heap
   (the G5 path, no runtime change). `*entity-debug-inspect*` now exists:
   gate `*entity-debug-inspect* val=0x500060 PASS` (global heap).
2. **Replayable records.** Ladder records are now index-based: a stable index
   is top*1000 + sub, and `acc_idx`, `gaps[].idx` and `retried_idx` are saved.
   Defmethod keys are "method type", replacing the colliding "m ((this".
   The B63 corpus was bootstrapped from its exact text, and replay
   reproduced it byte for byte. hostgate now rebuilds corpus-b61.gc from
   the tracked `gklite/ladder-b64-stop275.json` (byte-identical, checked).
   No gz any more.
3. **display-loop was then blocked by a true 64-bit constant** (GS gif-tag
   0x9000000000008001 in dma-buffer-add-gs-set). The goalc fix is a
   *const64 -> single 8-byte store* fusion. A true 64-bit constant is
   allowed only if its value reaches exactly one 8-byte StoreConstOffset
   (single-use moves may sit in between) and no jump target lies between
   them. The low word comes from the reg; the high word goes through lr
   (reserved, and saved by every prologue). That is 36 fused stores in the
   slice. Patch regenerated: `tools/opengoal/armv6-goalc-target.patch`.
4. **Targeted retry** over main plus the 27 objects with 64-bit-constant gaps:
   display-loop, real-main-draw-hook, debug-init-buffer, sky textures,
   texture uploads, sprite-draw, generic-init-buf, render-boundary and more.
5. The ladder gained gd 273..275 (collectables-part, collectables,
   task-control). The slow per-form bisect of defpart-heavy objects stopped it there.

## Result
- **display-loop LINKED.** play, on and display-loop are all linked; none is called.
  New device verdict: `BOOT verdict=DISPLAY-LOOP-LINKED (play + display-loop linked; neither called)`.
- Slice: syms=3306, funcs=2765, types=348, statics=164,016, fixups=4,536.
  237 objects, 3,556 forms, 1,058 defuns.
- Gate ALL-PASS (qemu), bootarm 8/8 plus the inspector check. Drift: no library symbols.
  clean-guard OK. SD unchanged.

## CIA version: cap reached
The CIA version is 16 bits (major 6 / minor 6 / micro 4), so major 64 does
not exist: makerom refuses 65536. B64 ships as **63.1.0** (64..126 map to
63.(N-63).0), which still upgrades over 63.0.0. The banner/log still says
Build 64. **Nate needs to choose the long-term scheme.**

## Known issues / next
- A non-fused 8-byte GPR store still writes only the low word. This is a
  latent correctness issue from before B64; audit it in the 64-bit rung.
- main-cheats is still blocked by a 64-bit constant with multiple uses
  (needs real register pairs). The shift>=32 class is still open.
- B65: continue the ladder from 276 (process-taskable onward).
  Per-object compiles now take ~25 s because the corpus is ~3 MB.
