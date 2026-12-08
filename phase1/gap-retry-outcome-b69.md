# Jak — Gap Retry Outcome, Build 69 sweep (Dec 8, 2026)

Companion to `gap-retry-report.md` (the census that specced this run).
Executed on branch `b69-gap-retry` in the returned tree
(`~/workspace/jak-proper-work/`), tree `phase1/spike2-b69/`, under Nate's
explicit go-ahead (Dec 7, 2026 17:44 EST).

## Trust check: PASSED (the precondition the first attempt failed)

The first trust check (Dec 7) failed because `jak-toolchain.zip` carried
an earlier compiler (`goalc-armv6-slice`, Dec 6) that throws on true
64-bit constants. Grok then supplied the real frozen archive
(`goalc-frozen-b68.tar.gz`, SHA1 `61b9d4c1…6e49390`, matching his stated
value): binary `goalc-frozen-b68` + libs `goalc-frozen/b68/`. Wired per
the B68 worklog (binary in `jak-project/armv6-bin/`, libs in
`$JAK_TOOLCHAIN/goalc-frozen/b68`), with the same environment repairs as
the earlier slice (patchelf onto the side-loaded glibc 2.43; the
transferred Dec-6 slice binary preserved as `goalc-armv6-slice-dec6-orig`,
with `goalc-armv6-slice` now a symlink to the frozen binary so
`scripts/hostgate.sh`'s hardcoded path uses it).

Replay of `ladder-b68-stop326.json` with the frozen compiler reproduced
the B68 record **exactly**: 5,590 forms / 1,523 defuns / 311 gaps, all 327
objects' acc/gap/defun sets identical, retried_idx 963 identical, and
qemu GK init **syms=4570 funcs=3999 types=509 statics=563004
fixups=11496** — the B68 numbers to the digit. Hostgate ALL-PASS.

## The sweep

- Tool change (NEW work, Ghost, labelled in-source; not Grok's
  uncommitted edit, which was never transferred): the retry bisection in
  `tools/rung3/game_ladder.py` now writes the compiler's fresh error back
  into a surviving gap's record entry. +16/−3 lines.
- `progress-draw` was deliberately NOT retried: its only 2 gaps are
  B68's dedupe artifacts ("superseded by a later retried defmethod");
  re-landing them would duplicate progress-pc's retained
  draw-progress/draw-notice-screen asm labels — the failure B68's dedupe
  exists to prevent. They remain gaps, by design.
- Process note: the monolithic `LADDER_RETRY=1` run was killed twice by
  runtime restarts (the ladder writes its record only at the very end, so
  both sweeps were lost whole). The sweep was therefore run as an
  11-batch chain of ladder invocations, each replaying the previous
  batch's output record (the record is cumulative by design), plus a
  final defer-only pass. Batch results were deterministic against the
  monolithic run's observed prefix (knuth-rand 7/7, texture 9/9,
  res 13/14, target 0/11, …). Driver + per-batch records/logs:
  `~/workspace/jak-toolchain/out/ladder-b69-chunked/`.

## Result: 311 → 107 gaps. 5,794 forms / 1,653 defuns.

- **204 gaps closed**: 186 of the 253 legacy gaps + 18 of the 56
  live-error gaps (the live closures are mostly the predicted
  second-order cascades: the anim-tester-x, hud-pc and subtitle chains).
- **107 survive**: 67 legacy + 38 live + 2 superseded (by design).
  Every survivor now carries its **real, current error** — the 253
  legacy gaps' errors are recorded for the first time in the new record,
  `phase1/spike2-b69/gklite/ladder-b69-stop326.json`.
- Post-retry hostgate: **ALL-PASS** (W64, A8, name-check, ring model).
  GK init: syms=4704 funcs=4218 types=517 **statics=580384**
  fixups=11976. Statics still fit the B67 region (606,208 B) with
  25,824 B headroom.

## Survivors by root cause (107)

