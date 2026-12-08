# Jak — Gap Retry Report (Dec 7, 2026)

## Headline

**Gap total unchanged: 311.** The retry sweep could not be executed in this
session — blocked by two independent, named causes (§1). Everything that can
be established by reading the B68 record and the committed ladder tool has
been established (§2–§5), so the run is now a single approval plus a single
toolchain transfer away from executing exactly as specced.

## 1. Why the retry did not run

1. **Execution-risk flag on the returned tree.** The `proper-handover` clone
   (this session's copy at `~/workspace/jak-proper-work/`, head `dca1492` =
   Build 68, matching the claims audit) failed the runtime's execution-risk
   check on arrival. Running its code — the ladder, the frozen goalc, the
   hostgate — is prohibited without Nate's explicit go-ahead. This report is
   therefore built from plain-text reading only: the ladder record, the
   committed `game_ladder.py` source, and the B65–B68 worklogs. No file in
   the clone was executed, built, or modified; no branch was created.
   (Same caution the SD-package audit applied to this clone.)
2. **The toolchain is not on this machine.** The ladder needs
   `$JAK_TOOLCHAIN/goalc-frozen/b68` (the frozen goalc + libs), a
   jak-project checkout (`goal_src/jak1`, read via `JAK_PROJECT`), and the
   ladder out-dir — all of which lived in Grok's WSL `~/jak-toolchain`
   (per the tree's AGENTS.md) and were never transferred. This machine has
   no `~/jak-toolchain`. The repo carries only the source side:
   `tools/opengoal/armv6-goalc-target.patch` + `UPSTREAM_COMMIT` +
   `seed-symbols-b35.txt`. Rebuilding goalc from those is possible in
   principle, but the B68 record replays byte-for-byte only against the
   frozen binary; a rebuilt compiler that differs in any codegen detail
   invalidates replay identity — and rebuilding is itself execution of
   flagged content, gated by (1) regardless.

**To unblock, in order:** (a) Nate's go-ahead to execute code from the
returned tree; (b) Grok's `~/jak-toolchain` transferred here (frozen b68
goalc + libs + jak-project checkout), or a sanctioned rebuild-and-freeze of
goalc from the committed patch with replay verified byte-for-byte against
`ladder-b68-stop326.json` before any retry output is trusted; (c) Grok's
uncommitted 14-line `game_ladder.py` edit obtained and committed first, if
it still exists (see §4) — otherwise the retry runs on the committed tool
with the limitation named in §4.

## 2. Verified census of the 311 gaps (from `ladder-b68-stop326.json`)

Read directly from the B68 record (327 objects, stop=326). The handover's
buckets reconcile as follows:

| Bucket | Count | Source |
|---|---|---|
| Legacy gaps (recorded `err: "legacy-gap"`) | **253** | record |
| Superseded retry artifacts | 2 | record |
| Live gaps with current-compiler errors | 56 | record |
| **Total** | **311** | record ✓ |

- The worklog/handover say "255 legacy". The record holds 253
  legacy-marked entries; the only other non-current entries are the 2
  "superseded by a later retried defmethod" forms (progress-draw's
  `draw-progress` / `draw-notice-screen`, replaced by progress-pc's
  retried defmethods at B68). 253 + 2 = 255 reconciles the counts **if**
  the worklog lumped the superseded pair into the legacy figure — stated
  as the plausible reconciliation, not a proven fact.
- The 253 legacy gaps span **80 objects**; largest clusters: collide-cache
  15, res 14, mood 11, target 11, target2 10, texture 9, knuth-rand 7,
  speedruns 7, cam-states 7, drawable 7. By kind: 107 defun, 84 defmethod,
  26 defstate, 24 defbehavior, 11 defun-debug, 1 deftype.
- **"Stale B61-era errors" is stronger than "stale": the errors are gone.**
  The committed tool's re-keying path writes the literal string
  `legacy-gap` in place of the original error (see §4). For all 253, the
  record contains no error text at all — current behaviour is knowable
  only by recompiling, which is precisely the blocked run.

## 3. The 56 live-error gaps, triaged by root

All 56 carry genuine B68-compiler errors in the record:

