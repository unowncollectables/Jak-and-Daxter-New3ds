# Build 63 worklog: GOOS compile-time forms, first defstates, ladder past main

Dec 7, 2026. Tree `phase1/spike2-b63`. Follows the B62 hardware PASS
(syms=2896 funcs=2319, PLAY-LINKED, misses display-loop/title-start only,
no BAD lines, no repeat of the duplicate top lines).

## What changed
- **seval/desfun forms are now kept** (mkcorpus_boot, mkcorpus_game,
  game_ladder). B62 treated them as load-time code and skipped them. They
  are compile-time GOOS state: gstate's `*defstate-type-stack*` and
  sparticle-launcher-h's `*last-field-id*`. That class was the biggest
  failure in B62 (247 gaps: 122 defstate, 125 defpart). No runtime code.
- **Retry pass** (`LADDER_RETRY=1`): after the walk, every gap that failed
  on a missing or forward symbol is retried per object, in bisected
  batches, on top of the full corpus. **93 forms recovered.** The corpus
  now holds **57 defstates** (B62: 0) and 46 defparts.
- **Ladder extended past main:** gd 263..272 (collide-cache, relocate,
  memory-usage, entity, path, vol, navigate, aligner, effect-control,
  water). Stopped at 272 on the time-box.
- Totals: 234 objects, 3,413 forms OK, 464 gaps, 1,020 defuns.

## display-loop: still a miss (next blocker)
It needs `*entity-debug-inspect*`. That is defined not in entity.gc but in
pc/pckernel-h.gc, inside a `(when *debug-segment* ...)` block holding its
deftype, `new` method and `(define ... (new 'debug ...))`. The whole block
is skipped as load-time code. Fix in B64: unwrap that block (debug segment
on) and serve `(new 'debug X)` from the global heap, the same way as the
G5 `'global` path.

## 64-bit gap (not closed, not cheap)
shift >= 32 (96 gaps) and true 64-bit constants (51 gaps, including main-cheats
and entity-remap-names) need register pairs through the ARMv6 regalloc and
emitter. The current high-word rule only covers proven shl->sar domains.
Truncating to 32 bits would be wrong. Deferred to a dedicated rung.

## Result
- Slice: syms=3217, funcs=2673, types=335, statics=151,972, fixups=4,298.
- Gate ALL-PASS (qemu), bootarm 8/8, zero BADTYPE/BADID/BAD statics.
- CIA `builds/JakP0-Build63.cia`, SHA1 `9243440a6dd512dce73240cd6f7a4d91026fc475`,
  968,128 B, TMD 63.0.0, TID 0004000004A4D000.
- Drift vs the B40 elf: harness/kernel symbols only, no libctru/citro3d.
  clean-guard OK. SD unchanged.
- corpus-b61.gc is 3.03 MB, over the clean-guard cap, so it is tracked as
  `corpus-b61.gc.gz` (578 KB, the exact ladder output). hostgate unzips it.
  Replay cannot rebuild it exactly yet: old defmethod keys collide (name
  "m ((this" not "m type"), so retried-form placement is ambiguous. Fix the
  key in B64.
