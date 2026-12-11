# Build 67 worklog: deferred static/global defines + ladder to gd 291

Dec 7, 2026 (batch; qemu-gated; no hardware test planned). Tree `phase1/spike2-b67`.
CIA `JakP0-Build67.cia`, version 63.4.0, SHA1 `61aaf65d2fe437fd6fcf3dbd91349076f7e73f00` (1,318,336 B).

## Ladder (gd 287 -> 291)
- Walked credits (3), projectiles (46), ocean (9), ocean-vu0 (2) and ocean-texture (10).
- The ocean-mid walk ran >10 min at gd 292. I stopped there and replayed the partial record to 291.
  The next batch starts at gd 292 (ocean-mid).
- The ladder now runs a **frozen goalc** (`LADDER_GOALC=./armv6-bin/goalc-frozen-b66`,
  libs in `$JAK_TOOLCHAIN/goalc-frozen/b66`), so goalc rebuilds can't disturb a running ladder.
- Totals: 292 objects, **4,841 forms** (+454 over B66), 1,231 defuns, 290 gaps.
  Record `gklite/ladder-b67-stop291.json`; corpus replay is byte-identical.

## Fixes
1. **Deferred static/global defines (`LADDER_DEFER=1`).** `(define X (new 'static|'global ...))`
   used to be dropped. These defines are now held and bisected in one end pass
   (`;; ---- Build 67 deferred static/global defines ----`), which runs before RETRY.
   The pass, plus the follow-on retry, recovered roughly 450 forms.
2. **`(unless *X-alloced* ...)` blocks unwrap** like debug-segment blocks.
   This takes care of progress-pc's `*temp-options*`.
3. **Deferred defines must not re-allocate base globals.** A deferred re-define of
   `*random-generator*` / `*identity-matrix*` and 9 other B59 vectors broke the G5 gate,
   so `classify` now returns `dup` for those.
4. **`DEFER_DENY` (5 global defines).** Each of these crashed the qemu boot, traced with gdb:
   - `*texture-pool*`: new method -> `initialize!`, which is a gap
   - `*sp-particle-system-2d/3d*`: new method calls an undefined function
   - `*matrix-engine*`: `boxed-array handle`, where handle is not a runtime type
   - `*backup-load-state*`: new method -> `reset!`, which is a gap
   The 8 forms that depend on them were also left out.
5. **Layout.** Statics grew to 482,220 B, more than the old 464 KiB region.
   `GK_STATIC_REGION` is now 0x94000 (0xC000..0xA0000); the type table moved to `GK_TYPE_OFF` 0xA0000,
   with 0x60000 (744 types). goalc's 0xC000 statics base is unchanged.
6. goalc: added a `GOALC_RA_DEBUG=<function>` env hook that prints regalloc debug (diagnostic only).

## Not done
- **8-arg spill (12 forms): not cheap.** At the call, 11 values are live against 10 GPRs:
  r0..r7 args, the function value, and 2 values live across the call.
  The v2 spill-temp fallback fails, and v1 then fails the constraints.
  I tried forcing non-call variables onto the stack; that still fails, so I reverted it.
  A real fix needs call-site argument staging through the stack (pre-spill args and reload just before `blx`).
  That is about 1 batch. `draw-string-xy-scaled` hits the same issue through the 8-arg `new 'stack font-context`.
- `*pc-temp-string*` (`new 'global 'string`) is deferred and kept. `*temp-options*` is fixed by fix 2.
- The 5 DENY globals need their gap methods compiled first (texture-pool `initialize!`, load-state `reset!`,
  the sparticle helpers).

## Gate
hostgate ALL-PASS; W64 bit-exact PASS. `GK init syms=4038 funcs=3327 types=461 statics=482220 fixups=8911`.
build.sh: TMD parse-back 63.4.0. clean-guard OK. drift vs B66: only the gk_* data tables (fixups, names) grew; no host-code drift.