| Count | Root |
|---|---|
| 27 | Unsupported IR: Int128Math3Asm (PS2 VU-style 128-bit ops) |
| 20 | Missing global `*cpad-history-list*` — the whole target/target2 defstate core (10 + 10 defstates) |
| 12 | Unsupported IR: 64-bit shift ≥ 32 |
| ~11 | `*atx*` family missing globals (PC-only ATX settings) |
| 6 | Missing global `*transform-regs*` (background ×2, bsp ×3, debug ×1) |
| 5 | `get_size_in_memory` on NullType |
| 4 | progress-pc deeper blockers (game-option `option-disabled-func` ×2, `bind-info` ×1, deftype inconsistency ×1) |
| 3 | No method `set-sky-vf27` for `(pointer uint128)` |
| 2 | Superseded pair (by design, see above) |
| ~17 | Singletons: *music-flava-name-list*, *pc-cpp-temp-string* ×2, *hub1-cell-list*, *fallback-text(-heap)*, *display-bones*, *subtitle-text-heap*, subtitle-process/init-by-other, sphere-cull-for-ocean ×2 (Int128 cascade), load-level-subtitle-files ×2, __pc-upload-collide-frag, *carousell-frame-rate-150fps*, *language-remap-info-pc*, *debug-temp-string*, one unrecognized-symbol head |

Corrections to the census's expected survivors (8 IR / 3 NullType /
1 crash → best case 299):
- **Unsupported IR is 39, not 8.** The 8 were only the live-error ones;
  31 legacy gaps were IR-blocked all along (collide-cache alone hides 10
  Int128 forms). Int128Math3Asm is the single largest remaining root.
- **NullType is 5, not 3**: the known crates ×2 + ocean, plus two legacy
  ones unmasked by the retry (logic-target `init-target`,
  target-death defstate).
- **The compiler crash is gone.** collectables `vent-pickup` no longer
  aborts goalc (`_M_range_check`); against the post-retry corpus it
  reaches codegen and fails cleanly on the 64-bit-shift IR limit. No
  compiler abort occurred anywhere in the sweep.
- progress-pc's 8 forms advanced one blocker: `*temp-options*` now
  lands (B67 unwrap/defer), exposing the game-option type errors and
  deeper missing globals recorded above.

## Defer pass + denied globals

- Post-retry `LADDER_DEFER=1` pass: **0/10** — none of the 10 un-landed
  deferred defines landed even against the enriched corpus (their
  errors are still unrecorded by design of the defer pass).
- The 5 `DEFER_DENY` globals were retested individually against the
  final corpus (§8 step 4): **all 5 now compile** — `*texture-pool*`,
  `*sp-particle-system-2d*`, `*sp-particle-system-3d*`,
  `*matrix-engine*`, `*backup-load-state*`. The B67 denial reason
  (constructors calling gap methods) is gone compile-side. Admission is
  NOT taken here: B67's crash was at qemu boot, so un-denying them is a
  build decision gated on a boot retest, not on this compile probe.

## Null-parent census thread

B68's 8 `inherit-state null parent` errors (4 distinct children:
28120 ×1, 21896 ×1, 11688 ×3, 0 ×3) still cannot be named from host-side
records — the printed values are gk-lite boot symbol-table offsets that
index no host-side table under any candidate mapping (previous crew's
finding, unchanged). What the retry adds: defstate gaps fell 34 → 26,
and the remaining target-family defstates are now known to be blocked
on exactly one missing global, `*cpad-history-list*` (20 of the 26).
The compiled-children-gapped-parents configuration that produces the
null-parent errors therefore persists into B69 for the target family;
defining `*cpad-history-list*` (a cpad history list global the ladder
never defines) is the single highest-leverage next fix — it plausibly
clears 20 gaps and the null-parent wart's main suspect pool in one move.

## Tree state

Branch `b69-gap-retry`: `tools/rung3/game_ladder.py` modified
(writeback patch, uncommitted), `phase1/spike2-b69/` untracked as
staged, now carrying the final corpus + `ladder-b69-stop326.json` +
hostgate-regenerated `source/gkslice.s` / `gkmanifest.h`. No commits,
no pushes — Nate's, per tree rules.