- **Missing-global family — 40 gaps.** PC-only or never-defined globals
  and their cascades: `*atx*` ×7, `*temp-options*` ×5, `*ATX-settings*` ×4,
  `*mood-override-table*` ×2, `*hud-parts-pc*` ×2,
  `dma-add-process-drawable-hud-with-hud-lights` ×2 (cascade), plus 18
  singletons/cascades across the atx, subtitle, hud-pc and progress-pc
  clusters (`*subtitle-text-heap*`, `*SUBTITLE-bank*`, `*pc-dead-pool*`,
  `*progress-scroll*`, `*language-remap-info-pc*`,
  `*carousell-frame-rate-150fps*`, `*debug-temp-string*`,
  `*music-flava-name-list*`, `*hud-pc-lights*`,
  `process-drawable-joint-callback-pc`, `group-dark-eco-box-explosion`,
  4× "Unrecognized symbol … as head of form", 4× "No method or function
  named …" second-order failures in subtitle/ocean).
  - The handover's "progress-pc options (8 forms)" = exactly the 8 gaps
    in the `progress-pc` object; their recorded proximate errors are the
    missing `*temp-options*` cluster (the handover's root-cause note —
    `game-option` lacking `option-disabled-func` under the non-PC
    progress-h deftype — is upstream of these; both readings are recorded
    here, the record's errors are the proximate ones).
  - Cascade structure matters for the retry: several of the 40 are
    second-order (a form failing only because an earlier form in its
    object is itself a gap — subtitle and hud-pc chains). A retry pass
    recovers children for free when a root lands.
- **Unsupported IR — 8 gaps.** Int128Math3Asm ×6 (ocean-mid ×2,
  ocean-transition ×2, ocean-near ×1, eye ×1) and 64-bit shift ≥ 32 ×2
  (collectables `pickup` defstate, hud `hud-collecting` defstate). These
  need compiler work (new ARMv6 codegen), not retries — a retry will
  re-confirm them unchanged. One further ocean gap
  (`sphere-cull-for-ocean`, Int128) roots 2 more "No method named"
  failures in ocean-mid.
- **`get_size_in_memory` on NullType — 3 gaps** (crates `art-init`,
  crates `params-init`, ocean `update-ocean`). Compiler/type-system
  issue, retry-invariant until fixed.
- **Compiler crash — 1 gap** (collectables `vent-pickup`:
  `vector::_M_range_check` inside goalc codegen). Retry-invariant until
  the compiler bug is fixed; also the one gap whose retry attempt costs
  a compiler abort rather than an error line.
- Remaining 4 of the 56 are the "No method named" second-order entries
  counted in the missing-global family above.

## 4. The committed tool, the retry mechanism, and Grok's missing edit

Read from the committed `tools/rung3/game_ladder.py` (409 lines):

- **The retry mechanism already exists in the committed tool.**
  `LADDER_RETRY=1` (or a comma list of objects) runs a final pass that
  re-expands each gapped object, bisects its gap forms against the full
  accumulated corpus, appends recoveries as "Build 63 retry" sections,
  removes them from the gap lists, and records them in `retried_idx`
  (963 entries in the B68 record). The B68 worklog itself prescribes it:
  "a RETRY=1 sweep is worth a batch."
- **Where `legacy-gap` comes from:** the bootstrap/replay re-keying path
  replaces each legacy gap's error with the literal marker (comment in
  source: "legacy gap list: keep the recorded errors, re-keyed" — the
  code does the opposite; the marker is all that survives).
- **The committed retry does not refresh errors.** Its bisection helper
  discards the compiler's error return; a gap that still fails keeps its
  old `err` string. A committed-tool retry therefore produces the
  recovery half of the outcome table (compiled) but records **no** new
  errors for survivors — their outcomes would exist only in the run's
  stdout, the same failure mode that already ate Grok's interrupted run.
- **Grok's missing 14-line edit — honest inference, labelled as such.**
  What the committed tool lacks for exactly this job is small and
  specific: writing fresh errors back into `ent['gaps']` for retry
  failures and/or a per-gap outcome log (compiled / new error / same
  error). An edit of ~14 lines inside the RETRY block is the plausible
  seat. **This is inference from the committed source, not knowledge of
  the edit.** It is not reinvented here: if the edit is recovered from
  Grok it should be committed before the retry runs; if it is not, the
  retry brief must add the error-writeback explicitly as new,
  attributed work — because without it the sweep cannot produce the
  per-gap outcome record this task requires.

## 5. Denied globals (outside the 311)

`DEFER_DENY` in the committed tool names exactly 5:
`*texture-pool*`, `*sp-particle-system-2d*`, `*sp-particle-system-3d*`,
`*matrix-engine*`, `*backup-load-state*`. These are defines classified
out before compilation, so they are **not** among the 311 gap forms.
Per the B67/B68 worklogs they are denied because their constructors call
gap methods; the dependency order (compile the methods first, then admit
the define) is resolved by the ladder's own defer pass during a full
run — it cannot be triaged further by reading, because the defer pass,
like the retry pass, discards the errors of defines that fail to land
(B68 headline: deferred defines 25/35 landed; the record does not name
the un-landed remainder's errors).

## 6. Expected value of the retry (grounded, not promised)

The 253 legacy gaps predate four capability landings, each of which
recovered named forms in its own build: B65 (64-bit math — cf.
knuth-rand's 7 legacy gaps, several being int64 time functions), B66
(engine/data imports — cf. texture's 9), B67 (deferred defines +
unless-alloced unwrap), B68 (8-arg calls — which alone recovered the 12
`_M_range_check` forms plus the progress/hud/font sets through this same
retry mechanism). A substantial recovery is plausible; no honest number
exists until the run. The 8 unsupported-IR gaps, 3 NullType gaps and 1
compiler-crash gap are retry-invariant and bound the best case at
311 − 12 = 299 → ≤ 253 + (recoverable share of 40 missing-global forms,
most of which need definitions authored, not retries).

## 7. Tree changes made by this session

**None.** The clone at `~/workspace/jak-proper-work/` is untouched
(read-only under the execution-risk flag; no branch created, nothing
run). The only file written is this report, in the Ghost tree.

## 8. The run, ready to execute on unblock

1. Copy `phase1/spike2-b68` → `phase1/spike2-b69` in the returned tree
   (tree rule: never edit a shipped tree); bump BUILD_NUM per
   `docs/LOCAL-SETUP.md` §4.
2. Replay first: `LADDER_REPLAY=ladder-b68-stop326.json` run must
   reproduce the B68 corpus byte-for-byte (validates the toolchain).
3. Retry: same replay + `LADDER_DEFER=1` + `LADDER_RETRY=1`, frozen b68
   goalc, committed tool (+ error-writeback per §4, attributed).
4. Record per-gap outcomes for all 253 legacy + 2 superseded; re-run the
   defer pass to retest the 5 denied globals against the post-retry
   corpus.
5. Gate: qemu hostgate ALL-PASS (23 W64 + A8) on the resulting corpus
   before anything is called done; new ladder record committed with the
   build's worklog/test-card per tree rules. No push, no merge — Nate's.
